#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>
#include <exception>
#include <utility>

#include "archivo_mapa.h"
#include "constantes_qt.h"
#include "controlador_inicio_editor.h"
#include "ui_ventanaeditor.h"
#include "validacion_mapas.h"

ControladorInicioEditor::ControladorInicioEditor(QWidget &ventana,
                                                 Ui::VentanaEditor &ui,
                                                 NavegadorPaginas &navegador,
                                                 DatosEditor &datos,
                                                 QObject *parent)
    : ControladorPaginaEditor(ventana, ui, navegador, parent), datos(datos) {
  connect(ui.botonCrearMapaInicioEditor, &QPushButton::clicked, this,
          &ControladorInicioEditor::crearMapa);
  connect(ui.botonEditarMapaInicioEditor, &QPushButton::clicked, this,
          &ControladorInicioEditor::cargarMapaExistente);
  connect(ui.botonSalirInicioEditor, &QPushButton::clicked, &ventana,
          &QWidget::close);
}

void ControladorInicioEditor::crearMapa() {
  datos = DatosEditor{};
  navegador.irAPagina(ui.pageMapas);
}

void ControladorInicioEditor::cargarMapaExistente() {
  QString ruta = QFileDialog::getOpenFileName(
      &ventana, TITULO_ABRIR, crearYObtenerCarpetaMapas(), FILTRO_MAPAS);
  if (ruta.isEmpty())
    return;
  try {
    MapaEditor mapa = ArchivoMapa(ruta.toStdString()).cargar();
    datos = DatosEditor{ruta, std::move(mapa)};
    navegador.irAPagina(ui.pageMapas);
    avisarSiFaltanElementos();
  } catch (const std::exception &error) {
    QMessageBox::warning(&ventana, TITULO_ERROR_CARGAR,
                         QString::fromUtf8(error.what()));
  }
}

void ControladorInicioEditor::avisarSiFaltanElementos() {
  ValidadorMapa validador(datos.mapa);
  if (!validador.esValido())
    QMessageBox::information(&ventana, TITULO_MAPA_CON_ERRORES,
                             QString::fromStdString(validador.textoErrores()));
}
