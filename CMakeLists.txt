cmake_minimum_required(VERSION 3.21)
project(Paquetes LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8)
endif()

option(PAQUETES_BUILD_GUI "Compilar la interfaz de escritorio" ON)

add_library(paquetes_core
    src/dijkstra.cpp
    src/escenario.cpp
    src/fenwick.cpp
)
target_include_directories(paquetes_core PUBLIC include)

if(PAQUETES_BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(paquetes WIN32
        src/ui/main.cpp
        src/ui/mapa_rutas.cpp
        src/ui/ventana_rutas.cpp
    )
    target_link_libraries(paquetes PRIVATE paquetes_core Qt6::Widgets)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(paquetes_pruebas tests/dijkstra.cpp)
    target_link_libraries(paquetes_pruebas PRIVATE paquetes_core)
    add_test(NAME dijkstra COMMAND paquetes_pruebas)
    add_executable(paquetes_pruebas_fenwick tests/fenwick.cpp)
    target_link_libraries(paquetes_pruebas_fenwick PRIVATE paquetes_core)
    add_test(NAME fenwick COMMAND paquetes_pruebas_fenwick)
endif()
