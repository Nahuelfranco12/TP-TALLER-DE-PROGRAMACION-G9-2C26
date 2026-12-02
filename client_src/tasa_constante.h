#ifndef TASA_CONSTANTE_H
#define TASA_CONSTANTE_H

#include <chrono>

class TasaConstante {
private:
  using Reloj = std::chrono::steady_clock;

  std::chrono::milliseconds periodo;
  Reloj::time_point t1;

public:
  explicit TasaConstante(std::chrono::milliseconds periodo);
  long esperar();
};

#endif
