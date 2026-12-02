#include "controlador_teclado.h"

#include "../constantes_sdl.h"

ControladorTeclado::ControladorTeclado(Client &client, Personaje &personaje,
                                       Escena &escena, Inventario &inventario,
                                       Interfaz &interfaz,
                                       const SectorTypeDto &zona)
    : client(client), personaje(personaje), escena(escena),
      inventario(inventario), interfaz(interfaz), zona(zona) {}

bool ControladorTeclado::es_tecla(const SDL_Event &evento, SDL_Keycode tecla) {
  return evento.type == SDL_KEYDOWN && evento.key.keysym.sym == tecla;
}

bool ControladorTeclado::es_tecla_sin_repetir(const SDL_Event &evento,
                                              SDL_Keycode tecla) {
  return es_tecla(evento, tecla) && evento.key.repeat == 0;
}

bool ControladorTeclado::manejar(const SDL_Event &evento) {
  bool seguir = true;
  // ESC cierra la tienda si está abierta y si no, el juego
  if (es_tecla(evento, TECLA_SALIR)) {
    if (escena.obtener_pueblo().hay_tienda_abierta()) {
      escena.obtener_pueblo().cerrar_tienda();
    } else {
      seguir = false;
    }
  }

  if (es_tecla(evento, TECLA_MAPA)) {
    viendo_mapa = !viendo_mapa;
  }

  if (evento.type == SDL_KEYDOWN &&
      evento.key.keysym.sym >= TECLA_PRIMER_CASILLERO &&
      evento.key.keysym.sym <= TECLA_ULTIMO_CASILLERO) {
    seleccionar_casillero(evento.key.keysym.sym);
  }

  if (es_tecla(evento, TECLA_ACEPTAR_REGALO)) {
    client.send_gift_response(true);
    interfaz.cerrar_regalo();
  }
  if (es_tecla(evento, TECLA_RECHAZAR_REGALO)) {
    client.send_gift_response(false);
    interfaz.cerrar_regalo();
  }

  const Frente frente = Conversiones::frente_de(personaje);

  manejar_cheats(evento, frente.direccion);

  if (es_tecla_sin_repetir(evento, TECLA_ACCION)) {
    accion(frente);
  }
  return seguir;
}

void ControladorTeclado::seleccionar_casillero(SDL_Keycode tecla) {
  inventario.seleccionar(tecla - TECLA_PRIMER_CASILLERO);
  ToolTypeDto herramienta = ToolTypeDto::PICKAXE;
  if (inventario.herramienta_seleccionada(herramienta)) {
    client.send_select_tool(herramienta);
  }
}

void ControladorTeclado::manejar_cheats(const SDL_Event &evento,
                                        DirectionDto direccion) {
  if (es_tecla_sin_repetir(evento, TECLA_CHEAT_RIEGO))
    client.send_cheat_water(direccion);

  if (es_tecla_sin_repetir(evento, TECLA_CHEAT_CRECIMIENTO))
    client.send_cheat_growth();

  if (es_tecla_sin_repetir(evento, TECLA_CHEAT_DIA))
    client.send_end_day_cheat();

  if (es_tecla_sin_repetir(evento, TECLA_CHEAT_ENEMIGOS))
    client.send_enemies_damage_cheat();

  if (es_tecla_sin_repetir(evento, TECLA_CHEAT_FIN_JUEGO))
    client.send_cheat_complete_sets();
}

void ControladorTeclado::accion(const Frente &frente) {
  InventorySlotDto en_la_mano;
  CropTypeDto cultivo = CropTypeDto::STRAWBERRY;

  // Mirando la cama se duerme, tenga lo que tenga en la mano
  if (zona == SectorTypeDto::CABIN &&
      escena.hay_cama_en_la_cabana(frente.x, frente.y)) {
    client.send_interact(
        {static_cast<size_t>(frente.x), static_cast<size_t>(frente.y)});
  } else if (inventario.tengo_en_la_mano(ESPADA)) {
    client.send_attack(frente.direccion);
    if (zona == SectorTypeDto::CAVERN) {
      escena.obtener_caverna().golpear(frente.x, frente.y);
    }
  } else if (zona == SectorTypeDto::CAVERN) {
    if (inventario.tengo_en_la_mano(PICO) && !personaje.esta_picando()) {
      personaje.picar();
      client.send_mine(frente.direccion);
    }
  } else if (inventario.tengo_en_la_mano(PALA)) {
    client.send_till(frente.direccion);
  } else if (inventario.tengo_en_la_mano(REGADERA)) {
    client.send_water(frente.direccion);
  } else if (inventario.item_seleccionado(en_la_mano) &&
             Conversiones::es_semilla(en_la_mano.item, cultivo)) {
    client.send_plant(frente.x, frente.y, cultivo);
  } else {
    // Sin herramienta manda las tres: juntar, interactuar y colocar
    client.send_collect(frente.direccion);
    client.send_interact(
        {static_cast<size_t>(frente.x), static_cast<size_t>(frente.y)});

    int casillero = 0;
    if (inventario.indice_item_seleccionado(casillero))
      client.send_place(casillero, frente.direccion);
  }
}

void ControladorTeclado::mover() {
  bool puede_caminar = !escena.obtener_pueblo().hay_tienda_abierta() &&
                       !escena.obtener_centro().hay_set_abierto() &&
                       !personaje.esta_muerto() && !interfaz.hay_fin_de_dia();
  if (puede_caminar) {
    const Uint8 *teclado = SDL_GetKeyboardState(nullptr);
    if (teclado[SDL_GetScancodeFromKey(TECLA_ARRIBA)]) {
      personaje.mirar(ARRIBA);
      client.send_move(DirectionDto::Up);
    } else if (teclado[SDL_GetScancodeFromKey(TECLA_ABAJO)]) {
      personaje.mirar(ABAJO);
      client.send_move(DirectionDto::Down);
    } else if (teclado[SDL_GetScancodeFromKey(TECLA_IZQUIERDA)]) {
      personaje.mirar(IZQUIERDA);
      client.send_move(DirectionDto::Left);
    } else if (teclado[SDL_GetScancodeFromKey(TECLA_DERECHA)]) {
      personaje.mirar(DERECHA);
      client.send_move(DirectionDto::Right);
    }
  }
}

bool ControladorTeclado::mapa_abierto() const { return viendo_mapa; }
