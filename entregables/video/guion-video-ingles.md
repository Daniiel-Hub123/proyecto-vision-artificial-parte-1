# Video blog · Real-time false-color thermal effect

**Integrantes:** Daniel Santiago Barros Pallango y Xavier Siguachi  
**Duración sugerida:** alrededor de 4 minutos, incluidas las demostraciones. La guía pide un vídeo en inglés y no fija una duración para la Parte I.

Las indicaciones de pantalla son para la grabación. El texto bajo cada nombre se dice en inglés.

## 0:00–0:25 · Introducción

**En pantalla:** título y nombres. Grabar unos segundos de la ventana **Original | Termico**, con la imagen original completa a la izquierda y el efecto térmico a la derecha. Al terminar la escena, pulsar **C** con la ventana de comparación o el lienzo activos para ocultar la comparación y pasar al diagrama.

**Daniel**

> Hi, I’m Daniel Barros. My teammate is Xavier Siguachi. For our Computer Vision project, we built a real-time false-color thermal effect for desktop and Android. I’ll start by showing you what it looks like. We use a regular camera. The colors represent image brightness, and the dark outlines help separate objects from the background.

## 0:25–1:10 · Procesamiento

**En pantalla:** mostrar el diagrama y pasar al lienzo de escritorio. Señalar Gris, Ecualizada, Gaussiano, Sobel y Morfología. [Diagrama](../informe/01-figuras/figuras/flujo-termico.pdf)

**Daniel**

> Both versions share the same C++ image processing code. We first convert the frame to grayscale. Histogram equalization improves contrast, and Gaussian smoothing reduces small intensity changes before edge detection. Sobel detects edges in two directions. We then use dilation with a cross-shaped kernel to thicken the outlines.
>
> A second branch sharpens the smoothed image. We use its intensity to assign colors, from blue through cyan and yellow to red. Finally, we darken pixels where the edge response exceeds the threshold.

## 1:10–1:50 · Kernel propio

**En pantalla:** mostrar el kernel de abajo. Con Gauss en 5, mover **Fuerza del realce** de 0 a 32 con una mano quieta frente a la cámara. Volver a 4 antes de medir.

```text
          0      -a      0
K(a) =   -a    1 + 4a   -a
          0      -a      0
```

**Daniel**

> Our sharpening kernel is three by three. The four direct neighbors each have a weight of minus a. The center has a weight of one plus four times a, so the weights add up to one. Uniform regions keep the same intensity. Increasing a makes local brightness differences stronger. We apply this kernel with OpenCV’s filter two D function.

## 1:50–2:40 · Escritorio, OpenCL y VTK

**En pantalla:** empezar en **Termico 3D** y girar el plano con el ratón mientras el vídeo sigue en movimiento. Luego pasar al **Lienzo** y subir **Kernel Gauss** de 5 a 75. Dejar unos segundos para leer el tiempo en CPU, pulsar **O** para activar OpenCL y mostrar el tiempo con el mismo valor de Gauss. [Plano VTK](../../results/vtk.png)

**Daniel**

> On desktop, VTK displays each processed frame as a texture on a plane in an interactive 3D scene. As I rotate the view, the video keeps playing on that surface.
>
> We can increase the Gaussian kernel size to change the workload and switch between CPU and OpenCL. In OpenCL mode, OpenCV’s Transparent API can run supported operations on the GPU. The final color mapping still runs on the CPU.
>
> Here you can compare the processing time per frame in CPU and OpenCL modes using the same Gaussian kernel size.

## 2:40–3:25 · Android

**En pantalla:** grabar el teléfono en horizontal. Mostrar **Original + térmico**, elegir **Sobel** en la lista, volver a la vista dual y mover Gauss. Alternar CPU y OpenCL con los mismos ajustes en un teléfono compatible.

**Xavier**

> On Android, the camera sends frames to our shared C++ code through JNI. The default view shows the original and the thermal effect side by side. The drop-down lets us inspect intermediate results such as Sobel. The controls adjust Gaussian smoothing, dilation, the edge threshold, and sharpening strength. On a compatible phone, we can switch between CPU and OpenCL and watch the same performance indicators.

## 3:25–4:10 · Resultados y cierre

**En pantalla:** mostrar las dos gráficas. Resaltar los pares mencionados y dejar unos segundos para leer los valores. Los tiempos citados corresponden a las muestras guardadas. Presentar por separado cualquier valor distinto que aparezca en vivo. [Gráfica de escritorio](../informe/02-resultados/graficas/benchmark-escritorio.pdf) · [Gráfica de Android](../informe/02-resultados/graficas/benchmark-android.pdf)

**Xavier**

> We measured the processing time per frame and the app’s resident memory. The FPS shown here are estimated from processing time. Camera capture and screen updates are outside that measurement.
>
> In a desktop sample with a seventy-five by seventy-five Gaussian kernel, processing took sixteen milliseconds on the CPU and thirteen point five three milliseconds with OpenCL. On our Galaxy A16, with an effective kernel of seventy-one by seventy-one, the sampled times were fifty-six point nine and ninety point three milliseconds, respectively.
>
> OpenCL was faster in the recorded desktop samples, while the CPU was faster in the recorded phone samples. We observed different results on the two devices, so we report the measurements with their settings. Thank you for watching.

**Cierre en pantalla:** nombres, asignatura y repositorio. Las fuentes y el detalle de las mediciones quedan en el informe.
