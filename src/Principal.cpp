#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/core/ocl.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <string>

using namespace std;
using namespace cv;

int tamañoImpar(int tamaño) {
  if (tamaño < 1)
    return 1;
  if (tamaño % 2 == 0)
    return tamaño + 1;
  return tamaño;
}

// Imagen es Mat o UMat. Las referencias de salida guardan cada paso.
template <typename Imagen>
void aplicarFiltros(const Imagen &frame, Imagen &gris, Imagen &ecualizada,
                    Imagen &suavizada, Imagen &bordesSobel, Imagen &bordesMorf,
                    Imagen &realzada, int kGauss, int kMorf, float a) {
  cvtColor(frame, gris, COLOR_BGR2GRAY);
  equalizeHist(gris, ecualizada);
  GaussianBlur(ecualizada, suavizada, Size(kGauss, kGauss), 0);

  // Combina los bordes horizontales y verticales.
  Imagen gX, gY, gXPos, gYPos;
  Sobel(suavizada, gX, CV_16S, 1, 0, 3, 1, 0);
  Sobel(suavizada, gY, CV_16S, 0, 1, 3, 1, 0);
  convertScaleAbs(gX, gXPos);
  convertScaleAbs(gY, gYPos);
  addWeighted(gXPos, 0.5, gYPos, 0.5, 0, bordesSobel);

  // La dilatacion en cruz engrosa los bordes de Sobel.
  Mat elementoMorf = getStructuringElement(MORPH_CROSS, Size(kMorf, kMorf));
  morphologyEx(bordesSobel, bordesMorf, MORPH_DILATE, elementoMorf);

  // Los cuatro vecinos pesan -a y el centro compensa para sumar 1.
  float pesos[3][3] = {
      {0.0f, -a, 0.0f}, {-a, 1.0f + 4.0f * a, -a}, {0.0f, -a, 0.0f}};
  // CV_32F guarda los pesos como float de 32 bits, incluidos los decimales.
  Mat kernel(3, 3, CV_32F, pesos);

  // Aplica el kernel al gris suavizado. El -1 conserva los 8 bits de entrada.
  filter2D(suavizada, realzada, -1, kernel);
}

Mat aplicarTermico(const Mat &realzada, const Mat &bordesMorf,
                   int umbralBorde) {
  // Crea la salida del mismo tamaño, con 8 bits por canal y tres canales BGR.
  Mat termico(realzada.size(), CV_8UC3);

  for (int fila = 0; fila < realzada.rows; fila++) {
    for (int columna = 0; columna < realzada.cols; columna++) {
      int gris = realzada.at<uchar>(fila, columna);
      Vec3b color;

      // Cambia de azul a cian, amarillo y rojo en orden BGR.
      if (gris <= 85) {
        color = Vec3b(255, 3 * gris, 0);
      } else if (gris <= 170) {
        int cambio = 3 * (gris - 85);
        color = Vec3b(255 - cambio, 255, cambio);
      } else {
        int cambio = 3 * (gris - 170);
        color = Vec3b(0, 255 - cambio, 255);
      }

      int borde = bordesMorf.at<uchar>(fila, columna);
      if (borde > umbralBorde) {
        // Mezcla con gris oscuro. El peso crece de 0 a 1 entre umbralBorde y
        // 255.
        double rango = 255.0 - umbralBorde;
        double peso = (borde - umbralBorde) / rango;
        for (int canal = 0; canal < 3; canal++) {
          color[canal] =
              static_cast<uchar>((1.0 - peso) * color[canal] + peso * 30);
        }
      }
      termico.at<Vec3b>(fila, columna) = color;
    }
  }

  return termico;
}

