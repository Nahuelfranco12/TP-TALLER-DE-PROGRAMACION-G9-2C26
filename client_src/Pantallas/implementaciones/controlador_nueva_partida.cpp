#include "controlador_nueva_partida.h"
#include "constantes_pantallas.h"
#include "ui_pantalla.h"
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>

ControladorNuevaPartida::ControladorNuevaPartida(
    QWidget &ventana, Ui::Pantalla &ui, NavegadorPaginas &navegador,
    DatosPartida &datosPartida, ServicioLobby &servicio, QObject *parent)
    : ControladorPagina(ventana, ui, navegador, parent),
      datosPartida(datosPartida), servicio(servicio) {

  listaMundos = new ListaSeleccionable(ui.contenedorMundos, this);

  connect(&navegador, &NavegadorPaginas::seAbrioPagina, this,
          &ControladorNuevaPartida::alAbrirPagina);

  ui.botonSiguienteNuevaPartida->setEnabled(false);

  conectarBotonVolver(ui.botonVolverNuevaPartida);

  connect(ui.campoNombrePartida, &QLineEdit::textChanged, this,
          &ControladorNuevaPartida::actualizarEstadoBotonAvanzar);

  listaMundos->setAccionAlSeleccionarTarjeta(
      [this]() { actualizarEstadoBotonAvanzar(); });

  connect(ui.botonSiguienteNuevaPartida, &QPushButton::clicked, this,
          &ControladorNuevaPartida::avanzarACustomizarPersonaje);
}

void ControladorNuevaPartida::alAbrirPagina(QWidget *pagina) {
  if (pagina == ui.pageNuevaPartida)
    pedirYMostrarMundos();
}

void ControladorNuevaPartida::avanzarACustomizarPersonaje() {
  datosPartida.modo = ModoPartida::Nueva;
  datosPartida.nombrePartida = ui.campoNombrePartida->text().trimmed();
  datosPartida.rutaMapa = listaMundos->idTarjetaSeleccionada();
  navegador.irAPagina(ui.pageCustomizarPersonaje);
}

void ControladorNuevaPartida::actualizarEstadoBotonAvanzar() {
  bool tieneNombre = !ui.campoNombrePartida->text().trimmed().isEmpty();
  bool tieneMundo = listaMundos->hayTarjetaSeleccionada();
  ui.botonSiguienteNuevaPartida->setEnabled(tieneNombre && tieneMundo);
}

void ControladorNuevaPartida::pedirYMostrarMundos() {
  QList<DatosMundo> mundos;
  ResultadoLobby resultado = servicio.pedirMundosDisponibles(mundos);
  QList<DatosTarjeta> tarjetas;
  for (const DatosMundo &mundo : mundos) {
    tarjetas.append(DatosTarjeta{mundo.rutaMapa, QPixmap(), mundo.nombreMundo,
                                 QString(), QString(), TEXTO_ELEGIR_MUNDO});
  }
  listaMundos->cargarTarjetas(tarjetas);
  if (!resultado.ok)
    QMessageBox::warning(&ventana, TITULO_ERROR_MUNDOS, resultado.mensajeError);
  else if (tarjetas.isEmpty())
    QMessageBox::warning(&ventana, TITULO_ERROR_MUNDOS, ERROR_LOBBY_SIN_MUNDOS);
}

void ControladorNuevaPartida::reiniciarPagina() {
  listaMundos->deseleccionarTarjeta();
  ui.campoNombrePartida->clear();
  actualizarEstadoBotonAvanzar();
  datosPartida = DatosPartida{};
}
