#pragma once

#include "paquetes/escenario.hpp"
#include "paquetes/fenwick.hpp"

#include <QTimer>
#include <QWidget>

#include <cstddef>
#include <optional>

class QComboBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;

namespace paquetes {

class MapaRutas;

class VentanaRutas : public QWidget {
public:
    explicit VentanaRutas(QWidget* parent = nullptr);

private:
    void calcularRuta();
    void reiniciarVisualizacion();
    void alternarReproduccion();
    void avanzar();
    void mostrarResultado();
    void actualizarControles();
    void consultarFenwick();
    void actualizarFenwick();
    void avanzarFenwick();
    void reiniciarFenwick();
    void actualizarControlesFenwick();
    void mostrarResultadoFenwick();
    QString nombre(NodoId nodo) const;

    Escenario escenario_;
    Grafo grafo_;
    QTimer temporizador_;
    QTimer temporizadorFenwick_;
    std::optional<ResultadoDijkstra> resultado_;
    std::size_t pasoActual_ = 0;
    FenwickTree fenwick_;
    std::optional<ResultadoFenwick> resultadoFenwick_;
    std::size_t pasoFenwickActual_ = 0;

    MapaRutas* mapa_ = nullptr;
    QComboBox* origen_ = nullptr;
    QComboBox* destino_ = nullptr;
    QPushButton* reproducir_ = nullptr;
    QPushButton* siguiente_ = nullptr;
    QPushButton* reiniciar_ = nullptr;
    QLabel* progreso_ = nullptr;
    QLabel* descripcionPaso_ = nullptr;
    QLabel* salida_ = nullptr;
    QSpinBox* inicioFenwick_ = nullptr;
    QSpinBox* finFenwick_ = nullptr;
    QSpinBox* posicionFenwick_ = nullptr;
    QSpinBox* pesoFenwick_ = nullptr;
    QTableWidget* tablaParadas_ = nullptr;
    QPushButton* reproducirFenwick_ = nullptr;
    QPushButton* siguienteFenwick_ = nullptr;
    QPushButton* reiniciarFenwick_ = nullptr;
    QLabel* progresoFenwick_ = nullptr;
    QLabel* descripcionFenwick_ = nullptr;
    QLabel* salidaFenwick_ = nullptr;
};

} // namespace paquetes
