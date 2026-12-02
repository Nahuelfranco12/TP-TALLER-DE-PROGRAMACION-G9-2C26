#include "procesador_estado.h"

#include <set>

#include "conversiones.h"

ProcesadorEstado::ProcesadorEstado(Client &client, SDL2pp::Renderer &renderer,
                                   Escena &escena, Jugadores &jugadores,
                                   Audio &audio, Interfaz &interfaz,
                                   Inventario &inventario, Chat &chat,
                                   VentanaCofre &ventana_cofre,
                                   SectorTypeDto &zona,
                                   SectorStateDto &ultimo_estado)
    : client(client), renderer(renderer), escena(escena), jugadores(jugadores),
      audio(audio), interfaz(interfaz), inventario(inventario), chat(chat),
      ventana_cofre(ventana_cofre), zona(zona), ultimo_estado(ultimo_estado) {}

bool ProcesadorEstado::procesar() {
  bool fin_de_juego = false;
  SectorStateDto state;
  if (client.try_get_latest_state(state)) {
    ultimo_estado = state;
    escena.obtener_centro().actualizar_sets(state.sets);
    if (state.gameFinished) {
      fin_de_juego = true;
    }
    chat.agregar(state.chat);
    ventana_cofre.actualizar(state.entities);
    interfaz.actualizar_tiempo(renderer, state.time, state.dayNumber);
    interfaz.actualizar_fin_dia(state.waitingNewDayConfirmation);

    if (state.type != zona) {
      cambiar_zona(state.type);
    }

    escena.actualizar(zona, state);

    actualizar_jugadores(state);
  }
  return fin_de_juego;
}

void ProcesadorEstado::cambiar_zona(SectorTypeDto nueva) {
  escena.obtener_pueblo().cerrar_tienda();
  escena.obtener_centro().cerrar_set();
  zona = nueva;
  switch (zona) {
  case SectorTypeDto::CAVERN:
    audio.poner_musica_caverna();
    break;
  case SectorTypeDto::VILLAGE:
  case SectorTypeDto::COMMUNITY_CENTER:
    audio.poner_musica_pueblo();
    break;
  default:
    audio.poner_musica_granja();
    break;
  }
}

void ProcesadorEstado::actualizar_jugadores(const SectorStateDto &estado) {
  std::set<size_t> presentes;
  const size_t mi_id = static_cast<size_t>(client.get_my_id());
  // players es un mapa: posición -> jugador
  for (const auto &[posicion, jugador] : estado.players) {
    const int x = static_cast<int>(posicion.x);
    const int y = static_cast<int>(posicion.y);
    if (jugador.id == mi_id) {
      actualizar_propio(jugador, x, y);
      continue;
    }
    presentes.insert(jugador.id);
    actualizar_otro(jugador, x, y);
  }
  jugadores.quitar_ausentes(presentes);
}

void ProcesadorEstado::actualizar_propio(const PlayerDto &jugador, int x,
                                         int y) {
  Personaje &personaje = jugadores.propio();
  if (personaje.aplicar(x, y)) {
    audio.reproducir_paso();
  }
  // Si perdió vida en la caverna, le pegaron los de al lado
  if (zona == SectorTypeDto::CAVERN &&
      jugador.life < personaje.obtener_vida()) {
    escena.obtener_caverna().golpearon_a(x, y);
  }
  personaje.agarrar(jugador.actualTool);
  inventario.actualizar(jugador.inventory);
  personaje.poner_vida(jugador.life);
  personaje.poner_energia(jugador.energy);
  interfaz.actualizar_monedas(renderer, jugador.coins);
  interfaz.actualizar_regalo(jugador.pendingGift);
}

void ProcesadorEstado::actualizar_otro(const PlayerDto &jugador, int x, int y) {
  bool recien_llegado = false;
  Personaje &otro = jugadores.otro(renderer, jugador, recien_llegado);
  otro.aplicar(x, y);
  otro.mirar(Conversiones::direccion_de(jugador.facing));
  if (zona == SectorTypeDto::CAVERN && !recien_llegado &&
      jugador.life < otro.obtener_vida()) {
    escena.obtener_caverna().golpearon_a(x, y);
  }
  otro.poner_vida(jugador.life);
  otro.poner_energia(jugador.energy);
  otro.agarrar(jugador.actualTool);
}
