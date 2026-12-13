cmake_minimum_required(VERSION 3.21)
project(Paquetes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(paquetes_core src/escenario.cpp)
target_include_directories(paquetes_core PUBLIC include)
