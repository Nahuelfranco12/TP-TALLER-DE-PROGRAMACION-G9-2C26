#include "controlador_retomar_partida.h"
#include "constantes_pantallas.h"
#include "ui_pantalla.h"
#include <QLineEdit>
#include <QMessageBox>

ControladorRetomarPartida::ControladorRetomarPartida(
    QWidget &ventana, Ui::Pantalla &ui, NavegadorPaginas &navegador,
    DatosPartida &datosPartida, const DibujarPersonaje &dibujante,
    ServicioLobby &servicio, QObject *parent)
    : ControladorPagina(ventana, ui, navegador, parent),
      datosPartida(datosPartida), dibujante(dibujante), servicio(servicio) {

  listaPartidas = new ListaSeleccionable(ui.contenedorPartidas, this);

  ui.botonBuscar->setEnabled(false);
  ui.botonJugarRetomarPartida->setEnabled(false);

  conectarBotonVolver(ui.botonVolverRetomarPartida);

  connect(ui.campoNombrePersonajeRetomar, &QLineEdit::textChanged, this,
          &ControladorRetomarPartida::actualizarEstadoBotonAvanzar);

  listaPartidas->setAccionAlSeleccionarTarjeta(
      [this]() { actualizarEstadoBotonAvanzar(); });

  connect(ui.botonBuscar, &QPushButton::clicked, this,
          &ControladorRetomarPartida::buscarPartidas);

  connect(ui.campoNombrePersonajeRetomar, &QLineEdit::returnPressed, this,
          &ControladorRetomarPartida::buscarPartidas);

  connect(ui.botonJugarRetomarPartida, &QPushButton::clicked, this,
          &ControladorRetomarPartida::jugarPartidaElegida);
}

void ControladorRetomarPartida::buscarPartidas() {
  QString nombre = ui.campoNombrePersonajeRetomar->text().trimmed();
  if (nombre.isEmpty())
    return;
  nombreBuscado = nombre;
  pedirYMostrarPartidas();
  actualizarEstadoBotonAvanzar();
}

void ControladorRetomarPartida::jugarPartidaElegida() {
  datosPartida.modo = ModoPartida::Retomar;
  datosPartida.idRetomarPartida = listaPartidas->idTarjetaSeleccionada();
  intentarEntrarAJugar(servicio, datosPartida, ui.botonJugarRetomarPartida);
}

void ControladorRetomarPartida::actualizarEstadoBotonAvanzar() {
  QString nombre = ui.campoNombrePersonajeRetomar->text().trimmed();
  bool tieneNombre = !nombre.isEmpty();
  bool buscoEseNombre = tieneNombre && nombre == nombreBuscado;
  bool tienePartida = listaPartidas->hayTarjetaSeleccionada();
  ui.botonBuscar->setEnabled(tieneNombre);
  ui.botonJugarRetomarPartida->setEnabled(buscoEseNombre && tienePartida);
}

void ControladorRetomarPartida::pedirYMostrarPartidas() {
  QList<DatosPartidaGuardada> partidas;
  ResultadoLobby resultado =
      servicio.pedirPartidasGuardadas(nombreBuscado, partidas);
  QList<DatosTarjeta> tarjetas;
  for (const DatosPartidaGuardada &partida : partidas) {
    QString modo = TEXTO_SINGLEPLAYER;
    if (partida.esMultiplayer)
      modo = TEXTO_MULTIPLAYER;
    tarjetas.append(DatosTarjeta{
        partida.id,
        dibujante.dibujarPersonaje(partida.personaje, ESCALA_TARJETA),
        partida.nombrePartida, partida.personaje.nombre, modo,
        TEXTO_SELECCIONAR});
  }
  listaPartidas->cargarTarjetas(tarjetas);
  if (!resultado.ok)
    QMessageBox::warning(&ventana, TITULO_ERROR_PARTIDAS,
                         resultado.mensajeError);
  else if (tarjetas.isEmpty())
    QMessageBox::information(&ventana, TITULO_SIN_PARTIDAS,
                             ERROR_LOBBY_SIN_PARTIDAS);
}

void ControladorRetomarPartida::reiniciarPagina() {
  listaPartidas->cargarTarjetas({});
  nombreBuscado.clear();
  ui.campoNombrePersonajeRetomar->clear();
  actualizarEstadoBotonAvanzar();
  datosPartida = DatosPartida{};
}