int main() {
  bool openCLDisponible = false;
  if (ocl::haveOpenCL()) {
    ocl::setUseOpenCL(true);
    if (ocl::useOpenCL()) {
      int tipoDispositivo = ocl::Device::getDefault().type();
      // Comprueba la marca de GPU entre las opciones del dispositivo.
      openCLDisponible = (tipoDispositivo & ocl::Device::TYPE_GPU) != 0;
    }
  }

  if (openCLDisponible) {
    cout << "GPU OpenCL: " << ocl::Device::getDefault().name() << endl;
    cout << "Presiona O en el lienzo para alternar entre CPU y OpenCL." << endl;
  } else {
    cout << "OpenCL sin GPU disponible. Se usara CPU." << endl;
  }
  ocl::setUseOpenCL(false);
  bool modoOpenCL = false;

  // 0 identifica la camara predeterminada. Probar 1 si hay otra camara.
  VideoCapture video(0);

  if (!video.isOpened()) {
    cerr << "Error: no se pudo abrir la camara." << endl;
    return 1;
  }

  Mat frame, gris, ecualizada, suavizada;
  Mat bordesSobel, bordesMorf, realzada;
  UMat frameCL, grisCL, ecualizadaCL, suavizadaCL;
  UMat bordesSobelCL, bordesMorfCL, realzadaCL;
  Mat lienzo, vistaBgr;
  int resultado = 0;

  namedWindow("Lienzo", WINDOW_NORMAL);

  // La posicion de cada control se lee dentro del bucle.
  createTrackbar("Kernel Gauss", "Lienzo", nullptr, 31);
  setTrackbarPos("Kernel Gauss", "Lienzo", 5);
  createTrackbar("Kernel Morf", "Lienzo", nullptr, 21);
  setTrackbarPos("Kernel Morf", "Lienzo", 3);
  createTrackbar("Umbral Borde", "Lienzo", nullptr, 255);
  setTrackbarPos("Umbral Borde", "Lienzo", 70);
  createTrackbar("Fuerza del realce", "Lienzo", nullptr, 32);
  setTrackbarPos("Fuerza del realce", "Lienzo", 4);

  cout << "Presiona ESC en el lienzo para salir." << endl;

  while (true) {
    video >> frame;

    // Comprobar antes de consultar o modificar los pixeles.
    if (frame.empty()) {
      cerr << "Error: no se pudo leer un fotograma de la camara." << endl;
      resultado = 1;
      break;
    }

    int kGauss = tamañoImpar(getTrackbarPos("Kernel Gauss", "Lienzo"));
    int kMorf = tamañoImpar(getTrackbarPos("Kernel Morf", "Lienzo"));
    int umbralBorde = getTrackbarPos("Umbral Borde", "Lienzo");
    int nivelRealce = getTrackbarPos("Fuerza del realce", "Lienzo");
    float fuerzaRealce = nivelRealce / 32.0f; // El nivel 4 da 0.125.

    if (modoOpenCL) {
      frame.copyTo(frameCL);
      aplicarFiltros(frameCL, grisCL, ecualizadaCL, suavizadaCL, bordesSobelCL,
                     bordesMorfCL, realzadaCL, kGauss, kMorf, fuerzaRealce);

      // Devuelve a Mat los pasos del lienzo y el gris realzado para la paleta.
      grisCL.copyTo(gris);
      ecualizadaCL.copyTo(ecualizada);
      suavizadaCL.copyTo(suavizada);
      bordesSobelCL.copyTo(bordesSobel);
      bordesMorfCL.copyTo(bordesMorf);
      realzadaCL.copyTo(realzada);
    } else {
      aplicarFiltros(frame, gris, ecualizada, suavizada, bordesSobel,
                     bordesMorf, realzada, kGauss, kMorf, fuerzaRealce);
    }
    Mat termico = aplicarTermico(realzada, bordesMorf, umbralBorde);

    int ancho = frame.cols;
    int alto = frame.rows;
    int margen = ancho / 2;
    if (lienzo.rows != 2 * alto || lienzo.cols != 4 * ancho) {
      lienzo = Mat::zeros(Size(4 * ancho, 2 * alto), CV_8UC3);
    }

    // Primera fila: original, gris y ecualizada.
    frame.copyTo(lienzo(Rect(margen, 0, ancho, alto)));
    cvtColor(gris, vistaBgr, COLOR_GRAY2BGR);
    vistaBgr.copyTo(lienzo(Rect(margen + ancho, 0, ancho, alto)));
    cvtColor(ecualizada, vistaBgr, COLOR_GRAY2BGR);
    vistaBgr.copyTo(lienzo(Rect(margen + 2 * ancho, 0, ancho, alto)));

    // Segunda fila: Gaussiano, Sobel, morfologia y termico.
    cvtColor(suavizada, vistaBgr, COLOR_GRAY2BGR);
    vistaBgr.copyTo(lienzo(Rect(0, alto, ancho, alto)));
    cvtColor(bordesSobel, vistaBgr, COLOR_GRAY2BGR);
    vistaBgr.copyTo(lienzo(Rect(ancho, alto, ancho, alto)));
    cvtColor(bordesMorf, vistaBgr, COLOR_GRAY2BGR);
    vistaBgr.copyTo(lienzo(Rect(2 * ancho, alto, ancho, alto)));
    termico.copyTo(lienzo(Rect(3 * ancho, alto, ancho, alto)));

    Scalar verde(0, 255, 0);
    putText(lienzo, "Original", Point(margen + 10, 30), FONT_HERSHEY_SIMPLEX,
            0.7, verde, 2);
    putText(lienzo, "Gris", Point(margen + ancho + 10, 30),
            FONT_HERSHEY_SIMPLEX, 0.7, verde, 2);
    putText(lienzo, "1. Ecualizada", Point(margen + 2 * ancho + 10, 30),
            FONT_HERSHEY_SIMPLEX, 0.7, verde, 2);
    putText(lienzo, "2. Gaussiano", Point(10, alto + 30), FONT_HERSHEY_SIMPLEX,
            0.7, verde, 2);
    putText(lienzo, "3. Sobel", Point(ancho + 10, alto + 30),
            FONT_HERSHEY_SIMPLEX, 0.7, verde, 2);
    putText(lienzo, "4. Morfologia (Grosor)", Point(2 * ancho + 10, alto + 30),
            FONT_HERSHEY_SIMPLEX, 0.7, verde, 2);
    string rotuloTermico = "5. Termico - CPU (Mat)";
    if (modoOpenCL)
      rotuloTermico = "5. Termico - OpenCL (UMat)";
    putText(lienzo, rotuloTermico, Point(3 * ancho + 10, alto + 30),
            FONT_HERSHEY_SIMPLEX, 0.7, verde, 2);

    imshow("Lienzo", lienzo);

    int tecla = waitKey(23);
    if (tecla == 27) { // 27 es el codigo de ESC.
      break;
    }
    if ((tecla == 'o' || tecla == 'O') && openCLDisponible) {
      modoOpenCL = !modoOpenCL;
      ocl::setUseOpenCL(modoOpenCL);
    }
  }

  video.release();
  destroyAllWindows();
  return resultado;
}
