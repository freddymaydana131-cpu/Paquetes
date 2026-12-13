#include "paquetes/fenwick.hpp"

#include <stdexcept>

namespace paquetes {

FenwickTree::FenwickTree(const std::vector<int>& valores)
    : valores_(valores.begin(), valores.end()), arbol_(valores.size() + 1, 0) {
    for (std::size_t indice = 1; indice <= valores_.size(); ++indice) {
        if (valores_[indice - 1] < 0) {
            throw std::invalid_argument("Los pesos no pueden ser negativos.");
        }
        arbol_[indice] += valores_[indice - 1];
        const auto padre = indice + bitBajo(indice);
        if (padre <= valores_.size()) {
            arbol_[padre] += arbol_[indice];
        }
    }
}

std::size_t FenwickTree::tamano() const noexcept {
    return valores_.size();
}

Peso FenwickTree::valorEn(std::size_t posicion) const {
    if (posicion == 0 || posicion > tamano()) {
        throw std::out_of_range("La posición debe estar entre 1 y N.");
    }
    return valores_[posicion - 1];
}

ResultadoFenwick FenwickTree::consultar(std::size_t inicio, std::size_t fin) const {
    if (inicio == 0 || fin < inicio || fin > tamano()) {
        throw std::out_of_range("El rango debe cumplir 1 <= inicio <= fin <= N.");
    }
    ResultadoFenwick resultado;
    const Peso sumaFin = prefijo(fin, &resultado.pasos);
    const Peso sumaAntes = prefijo(inicio - 1, &resultado.pasos);
    resultado.resultado = sumaFin - sumaAntes;
    return resultado;
}

ResultadoFenwick FenwickTree::asignar(std::size_t posicion, Peso nuevoValor) {
    if (posicion == 0 || posicion > tamano()) {
        throw std::out_of_range("La posición debe estar entre 1 y N.");
    }
    if (nuevoValor < 0) {
        throw std::invalid_argument("Los pesos no pueden ser negativos.");
    }

    ResultadoFenwick resultado;
    const Peso anterior = valores_[posicion - 1];
    const Peso delta = nuevoValor - anterior;
    valores_[posicion - 1] = nuevoValor;
    for (std::size_t indice = posicion; indice <= tamano(); indice += bitBajo(indice)) {
        const Peso valorAnterior = arbol_[indice];
        arbol_[indice] += delta;
        resultado.pasos.push_back(NodoFenwickActualizado{indice, valorAnterior, arbol_[indice]});
    }
    resultado.resultado = nuevoValor;
    return resultado;
}

std::size_t FenwickTree::bitBajo(std::size_t indice) noexcept {
    return indice & (~indice + 1);
}

Peso FenwickTree::prefijo(std::size_t fin, std::vector<PasoFenwick>* pasos) const {
    Peso acumulado = 0;
    for (std::size_t indice = fin; indice > 0; indice -= bitBajo(indice)) {
        acumulado += arbol_[indice];
        pasos->push_back(NodoFenwickConsultado{indice, arbol_[indice], acumulado});
    }
    return acumulado;
}

} // namespace paquetes
