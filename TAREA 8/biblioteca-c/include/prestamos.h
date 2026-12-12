#ifndef PRESTAMOS_H
#define PRESTAMOS_H
#include "modelos.h"

int prestamos_persona_tiene_activo(const PrestamoVec *v, int persona_id);
int prestamos_libro_tiene_activo(const PrestamoVec *v, int libro_id);
Prestamo *prestamos_buscar_por_id(PrestamoVec *v, int id);

Resultado prestamos_registrar(Biblioteca *b, int id, int libro_id, int persona_id, const char *fp, const char *fl);
Resultado prestamos_devolver(Biblioteca *b, int prestamo_id, const char *fecha_dev);
void prestamos_listar(const Biblioteca *b, int solo_activos, int solo_vencidos, const char *fecha_ref);

#endif
