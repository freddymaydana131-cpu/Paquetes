#pragma once

#include "paquetes/escenario.hpp"

#include <QTimer>
#include <QWidget>

#include <cstddef>
#include <optional>

class QComboBox;
class QLabel;
class QPushButton;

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
    QString nombre(NodoId nodo) const;

    Escenario escenario_;
    Grafo grafo_;
    QTimer temporizador_;
    std::optional<ResultadoDijkstra> resultado_;
    std::size_t pasoActual_ = 0;

    MapaRutas* mapa_ = nullptr;
    QComboBox* origen_ = nullptr;
    QComboBox* destino_ = nullptr;
    QPushButton* reproducir_ = nullptr;
    QPushButton* siguiente_ = nullptr;
    QPushButton* reiniciar_ = nullptr;
    QLabel* progreso_ = nullptr;
    QLabel* descripcionPaso_ = nullptr;
    QLabel* salida_ = nullptr;
};

} // namespace paquetes
