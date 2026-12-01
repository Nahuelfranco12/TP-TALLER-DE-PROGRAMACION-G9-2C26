#ifndef SERVICIO_LOBBY_H_
#define SERVICIO_LOBBY_H_

#include "dtos_pantallas.h"
#include <QList>
#include <QString>
class ServicioLobby {
public:
  virtual ~ServicioLobby() = default;
  virtual QList<DatosMundo> pedirMundosDisponibles() = 0;
  virtual QList<DatosPartidaGuardada>
  pedirPartidasGuardadas(const QString &nombreJugador) = 0;
  virtual ResultadoLobby entrarAJugar(const DatosPartida &datos) = 0;
  virtual ResultadoLobby verificarCodigoPartida(const QString &codigo) = 0;
};

#endif // SERVICIO_LOBBY_H_
