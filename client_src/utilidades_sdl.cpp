#include "utilidades_sdl.h"

#include "constantes_sdl.h"

int tile_de_pixel(int pixel) {
    int tile = pixel / TAMANIO_TILE;
    if (pixel < 0 && pixel % TAMANIO_TILE != 0) {
        tile--;
    }
    return tile;
}

void dibujar_boton(SDL2pp::Renderer &renderer, const SDL2pp::Rect &boton, SDL2pp::Texture &texto) {
    const SDL2pp::Color fondo = COLOR_BOTON_FONDO;
    const SDL2pp::Color borde = COLOR_BOTON_BORDE;
    renderer.SetDrawColor(fondo);
    renderer.FillRect(boton);
    renderer.SetDrawColor(borde);
    renderer.DrawRect(boton);

    int ancho = texto.GetWidth();
    int alto = texto.GetHeight();
    SDL2pp::Rect destino(boton.x + (boton.w - ancho) / 2, boton.y + (boton.h - alto) / 2, ancho, alto);
    renderer.Copy(texto, SDL2pp::NullOpt, destino);
}

void oscurecer_pantalla(SDL2pp::Renderer &renderer, const SDL2pp::Color &color) {
    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderer.SetDrawColor(color);
    renderer.FillRect(SDL2pp::Rect(0, 0, renderer.GetOutputWidth(), renderer.GetOutputHeight()));
}