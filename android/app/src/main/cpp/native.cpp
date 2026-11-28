#include "FiltroTermico.hpp"
#include <android/log.h>
#include <chrono>
#include <fstream>
#include <jni.h>
#include <opencv2/core/ocl.hpp>
#include <unistd.h>

using namespace std;
using namespace cv;

// #Generado con IA: lectura de memoria RAM residente en Linux/Android (MB)
static double obtenerRamAndroidMB() {
  ifstream statm("/proc/self/statm");
  long totalPaginas = 0, residentePaginas = 0;
  if (statm >> totalPaginas >> residentePaginas) {
    long tamPagina = sysconf(_SC_PAGESIZE);
    return (residentePaginas * static_cast<double>(tamPagina)) /
           (1024.0 * 1024.0);
  }
  return 0.0;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_vision_interciclo_MainActivity_nativeTieneOpenCL(JNIEnv *, jclass) {
  if (!ocl::haveOpenCL()) {
    __android_log_print(ANDROID_LOG_INFO, "VisionInterciclo",
                        "haveOpenCL() = false");
    return JNI_FALSE;
  }
  ocl::setUseOpenCL(true);
  bool ok = ocl::useOpenCL() &&
            ((ocl::Device::getDefault().type() & ocl::Device::TYPE_GPU) != 0);
  __android_log_print(ANDROID_LOG_INFO, "VisionInterciclo",
                      "OpenCL GPU=%s ok=%d",
                      ocl::Device::getDefault().name().c_str(), ok ? 1 : 0);
  ocl::setUseOpenCL(false);
  return ok ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_vision_interciclo_MainActivity_nativeNombreGPU(JNIEnv *env, jclass) {
  if (ocl::haveOpenCL()) {
    return env->NewStringUTF(ocl::Device::getDefault().name().c_str());
  }
  return env->NewStringUTF("CPU");
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_vision_interciclo_MainActivity_nativeProcesar(
    JNIEnv *env, jclass, jlong rgbaAddr, jint kGaussIn, jint kMorfIn,
    jint umbralBorde, jint nivelRealce, jint vista, jboolean usarOpenCL,
    jdoubleArray metricasOut) {
  try {
    Mat &rgba = *reinterpret_cast<Mat *>(rgbaAddr);
    if (rgba.empty()) {
      return JNI_FALSE;
    }

    int kGauss = tamanoImpar(kGaussIn);
    int kMorf = tamanoImpar(kMorfIn);
    float fuerzaRealce = nivelRealce / 32.0f;
    bool openCLActivo = (usarOpenCL == JNI_TRUE) && ocl::haveOpenCL();
    ocl::setUseOpenCL(openCLActivo);

    Mat bgr;
    cvtColor(rgba, bgr, COLOR_RGBA2BGR);

    // #Generado con IA: medicion de procesamiento equivalente en Android (Mat/UMat)
    auto inicio = chrono::high_resolution_clock::now();

    Mat gris, ecualizada, suavizada, bordesSobel, bordesMorf, realzada, termico;
    if (openCLActivo) {
      UMat bgrCL, grisCL, ecualizadaCL, suavizadaCL;
      UMat bordesSobelCL, bordesMorfCL, realzadaCL;
      bgr.copyTo(bgrCL);
      aplicarFiltros(bgrCL, grisCL, ecualizadaCL, suavizadaCL, bordesSobelCL,
                     bordesMorfCL, realzadaCL, kGauss, kMorf, fuerzaRealce);

      // Descarga solo las matrices necesarias para la vista seleccionada.
      if (vista == 0 || vista == 7) {
        bordesMorfCL.copyTo(bordesMorf);
        realzadaCL.copyTo(realzada);
      } else if (vista == 2) {
        grisCL.copyTo(gris);
      } else if (vista == 3) {
        ecualizadaCL.copyTo(ecualizada);
      } else if (vista == 4) {
        suavizadaCL.copyTo(suavizada);
      } else if (vista == 5) {
        bordesSobelCL.copyTo(bordesSobel);
      } else if (vista == 6) {
        bordesMorfCL.copyTo(bordesMorf);
      }
    } else {
      aplicarFiltros(bgr, gris, ecualizada, suavizada, bordesSobel, bordesMorf,
                     realzada, kGauss, kMorf, fuerzaRealce);
    }

    if (vista == 0 || vista == 7) {
      termico = aplicarTermico(realzada, bordesMorf, umbralBorde);
    }

    if (openCLActivo) {
      ocl::finish();
    }
    auto fin = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(fin - inicio).count();
    double fps = (ms > 0.0) ? 1000.0 / ms : 0.0;
    double ramMB = obtenerRamAndroidMB();

    // #Generado con IA: seleccion de vista (0=Dual Original+Termico, 1..7=pasos)
    Mat salidaBgr;
    if (vista == 0) {
      salidaBgr = Mat::zeros(bgr.size(), CV_8UC3);
      int medioW = bgr.cols / 2;
      int medioH = bgr.rows / 2;
      int top = (bgr.rows - medioH) / 2;
      Mat origChico, termChico;
      resize(bgr, origChico, Size(medioW, medioH));
      resize(termico, termChico, Size(medioW, medioH));
      origChico.copyTo(salidaBgr(Rect(0, top, medioW, medioH)));
      termChico.copyTo(salidaBgr(Rect(medioW, top, medioW, medioH)));
      putText(salidaBgr, "Original", Point(10, top + 25), FONT_HERSHEY_SIMPLEX,
              0.6, Scalar(0, 255, 0), 2);
      putText(salidaBgr, "Termico", Point(medioW + 10, top + 25),
              FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 0), 2);
    } else if (vista == 1) {
      salidaBgr = bgr;
    } else if (vista == 2) {
      cvtColor(gris, salidaBgr, COLOR_GRAY2BGR);
    } else if (vista == 3) {
      cvtColor(ecualizada, salidaBgr, COLOR_GRAY2BGR);
    } else if (vista == 4) {
      cvtColor(suavizada, salidaBgr, COLOR_GRAY2BGR);
    } else if (vista == 5) {
      cvtColor(bordesSobel, salidaBgr, COLOR_GRAY2BGR);
    } else if (vista == 6) {
      cvtColor(bordesMorf, salidaBgr, COLOR_GRAY2BGR);
    } else {
      salidaBgr = termico;
    }

    cvtColor(salidaBgr, rgba, COLOR_BGR2RGBA);

    if (metricasOut != nullptr && env->GetArrayLength(metricasOut) >= 3) {
      jdouble valores[3] = {ms, fps, ramMB};
      env->SetDoubleArrayRegion(metricasOut, 0, 3, valores);
    }
    return JNI_TRUE;
  } catch (const cv::Exception &) {
    return JNI_FALSE;
  }
}
