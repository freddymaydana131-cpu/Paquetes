#include "paquetes/escenario.hpp"

namespace paquetes {

Escenario crearEscenarioDemo() {
    return {
        {
            {"Depósito", 76, 180},
            {"Mercado", 216, 69},
            {"Parque", 216, 285},
            {"Estación", 358, 164},
            {"Colegio", 489, 65},
            {"Hospital", 489, 278},
            {"Plaza", 611, 168},
        },
        {
            {0, 1, 340}, {0, 2, 180}, {1, 2, 210}, {1, 3, 200},
            {2, 3, 150}, {2, 5, 420}, {3, 4, 130}, {3, 5, 190},
            {3, 6, 360}, {4, 6, 190}, {5, 6, 160},
        },
        {{1, 12}, {2, 7}, {4, 15}, {5, 9}, {6, 6}},
    };
}

} // namespace paquetes
