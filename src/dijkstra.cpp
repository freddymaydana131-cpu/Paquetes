#include "paquetes/dijkstra.hpp"

#include <algorithm>
#include <set>
#include <stdexcept>
#include <utility>

namespace paquetes {

Grafo::Grafo(int cantidadNodos) {
    if (cantidadNodos < 0) {
        throw std::invalid_argument("La cantidad de nodos debe ser no negativa.");
    }
    adyacencias_.resize(cantidadNodos);
}

void Grafo::agregarCalle(NodoId a, NodoId b, int metros) {
    if (metros < 0) {
        throw std::invalid_argument("Dijkstra requiere distancias no negativas.");
    }
    auto& vecinosA = adyacencias_.at(a);
    auto& vecinosB = adyacencias_.at(b);
    vecinosA.push_back({b, metros});
    vecinosB.push_back({a, metros});
}

int Grafo::cantidadNodos() const {
    return static_cast<int>(adyacencias_.size());
}

const std::vector<Arista>& Grafo::vecinos(NodoId nodo) const {
    return adyacencias_.at(nodo);
}

ResultadoDijkstra dijkstra(const Grafo& grafo, NodoId origen, NodoId destino) {
    const int cantidadNodos = grafo.cantidadNodos();
    if (origen < 0 || origen >= cantidadNodos || destino < 0 || destino >= cantidadNodos) {
        throw std::out_of_range("El origen y el destino deben pertenecer al grafo.");
    }

    std::vector<std::optional<Distancia>> distancias(cantidadNodos);
    std::vector<NodoId> predecesores(cantidadNodos, -1);
    std::set<std::pair<Distancia, NodoId>> pendientes;
    ResultadoDijkstra resultado;

    distancias[origen] = 0;
    pendientes.emplace(0, origen);

    // Como en el ejemplo de clase, el set mantiene una entrada por nodo pendiente.
    while (!pendientes.empty()) {
        const auto [distancia, nodo] = *pendientes.begin();
        pendientes.erase(pendientes.begin());
        resultado.pasos.push_back(NodoFijado{nodo, distancia});

        if (nodo == destino) {
            resultado.distancia = distancia;
            for (NodoId paso = destino; paso != origen; paso = predecesores[paso]) {
                resultado.ruta.push_back(paso);
            }
            resultado.ruta.push_back(origen);
            std::reverse(resultado.ruta.begin(), resultado.ruta.end());
            return resultado;
        }

        for (const auto& arista : grafo.vecinos(nodo)) {
            const Distancia candidata = distancia + arista.metros;
            auto& anterior = distancias[arista.destino];
            if (anterior && candidata >= *anterior) {
                continue;
            }

            if (anterior) {
                pendientes.erase({*anterior, arista.destino});
            }
            anterior = candidata;
            predecesores[arista.destino] = nodo;
            pendientes.emplace(candidata, arista.destino);
            resultado.pasos.push_back(DistanciaMejorada{nodo, arista.destino, candidata});
        }
    }

    return resultado;
}

} // namespace paquetes
