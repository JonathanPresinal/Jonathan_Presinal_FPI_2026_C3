#ifndef STORE_JSON_H
#define STORE_JSON_H
#include "modelos.h"

Resultado store_guardar(const Biblioteca *b, const char *path);
Resultado store_cargar(Biblioteca *b, const char *path, char *err, size_t err_sz);

#endif
