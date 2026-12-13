#include "paquetes/fenwick.hpp"
#include "paquetes/escenario.hpp"

#include <iostream>
#include <utility>
#include <stdexcept>
#include <vector>

using namespace paquetes;

namespace {
void comprobar(bool condicion, const char* mensaje) {
    if (!condicion) throw std::runtime_error(mensaje);
}

void pruebaRangos() {
    const auto escenario = crearEscenarioDemo();
    std::vector<int> pesos;
    for (const auto& parada : escenario.paradas) pesos.push_back(parada.pesoKg);
    FenwickTree tree(pesos);
    comprobar(tree.consultar(2, 4).resultado == 31, "El rango 2..4 debe sumar 31 kg.");
    comprobar(tree.consultar(3, 3).resultado == 15, "El rango unitario debe devolver su elemento.");
    comprobar(tree.consultar(1, 5).resultado == 49, "El rango completo debe sumar 49 kg.");
    comprobar(tree.consultar(5, 5).resultado == 6, "El último índice debe poder consultarse.");
    comprobar(tree.consultar(1, 1).resultado == 12, "El primer índice debe poder consultarse.");
}

void pruebaActualizacion() {
    FenwickTree tree({12, 7, 15, 9, 6});
    const auto pasos = tree.asignar(2, 10);
    comprobar(pasos.resultado == 10, "La actualización debe confirmar el nuevo peso.");
    comprobar(tree.valorEn(2) == 10, "El valor de la posición debe actualizarse.");
    comprobar(tree.consultar(2, 4).resultado == 34, "El rango debe reflejar el delta positivo.");
    tree.asignar(2, 5);
    comprobar(tree.consultar(1, 5).resultado == 47, "El árbol debe reflejar el delta negativo.");
    tree.asignar(2, 5);
    comprobar(tree.consultar(2, 2).resultado == 5, "La asignación sin cambio debe ser estable.");
}

void pruebaEntradasInvalidas() {
    FenwickTree tree({3, 4});
    for (const auto rango : {std::pair<std::size_t, std::size_t>{0, 1}, {2, 1}, {1, 3}}) {
        try { tree.consultar(rango.first, rango.second); throw std::runtime_error("Se aceptó un rango inválido."); }
        catch (const std::out_of_range&) {}
    }
    try { tree.asignar(0, 1); throw std::runtime_error("Se aceptó una posición inválida."); }
    catch (const std::out_of_range&) {}
    try { tree.asignar(1, -1); throw std::runtime_error("Se aceptó un peso negativo."); }
    catch (const std::invalid_argument&) {}
    try { FenwickTree invalid({2, -1}); throw std::runtime_error("Se construyó con peso negativo."); }
    catch (const std::invalid_argument&) {}
}
} // namespace

int main() {
    try {
        pruebaRangos();
        pruebaActualizacion();
        pruebaEntradasInvalidas();
        std::cout << "Pruebas de Fenwick correctas.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
