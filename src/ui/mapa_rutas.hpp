#pragma once

#include "paquetes/escenario.hpp"

#include <QGraphicsView>

#include <map>
#include <utility>
#include <vector>

class QGraphicsEllipseItem;
class QGraphicsLineItem;
class QGraphicsSimpleTextItem;
class QResizeEvent;

namespace paquetes {

class MapaRutas : public QGraphicsView {
public:
    explicit MapaRutas(const Escenario& escenario, QWidget* parent = nullptr);

    void reiniciar();
    void mostrarPaso(const NodoFijado& paso);
    void mostrarPaso(const DistanciaMejorada& paso);
    void mostrarRuta(const std::vector<NodoId>& ruta);

protected:
    void resizeEvent(QResizeEvent* evento) override;

private:
    struct Marcador {
        QGraphicsEllipseItem* circulo;
        QGraphicsSimpleTextItem* distancia;
    };

    void limpiarCalleActiva();
    void mostrarDistancia(NodoId nodo, const QString& texto);
    QGraphicsLineItem* calle(NodoId a, NodoId b) const;

    std::vector<Marcador> marcadores_;
    std::map<std::pair<NodoId, NodoId>, QGraphicsLineItem*> calles_;
    QGraphicsLineItem* calleActiva_ = nullptr;
};

} // namespace paquetes
