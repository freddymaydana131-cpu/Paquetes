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
#include <QSpinBox>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>

#include <limits>
#include <vector>

namespace paquetes {

VentanaRutas::VentanaRutas(QWidget* parent)
    : QWidget(parent),
      escenario_(crearEscenarioDemo()),
      grafo_(escenario_.crearGrafo()),
      fenwick_([this] {
          std::vector<int> pesos;
          for (const auto& parada : escenario_.paradas) pesos.push_back(parada.pesoKg);
          return pesos;
      }()) {
    setWindowTitle(QStringLiteral("Simulador de reparto de paquetes"));
    resize(1160, 780);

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
    controles->addWidget(panelRuta, 1);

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
    tablaParadas_ = new QTableWidget(static_cast<int>(escenario_.paradas.size()), 2);
    tablaParadas_->setHorizontalHeaderLabels({QStringLiteral("Parada"), QStringLiteral("Peso (kg)")});
    tablaParadas_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    tablaParadas_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tablaParadas_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaParadas_->setMinimumHeight(166);
    tablaParadas_->setAccessibleName(QStringLiteral("Paradas ordenadas y peso de los paquetes"));
    for (int fila = 0; fila < tablaParadas_->rowCount(); ++fila) {
        const auto& parada = escenario_.paradas[fila];
        tablaParadas_->setItem(fila, 0, new QTableWidgetItem(QStringLiteral("%1 · %2").arg(fila + 1).arg(nombre(parada.nodo))));
        auto* peso = new QTableWidgetItem(QString::number(parada.pesoKg));
        peso->setTextAlignment(Qt::AlignCenter);
        tablaParadas_->setItem(fila, 1, peso);
    }
    disenoParadas->addWidget(tablaParadas_);
    controles->addWidget(panelParadas);

    auto* panelFenwick = new QGroupBox(QStringLiteral("Consultas de pesos · Fenwick Tree"));
    auto* disenoFenwick = new QVBoxLayout(panelFenwick);
    auto* formularioFenwick = new QFormLayout;
    inicioFenwick_ = new QSpinBox;
    finFenwick_ = new QSpinBox;
    posicionFenwick_ = new QSpinBox;
    pesoFenwick_ = new QSpinBox;
    for (auto* campo : {inicioFenwick_, finFenwick_, posicionFenwick_}) campo->setRange(1, static_cast<int>(escenario_.paradas.size()));
    pesoFenwick_->setRange(0, std::numeric_limits<int>::max());
    inicioFenwick_->setValue(2);
    finFenwick_->setValue(4);
    formularioFenwick->addRow(QStringLiteral("Desde parada"), inicioFenwick_);
    formularioFenwick->addRow(QStringLiteral("Hasta parada"), finFenwick_);
    formularioFenwick->addRow(QStringLiteral("Editar parada"), posicionFenwick_);
    formularioFenwick->addRow(QStringLiteral("Nuevo peso (kg)"), pesoFenwick_);
    disenoFenwick->addLayout(formularioFenwick);
    auto* accionesFenwick = new QHBoxLayout;
    auto* consultar = new QPushButton(QStringLiteral("Consultar rango"));
    auto* actualizar = new QPushButton(QStringLiteral("Actualizar peso"));
    accionesFenwick->addWidget(consultar);
    accionesFenwick->addWidget(actualizar);
    disenoFenwick->addLayout(accionesFenwick);
    auto* reproduccionFenwick = new QHBoxLayout;
    reproducirFenwick_ = new QPushButton(QStringLiteral("Reproducir"));
    siguienteFenwick_ = new QPushButton(QStringLiteral("Siguiente paso"));
    reiniciarFenwick_ = new QPushButton(QStringLiteral("Reiniciar"));
    reproduccionFenwick->addWidget(reproducirFenwick_);
    reproduccionFenwick->addWidget(siguienteFenwick_);
    reproduccionFenwick->addWidget(reiniciarFenwick_);
    disenoFenwick->addLayout(reproduccionFenwick);
    progresoFenwick_ = new QLabel;
    descripcionFenwick_ = new QLabel;
    descripcionFenwick_->setWordWrap(true);
    salidaFenwick_ = new QLabel;
    salidaFenwick_->setWordWrap(true);
    disenoFenwick->addWidget(progresoFenwick_);
    disenoFenwick->addWidget(descripcionFenwick_);
    disenoFenwick->addWidget(salidaFenwick_);
    controles->addWidget(panelFenwick, 1);

    temporizador_.setInterval(650);
    connect(&temporizador_, &QTimer::timeout, this, &VentanaRutas::avanzar);
    temporizadorFenwick_.setInterval(650);
    connect(&temporizadorFenwick_, &QTimer::timeout, this, &VentanaRutas::avanzarFenwick);
    connect(calcular, &QPushButton::clicked, this, &VentanaRutas::calcularRuta);
    connect(reproducir_, &QPushButton::clicked, this, &VentanaRutas::alternarReproduccion);
    connect(siguiente_, &QPushButton::clicked, this, &VentanaRutas::avanzar);
    connect(reiniciar_, &QPushButton::clicked, this, &VentanaRutas::reiniciarVisualizacion);
    connect(consultar, &QPushButton::clicked, this, &VentanaRutas::consultarFenwick);
    connect(actualizar, &QPushButton::clicked, this, &VentanaRutas::actualizarFenwick);
    connect(reproducirFenwick_, &QPushButton::clicked, this, [this] {
        if (temporizadorFenwick_.isActive()) temporizadorFenwick_.stop(); else temporizadorFenwick_.start();
        if (temporizadorFenwick_.isActive()) avanzarFenwick();
        actualizarControlesFenwick();
    });
    connect(siguienteFenwick_, &QPushButton::clicked, this, &VentanaRutas::avanzarFenwick);
    connect(reiniciarFenwick_, &QPushButton::clicked, this, &VentanaRutas::reiniciarFenwick);
    const auto limpiarSeleccion = [this] {
        resultado_.reset();
        reiniciarVisualizacion();
    };
    connect(origen_, &QComboBox::currentIndexChanged, this, limpiarSeleccion);
    connect(destino_, &QComboBox::currentIndexChanged, this, limpiarSeleccion);
    reiniciarVisualizacion();
    actualizarControlesFenwick();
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

void VentanaRutas::consultarFenwick() {
    try {
        resultadoFenwick_ = fenwick_.consultar(static_cast<std::size_t>(inicioFenwick_->value()),
                                               static_cast<std::size_t>(finFenwick_->value()));
        reiniciarFenwick();
    } catch (const std::exception& error) {
        salidaFenwick_->setText(QString::fromUtf8(error.what()));
    }
}

void VentanaRutas::actualizarFenwick() {
    try {
        const auto posicion = static_cast<std::size_t>(posicionFenwick_->value());
        resultadoFenwick_ = fenwick_.asignar(posicion, pesoFenwick_->value());
        escenario_.paradas.at(posicion - 1).pesoKg = pesoFenwick_->value();
        tablaParadas_->item(static_cast<int>(posicion - 1), 1)->setText(QString::number(pesoFenwick_->value()));
        reiniciarFenwick();
    } catch (const std::exception& error) {
        salidaFenwick_->setText(QString::fromUtf8(error.what()));
    }
}

void VentanaRutas::avanzarFenwick() {
    if (!resultadoFenwick_ || pasoFenwickActual_ >= resultadoFenwick_->pasos.size()) return;
    const auto& paso = resultadoFenwick_->pasos[pasoFenwickActual_++];
    if (const auto* consulta = std::get_if<NodoFenwickConsultado>(&paso)) {
        descripcionFenwick_->setText(QStringLiteral("Se consulta ft[%1] = %2; acumulado: %3 kg.")
                                         .arg(consulta->indice).arg(consulta->valor).arg(consulta->acumulado));
    } else {
        const auto& actualizacion = std::get<NodoFenwickActualizado>(paso);
        descripcionFenwick_->setText(QStringLiteral("Se actualiza ft[%1] de %2 a %3 kg.")
                                         .arg(actualizacion.indice).arg(actualizacion.valorAnterior)
                                         .arg(actualizacion.valorNuevo));
    }
    progresoFenwick_->setText(QStringLiteral("Paso %1 de %2")
                                  .arg(pasoFenwickActual_).arg(resultadoFenwick_->pasos.size()));
    if (pasoFenwickActual_ == resultadoFenwick_->pasos.size()) {
        temporizadorFenwick_.stop();
        mostrarResultadoFenwick();
    }
    actualizarControlesFenwick();
}

void VentanaRutas::reiniciarFenwick() {
    temporizadorFenwick_.stop();
    pasoFenwickActual_ = 0;
    progresoFenwick_->clear();
    salidaFenwick_->clear();
    if (resultadoFenwick_) {
        progresoFenwick_->setText(QStringLiteral("Paso 0 de %1").arg(resultadoFenwick_->pasos.size()));
        descripcionFenwick_->setText(QStringLiteral("Avanza o reproduce los accesos al árbol."));
        if (resultadoFenwick_->pasos.empty()) mostrarResultadoFenwick();
    } else {
        descripcionFenwick_->setText(QStringLiteral("Consulta un rango o actualiza el peso de una parada."));
    }
    actualizarControlesFenwick();
}

void VentanaRutas::actualizarControlesFenwick() {
    const bool quedan = resultadoFenwick_ && pasoFenwickActual_ < resultadoFenwick_->pasos.size();
    const bool reproduciendo = temporizadorFenwick_.isActive();
    reproducirFenwick_->setText(reproduciendo ? QStringLiteral("Pausar") : QStringLiteral("Reproducir"));
    reproducirFenwick_->setEnabled(quedan);
    siguienteFenwick_->setEnabled(quedan && !reproduciendo);
    reiniciarFenwick_->setEnabled(resultadoFenwick_.has_value());
}

void VentanaRutas::mostrarResultadoFenwick() {
    if (resultadoFenwick_) salidaFenwick_->setText(QStringLiteral("Resultado: %1 kg").arg(resultadoFenwick_->resultado));
}

QString VentanaRutas::nombre(NodoId nodo) const {
    return QString::fromStdString(escenario_.puntos.at(nodo).nombre);
}

} // namespace paquetes
