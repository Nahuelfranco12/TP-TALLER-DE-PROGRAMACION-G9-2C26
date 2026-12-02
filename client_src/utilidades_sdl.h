#ifndef UTILIZADES_SDL_H
#define UTILIZADES_SDL_H

#include <SDL2pp/SDL2pp.hh>

int tile_de_pixel(int pixel);

void dibujar_boton(SDL2pp::Renderer &renderer, const SDL2pp::Rect &boton, SDL2pp::Texture &texto);

void oscurecer_pantalla(SDL2pp::Renderer &renderer, const SDL2pp::Color &color);

#endif