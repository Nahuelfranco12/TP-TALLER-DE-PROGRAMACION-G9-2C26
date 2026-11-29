#ifndef SERVICIO_LOBBY_RED_H_
#define SERVICIO_LOBBY_RED_H_

#include <string>
#include <string>
#include <vector>

#include "client.h"
#include "servicio_lobby.h"

#include <QList>

class ServicioLobbyRed : public ServicioLobby {
public:
  explicit ServicioLobbyRed(Client &client);

  QList<MundoMock> pedirMundosDisponibles() override;
  QList<PartidaGuardada> pedirPartidasGuardadas(const QString &nombreJugador) override;
  ResultadoLobby entrarAJugar(const DatosPartida &datos) override;
  ResultadoLobby verificarCodigoPartida(const QString &codigo) override;

  bool estaEnPartida() const;
  const std::string &codigoPartidaActual() const;
  const DatosPersonaje &personajeEnPartida() const;

private:
  Client &client;
  bool enPartida = false;
  std::string codigoPartida;
  DatosPersonaje personaje;
  QList<PartidaGuardada> partidasGuardadas;
  std::vector<std::string> codigosGuardados;
};

#endif // SERVICIO_LOBBY_RED_H_
