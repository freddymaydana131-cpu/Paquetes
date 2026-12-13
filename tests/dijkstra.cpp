#include "paquetes/dijkstra.hpp"
#include "paquetes/escenario.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace paquetes;

namespace {

void comprobar(bool condicion, const char* mensaje) {
    if (!condicion) {
        throw std::runtime_error(mensaje);
    }
}

void pruebaMejoraUnaEntradaPendiente() {
    Grafo grafo(4);
    grafo.agregarCalle(0, 1, 10);
    grafo.agregarCalle(0, 2, 2);
    grafo.agregarCalle(2, 1, 3);
    grafo.agregarCalle(1, 3, 12);

    const auto resultado = dijkstra(grafo, 0, 3);
    comprobar(resultado.distancia == 17, "La relajación debía reducir la distancia a 17.");
    comprobar(resultado.ruta == std::vector<NodoId>{0, 2, 1, 3},
              "La ruta debía seguir el predecesor actualizado.");

    const auto fijaciones = std::count_if(resultado.pasos.begin(), resultado.pasos.end(),
                                          [](const PasoDijkstra& paso) {
        const auto* fijacion = std::get_if<NodoFijado>(&paso);
        return fijacion && fijacion->nodo == 1;
    });
    comprobar(fijaciones == 1, "Se debía retirar la entrada anterior del nodo pendiente.");
    comprobar(std::get<NodoFijado>(resultado.pasos.back()).nodo == 3,
              "La ejecución debía terminar al fijar el destino.");
}

void pruebaExtremos() {
    Grafo grafo(4);
    const int tramo = std::numeric_limits<int>::max();
    grafo.agregarCalle(0, 1, tramo);
    grafo.agregarCalle(1, 2, tramo);
    comprobar(dijkstra(grafo, 0, 2).distancia == 2 * static_cast<Distancia>(tramo),
              "Las distancias largas deben caber en el acumulador.");

    const auto sinRuta = dijkstra(grafo, 0, 3);
    comprobar(!sinRuta.distancia && sinRuta.ruta.empty(), "El destino está desconectado.");

    const auto mismaParada = dijkstra(grafo, 2, 2);
    comprobar(mismaParada.distancia == 0 && mismaParada.ruta == std::vector<NodoId>{2},
              "El origen igual al destino debe producir una distancia de cero.");
}

void pruebaEntradasInvalidas() {
    Grafo grafo(2);
    try {
        grafo.agregarCalle(0, 1, -1);
        throw std::runtime_error("Se debía rechazar una distancia negativa.");
    } catch (const std::invalid_argument&) {
    }

    try {
        dijkstra(grafo, 0, 2);
        throw std::runtime_error("Se debía rechazar un destino fuera del grafo.");
    } catch (const std::out_of_range&) {
    }
}

void pruebaEscenarioDemo() {
    const auto grafo = crearEscenarioDemo().crearGrafo();
    const auto resultado = dijkstra(grafo, 0, 6);
    comprobar(resultado.distancia == 650, "La ruta de la demo debe medir 650 m.");
    comprobar(resultado.ruta == std::vector<NodoId>{0, 2, 3, 4, 6},
              "La ruta de la demo debe pasar por Parque, Estación y Colegio.");
    comprobar(dijkstra(grafo, 6, 0).distancia == 650, "Las calles de la demo son bidireccionales.");
}

} // namespace

int main() {
    try {
        pruebaMejoraUnaEntradaPendiente();
        pruebaExtremos();
        pruebaEntradasInvalidas();
        pruebaEscenarioDemo();
        std::cout << "Pruebas de Dijkstra correctas.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
