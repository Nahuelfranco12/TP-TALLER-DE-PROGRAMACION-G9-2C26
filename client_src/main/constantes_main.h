#ifndef MAIN_CONSTANTES_MAIN_H
#define MAIN_CONSTANTES_MAIN_H

// Inicio de SDL -> juego.cpp
#define SUBSISTEMAS_SDL (SDL_INIT_VIDEO | SDL_INIT_AUDIO)
#define FORMATOS_IMAGEN IMG_INIT_PNG

// Loop -> juego.cpp
#define VUELTAS_INICIALES 1

// Mapa de la cabaña (no usa semilla) -> mapas.cpp
#define SEMILLA_CABANA 0

// Canje del set de dinero (el server decide cuánto) -> controlador_mouse.cpp
#define CASILLERO_SET_DINERO 0
#define MONTO_SET_DINERO 0

#endif
