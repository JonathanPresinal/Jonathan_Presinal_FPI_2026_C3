#ifndef LIBROS_H
#define LIBROS_H

#include "modelos.h"

Libro *libros_buscar_por_id(LibroVec *v, int id);
const Libro *libros_buscar_por_id_const(const LibroVec *v, int id);
/* Registra libro. Rechaza ID duplicado o datos inválidos. */
Resultado libros_registrar(LibroVec *v, int id, const char *titulo, const char *autor, int anio);
/* Actualiza datos de un libro existente. */
Resultado libros_actualizar(LibroVec *v, int id, const char *titulo, const char *autor, int anio);
/* Elimina un libro solo si no está prestado actualmente (disponible == true). */
Resultado libros_eliminar(LibroVec *v, int id);
void libros_listar(const LibroVec *v);
int libros_buscar_titulo(const LibroVec *v, const char *texto);

#endif
