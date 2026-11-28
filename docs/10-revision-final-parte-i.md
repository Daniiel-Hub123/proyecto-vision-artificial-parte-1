# Revisión final de la Parte I

La aplicación de escritorio y la versión Android ya están implementadas. El informe completo y el vídeo grabado quedan pendientes. Esta revisión cubre las instrucciones generales, la sustentación, la rúbrica de interciclo y las recomendaciones del PDF. [Guía del proyecto, págs. 1–8 y 14–15](../../Guia-Proyecto-Integrador-Visión-Artificial-G9_.pdf)

## Aplicación · 15 puntos

| Criterio | Estado y evidencia | Qué mostrar o completar |
| --- | --- | --- |
| Arquitectura multiplataforma, 20 % | Escritorio y Android comparten el filtro C++ con OpenCV. Android lo invoca mediante JNI. Ambos tienen rutas `Mat` y `UMat`. El repositorio documenta OpenCL en un Galaxy A16 y contiene una captura de actividad del proceso de escritorio. | Mostrar el cambio de modo en vivo. En escritorio, enseñar la actividad de `vision_parte1.exe` en Windows. En el teléfono, mostrar el nombre de GPU si OpenCL está disponible y conservar un registro de Logcat de la GPU detectada si hace falta identificar el dispositivo. |
| Calidad y diseño, 25 % | Cuatro filtros de clase implementados: ecualización, Gaussiano, Sobel y dilatación. El filtro propio añade un kernel de realce de 3 × 3 con `filter2D`, paleta de falso color por píxel y contornos según el umbral. | Explicar los pesos del kernel y por qué suman uno. Mostrar el realce con Gauss bajo y una escena con bordes definidos. El Gaussiano ya cubre el suavizado y Sobel con dilatación cubre la detección y el grosor del borde. |
| Benchmark OpenCL, 25 % | Ambas interfaces permiten variar la carga y alternar entre CPU y OpenCL. Muestran los ms, FPS de procesamiento y RAM del modo activo. El CSV y las capturas aportan pares de mediciones puntuales. | Este es el criterio que requiere más evidencia. Mostrar la comparación de ambos modos en pantalla, alternando con ajustes fijos y presentando la tabla o gráfica junto a la demostración. Para fortalecer el análisis, recoger varias lecturas por modo después del calentamiento y reportar el número de muestras. Registrar la actividad de GPU aparte de la RAM del proceso. |
| Integración espacial 3D, 30 % con `cv::viz` | El térmico de escritorio es una textura dinámica en un plano que se puede observar desde distintos ángulos. Android muestra el original y el térmico juntos y permite elegir pasos intermedios. | Girar la vista mientras el vídeo se actualiza y luego mostrar Sobel en el teléfono. Comprobar que `make run` abre **Térmico 3D** en el equipo de la defensa. La guía acepta el plano y asigna un máximo de 15 % a este criterio cuando no se puede visualizar el vídeo con `cv::viz`. |

[Filtro C++](../include/FiltroTermico.hpp) · [APK y configuración Android](09-android-jni.md) · [Evidencia de GPU](../results/detalle.png) · [CSV de escritorio](../results/mediciones/benchmark.csv) · [Captura de VTK](../results/vtk.png) · [Sobel en Android](../results/movil-paso-sobel.jpeg)

## Comprobaciones

- `make` terminó correctamente con `cv::viz` habilitado.
- En una foto de prueba de 640 × 480, OpenCV habilitó OpenCL en la RTX 2050. Al comparar el efecto de CPU y `UMat` con Gauss de 5 × 5 y 75 × 75, la diferencia media fue menor a 0,006 niveles de intensidad por canal. Esta comprobación usó una sola imagen y evaluó la coincidencia de la salida.
- El APK de prueba de la copia local contiene la biblioteca JNI del proyecto, OpenCV y el runtime de C++ para `arm64-v8a`. Los archivos Java, JNI y la cabecera compartida de esa copia coinciden con el repositorio. Para Android, la evidencia de ejecución son las pruebas y capturas existentes del equipo.
- El modo `UMat` usa la GPU en las operaciones compatibles. Las matrices requeridas vuelven a `Mat` para la paleta y el trazado de contornos por píxel. Al presentar resultados, indicar esta parte en CPU y el coste de las transferencias.
- En Android, la etiqueta de OpenCL indica el modo seleccionado. La disponibilidad de GPU se comprueba al iniciar y conviene confirmarla en el teléfono de la defensa. La RAM mostrada en ambos equipos es memoria residente del proceso. El FPS mostrado se deriva del tiempo de procesamiento y excluye cámara y renderizado.

