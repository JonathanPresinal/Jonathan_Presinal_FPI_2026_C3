#ifndef VALIDACION_H
#define VALIDACION_H

#include "modelos.h"

int validar_id(int id);
int validar_texto(const char *s, size_t max_len);
int validar_anio(int anio);
int validar_rol(int rol);
const char *rol_str(Rol rol);
int rol_desde_texto(const char *s, Rol *out);

int libro_id_existe(const LibroVec *v, int id);
int persona_id_existe(const PersonaVec *v, int id);
int prestamo_id_existe(const PrestamoVec *v, int id);

Resultado validar_libro(const LibroVec *v, int id, const char *titulo, const char *autor, int anio, int permitir_mismo_id);
Resultado validar_persona(const PersonaVec *v, int id, const char *nombre, const char *contacto, int rol, int permitir_mismo_id);
Resultado validar_prestamo_fechas(const char *fp, const char *fl, const char *fd, int requiere_fd);

#endif
