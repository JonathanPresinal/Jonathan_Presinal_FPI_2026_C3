#ifndef PERSONAS_H
#define PERSONAS_H
#include "modelos.h"
Persona *personas_buscar_por_id(PersonaVec *v, int id);
const Persona *personas_buscar_por_id_const(const PersonaVec *v, int id);
/* Registra persona (estudiante/empleado). */
Resultado personas_registrar(PersonaVec *v, int id, const char *nombre, const char *contacto, Rol rol);
/* Actualiza persona existente. */
Resultado personas_actualizar(PersonaVec *v, int id, const char *nombre, const char *contacto, Rol rol);
/* Elimina persona solo si no tiene préstamos activos (se verifica externamente). */
Resultado personas_eliminar(PersonaVec *v, int id, int tiene_prestamos_activos);
void personas_listar(const PersonaVec *v, int filtro_rol); /* filtro_rol: 0=todos, 1=est,2=emp */
int personas_buscar_nombre(const PersonaVec *v, const char *texto);
#endif
