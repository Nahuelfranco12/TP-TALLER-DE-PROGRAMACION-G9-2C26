#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <SDL2pp/SDL2pp.hh>

#include "common_src/game_dtos.h"
#include "direccion.h"

#include <vector>

// El granjero
class Personaje {
private:
  // Texturas
  SDL2pp::Texture cuerpo;
  SDL2pp::Texture pantalones;
  SDL2pp::Texture remeras;
  SDL2pp::Texture pelos;
  SDL2pp::Texture sombreros;
  std::vector<SDL2pp::Texture> herramientas;

  // Ropa y colores
  int pantalon;
  int remera;
  int pelo;
  int sombrero;
  int color_pantalon;
  int color_pelo;

  // Posición en tiles
  int tile_x;
  int tile_y;

  // Animación
  Direccion mirando;
  long vueltas_caminando;
  long vueltas_restantes_paso;
  long vueltas_picando;

  ToolTypeDto en_la_mano;

  double vida;
  double energia;

  bool muerto;
  long vueltas_muriendo;
  long vueltas_rojo;

  void dibujar_capas(SDL2pp::Renderer &renderer, int x, int y, int lado,
                     int columna, int fila_cuerpo, Direccion direccion,
                     int rebote, double angulo);

  double angulo_caida() const;

  void dibujar_herramienta(SDL2pp::Renderer &renderer, int x, int y, int lado);

  static void dibujar_barra(SDL2pp::Renderer &renderer, int x, int y,
                            double valor, const SDL2pp::Color &color);

  void pintar(SDL2pp::Texture &textura, const Uint8 color[3]) const;

public:
  // Cargo las texturas
  explicit Personaje(SDL2pp::Renderer &renderer);

  // POne al personaje donde dice el servidor (true si se movió)
  bool aplicar(int nuevo_x, int nuevo_y);

  // Avanza la animación de caminar
  void animar(long vueltas);

  void mirar(Direccion direccion);

  void picar();
  void agarrar(ToolTypeDto herramienta);
  void poner_vida(double nueva_vida);
  void poner_energia(double nueva_energia);
  double obtener_vida() const;
  bool esta_picando() const { return vueltas_picando > 0; }

  // Dónde está (en tiles)
  int obtener_tile_x() const;
  int obtener_tile_y() const;

  Direccion obtener_direccion() const;

  // Dibuja el granjero (capas)
  void dibujar(SDL2pp::Renderer &renderer, int camara_x, int camara_y);

  void dibujar_quieto(SDL2pp::Renderer &renderer, int otro_tile_x,
                      int otro_tile_y, int camara_x, int camara_y, int lado);

  // Cambiar colores de ropa
  void cambiar_color_pantalon();
  void cambiar_color_pelo();
  void vestir(int nuevo_sombrero, int nuevo_pelo, int nuevo_pantalon,
              int nueva_remera);

  void dibujar_icono(SDL2pp::Renderer &renderer, int centro_x, int pie_y,
                     int lado);

  bool esta_muerto() const { return muerto; }

  long vueltas_por_paso() const;
};

#endif
