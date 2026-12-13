#include "ventana_rutas.hpp"

#include "mapa_rutas.hpp"

#include <QAbstractItemView>
#include <QComboBox>
#include <QFont>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>

namespace paquetes {

VentanaRutas::VentanaRutas(QWidget* parent)
    : QWidget(parent),
      escenario_(crearEscenarioDemo()),
      grafo_(escenario_.crearGrafo()) {
    setWindowTitle(QStringLiteral("Simulador de reparto de paquetes"));
    resize(1060, 620);

    auto* contenido = new QVBoxLayout(this);
    contenido->setContentsMargins(20, 18, 20, 20);
    contenido->setSpacing(12);

    auto* titulo = new QLabel(QStringLiteral("Simulador de reparto de paquetes"));
    QFont tipografia = titulo->font();
    tipografia.setPointSize(17);
    tipografia.setBold(true);
    titulo->setFont(tipografia);
    contenido->addWidget(titulo);

    auto* columnas = new QHBoxLayout;
    columnas->setSpacing(14);
    contenido->addLayout(columnas, 1);

    auto* panelMapa = new QGroupBox(QStringLiteral("Mapa de entregas"));
    auto* disenoMapa = new QVBoxLayout(panelMapa);
    mapa_ = new MapaRutas(escenario_);
    disenoMapa->addWidget(mapa_, 1);
    auto* leyenda = new QLabel(QStringLiteral(
        "La cifra bajo cada nodo es su distancia desde el origen.\n"
        "Verde: nodo fijado   ·   Naranja: distancia mejorada   ·   Azul: ruta final"));
    leyenda->setWordWrap(true);
    disenoMapa->addWidget(leyenda);
    columnas->addWidget(panelMapa, 1);

    auto* controles = new QVBoxLayout;
    columnas->addLayout(controles);
    auto* panelRuta = new QGroupBox(QStringLiteral("Ruta más corta · Dijkstra"));
    auto* disenoRuta = new QVBoxLayout(panelRuta);
    controles->addWidget(panelRuta);

    auto* formulario = new QFormLayout;
    origen_ = new QComboBox;
    destino_ = new QComboBox;
    for (const auto& punto : escenario_.puntos) {
        const auto etiqueta = QString::fromStdString(punto.nombre);
        origen_->addItem(etiqueta);
        destino_->addItem(etiqueta);
    }
    destino_->setCurrentIndex(destino_->count() - 1);
    formulario->addRow(QStringLiteral("&Origen"), origen_);
    formulario->addRow(QStringLiteral("&Destino"), destino_);
    disenoRuta->addLayout(formulario);

    auto* calcular = new QPushButton(QStringLiteral("&Calcular ruta"));
    disenoRuta->addWidget(calcular);
    auto* reproduccion = new QHBoxLayout;
    reproducir_ = new QPushButton(QStringLiteral("Reproducir"));
    siguiente_ = new QPushButton(QStringLiteral("Siguiente paso"));
    reiniciar_ = new QPushButton(QStringLiteral("Reiniciar"));
    reproduccion->addWidget(reproducir_);
    reproduccion->addWidget(siguiente_);
    reproduccion->addWidget(reiniciar_);
    disenoRuta->addLayout(reproduccion);

    progreso_ = new QLabel;
    descripcionPaso_ = new QLabel;
    descripcionPaso_->setWordWrap(true);
    descripcionPaso_->setMinimumHeight(36);
    salida_ = new QLabel;
    salida_->setWordWrap(true);
    salida_->setMinimumHeight(42);
    salida_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    disenoRuta->addWidget(progreso_);
    disenoRuta->addWidget(descripcionPaso_);
    disenoRuta->addWidget(salida_);

    auto* panelParadas = new QGroupBox(QStringLiteral("Orden de entregas"));
    auto* disenoParadas = new QVBoxLayout(panelParadas);
    auto* tabla = new QTableWidget(static_cast<int>(escenario_.paradas.size()), 2);
    tabla->setHorizontalHeaderLabels({QStringLiteral("Parada"), QStringLiteral("Peso (kg)")});
    tabla->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    tabla->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setMinimumHeight(166);
    tabla->setAccessibleName(QStringLiteral("Paradas ordenadas y peso de los paquetes"));
    for (int fila = 0; fila < tabla->rowCount(); ++fila) {
        const auto& parada = escenario_.paradas[fila];
        tabla->setItem(fila, 0, new QTableWidgetItem(nombre(parada.nodo)));
        auto* peso = new QTableWidgetItem(QString::number(parada.pesoKg));
        peso->setTextAlignment(Qt::AlignCenter);
        tabla->setItem(fila, 1, peso);
    }
    disenoParadas->addWidget(tabla);
    controles->addWidget(panelParadas, 1);

    temporizador_.setInterval(650);
    connect(&temporizador_, &QTimer::timeout, this, &VentanaRutas::avanzar);
    connect(calcular, &QPushButton::clicked, this, &VentanaRutas::calcularRuta);
    connect(reproducir_, &QPushButton::clicked, this, &VentanaRutas::alternarReproduccion);
    connect(siguiente_, &QPushButton::clicked, this, &VentanaRutas::avanzar);
    connect(reiniciar_, &QPushButton::clicked, this, &VentanaRutas::reiniciarVisualizacion);
    const auto limpiarSeleccion = [this] {
        resultado_.reset();
        reiniciarVisualizacion();
    };
    connect(origen_, &QComboBox::currentIndexChanged, this, limpiarSeleccion);
    connect(destino_, &QComboBox::currentIndexChanged, this, limpiarSeleccion);
    reiniciarVisualizacion();
}

void VentanaRutas::calcularRuta() {
    resultado_ = dijkstra(grafo_, origen_->currentIndex(), destino_->currentIndex());
    reiniciarVisualizacion();
}

void VentanaRutas::reiniciarVisualizacion() {
    temporizador_.stop();
    pasoActual_ = 0;
    mapa_->reiniciar();
    salida_->clear();
    progreso_->clear();
    if (resultado_) {
        progreso_->setText(QStringLiteral("Paso 0 de %1").arg(resultado_->pasos.size()));
        descripcionPaso_->setText(QStringLiteral("Reproduce la ejecución o avanza un paso."));
    } else {
        descripcionPaso_->setText(QStringLiteral("Elige el origen y el destino para calcular la ruta."));
    }
    actualizarControles();
}

void VentanaRutas::alternarReproduccion() {
    if (temporizador_.isActive()) {
        temporizador_.stop();
    } else {
        temporizador_.start();
        avanzar();
    }
    actualizarControles();
}

void VentanaRutas::avanzar() {
    if (!resultado_ || pasoActual_ >= resultado_->pasos.size()) {
        return;
    }

    const auto& paso = resultado_->pasos[pasoActual_++];
    if (const auto* fijado = std::get_if<NodoFijado>(&paso)) {
        mapa_->mostrarPaso(*fijado);
        descripcionPaso_->setText(QStringLiteral("Se fija %1 a %2 m del origen.")
                                      .arg(nombre(fijado->nodo))
                                      .arg(fijado->distancia));
    } else {
        const auto& mejora = std::get<DistanciaMejorada>(paso);
        mapa_->mostrarPaso(mejora);
        descripcionPaso_->setText(QStringLiteral("Vía %1, la distancia a %2 baja a %3 m.")
                                      .arg(nombre(mejora.desde), nombre(mejora.hasta))
                                      .arg(mejora.distancia));
    }
    progreso_->setText(QStringLiteral("Paso %1 de %2").arg(pasoActual_).arg(resultado_->pasos.size()));

    if (pasoActual_ == resultado_->pasos.size()) {
        temporizador_.stop();
        mostrarResultado();
    }
    actualizarControles();
}

void VentanaRutas::mostrarResultado() {
    if (!resultado_->distancia) {
        salida_->setText(QStringLiteral("No hay una ruta entre los puntos seleccionados."));
        return;
    }

    QStringList puntos;
    for (const NodoId nodo : resultado_->ruta) {
        puntos.append(nombre(nodo));
    }
    mapa_->mostrarRuta(resultado_->ruta);
    salida_->setText(QStringLiteral("%1 m\n%2")
                         .arg(*resultado_->distancia)
                         .arg(puntos.join(QStringLiteral(" → "))));
}

void VentanaRutas::actualizarControles() {
    const bool quedanPasos = resultado_ && pasoActual_ < resultado_->pasos.size();
    const bool reproduciendo = temporizador_.isActive();
    reproducir_->setText(reproduciendo ? QStringLiteral("Pausar") : QStringLiteral("Reproducir"));
    reproducir_->setEnabled(quedanPasos);
    siguiente_->setEnabled(quedanPasos && !reproduciendo);
    reiniciar_->setEnabled(pasoActual_ > 0);
}

QString VentanaRutas::nombre(NodoId nodo) const {
    return QString::fromStdString(escenario_.puntos.at(nodo).nombre);
}

} // namespace paquetes
