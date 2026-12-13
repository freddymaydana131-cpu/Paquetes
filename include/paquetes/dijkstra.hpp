#pragma once

#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

namespace paquetes {

using NodoId = int;
using Distancia = std::int64_t;

struct Arista {
    NodoId destino;
    int metros;
};

class Grafo {
public:
    explicit Grafo(int cantidadNodos);

    void agregarCalle(NodoId a, NodoId b, int metros);
    int cantidadNodos() const;
    const std::vector<Arista>& vecinos(NodoId nodo) const;

private:
    std::vector<std::vector<Arista>> adyacencias_;
};

struct NodoFijado {
    NodoId nodo;
    Distancia distancia;
};

struct DistanciaMejorada {
    NodoId desde;
    NodoId hasta;
    Distancia distancia;
};

using PasoDijkstra = std::variant<NodoFijado, DistanciaMejorada>;

struct ResultadoDijkstra {
    std::optional<Distancia> distancia;
    std::vector<NodoId> ruta;
    std::vector<PasoDijkstra> pasos;
};

ResultadoDijkstra dijkstra(const Grafo& grafo, NodoId origen, NodoId destino);

} // namespace paquetes
