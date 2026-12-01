#ifndef SERVICIO_LOBBY_RED_H_
#define SERVICIO_LOBBY_RED_H_

#include <exception>
#include <optional>
#include <string>
#include <vector>

#include "client.h"
#include "servicio_lobby.h"

#include <QList>

class ServicioLobbyRed : public ServicioLobby {
public:
  explicit ServicioLobbyRed(Client &client);

  ResultadoLobby pedirMundosDisponibles(QList<DatosMundo> &mundos) override;
  ResultadoLobby
  pedirPartidasGuardadas(const QString &nombreJugador,
                         QList<DatosPartidaGuardada> &partidas) override;
  ResultadoLobby entrarAJugar(const DatosPartida &datos) override;
  ResultadoLobby verificarCodigoPartida(const QString &codigo) override;

  bool estaEnPartida() const;
  const std::string &codigoPartidaActual() const;
  const DatosPersonaje &personajeEnPartida() const;

private:
  struct PartidaCreada {
    QString nombre;
    QString rutaMapa;
    std::string codigo;
  };

  Client &client;
  bool enPartida = false;
  bool conexionRota = false;
  std::string codigoPartida;
  DatosPersonaje personaje;
  QList<DatosPartidaGuardada> partidasGuardadas;
  std::vector<std::string> codigosGuardados;
  std::optional<PartidaCreada> partidaCreada;

  ResultadoLobby marcarConexionRota(const std::exception &error);
  std::string codigoDePartidaNueva(const DatosPartida &datos);
};

#endif // SERVICIO_LOBBY_RED_H_
