# Visualización 3D de escritorio

El avance usa `cv::viz` para mostrar el térmico como textura dinámica en un plano 3D interactivo. El plano conserva la proporción del vídeo y actualiza su textura con cada fotograma. Esto corresponde al criterio de integración espacial de la Parte I.

## Uso

1. Ejecutar `make run` desde el proyecto. Si OpenCV incluye `cv::viz`, se abre **Termico 3D** junto al **Lienzo**.
2. Arrastrar dentro de la escena para girar la vista. Usar la rueda del ratón para acercar o alejar.
3. Usar los trackbars, **O** para alternar CPU y OpenCL, y **G** para guardar una medición desde el lienzo. Salir con **Esc** desde el lienzo.

## Implementación y prueba

`Viz3d` contiene la escena. `WImage3D` crea el plano y `setImage` actualiza la textura. El procesamiento y el cronómetro se ejecutan antes de actualizar ambas ventanas.

En Windows, si CMake encuentra `VTK::RenderingUI`, `VentanaVizWindows.cpp` adapta el manejo de eventos. Windows puede pausar el vídeo mientras se arrastra una ventana por la barra de título. El procesamiento continúa al soltarla.

Se comprobó la compilación con y sin `cv::viz`. Con fotogramas sintéticos se verificó la actualización de la textura, el giro de la vista y la reanudación del vídeo después de mover ambas ventanas.
