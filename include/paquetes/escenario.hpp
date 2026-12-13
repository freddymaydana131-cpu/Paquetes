#pragma once

#include "paquetes/dijkstra.hpp"

#include <string>
#include <vector>

namespace paquetes {

struct PuntoMapa {
    std::string nombre;
    int x;
    int y;
};

struct Calle {
    NodoId a;
    NodoId b;
    int metros;
};

struct Parada {
    NodoId nodo;
    int pesoKg;
};

struct Escenario {
    std::vector<PuntoMapa> puntos;
    std::vector<Calle> calles;
    std::vector<Parada> paradas;

    Grafo crearGrafo() const;
};

Escenario crearEscenarioDemo();

} // namespace paquetes
