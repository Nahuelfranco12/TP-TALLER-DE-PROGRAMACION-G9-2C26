#include "juego.h"

#include <chrono>
#include <iostream>

#include <SDL.h>
#include <SDL_image.h>

#include "../constantes_sdl.h"
#include "common_src/constants.h"
#include "constantes_main.h"

Juego::Juego(Client &client, const DatosPersonaje &elegido,
             const std::string &codigo_partida)
    : client(client), sdl(SUBSISTEMAS_SDL), image(FORMATOS_IMAGEN),
      // Ventana redimensionable, con el código de la partida en el título
      window(TEXTO_JUEGO_TITULO_VENTANA + codigo_partida,
             SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, VENTANA_ANCHO,
             VENTANA_ALTO, SDL_WINDOW_RESIZABLE),
      renderer(window, RENDERER_DRIVER_POR_DEFECTO, SDL_RENDERER_ACCELERATED),
      jugadores(renderer, elegido), escena(renderer, client.get_world_map()),
      interfaz(renderer, codigo_partida), inventario(renderer), chat(renderer),
      tasa(std::chrono::milliseconds(LOOP_PERIODO_MS)),
      vueltas(VUELTAS_INICIALES), fondo COLOR_FONDO_JUEGO,
      procesador(client, renderer, escena, jugadores, audio, interfaz,
                 inventario, chat, ventana_cofre, zona, ultimo_estado),
      mouse(client, window, camara, jugadores.propio(), escena, interfaz,
            inventario, ventana_cofre, audio, zona, ultimo_estado),
      teclado(client, jugadores.propio(), escena, inventario, interfaz, zona) {}

bool Juego::ejecutar() {
  bool corriendo = true;
  bool fin_de_juego = false;
  while (corriendo) {
    if (!procesar_eventos()) {
      corriendo = false;
    }

    if (procesador.procesar()) {
      fin_de_juego = true;
      corriendo = false;
    }

    if (!client.is_connected()) {
      std::cerr << TEXTO_JUEGO_CONEXION_PERDIDA << STRING_BRK;
      corriendo = false;
    }

    teclado.mover();

    jugadores.animar(vueltas);
    escena.animar(vueltas);

    camara.centrar(jugadores.propio(), window.GetWidth(), window.GetHeight());

    dibujar();

    // Espera al próximo casillero de 16 ms; si me pasé, se saltean vueltas
    vueltas = tasa.esperar();
  }
  return fin_de_juego;
}

bool Juego::procesar_eventos() {
  bool seguir = true;
  SDL_Event evento;
  while (SDL_PollEvent(&evento)) {
    std::string mensaje;
    if (chat.manejar_evento(evento, mensaje)) {
      if (!mensaje.empty())
        client.send_chat(mensaje);
      continue;
    }
    if (evento.type == SDL_MOUSEBUTTONDOWN &&
        evento.button.button == SDL_BUTTON_LEFT) {
      mouse.click(evento.button.x, evento.button.y);
    }

    if (evento.type == SDL_QUIT) {
      seguir = false;
    }
    if (!teclado.manejar(evento)) {
      seguir = false;
    }
  }
  return seguir;
}

void Juego::dibujar() {
  Personaje &personaje = jugadores.propio();

  renderer.SetDrawColor(fondo);
  renderer.Clear();

  escena.dibujar(renderer, window, zona, camara);

  jugadores.dibujar(renderer, camara.obtener_x(), camara.obtener_y());

  interfaz.dibujar_noche(renderer);

  escena.obtener_pueblo().dibujar_tienda(renderer, personaje);

  escena.obtener_centro().dibujar_set(renderer);

  if (teclado.mapa_abierto()) {
    escena.obtener_mapa_mundo().dibujar(
        renderer, window.GetWidth(), window.GetHeight(),
        ultimo_estado.playerLocations, client.get_my_id(), personaje);
  }

  interfaz.dibujar(renderer, audio);
  chat.dibujar(window.GetHeight());
  ventana_cofre.dibujar(renderer, inventario, window.GetWidth(),
                        window.GetHeight());

  if (interfaz.hay_regalo_pendiente()) {
    interfaz.dibujar_regalo(renderer);
    inventario.dibujar_regalo(renderer, interfaz.regalo_pendiente(),
                              interfaz.lugar_icono_regalo());
  }

  if (!teclado.mapa_abierto()) {
    inventario.dibujar(renderer, window.GetWidth(), window.GetHeight());
  }

  interfaz.dibujar_fin_dia(renderer);

  renderer.Present();
}

void Juego::ocultar_ventana() { window.Hide(); }
