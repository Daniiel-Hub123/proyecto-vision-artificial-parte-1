# Procesamiento con Mat y UMat

Ejecutar `make run`. El lienzo empieza en **CPU (Mat)**. Pulsar **O** con el lienzo activo para alternar el modo. El panel térmico indica el modo seleccionado y la terminal muestra el nombre de la GPU detectada. Si OpenCV no puede habilitar OpenCL con una GPU, el programa sigue en CPU.

`aplicarFiltros` usa las mismas operaciones y parámetros para `Mat` y `UMat`. En el modo OpenCL, el fotograma pasa a `UMat` y las operaciones compatibles pueden usar la GPU. OpenCV puede recurrir a CPU para operaciones concretas. Después de `filter2D`, las imágenes vuelven a `Mat` para mostrar el lienzo y para la paleta térmica, que conserva el recorrido con `at<uchar>` y `Vec3b`.

Para el benchmark, usar el mismo vídeo, resolución y ajustes en ambos modos. Medir el procesamiento del fotograma incluyendo las transferencias y la paleta, con captura y visualización fuera de ese intervalo. El trabajo en GPU puede ser asíncrono y debe haber terminado antes de detener el cronómetro. Conservar los FPS, memoria y uso de recursos como mediciones aparte, y comprobar la actividad de la GPU durante la prueba.
