#include "ventana_rutas.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("Paquetes"));

    paquetes::VentanaRutas ventana;
    ventana.show();
    return app.exec();
}
