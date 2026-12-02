#include "controlador_mouse.h"

#include <cmath>
#include <cstdlib>

#include "../constantes_sdl.h"
#include "constantes_main.h"

ControladorMouse::ControladorMouse(Client &client, const SDL2pp::Window &window,
                                   Camara &camara, Personaje &personaje,
                                   Escena &escena, Interfaz &interfaz,
                                   Inventario &inventario,
                                   VentanaCofre &ventana_cofre, Audio &audio,
                                   const SectorTypeDto &zona,
                                   const SectorStateDto &ultimo_estado)
    : client(client), window(window), camara(camara), personaje(personaje),
      escena(escena), interfaz(interfaz), inventario(inventario),
      ventana_cofre(ventana_cofre), audio(audio), zona(zona),
      ultimo_estado(ultimo_estado) {}

void ControladorMouse::click(int mouse_x, int mouse_y) {
  camara.centrar(personaje, window.GetWidth(), window.GetHeight());
  int camara_x = camara.obtener_x();
  int camara_y = camara.obtener_y();
  if (zona == SectorTypeDto::FARM) {
    camara.guardar_granja();
  }
  bool acepto = false;
  GamePositionDto posicion_npc;

  int casillero_cofre = 0;
  // El orden importa: el primero que acepta el clic se lo queda
  if (interfaz.click_fin_dia(mouse_x, mouse_y)) {
    client.send_confirm_day();
  } else if (interfaz.hay_fin_de_dia()) {
    // El fin de día bloquea todo lo demás
  } else if (ventana_cofre.click(mouse_x, mouse_y, window.GetWidth(),
                                 window.GetHeight(), casillero_cofre)) {
    client.send_chest_move(casillero_cofre, false);
  } else if (ventana_cofre.esta_abierta() &&
             inventario.click(mouse_x, mouse_y, window.GetWidth(),
                              window.GetHeight()) &&
             inventario.indice_item_seleccionado(casillero_cofre)) {
    client.send_chest_move(casillero_cofre, true);
  } else if (interfaz.click_regalo(mouse_x, mouse_y, acepto)) {
    client.send_gift_response(acepto);
  } else if (escena.obtener_pueblo().hay_tienda_abierta()) {
    click_tienda(mouse_x, mouse_y);
  } else if (zona == SectorTypeDto::VILLAGE &&
             escena.obtener_pueblo().click_npc(mouse_x, mouse_y, camara_x,
                                               camara_y, posicion_npc)) {
    client.send_interact(posicion_npc);
  } else if (zona == SectorTypeDto::COMMUNITY_CENTER) {
    click_centro(mouse_x, mouse_y);
  } else if (!interfaz.click(mouse_x, mouse_y, audio)) {
    click_mundo(mouse_x, mouse_y);
  }
}

void ControladorMouse::click_tienda(int mouse_x, int mouse_y) {
  Pueblo &pueblo = escena.obtener_pueblo();
  switch (pueblo.click_tienda(mouse_x, mouse_y)) {
  case Pueblo::COMPRAR:
    // TODO
    break;
  case Pueblo::VENDER:
    // TODO
    break;
  case Pueblo::HABLAR:
    // TODO
    break;
  case Pueblo::SALIR:
    pueblo.cerrar_tienda();
    break;
  default:
    break;
  }
}

void ControladorMouse::click_centro(int mouse_x, int mouse_y) {
  CentroComunitario &centro = escena.obtener_centro();
  CentroComunitario::AccionCentro accion = centro.click_set(
      mouse_x, mouse_y, camara.obtener_x(), camara.obtener_y());
  if (accion == CentroComunitario::CANJEAR) {
    if (centro.get_set_abierto() == SET_DINERO) {
      client.send_redeem_set(SET_DINERO, CASILLERO_SET_DINERO,
                             MONTO_SET_DINERO);
    } else {
      int slot = 0;
      InventorySlotDto casillero;
      if (inventario.indice_item_seleccionado(slot) &&
          inventario.item_seleccionado(casillero)) {
        client.send_redeem_set(centro.get_set_abierto(), slot, casillero.count);
      }
    }
  }
}

void ControladorMouse::click_mundo(int mouse_x, int mouse_y) {
  if (inventario.click(mouse_x, mouse_y, window.GetWidth(),
                       window.GetHeight())) {
    ToolTypeDto herramienta = ToolTypeDto::PICKAXE;
    if (inventario.herramienta_seleccionada(herramienta)) {
      client.send_select_tool(herramienta);
    }
  } else {
    int casillero = 0;
    if (inventario.indice_item_seleccionado(casillero)) {
      ofrecer_regalo(mouse_x, mouse_y, casillero);
    }
  }
}

void ControladorMouse::ofrecer_regalo(int mouse_x, int mouse_y, int casillero) {
  int tile_x = static_cast<int>(
      std::floor((mouse_x + camara.obtener_x()) / double(TAMANIO_TILE)));
  int tile_y = static_cast<int>(
      std::floor((mouse_y + camara.obtener_y()) / double(TAMANIO_TILE)));

  for (const auto &[posicion, jugador] : ultimo_estado.players) {
    int px = static_cast<int>(posicion.x);
    int py = static_cast<int>(posicion.y);

    bool lo_toque = px == tile_x && (py == tile_y || py == tile_y + 1);

    int distancia = std::abs(px - personaje.obtener_tile_x()) +
                    std::abs(py - personaje.obtener_tile_y());

    bool es_otro = static_cast<int>(jugador.id) != client.get_my_id();

    if (lo_toque && es_otro && distancia == REGALO_DISTANCIA) {
      client.send_gift_offer(static_cast<int>(jugador.id), casillero);
    }
  }
}
