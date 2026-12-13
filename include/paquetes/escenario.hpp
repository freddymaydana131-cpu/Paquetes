#pragma once

#include <string>
#include <vector>

namespace paquetes {

using NodoId = int;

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
};

Escenario crearEscenarioDemo();

} // namespace paquetes
