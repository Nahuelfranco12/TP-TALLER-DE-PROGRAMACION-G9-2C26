#ifndef SERVICIO_LOBBY_H_
#define SERVICIO_LOBBY_H_

#include "dtos_pantallas.h"
#include <QList>
#include <QString>

class ServicioLobby {
public:
  virtual ~ServicioLobby() = default;
  virtual ResultadoLobby pedirMundosDisponibles(QList<DatosMundo> &mundos) = 0;
  virtual ResultadoLobby
  pedirPartidasGuardadas(const QString &nombreJugador,
                         QList<DatosPartidaGuardada> &partidas) = 0;
  virtual ResultadoLobby entrarAJugar(const DatosPartida &datos) = 0;
  virtual ResultadoLobby verificarCodigoPartida(const QString &codigo) = 0;
};

#endif // SERVICIO_LOBBY_H_
