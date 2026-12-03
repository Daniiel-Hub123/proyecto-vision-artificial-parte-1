# Guía de defensa de Visión por Computador

**Parte I del Proyecto Interciclo · Daniel Barros y Xavier Siguachi**

## Orden de la demostración en vivo

| Quién | Qué muestra | Qué explica |
| --- | --- | --- |
| **Daniel** | **Original \| Termico** y luego el **Lienzo** | El efecto usa una cámara común. Los colores representan el brillo de la imagen y los contornos oscuros ayudan a distinguir objetos. |
| **Daniel** | `aplicarFiltros()` y la matriz **3 × 3** | Qué hacen los cuatro filtros de clase, dónde se separan las dos ramas y cómo funciona el kernel propio. |
| **Daniel** | **Termico 3D**, el Lienzo y la actividad de GPU | Gira el plano mientras se actualiza el video. Después sube **Gauss de 5 a 75**, muestra la lectura en CPU y pulsa **O** para cambiar a OpenCL con los mismos ajustes. Enseña la actividad de GPU mientras el programa sigue corriendo. |
| **Xavier** | Android en **Original + térmico**, luego **Sobel** y de vuelta a la vista dual | Cómo llega el fotograma de Java a C++ mediante JNI, cómo se reutiliza el filtro y cómo se cambia de CPU a OpenCL en el teléfono. Mantén la misma vista al comparar tiempos. |
| **Xavier** | Tablas o gráficas del informe | Qué se midió, en qué equipos y por qué las lecturas puntuales del video y las del informe se presentan por separado. |

## Daniel · Qué explicar del código

