cmake_minimum_required(VERSION 3.22.1)
project(vision_android LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED COMPONENTS java)

add_library(vision_android SHARED native.cpp)

# Comparte la cabecera de procesamiento del proyecto (include/FiltroTermico.hpp).
target_include_directories(vision_android PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../include"
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(vision_android PRIVATE ${OpenCV_LIBS} log)
