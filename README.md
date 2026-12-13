# Simulador de reparto de paquetes

Proyecto de Algorítmica II en C++17, con interfaz de escritorio en Qt 6 Widgets. El escenario local incluye un depósito, un mapa ficticio con calles bidireccionales y una lista ordenada de paradas con sus pesos de entrega.

## Estado de la primera mitad

Este hito entrega la estructura de compilación, el escenario compartido y **Dijkstra completo**, desde la selección de origen y destino hasta la animación de sus pasos y la ruta final. La tabla de entregas permite inspeccionar el escenario. La edición de pesos, Fenwick Tree y la planificación de viajes se incorporan en el siguiente hito.

## Ejecutar en Windows con MSYS2 UCRT64

Usa la terminal **MSYS2 UCRT64** y abre la raíz del repositorio. Estos paquetes cubren el compilador, el sistema de compilación y la interfaz. `--needed` omite los que ya están instalados.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-qt6-base
```

Los cuatro paquetes deben ser de UCRT64 para que el compilador y Qt usen el mismo entorno. Si algún paquete ya no está disponible en los mirrors, actualiza MSYS2 según su [guía oficial](https://www.msys2.org/docs/updating/) y vuelve a ejecutar la instalación desde UCRT64. El proyecto requiere CMake 3.21 o posterior.

```bash
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
./build/paquetes.exe
```

Para verificar solo el núcleo con CMake, configura otra carpeta con `cmake -S . -B build-core -G Ninja -DPAQUETES_BUILD_GUI=OFF` y ejecuta los comandos de compilación y pruebas sobre `build-core`. También puedes ejecutar las pruebas con g++ directamente desde la raíz.

```bash
mkdir -p build-gcc
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/dijkstra.cpp src/escenario.cpp tests/dijkstra.cpp -o build-gcc/paquetes_pruebas.exe
./build-gcc/paquetes_pruebas.exe
```

## Probar una ruta

1. Selecciona **Depósito** como origen y **Plaza** como destino. Pulsa **Calcular ruta**.
2. Pulsa **Siguiente paso** para ver cada nodo fijado y cada distancia mejorada. **Reproducir** avanza automáticamente, **Pausar** detiene el avance y **Reiniciar** vuelve al inicio de la misma consulta.
3. Al terminar, la ruta debe medir **650 m** y pasar por **Depósito → Parque → Estación → Colegio → Plaza**. Cambiar los puntos limpia la consulta y permite iniciar otra. Elegir el mismo punto en ambos campos produce una ruta de **0 m**.

## Estructura del código

| Ruta | Responsabilidad |
|---|---|
| `include/paquetes/` | Tipos y funciones públicos del núcleo C++. |
| `src/dijkstra.cpp` | Grafo con listas de adyacencia, búsqueda y reconstrucción con predecesores. |
| `src/escenario.cpp` | Escenario en memoria: puntos del mapa, calles en metros y paradas ordenadas con pesos enteros en kg. |
| `src/ui/ventana_rutas.cpp` | Formulario, tabla de entregas y reproducción de los pasos mediante `QTimer`. |
| `src/ui/mapa_rutas.cpp` | Representación del mapa y actualización visual de nodos, distancias y calles. |
| `tests/dijkstra.cpp` | Pruebas de la ruta de la demo, relajaciones, destino inalcanzable, mismo punto, entradas inválidas y distancias largas. |

La biblioteca `paquetes_core` usa la biblioteca estándar de C++. La aplicación Qt consulta el núcleo y reproduce los eventos `NodoFijado` y `DistanciaMejorada` que genera la ejecución.

Dijkstra está adaptado de `Clase08-Dijkstra.cpp`. Conserva la lista de adyacencia, las relajaciones y el `std::set` ordenado por distancia y nodo. Cuando hay una mejora, retira la entrada anterior y encola la nueva. La adaptación valida entradas, termina cuando fija el destino y reconstruye la ruta. Para `V` nodos y `E` calles, el `set` contiene como máximo `V` entradas y cada inserción o borrado cuesta `O(log(V+1))`. El tiempo total es `O((V+E) log(V+1))`. El núcleo usa `O(V)` de espacio auxiliar, más `O(V+E)` para guardar los pasos en el peor caso.

## Continuar el proyecto

1. **Fenwick Tree.** Implementar el árbol en `paquetes_core` a partir de los pesos de `Escenario::paradas`. La posición del árbol sigue el orden de entrega, que es independiente del identificador del nodo del mapa. Habilitar la edición validada de pesos y aplicar al árbol la diferencia para cada cambio. Consultar un rango inclusivo como diferencia de dos sumas prefijo y animar los índices que se visitan. En la demo, las paradas 2 a 4 suman **31 kg**.
2. **Capacidad mínima.** Leer los pesos vigentes en orden. Buscar entre el peso máximo y la suma total. Para cada capacidad, recorrer las paradas y abrir un viaje cuando el peso de la siguiente parada ya no quepa. Cada parada se entrega completa y la capacidad es factible si alcanza con **hasta tres viajes**. Mostrar la capacidad probada, los cortes entre viajes y el intervalo restante. La capacidad mínima del escenario inicial es **19 kg**.
3. **Integrar ambas vistas.** Usar la lista de paradas como fuente compartida de pesos, registrar los pasos desde cada algoritmo y conectar los controles de reproducción a la operación activa. Verificar que una edición de peso se refleje tanto en la consulta de Fenwick como en la capacidad calculada.
