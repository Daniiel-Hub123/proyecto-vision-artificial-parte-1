#pragma once

#include <algorithm>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

// Asegura un tamano impar >= 1 para kernels de Gaussiano y morfologia.
inline int tamanoImpar(int tamano) {
  if (tamano < 1)
    return 1;
  if (tamano % 2 == 0)
    return tamano + 1;
  return tamano;
}

// Imagen es cv::Mat o cv::UMat. Las referencias de salida guardan cada paso.
template <typename Imagen>
inline void aplicarFiltros(const Imagen &frame, Imagen &gris, Imagen &ecualizada,
                           Imagen &suavizada, Imagen &bordesSobel,
                           Imagen &bordesMorf, Imagen &realzada, int kGauss,
                           int kMorf, float a) {
  cv::cvtColor(frame, gris, cv::COLOR_BGR2GRAY);
  cv::equalizeHist(gris, ecualizada);
  cv::GaussianBlur(ecualizada, suavizada, cv::Size(kGauss, kGauss), 0);

  // Combina los bordes horizontales y verticales.
  Imagen gX, gY, gXPos, gYPos;
  cv::Sobel(suavizada, gX, CV_16S, 1, 0, 3, 1, 0);
  cv::Sobel(suavizada, gY, CV_16S, 0, 1, 3, 1, 0);
  cv::convertScaleAbs(gX, gXPos);
  cv::convertScaleAbs(gY, gYPos);
  cv::addWeighted(gXPos, 0.5, gYPos, 0.5, 0, bordesSobel);

  // La dilatacion en cruz engrosa los bordes de Sobel.
  cv::Mat elementoMorf =
      cv::getStructuringElement(cv::MORPH_CROSS, cv::Size(kMorf, kMorf));
  cv::morphologyEx(bordesSobel, bordesMorf, cv::MORPH_DILATE, elementoMorf);

  // Los cuatro vecinos pesan -a y el centro compensa para sumar 1.
  float pesos[3][3] = {
      {0.0f,       -a,        0.0f},
      {  -a, 1.0f + 4.0f * a,   -a},
      {0.0f,       -a,        0.0f},
  };
  cv::Mat kernel(3, 3, CV_32F, pesos);

  // Aplica el kernel al gris suavizado. El -1 conserva los 8 bits de entrada.
  cv::filter2D(suavizada, realzada, -1, kernel);
}

inline cv::Mat aplicarTermico(const cv::Mat &realzada,
                              const cv::Mat &bordesMorf, int umbralBorde) {
  cv::Mat termico(realzada.size(), CV_8UC3);

  for (int fila = 0; fila < realzada.rows; fila++) {
    for (int columna = 0; columna < realzada.cols; columna++) {
      int gris = realzada.at<uchar>(fila, columna);
      cv::Vec3b color;

      // Cambia de azul a cian, amarillo y rojo en orden BGR.
      if (gris <= 85) {
        color = cv::Vec3b(255, 3 * gris, 0);
      } else if (gris <= 170) {
        int cambio = 3 * (gris - 85);
        color = cv::Vec3b(255 - cambio, 255, cambio);
      } else {
        int cambio = 3 * (gris - 170);
        color = cv::Vec3b(0, 255 - cambio, 255);
      }

      int borde = bordesMorf.at<uchar>(fila, columna);
      if (borde > umbralBorde) {
        double rango = std::max(1.0, 255.0 - umbralBorde);
        double peso = (borde - umbralBorde) / rango;
        for (int canal = 0; canal < 3; canal++) {
          color[canal] =
              static_cast<uchar>((1.0 - peso) * color[canal] + peso * 30);
        }
      }
      termico.at<cv::Vec3b>(fila, columna) = color;
    }
  }

  return termico;
}
