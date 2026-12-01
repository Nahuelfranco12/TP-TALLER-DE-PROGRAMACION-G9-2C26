#include "servicio_lobby_red.h"
#include "constantes_pantallas.h"

#include <QString>
#include <exception>

namespace {
AparienciaPersonaje aparienciaDe(const PlayerOutfitDto &outfit) {
  AparienciaPersonaje ropa;
  ropa.gorro = static_cast<int>(outfit.hat);
  ropa.pelo = static_cast<int>(outfit.hair);
  ropa.remera = static_cast<int>(outfit.tshirt);
  ropa.pantalon = static_cast<int>(outfit.pants);
  return ropa;
}

PlayerOutfitDto outfitDe(const AparienciaPersonaje &ropa) {
  return PlayerOutfitDto{static_cast<PlayerHatsDto>(ropa.gorro),
                         static_cast<PlayerHairsDto>(ropa.pelo),
                         static_cast<PlayerTShirtsDto>(ropa.remera),
                         static_cast<PlayerPantsDto>(ropa.pantalon)};
}

DatosPartidaGuardada tarjetaDe(const SavedMatchInfoDto &partida,
                               const SavedCharacterDto &guardado,
                               qsizetype indice) {
  DatosPartidaGuardada tarjeta;
  tarjeta.id = QString::number(indice);
  tarjeta.nombrePartida = QString::fromStdString(partida.name);
  tarjeta.personaje.nombre = QString::fromStdString(guardado.name);
  tarjeta.personaje.ropa = aparienciaDe(guardado.outfit);
  tarjeta.esMultiplayer = partida.multiplayer;
  return tarjeta;
}
} // namespace

ServicioLobbyRed::ServicioLobbyRed(Client &client) : client(client) {}

ResultadoLobby
ServicioLobbyRed::pedirMundosDisponibles(QList<DatosMundo> &mundos) {
  mundos.clear();
  if (conexionRota)
    return ResultadoLobby{false, ERROR_LOBBY_CONEXION_ROTA};
  try {
    for (const MapInfoDto &mapa : client.list_maps())
      mundos.append({QString::fromStdString(mapa.name),
                     QString::fromStdString(mapa.path)});
  } catch (const std::exception &error) {
    mundos.clear();
    return marcarConexionRota(error);
  }
  return ResultadoLobby{true, QString()};
}

ResultadoLobby
ServicioLobbyRed::pedirPartidasGuardadas(const QString &nombreJugador,
                                         QList<DatosPartidaGuardada> &partidas) {
  partidas.clear();
  partidasGuardadas.clear();
  codigosGuardados.clear();
  if (conexionRota)
    return ResultadoLobby{false, ERROR_LOBBY_CONEXION_ROTA};
  try {
    for (const SavedMatchInfoDto &partida :
         client.list_saved_matches(nombreJugador.toStdString())) {
      for (const SavedCharacterDto &guardado : partida.characters) {
        partidasGuardadas.append(
            tarjetaDe(partida, guardado, partidasGuardadas.size()));
        codigosGuardados.push_back(partida.code);
      }
    }
  } catch (const std::exception &error) {
    partidasGuardadas.clear();
    codigosGuardados.clear();
    return marcarConexionRota(error);
  }
  partidas = partidasGuardadas;
  return ResultadoLobby{true, QString()};
}

ResultadoLobby ServicioLobbyRed::entrarAJugar(const DatosPartida &datos) {
  if (conexionRota)
    return ResultadoLobby{false, ERROR_LOBBY_CONEXION_ROTA};
  try {
    std::string codigoAUnirse;
    DatosPersonaje personajeElegido = datos.personaje;
    switch (datos.modo) {
    case ModoPartida::Nueva:
      codigoAUnirse = codigoDePartidaNueva(datos);
      if (codigoAUnirse.empty())
        return ResultadoLobby{false, ERROR_LOBBY_CREAR};
      break;
    case ModoPartida::Unirse:
      codigoAUnirse = datos.codigoUnirsePartida.toStdString();
      break;
    case ModoPartida::Retomar: {
      bool esNumero = false;
      int indice = datos.idRetomarPartida.toInt(&esNumero);
      if (!esNumero || indice < 0 ||
          indice >= static_cast<int>(codigosGuardados.size()))
        return ResultadoLobby{false, ERROR_LOBBY_RETOMAR};
      if (!client.resume_match(codigosGuardados[indice]))
        return ResultadoLobby{false, ERROR_LOBBY_RETOMAR};
      codigoAUnirse = codigosGuardados[indice];
      personajeElegido = partidasGuardadas[indice].personaje;
      break;
    }
    case ModoPartida::Ninguno:
      return ResultadoLobby{false, ERROR_LOBBY_SIN_MODO};
    }
    if (!client.join_match(codigoAUnirse, personajeElegido.nombre.toStdString(),
                           outfitDe(personajeElegido.ropa))) {
      if (datos.modo == ModoPartida::Nueva)
        return ResultadoLobby{false, ERROR_LOBBY_ENTRAR_CREADA};
      if (datos.modo == ModoPartida::Retomar)
        return ResultadoLobby{false, ERROR_LOBBY_RETOMAR};
      return ResultadoLobby{false, ERROR_LOBBY_CODIGO};
    }

    enPartida = true;
    codigoPartida = codigoAUnirse;
    personaje = personajeElegido;
    return ResultadoLobby{true, QString()};
  } catch (const std::exception &error) {
    return marcarConexionRota(error);
  }
}

ResultadoLobby ServicioLobbyRed::verificarCodigoPartida(const QString &codigo) {
  if (conexionRota)
    return ResultadoLobby{false, ERROR_LOBBY_CONEXION_ROTA};
  try {
    std::string buscado = codigo.toStdString();
    for (const MatchInfoDto &partida : client.list_matches())
      if (partida.code == buscado)
        return ResultadoLobby{true, QString()};
    return ResultadoLobby{false, ERROR_LOBBY_CODIGO};
  } catch (const std::exception &error) {
    return marcarConexionRota(error);
  }
}

bool ServicioLobbyRed::estaEnPartida() const { return enPartida; }

const std::string &ServicioLobbyRed::codigoPartidaActual() const {
  return codigoPartida;
}

const DatosPersonaje &ServicioLobbyRed::personajeEnPartida() const {
  return personaje;
}

ResultadoLobby
ServicioLobbyRed::marcarConexionRota(const std::exception &error) {
  conexionRota = true;
  return ResultadoLobby{false, QString(ERROR_LOBBY_CONEXION) + error.what()};
}

std::string ServicioLobbyRed::codigoDePartidaNueva(const DatosPartida &datos) {
  if (partidaCreada && partidaCreada->nombre == datos.nombrePartida &&
      partidaCreada->rutaMapa == datos.rutaMapa)
    return partidaCreada->codigo;
  std::string codigo = client.create_match(datos.nombrePartida.toStdString(),
                                           datos.rutaMapa.toStdString());
  if (!codigo.empty())
    partidaCreada = PartidaCreada{datos.nombrePartida, datos.rutaMapa, codigo};
  return codigo;
}
