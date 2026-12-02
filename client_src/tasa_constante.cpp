#include "tasa_constante.h"

#include <thread>

TasaConstante::TasaConstante(std::chrono::milliseconds periodo)
    : periodo(periodo), t1(Reloj::now()) {}

long TasaConstante::esperar() {
  long vueltas = 1;

  Reloj::time_point t2 = Reloj::now();
  Reloj::duration descanso = periodo - (t2 - t1);

  if (descanso < Reloj::duration::zero()) {
    Reloj::duration atraso = -descanso;
    descanso = periodo - (atraso % periodo);
    Reloj::duration perdido = atraso + descanso;
    t1 += perdido;
    vueltas += static_cast<long>(perdido / periodo);
  }

  std::this_thread::sleep_for(descanso);
  t1 += periodo;
  return vueltas;
}
