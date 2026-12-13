#include "mapa_rutas.hpp"

#include <QBrush>
#include <QColor>
#include <QFont>
#include <QFrame>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QLineF>
#include <QPainter>
#include <QPen>

#include <algorithm>

namespace paquetes {
namespace {

const QColor colorCalle("#8a99ab");
const QColor colorPendiente("#edf2f7");
const QColor colorVisita("#107369");
const QColor colorMejora("#b35a00");
const QColor colorRuta("#214fd4");
const QColor colorTexto("#27394d");
constexpr qreal radio = 13;

std::pair<NodoId, NodoId> extremos(NodoId a, NodoId b) {
    return {std::min(a, b), std::max(a, b)};
}

void centrarTexto(QGraphicsSimpleTextItem* etiqueta, qreal x, qreal y) {
    etiqueta->setPos(x - etiqueta->boundingRect().width() / 2, y);
}

} // namespace

MapaRutas::MapaRutas(const Escenario& escenario, QWidget* parent)
    : QGraphicsView(parent) {
    auto* dibujo = new QGraphicsScene(this);
    setScene(dibujo);
    setFrameShape(QFrame::NoFrame);
    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMinimumSize(460, 270);
    setBackgroundBrush(QColor("#f7f9fc"));
    setAccessibleName(QStringLiteral("Mapa de calles y distancias"));

    QFont fuenteDistancia = font();
    fuenteDistancia.setPointSize(9);
    QFont fuenteNombres = font();
    fuenteNombres.setBold(true);

    for (const auto& tramo : escenario.calles) {
        const auto& a = escenario.puntos.at(tramo.a);
        const auto& b = escenario.puntos.at(tramo.b);
        auto* linea = dibujo->addLine(a.x, a.y, b.x, b.y, QPen(colorCalle, 2));
        calles_.emplace(extremos(tramo.a, tramo.b), linea);
    }

    for (const auto& tramo : escenario.calles) {
        const QLineF linea = calle(tramo.a, tramo.b)->line();
        const QLineF normal = linea.normalVector().unitVector();
        const QPointF centro = linea.center() + 19 * (normal.p2() - normal.p1());
        auto* peso = dibujo->addSimpleText(QStringLiteral("%1 m").arg(tramo.metros),
                                          fuenteDistancia);
        peso->setBrush(colorTexto);
        centrarTexto(peso, centro.x(), centro.y() - peso->boundingRect().height() / 2);
    }

    for (const auto& punto : escenario.puntos) {
        auto* circulo = dibujo->addEllipse(punto.x - radio, punto.y - radio,
                                           2 * radio, 2 * radio,
                                           QPen(colorCalle, 2), QBrush(colorPendiente));
        auto* nombre = dibujo->addSimpleText(QString::fromStdString(punto.nombre), fuenteNombres);
        nombre->setBrush(colorTexto);
        centrarTexto(nombre, punto.x, punto.y + 16);
        auto* distancia = dibujo->addSimpleText(QStringLiteral("—"), fuenteDistancia);
        distancia->setBrush(colorTexto);
        centrarTexto(distancia, punto.x, punto.y + 36);
        marcadores_.push_back({circulo, distancia});
    }
    dibujo->setSceneRect(dibujo->itemsBoundingRect().adjusted(-35, -35, 35, 35));
}

void MapaRutas::resizeEvent(QResizeEvent* evento) {
    QGraphicsView::resizeEvent(evento);
    fitInView(sceneRect(), Qt::KeepAspectRatio);
}

void MapaRutas::reiniciar() {
    limpiarCalleActiva();
    for (const auto& entrada : calles_) {
        entrada.second->setPen(QPen(colorCalle, 2));
    }
    for (NodoId nodo = 0; nodo < static_cast<NodoId>(marcadores_.size()); ++nodo) {
        auto* circulo = marcadores_[nodo].circulo;
        circulo->setBrush(colorPendiente);
        circulo->setPen(QPen(colorCalle, 2));
        mostrarDistancia(nodo, QStringLiteral("—"));
    }
}

void MapaRutas::mostrarPaso(const NodoFijado& paso) {
    limpiarCalleActiva();
    auto* circulo = marcadores_.at(paso.nodo).circulo;
    circulo->setBrush(colorVisita);
    circulo->setPen(QPen(colorVisita, 2));
    mostrarDistancia(paso.nodo, QStringLiteral("%1 m").arg(paso.distancia));
}

void MapaRutas::mostrarPaso(const DistanciaMejorada& paso) {
    limpiarCalleActiva();
    calleActiva_ = calle(paso.desde, paso.hasta);
    calleActiva_->setPen(QPen(colorMejora, 4));
    mostrarDistancia(paso.hasta, QStringLiteral("%1 m").arg(paso.distancia));
}

void MapaRutas::mostrarRuta(const std::vector<NodoId>& ruta) {
    limpiarCalleActiva();
    for (const NodoId nodo : ruta) {
        auto* circulo = marcadores_.at(nodo).circulo;
        circulo->setBrush(colorRuta);
        circulo->setPen(QPen(colorRuta, 2));
    }
    for (std::size_t i = 1; i < ruta.size(); ++i) {
        calle(ruta[i - 1], ruta[i])->setPen(QPen(colorRuta, 4));
    }
}

void MapaRutas::limpiarCalleActiva() {
    if (calleActiva_) {
        calleActiva_->setPen(QPen(colorCalle, 2));
        calleActiva_ = nullptr;
    }
}

void MapaRutas::mostrarDistancia(NodoId nodo, const QString& texto) {
    const auto& marcador = marcadores_.at(nodo);
    auto* distancia = marcador.distancia;
    distancia->setText(texto);
    centrarTexto(distancia, marcador.circulo->rect().center().x(), distancia->y());
}

QGraphicsLineItem* MapaRutas::calle(NodoId a, NodoId b) const {
    return calles_.at(extremos(a, b));
}

} // namespace paquetes
