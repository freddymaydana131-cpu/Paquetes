# Simulador de reparto de paquetes

Proyecto de Algorítmica II en C++17. El escenario de demostración incluye un depósito, un mapa ficticio con calles bidireccionales y una lista ordenada de paradas con sus pesos de entrega.

## Estructura inicial

- `include/paquetes/` contiene los tipos públicos del núcleo.
- `src/escenario.cpp` define los puntos del mapa, las calles en metros y las paradas con pesos en kg.
- `CMakeLists.txt` compila la biblioteca del núcleo `paquetes_core`.

## Compilar el núcleo

Desde la raíz del repositorio, con un compilador de C++17, CMake 3.21 o posterior y Ninja:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Funciones previstas

1. Encontrar la ruta más corta entre dos puntos con Dijkstra.
2. Consultar pesos por tramo y actualizar pedidos con Fenwick Tree.
3. Calcular la capacidad mínima de un camión para completar el reparto en hasta tres viajes mediante búsqueda binaria.

La interfaz de escritorio usará Qt 6 Widgets para ingresar datos y reproducir los pasos de cada algoritmo.
