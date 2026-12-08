#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

int leer_entero(const char *mensaje, int *salida);
int leer_flotante(const char *mensaje, float *salida);
int leer_texto(const char *mensaje, char *destino, size_t tam);

#endif
