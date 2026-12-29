#pragma once
#include <stdint.h>
// Reloj explícito en PetModel. Se usa el punto medio de cada intervalo aleatorio.
inline long random(long low, long high) { return low + (high - low) / 2; }
inline int constrain(int x, int low, int high) { return x < low ? low : (x > high ? high : x); }
