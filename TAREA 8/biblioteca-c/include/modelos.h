#ifndef MODELOS_H
#define MODELOS_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_FECHA 11
#define MAX_TEXTO 120

typedef enum {
    ROL_ESTUDIANTE = 1,
    ROL_EMPLEADO = 2
} Rol;

typedef struct {
    int id;
    char *titulo;
    char *autor;
    int anio;
    bool disponible;
} Libro;

typedef struct {
    Libro *items;
    size_t len;
    size_t cap;
} LibroVec;

typedef struct {
    int id;
    char *nombre;
    char *contacto;
    Rol rol;
} Persona;

typedef struct {
    Persona *items;
    size_t len;
    size_t cap;
} PersonaVec;

typedef struct {
    int id;
    int libro_id;
    int persona_id;
    char fecha_prestamo[MAX_FECHA];
    char fecha_limite[MAX_FECHA];
    char fecha_devolucion[MAX_FECHA]; /* "" si no devuelto */
    bool activo;
} Prestamo;

typedef struct {
    Prestamo *items;
    size_t len;
    size_t cap;
} PrestamoVec;

typedef enum {
    OK = 0,
    ERR_VALIDACION,
    ERR_DUPLICADO,
    ERR_NO_ENCONTRADO,
    ERR_REGLA_NEGOCIO,
    ERR_IO
} Resultado;

typedef struct {
    LibroVec libros;
    PersonaVec personas;
    PrestamoVec prestamos;
    int next_libro_id;
    int next_persona_id;
    int next_prestamo_id;
} Biblioteca;

#endif
