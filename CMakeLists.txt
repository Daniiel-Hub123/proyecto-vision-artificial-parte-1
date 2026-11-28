cmake_minimum_required(VERSION 3.16)
project(ProyectoInterciclo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# La ruta local de OpenCV se indica al configurar, no se fija en este archivo.
option(VISION_CON_VIZ "Mostrar el termico en una escena 3D" ON)
if(VISION_CON_VIZ)
  find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio
              OPTIONAL_COMPONENTS viz)
else()
  find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio)
endif()

add_executable(vision_parte1 src/Principal.cpp)
target_include_directories(vision_parte1 PRIVATE include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(vision_parte1 PRIVATE ${OpenCV_LIBS})

if(VISION_CON_VIZ AND OpenCV_viz_FOUND)
  target_compile_definitions(vision_parte1 PRIVATE VISION_CON_VIZ)
  message(STATUS "Visualizacion 3D con cv::viz habilitada")
  if(WIN32)
    find_package(VTK QUIET COMPONENTS RenderingUI
                OPTIONAL_COMPONENTS freetype jsoncpp)
    if(VTK_FOUND AND TARGET VTK::RenderingUI)
      target_sources(vision_parte1 PRIVATE src/VentanaVizWindows.cpp)
      target_link_libraries(vision_parte1 PRIVATE VTK::RenderingUI)
      target_compile_definitions(vision_parte1 PRIVATE VISION_VIZ_EVENTOS_WINDOWS)
    else()
      message(WARNING "VTK RenderingUI no disponible: se usaran los eventos de cv::viz")
    endif()
  endif()
elseif(VISION_CON_VIZ)
  message(WARNING "OpenCV sin cv::viz: se usara el lienzo 2D")
endif()

message(STATUS "OpenCV encontrado: ${OpenCV_VERSION}")
