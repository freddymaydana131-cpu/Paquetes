#pragma once

#include <cstddef>
#include <cstdint>
#include <variant>
#include <vector>

namespace paquetes {

using Peso = std::int64_t;

struct NodoFenwickConsultado {
    std::size_t indice;
    Peso valor;
    Peso acumulado;
};

struct NodoFenwickActualizado {
    std::size_t indice;
    Peso valorAnterior;
    Peso valorNuevo;
};

using PasoFenwick = std::variant<NodoFenwickConsultado, NodoFenwickActualizado>;

struct ResultadoFenwick {
    Peso resultado = 0;
    std::vector<PasoFenwick> pasos;
};

class FenwickTree {
public:
    explicit FenwickTree(const std::vector<int>& valores);

    std::size_t tamano() const noexcept;
    Peso valorEn(std::size_t posicion) const;
    ResultadoFenwick consultar(std::size_t inicio, std::size_t fin) const;
    ResultadoFenwick asignar(std::size_t posicion, Peso nuevoValor);

private:
    static std::size_t bitBajo(std::size_t indice) noexcept;
    Peso prefijo(std::size_t fin, std::vector<PasoFenwick>* pasos) const;

    std::vector<Peso> valores_;
    std::vector<Peso> arbol_;
};

} // namespace paquetes
