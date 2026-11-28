# Filtro térmico de falso color

## Diagrama del procesamiento

```mermaid
flowchart TD
    A["Fotograma de entrada"] --> B{"Modo de procesamiento"}
    B --> C["CPU con Mat"]
    B --> D["OpenCL con UMat"]
    C --> E["Conversión a gris"]
    D --> E
    E --> F["Ecualización del histograma"]
    F --> G["Suavizado gaussiano"]
    G --> H["Detección de bordes con Sobel X e Y"]
    H --> I["Dilatación en cruz"]
    G --> J["Realce 3 × 3 con filter2D"]
    J --> K["Paleta de falso color por píxel"]
    K --> L["Mezcla con gris oscuro según el umbral de borde"]
    I --> L
    L --> M["Fotograma térmico"]
    M --> N["Escritorio: textura dinámica en un plano 3D con cv::viz"]
    M --> O["Android: vista original + térmico y selector de etapas"]
```

**Figura 1.** Flujo compartido en C++ para escritorio y Android. Desde el gris suavizado salen dos ramas. Sobel y la dilatación generan los contornos, mientras que `filter2D` realza la intensidad que se usa para asignar el color. La paleta y la mezcla de contornos se ejecutan en CPU en ambos modos. Si se utiliza OpenCL, las matrices requeridas para esas etapas regresan de `UMat` a `Mat`. [Procesamiento compartido](../../include/FiltroTermico.hpp)

## Medición

Se compara el tiempo de procesamiento por fotograma en milisegundos, los FPS de procesamiento estimados como `1000 / tiempo en ms` y la RAM residente del proceso. El tiempo incluye los filtros, las transferencias del modo OpenCL necesarias para las vistas y la paleta térmica cuando se muestra el resultado final. La captura y el renderizado quedan fuera de esa medición. Las lecturas de RAM corresponden al proceso. La actividad de GPU se documenta por separado. [Medición en escritorio](../../docs/07-cpu-opencl.md) · [Medición en Android](../../docs/09-android-jni.md)

## Resultados en escritorio

**Tabla 1.** Pares de muestras del CSV por tamaño de Gaussiano. La morfología se mantuvo en 3 × 3, el umbral de borde en 70 y el peso de realce en 0,125. Cada celda muestra una lectura puntual redondeada a dos decimales. [CSV original](../../results/mediciones/benchmark.csv)

| Gaussiano | CPU (ms) | OpenCL (ms) | CPU (FPS) | OpenCL (FPS) | CPU RAM (MB) | OpenCL RAM (MB) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 21 × 21 | 13,67 | 11,75 | 73,16 | 85,08 | 303,34 | 301,91 |
| 25 × 25 | 11,23 | 9,77 | 89,09 | 102,34 | 259,48 | 295,15 |
| 51 × 51 | 12,51 | 12,03 | 79,94 | 83,13 | 302,36 | 300,23 |
| 75 × 75 | 16,00 | 13,53 | 62,51 | 73,91 | 303,77 | 300,78 |

OpenCL registró un tiempo menor en los cuatro pares del CSV. Con Gaussiano de 75 × 75, el tiempo pasó de 16,00 a 13,53 ms, una reducción del 15,4 % respecto de CPU calculada con los datos originales. La RAM varió entre ajustes. Cada modo cuenta con una sola muestra por tamaño en el archivo, así que estos valores describen las ejecuciones registradas.

## Resultados en Android

**Tabla 2.** Lecturas visibles en la vista dual del Samsung Galaxy A16 con GPU Mali-G57 MC2 y cámara de 640 × 480. Las capturas muestran morfología en 3, umbral en 70 y realce en 4, que corresponde a un peso de 0,125. El control Gauss en 70 se convierte a un kernel efectivo de 71 × 71 porque la aplicación ajusta los tamaños pares al siguiente impar. [Configuración de la prueba móvil](../../docs/09-android-jni.md) · [Conversión a tamaño impar](../../include/FiltroTermico.hpp)

| Gauss en pantalla | Kernel efectivo | CPU (ms) | OpenCL (ms) | CPU (FPS) | OpenCL (FPS) | CPU RAM (MB) | OpenCL RAM (MB) |
| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 5 | 5 × 5 | 49,6 | 69,9 | 20,2 | 14,3 | 123,6 | 125,6 |
| 70 | 71 × 71 | 56,9 | 90,3 | 17,6 | 11,1 | 129,3 | 144,4 |

Con Gauss en 5, OpenCL tardó 20,3 ms más que CPU. Con Gauss en 70, la diferencia fue de 33,4 ms. En el teléfono probado, el modo OpenCL registró más tiempo y RAM en ambas capturas. Las transferencias de datos, la sincronización y la paleta que se ejecuta en CPU forman parte del tiempo medido. Las capturas muestran una lectura por ajuste y modo, por lo que la comparación se limita a esas muestras. [CPU en 5](../../results/movil-cpu-gauss5.jpeg) · [OpenCL en 5](../../results/movil-opencl-gauss5.jpeg) · [CPU en 70](../../results/movil-cpu-gauss70.jpeg) · [OpenCL en 70](../../results/movil-opencl-gauss70.jpeg)

## Evidencias para el informe

- **Visualización 3D.** El efecto térmico aparece como textura en un plano inclinado y el lienzo muestra las etapas del mismo vídeo. [Captura VTK](../../results/vtk.png)
- **Actividad de GPU en escritorio.** El Administrador de tareas registra actividad de GPU del proceso `vision_parte1.exe` mientras el lienzo está en modo OpenCL. [Detalle del proceso](../../results/detalle.png)
- **Etapa intermedia en Android.** La app permite inspeccionar los bordes de Sobel con los controles visibles. [Captura de Sobel](../../results/movil-paso-sobel.jpeg)
