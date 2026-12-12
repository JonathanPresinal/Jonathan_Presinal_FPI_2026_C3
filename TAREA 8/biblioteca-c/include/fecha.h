#ifndef FECHA_H
#define FECHA_H

#include "modelos.h"

int fecha_valida(const char *iso); /* YYYY-MM-DD */
int fecha_comparar(const char *a, const char *b); /* -1,0,1; asume validas */
void fecha_hoy(char out[MAX_FECHA]);

#endif