## Informe y vídeo · 5 puntos

| Criterio de la página 8 | Estado |
| --- | --- |
| Descripción del trabajo, 35 % | Xavier está integrando introducción, problema, propuesta, conclusiones y bibliografía en su plantilla. El PDF final queda por revisar. |
| Resultados, gráficas y matemática, 25 % | Están listos los módulos de cifras y gráficas. Incorporar la justificación del kernel y explicar el trazado de contornos. Los datos existentes muestran OpenCL más rápido en los pares de escritorio y CPU más rápida en los del móvil. Reportarlos con sus ajustes y alcance. |
| Redacción, citas a artículos y esquema, 20 % | Están listos el esquema vectorial y las figuras con pies. Revisar que la bibliografía cite los ejemplos, los materiales de terceros utilizados y la asistencia de IA según la instrucción general de la página 1. Incluir artículos que respalden las técnicas explicadas. |
| Vídeo en inglés, 20 % | El guion está repartido entre Daniel y Xavier. Queda grabar y comprobar que las métricas, los controles y el plano se lean en el vídeo exportado. |

[Figuras LaTeX](../entregables/informe/01-figuras/figuras.tex) · [Resultados LaTeX](../entregables/informe/02-resultados/resultados.tex) · [Justificación del filtro](05-filtro-termico.md) · [Guion en inglés](../entregables/video/guion-video-ingles.md)

Para la bibliografía, Lindeberg (1990) puede servir como respaldo del suavizado multiescala y Maragos y Schafer (1987) para las operaciones morfológicas. Citar los artículos que se consulten y explicar cómo se relacionan con el filtro. [Scale-Space for Discrete Signals](https://www.csc.kth.se/~tony/abstracts/Lin90-PAMI.html) · [Morphological Filters, Part I](https://robotics.ntua.gr/wp-content/uploads/publications/1987_MaragosSchafer_MorphologicFilters-part1_ieeetASSP_%2Bcorrections1989.pdf)

## Antes de la defensa

1. **Probar el equipo de la demostración.** La guía recomienda preparar temprano NDK, JNI y CMake y disponer de OpenGL, VTK y OpenCL. La app Android ya se construyó con JNI. Dejar el APK instalado, autorizar la cámara y comprobar que OpenCL se pueda activar en el teléfono elegido.
2. **Presentar datos comparables.** Mantener resolución, parámetros y vista iguales en cada par CPU/OpenCL. En escritorio se puede repetir con el mismo archivo de vídeo. En Android, usar la misma escena fija y la misma vista dual. Si agregan promedios, conservar los datos individuales. Para medir FPS de la aplicación completa, contar los fotogramas mostrados por segundo como una medición adicional.
3. **Ensayar ambos la defensa.** Cada integrante debe poder explicar el peso central, los cuatro vecinos, Sobel, la dilatación, el umbral, el cambio `Mat`/`UMat`, las métricas y el mapeo de textura. La guía aplica a los 15 puntos prácticos un factor individual de sustentación. La demostración debe funcionar en vivo durante la semana de revisión de exámenes.
4. **Cerrar la documentación.** Compilar el informe de Xavier, revisar las referencias y actualizar el README si aún presenta Android como futuro. El plazo indicado en el PDF es la semana de revisión de exámenes de interciclo. El vídeo se presenta en inglés.

Las recomendaciones sobre segmentación de señas, Fourier y Telegram corresponden a la Parte II. El anexo ABET se usa para acreditación y la guía indica que queda fuera de la calificación sumativa. [Guía del proyecto, págs. 8–15](../../Guia-Proyecto-Integrador-Visión-Artificial-G9_.pdf)
