# Procesamiento con Mat y UMat

Ejecutar `make run`. El lienzo empieza en **CPU (Mat)**. Pulsar **O** con el lienzo activo para alternar el modo. El panel térmico indica el modo seleccionado y la terminal muestra el nombre de la GPU detectada. Si OpenCV no puede habilitar OpenCL con una GPU, el programa sigue en CPU.

`aplicarFiltros` usa las mismas operaciones y parámetros para `Mat` y `UMat`. En el modo OpenCL, el fotograma pasa a `UMat` y las operaciones compatibles pueden usar la GPU. OpenCV puede recurrir a CPU para operaciones concretas. Después de `filter2D`, las imágenes vuelven a `Mat` para mostrar el lienzo y para la paleta térmica, que conserva el recorrido con `at<uchar>` y `Vec3b`.

Para el benchmark, usar el mismo vídeo, resolución y ajustes en ambos modos. Medir el procesamiento del fotograma incluyendo las transferencias y la paleta, con captura y visualización fuera de ese intervalo. El trabajo en GPU puede ser asíncrono y debe haber terminado antes de detener el cronómetro. Conservar los FPS, memoria y uso de recursos como mediciones aparte, y comprobar la actividad de la GPU durante la prueba.

## Mediciones y exportación (Xavier)

- **Tiempo (`ms`) y FPS:** Se miden con `std::chrono::high_resolution_clock` (como en Unidad 2 - Ejemplo 9 y la guía del curso) justo antes de procesar y justo después de `ocl::finish()` y `aplicarTermico`, dejando fuera la captura de cámara y la actualización de la ventana.
- **Memoria RAM (`MB`):** `obtenerRamMB()` consulta `WorkingSetSize` del proceso en Windows mediante `GetProcessMemoryInfo`.
- **Archivo de vídeo fijo:** Se puede pasar la ruta de un vídeo como argumento (`./build/vision_parte1.exe ruta/video.mp4`) para evaluar CPU y OpenCL exactamente con los mismos fotogramas.
- **Exportar CSV (`G`):** Al presionar **G** en el lienzo, se guarda una fila en `results/mediciones/benchmark.csv` (usando `ofstream`, como en Ejemplo 1 y Ejemplo 5) con `Modo;KernelGauss;KernelMorf;UmbralBorde;FuerzaRealce;Tiempo_ms;FPS;RAM_MB`.
- **Carga dinámica:** El límite de `Kernel Gauss` se amplió hasta `75` para poder saturar la CPU y observar la diferencia de tiempo frente a OpenCL.

