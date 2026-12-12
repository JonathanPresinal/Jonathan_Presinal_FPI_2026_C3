#ifndef UTIL_H
#define UTIL_H

#include "modelos.h"

void *xmalloc(size_t n);
void *xrealloc(void *p, size_t n);
char *str_dup(const char *s);
void str_trim(char *s);
int str_vacio(const char *s);
const char *resultado_str(Resultado r);

void libros_init(LibroVec *v);
int libros_push(LibroVec *v, Libro item);
void libros_free(LibroVec *v);

void personas_init(PersonaVec *v);
int personas_push(PersonaVec *v, Persona item);
void personas_free(PersonaVec *v);

void prestamos_init(PrestamoVec *v);
int prestamos_push(PrestamoVec *v, Prestamo item);
void prestamos_free(PrestamoVec *v);

void biblioteca_init(Biblioteca *b);
void biblioteca_free(Biblioteca *b);

#endif
