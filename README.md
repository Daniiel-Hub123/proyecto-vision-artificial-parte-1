# Proyecto Interciclo · Visión Artificial

Entrega final de la Parte I del proyecto integrador de Visión Artificial de la Universidad Politécnica Salesiana, sede Cuenca, Grupo 9. La aplicación aplica un filtro térmico de falso color en tiempo real a la cámara en Windows y Android con C++ y OpenCV. Los colores representan la intensidad de la imagen y los contornos destacan los bordes.

## Integrantes

- Daniel Santiago Barros Pallango
- Xavier Stalin Siguachi Inga

## Entrega final

- [Informe final en inglés (PDF)](entregables/informe/informe_parte1_en_revisado.pdf)
- [Proyecto LaTeX para importar en Overleaf (ZIP)](entregables/informe/Informe_Interciclo_Overleaf.zip)
- [Paquete de entrega con el informe y el video de demostración en inglés (ZIP)](entregables/Proyecto_Interciclo_Entrega_Final.zip). En la copia local, el video también está en `entregables/video/Interciclo-video-final.mp4`.
- [Mediciones de escritorio (CSV)](results/mediciones/benchmark.csv) y [capturas de las pruebas](results/).

## Implementación

El [filtro compartido](include/FiltroTermico.hpp) convierte cada fotograma a gris, ecualiza el histograma y aplica suavizado gaussiano. Sobel y la dilatación en cruz producen el mapa de bordes. Un kernel de realce de 3 × 3 y una paleta de falso color generan el efecto. El mapa de bordes oscurece los contornos.

- **Windows.** El lienzo muestra las etapas intermedias y los controles. `cv::viz` y VTK muestran el efecto como una textura dinámica sobre un plano 3D interactivo. El [código de escritorio](src/) contiene el procesamiento y la visualización.
- **Android.** La [aplicación móvil](android/) usa Android NDK y JNI para invocar el filtro compartido. Muestra la cámara y el efecto lado a lado, y permite seleccionar etapas intermedias desde la interfaz.
- **CPU y OpenCL.** Las dos aplicaciones permiten ajustar el filtro y alternar entre `cv::Mat` y `cv::UMat` cuando OpenCL está disponible. La coloración final se ejecuta en CPU en ambos modos.

## Resultados

En el benchmark de escritorio con una RTX 4070 Laptop GPU y un kernel gaussiano de 75 × 75, el tiempo de procesamiento pasó de 16,00 ms con CPU a 13,53 ms con OpenCL. En el Galaxy A16, la CPU fue más rápida en los dos ajustes medidos. Con el kernel de 71 × 71, se registraron 56,9 ms con CPU y 90,3 ms con OpenCL. El informe reúne las tablas, las gráficas y las condiciones de las pruebas. Los FPS se calculan a partir del tiempo de procesamiento por fotograma y la RAM corresponde a la memoria residente del proceso.

## Ejecutar en Windows

Instala Make, CMake y Ninja y agrégalos al `PATH`. El Makefile usa por defecto el compilador UCRT64 de MSYS2 y OpenCV 5 en `C:/msys64/ucrt64`. Para la vista 3D, la instalación de OpenCV debe incluir `cv::viz` con VTK.

```powershell
make
make run
```

`make run` compila y abre la aplicación. Desde el lienzo, **O** alterna CPU y OpenCL, **G** registra la lectura del fotograma actual en el CSV y **Esc** cierra el lienzo. En la ventana térmica 3D, arrastra para girar el plano y usa la rueda del ratón para acercar o alejar.

Si MSYS2 está en otro directorio, pasa la ruta con `OPENCV_ROOT`. Se puede configurar `OPENCV_DIR` para una instalación diferente de OpenCV y `CMAKE` para indicar la ruta al ejecutable de CMake. Al cambiar de compilador o de instalación de OpenCV, usa otra carpeta con `BUILD_DIR`.

```powershell
make run OPENCV_ROOT=D:/msys64/ucrt64
```

Para ejecutar la aplicación en 2D, desactiva `cv::viz` en una carpeta de compilación independiente.

```powershell
make run BUILD_DIR=build-sin-viz CMAKE_ARGS=-DVISION_CON_VIZ=OFF
```

## Compilar para Android

1. Copia [`android/local.properties.example`](android/local.properties.example) a `android/local.properties` y configura `sdk.dir` y `opencv.sdk` con las rutas del SDK de Android y el SDK de OpenCV Android.
2. Abre `android/` en Android Studio y ejecuta la aplicación en un dispositivo. También puedes generar el APK de depuración desde PowerShell.

   ```powershell
   cd android
   .\gradlew.bat :app:assembleDebug
   ```

Para usar OpenCL, el SDK de OpenCV Android debe tener `WITH_OPENCL=ON` y el dispositivo debe exponer `libOpenCL.so`. La [documentación de Android](docs/09-android-jni.md) describe la configuración, los controles y las pruebas realizadas en el Galaxy A16.

## Documentación técnica

- [Ecualización y suavizado gaussiano](docs/03-ecualizacion-gaussiano.md)
- [Sobel y morfología](docs/04-sobel-morfologia.md)
- [Diseño del filtro térmico](docs/05-filtro-termico.md)
- [Rutas CPU y OpenCL](docs/07-cpu-opencl.md)
- [Visualización 3D con VTK](docs/08-visualizacion-vtk.md)
