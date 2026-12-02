#include "client.h"
#include "constantes_sdl.h"
#include "main/juego.h"

#include "../editor/headers/constantes_qt.h"
#include "Pantallas/PantallaFinDeJuego/pantallafinjuego.h"
#include "constantes_pantallas.h"
#include "pantalla.h"
#include "servicio_lobby_red.h"

#include <QApplication>
#include <QFontDatabase>

#include <cstdlib>
#include <exception>
#include <iostream>

namespace {
void mostrarLobby(ServicioLobby &servicio) {
  Pantalla pantalla(servicio);
  pantalla.show();
  QApplication::exec();
}

void mostrarFinDeJuego() {
  QFontDatabase::addApplicationFont(RUTA_FUENTE);
  PantallaFinJuego pantalla;
  pantalla.show();
  QApplication::exec();
}
} // namespace

int main(int argc, char *argv[]) try {
  if (argc != CANTIDAD_ARGUMENTOS) {
    std::cerr << TEXTO_JUEGO_USO << argv[0] << TEXTO_JUEGO_ARGUMENTOS
              << std::endl;
    return EXIT_FAILURE;
  }

  QApplication app(argc, argv);
  QApplication::setStyle(ESTILO_APLICACION);
  Client client(argv[ARGUMENTO_HOST], argv[ARGUMENTO_PUERTO]);
  ServicioLobbyRed servicio(client);

  mostrarLobby(servicio);
  if (!servicio.estaEnPartida())
    return EXIT_SUCCESS;

  Juego juego(client, servicio.personajeEnPartida(),
              servicio.codigoPartidaActual());
  if (juego.ejecutar()) {
    juego.ocultar_ventana();
    mostrarFinDeJuego();
  }

  return EXIT_SUCCESS;
} catch (std::exception &e) {
  std::cerr << e.what() << std::endl;
  return EXIT_FAILURE;
}
