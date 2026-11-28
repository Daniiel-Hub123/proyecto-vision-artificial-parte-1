# Procesamiento con Mat y UMat

Ejecutar `make run`. El lienzo empieza en **CPU (Mat)**. Pulsar **O** con el lienzo activo para alternar el modo. El recuadro de mediciones del lienzo indica el modo seleccionado y la terminal muestra el nombre de la GPU detectada. Si OpenCV no puede habilitar OpenCL con una GPU, el programa sigue en CPU.

`aplicarFiltros` usa las mismas operaciones y parámetros para `Mat` y `UMat`. En el modo OpenCL, el fotograma pasa a `UMat` y las operaciones compatibles pueden usar la GPU. OpenCV puede recurrir a CPU para operaciones concretas. Después de `filter2D`, las imágenes vuelven a `Mat` para mostrar el lienzo y para la paleta térmica, que conserva el recorrido con `at<uchar>` y `Vec3b`.

Para el benchmark, usar el mismo vídeo, resolución y ajustes en ambos modos. Medir el procesamiento del fotograma incluyendo las transferencias y la paleta, con captura y visualización fuera de ese intervalo. El trabajo en GPU puede ser asíncrono y debe haber terminado antes de detener el cronómetro. Conservar los FPS, memoria y uso de recursos como mediciones aparte, y comprobar la actividad de la GPU durante la prueba.

## Mediciones y exportación (Xavier)

- **Tiempo y FPS de procesamiento.** El cronómetro abarca los filtros, las transferencias del modo OpenCL y la paleta térmica. El valor de FPS se calcula como `1000 / ms`. La captura y la actualización de las ventanas quedan fuera del intervalo.
- **Memoria RAM.** Se registra la memoria física residente del proceso en Windows. La actividad de la GPU se observa en el Administrador de tareas.
- **Exportar CSV.** Cada pulsación de **G** guarda el dato de un fotograma junto con el modo y los ajustes. Para comparar, guardar varias muestras por modo tras el calentamiento. [CSV de mediciones](../results/mediciones/benchmark.csv)
- **Carga dinámica.** Se puede subir `Kernel Gauss` hasta `75` para comparar ambos modos con mayor carga.

Para repetir la prueba con la misma secuencia, compilar y pasar la ruta del vídeo al ejecutable. Con la configuración predeterminada de Windows se usa:

```powershell
make
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
.\build-make-ninja\vision_parte1.exe "C:\ruta\prueba.mp4"
```

La captura del Administrador de tareas registra actividad del proceso `vision_parte1.exe` mientras el lienzo está en OpenCL. [Evidencia de actividad de GPU](../results/detalle.png)
