#include "pantallafinjuego.h"
#include "ui_pantallafinjuego.h"

#include <QSize>

#include "constantes_pantallas.h"
#include "vista_responsive.h"

PantallaFinJuego::PantallaFinJuego(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::PantallaFinJuego) {
  ui->setupUi(this);
  connect(ui->botonSalir, &QPushButton::clicked, this,
          [this]() { this->close(); });
  setCentralWidget(new VistaEscalada(takeCentralWidget(),
                                     QSize(ANCHO_DISENIO, ALTO_DISENIO), this));
  setWindowState(Qt::WindowMaximized);
}

PantallaFinJuego::~PantallaFinJuego() { delete ui; }