- **El flujo del filtro.** Primero se convierte el fotograma a gris. La **ecualización** mejora el contraste y el **Gaussiano** reduce pequeñas variaciones de brillo. Desde ahí salen dos ramas. **Sobel** encuentra cambios fuertes de brillo en dos direcciones y la **dilatación en cruz** engrosa esos bordes. La otra rama **realza** la imagen y le asigna colores. Al final, los bordes fuertes se oscurecen sobre la imagen coloreada. [Filtros compartidos](../include/FiltroTermico.hpp#L18)
- **El kernel propio.** El píxel central pesa `1 + 4a`, sus cuatro vecinos directos pesan `−a` y las esquinas pesan cero. Los pesos suman **1**, por eso una zona uniforme conserva su brillo. `a` es el nivel del control dividido para **32**. En **0**, el kernel deja el píxel igual. En el valor inicial **4**, `a = 0,125`. `cv::filter2D` aplica la matriz a la imagen suavizada y guarda el resultado en `realzada`. [Matriz y aplicación](../include/FiltroTermico.hpp#L39)
- **VTK.** `WImage3D` coloca la imagen térmica como textura sobre un plano. `setImage()` actualiza la textura con cada fotograma. Al girar con el ratón, cambia el punto de vista desde el que se observa el plano. [Visualización 3D](../src/Principal.cpp#L277)

## Xavier · Qué explicar del código

- **El recorrido en Android.** `onCameraFrame()` recibe el fotograma y llama a `nativeProcesar()`. JNI conecta la interfaz Java con C++. En `native.cpp`, se procesa la imagen con el filtro compartido y se devuelve la vista elegida junto con los tiempos, FPS y RAM. [Entrada en Java](../android/app/src/main/java/com/vision/interciclo/MainActivity.java#L265) · [Procesamiento en C++](../android/app/src/main/cpp/native.cpp#L49)
- **CPU y OpenCL.** `cv::Mat` se usa en la ruta CPU. `cv::UMat` permite a OpenCV enviar operaciones compatibles a la GPU cuando OpenCL está activo. La paleta y el oscurecimiento final se calculan en CPU. En Android, la ruta OpenCL recupera las matrices que necesita la vista seleccionada. [Cambio de modo y transferencias](../android/app/src/main/cpp/native.cpp#L63)
- **Los resultados que deben tener a mano.** En el benchmark de escritorio con la **RTX 4070** y **Gauss 75 × 75**, CPU tardó **16,00 ms** y OpenCL **13,53 ms**. En el **Galaxy A16** con **Gauss 71 × 71**, CPU tardó **56,9 ms** y OpenCL **90,3 ms**. En las lecturas de escritorio destacadas en el video, CPU fue más rápida. Presenten cada resultado con su equipo y condiciones. [Resultados del informe](informe/informe_parte1_en_revisado.pdf)

## Preguntas probables del profesor

| Pregunta | Respuesta corta |
| --- | --- |
| **¿Qué parte diseñaron ustedes?** | El kernel de realce, la paleta de falso color y la regla que mezcla el color con gris oscuro en los bordes fuertes. OpenCV aporta las operaciones con las que construimos el efecto. |
| **¿Por qué aplican Gauss antes de Sobel?** | Porque Sobel detecta cambios de brillo y el ruido también produce cambios. Suavizar primero reduce los bordes falsos. |
| **¿Para qué usan dos llamadas a Sobel?** | Una mide cambios en el eje X y otra en el eje Y. Tomamos sus magnitudes y las combinamos con el mismo peso para detectar bordes en ambas direcciones. |
| **¿Qué pasa si suben el umbral de borde?** | Menos píxeles superan el umbral. Quedan menos contornos oscuros y se resaltan los bordes más fuertes. |
| **¿Por qué los kernels tienen tamaño impar?** | Para tener un píxel central y la misma cantidad de vecinos a cada lado. Por eso el control en **70** produce un kernel de **71 × 71**. |
| **¿Qué significa `-1` en `filter2D`?** | Conserva la profundidad de la imagen de entrada. Aquí la salida mantiene los 8 bits de la imagen gris suavizada. |
| **¿Qué hacen `template` e `inline`?** | `template` permite que la misma función acepte `Mat` y `UMat`. `inline` permite definir funciones en la cabecera compartida sin problemas de definiciones duplicadas cuando se incluye desde varios archivos. |
| **¿Cómo saben que OpenCL está disponible?** | Al iniciar, el programa consulta OpenCL y verifica que el dispositivo sea una GPU. En la defensa, muestren el nombre detectado y la actividad de GPU. En Android también pueden enseñar el registro de **Logcat**. |
| **¿Qué miden los milisegundos, los FPS y la RAM?** | Los milisegundos corresponden al procesamiento del fotograma, incluidas las copias necesarias y la paleta cuando se genera. Los FPS son una estimación, `1000 ÷ ms`. La captura y el dibujo de la ventana quedan fuera de ese tiempo. La RAM indicada es memoria del proceso. |
| **¿Por qué llaman a `ocl::finish()`?** | Para esperar a que termine el trabajo pendiente de OpenCL antes de detener el cronómetro. |
| **¿Por qué OpenCL ganó en el informe y la CPU en el video?** | Fueron pruebas distintas. En el benchmark de escritorio, OpenCL tardó menos en los cuatro pares medidos. En las lecturas mostradas en el video, CPU tardó menos. Para saber qué explica la diferencia habría que repetir la prueba con condiciones controladas y medir cada etapa. |
| **¿Qué tomarían en cuenta si repitieran el benchmark?** | Usaríamos la misma escena, resolución, vista y parámetros para ambos modos. Haríamos varias mediciones después de un calentamiento y reportaríamos un resumen junto con el número de muestras. |
| **¿Qué tomaron de los ejemplos y dónde usaron IA?** | Señalen los ejemplos y las ayudas que declararon en el informe. Si el profesor elige un bloque marcado `#Generado con IA`, expliquen qué datos recibe, qué hace y por qué lo incorporaron. |

**Para el ensayo:** intercambien las preguntas. Xavier debe poder dibujar la matriz y explicar por qué suma **1**. Daniel debe poder explicar el recorrido **Java → JNI → C++** y la diferencia entre las pruebas de escritorio y Android. La rúbrica aplica un factor individual sobre la parte práctica, así que conviene que ambos puedan responder fuera de su sección. [Rúbrica y sustentación, págs. 2, 4 y 7–8](../../Guia-Proyecto-Integrador-Visión-Artificial-G9_.pdf)
