# Aplicación móvil Android (C++ nativo / JNI / OpenCL)

La carpeta `android/` implementa el mismo pipeline del proyecto en dispositivos móviles mediante **Android NDK**, **JNI** y **OpenCV 4.14.0**.

## Código compartido

- El procesamiento de imagen (`tamanoImpar`, `aplicarFiltros` y `aplicarTermico`) reside en [`include/FiltroTermico.hpp`](../include/FiltroTermico.hpp), compartido directamente entre escritorio ([`src/Principal.cpp`](../src/Principal.cpp)) y Android ([`android/app/src/main/cpp/native.cpp`](../android/app/src/main/cpp/native.cpp)).

## Interfaz y controles en Android

- **Vista dual por defecto (`Original` + `Termico`):** muestra la cámara original y el efecto térmico lado a lado conservando la relación de aspecto.
- **Lista desplegable de vistas.** Permite elegir directamente `Original + térmico`, `Original`, `Gris`, `Ecualización`, `Gaussiano`, `Sobel`, `Morfología` o `Térmico`.
- **Pantalla completa.** La barra de estado y la navegación se ocultan. Deslizar desde el borde permite recuperarlas temporalmente.
- **Botón `CPU / OpenCL`:** alterna entre `cv::Mat` y `cv::UMat` cuando el dispositivo expone `libOpenCL.so` y un SDK de OpenCV Android compilado con `-DWITH_OPENCL=ON`.
- **Sliders (`Gauss`, `Morf`, `Umbral`, `Realce`):** ajustan tamaños de kernels y parámetros en tiempo real desde el botón `Controles`.
- **Métricas en vivo:** muestra `ms`, `FPS` de procesamiento y `RAM` residente (`/proc/self/statm`).

## Configuración local

1. Copiar `android/local.properties.example` como `android/local.properties` (ignorado por Git).
2. Indicar las rutas locales de `sdk.dir` (Android SDK) y `opencv.sdk` (OpenCV Android SDK).
3. Para habilitar OpenCL GPU en Android (`cv::ocl::haveOpenCL()`), compilar OpenCV 4.14.0 para `arm64-v8a` con `-DWITH_OPENCL=ON` y declarar `<uses-native-library android:name="libOpenCL.so" android:required="false" />` en `AndroidManifest.xml`.

## Pruebas realizadas (Samsung Galaxy A16 - SM-A165M)

- **Dispositivo y GPU:** `Mali-G57 MC2 r0p1` detectada por OpenCL (`ok=1`), resolución de cámara `640 × 480`.
- **Evidencias guardadas en `results/`:**
  - `movil-cpu-gauss5.jpeg` y `movil-opencl-gauss5.jpeg`
  - `movil-cpu-gauss70.jpeg` y `movil-opencl-gauss70.jpeg`
  - `movil-paso-sobel.jpeg`
