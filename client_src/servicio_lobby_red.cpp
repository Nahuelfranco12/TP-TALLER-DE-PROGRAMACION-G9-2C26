#include "servicio_lobby_red.h"
#include "constantes_pantallas.h"

#include <QString>
#include <exception>

ServicioLobbyRed::ServicioLobbyRed(Client &client) : client(client) {}

QList<DatosMundo> ServicioLobbyRed::pedirMundosDisponibles() {
  QList<DatosMundo> mundos;
  if (conexionRota)
    return mundos;
  try {
    for (const MapInfoDto &mapa : client.list_maps()) {
      mundos.append({QString::fromStdString(mapa.name),
                     QString::fromStdString(mapa.path)});
    }
  } catch (const std::exception &error) {
    marcarConexionRota(error);
    mundos.clear();
  }
  return mundos;
}

QList<DatosPartidaGuardada>
ServicioLobbyRed::pedirPartidasGuardadas(const QString &nombreJugador) {
  partidasGuardadas.clear();
  codigosGuardados.clear();
  if (conexionRota)
    return partidasGuardadas;
  try {
    std::vector<SavedMatchInfoDto> partidas =
        client.list_saved_matches(nombreJugador.toStdString());
    for (const SavedMatchInfoDto &partida : partidas) {
      for (const SavedCharacterDto &guardado : partida.characters) {
        DatosPartidaGuardada tarjeta;
        tarjeta.id = QString::number(partidasGuardadas.size());
        tarjeta.nombrePartida = QString::fromStdString(partida.name);
        tarjeta.personaje.nombre = QString::fromStdString(guardado.name);
        tarjeta.personaje.ropa.gorro = static_cast<int>(guardado.outfit.hat);
        tarjeta.personaje.ropa.pelo = static_cast<int>(guardado.outfit.hair);
        tarjeta.personaje.ropa.remera =
            static_cast<int>(guardado.outfit.tshirt);
        tarjeta.personaje.ropa.pantalon =
            static_cast<int>(guardado.outfit.pants);
        tarjeta.esMultiplayer = partida.multiplayer;
        partidasGuardadas.append(tarjeta);
        codigosGuardados.push_back(partida.code);
      }
    }
  } catch (const std::exception &error) {
    marcarConexionRota(error);
    partidasGuardadas.clear();
    codigosGuardados.clear();
  }
  return partidasGuardadas;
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
    PlayerOutfitDto outfit{
        static_cast<PlayerHatsDto>(personajeElegido.ropa.gorro),
        static_cast<PlayerHairsDto>(personajeElegido.ropa.pelo),
        static_cast<PlayerTShirtsDto>(personajeElegido.ropa.remera),
        static_cast<PlayerPantsDto>(personajeElegido.ropa.pantalon)};
    if (!client.join_match(codigoAUnirse, personajeElegido.nombre.toStdString(),
                           outfit)) {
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
