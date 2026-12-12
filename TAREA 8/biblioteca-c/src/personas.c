#include "personas.h"
#include "util.h"
#include "validacion.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static int contiene_ci(const char *hay, const char *needle) {
    size_t i, j, nlen, hlen;
    if (!hay || !needle) return 0;
    hlen = strlen(hay); nlen = strlen(needle);
    if (nlen == 0) return 1;
    for (i = 0; i + nlen <= hlen; i++) {
        for (j = 0; j < nlen; j++) {
            char a = (char)tolower((unsigned char)hay[i + j]);
            char b = (char)tolower((unsigned char)needle[j]);
            if (a != b) break;
        }
        if (j == nlen) return 1;
    }
    return 0;
}

Persona *personas_buscar_por_id(PersonaVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return &v->items[i]; return NULL;
}
const Persona *personas_buscar_por_id_const(const PersonaVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return &v->items[i]; return NULL;
}

Resultado personas_registrar(PersonaVec *v, int id, const char *nombre, const char *contacto, Rol rol) {
    Resultado r = validar_persona(v, id, nombre, contacto, (int)rol, 0);
    Persona p;
    if (r != OK) return r;
    p.id = id;
    p.nombre = str_dup(nombre);
    p.contacto = str_dup(contacto);
    p.rol = rol;
    personas_push(v, p);
    return OK;
}

Resultado personas_actualizar(PersonaVec *v, int id, const char *nombre, const char *contacto, Rol rol) {
    Persona *p;
    Resultado r = validar_persona(v, id, nombre, contacto, (int)rol, 1);
    if (r != OK) return r;
    p = personas_buscar_por_id(v, id);
    if (!p) return ERR_NO_ENCONTRADO;
    free(p->nombre);
    free(p->contacto);
    p->nombre = str_dup(nombre);
    p->contacto = str_dup(contacto);
    p->rol = rol;
    return OK;
}

Resultado personas_eliminar(PersonaVec *v, int id, int tiene_prestamos_activos) {
    size_t i;
    for (i = 0; i < v->len; i++) {
        if (v->items[i].id == id) {
            if (tiene_prestamos_activos) return ERR_REGLA_NEGOCIO;
            free(v->items[i].nombre);
            free(v->items[i].contacto);
            v->items[i] = v->items[v->len - 1];
            v->len--;
            return OK;
        }
    }
    return ERR_NO_ENCONTRADO;
}

void personas_listar(const PersonaVec *v, int filtro_rol) {
    size_t i; int count = 0;
    printf("\n%-5s | %-25s | %-25s | %s\n", "ID", "NOMBRE", "CONTACTO", "ROL");
    printf("------+---------------------------+---------------------------+-----------\n");
    for (i = 0; i < v->len; i++) {
        const Persona *p = &v->items[i];
        if (filtro_rol != 0 && (int)p->rol != filtro_rol) continue;
        printf("%-5d | %-25.25s | %-25.25s | %s\n", p->id, p->nombre, p->contacto, rol_str(p->rol));
        count++;
    }
    if (count == 0) printf("(sin personas)\n");
}

int personas_buscar_nombre(const PersonaVec *v, const char *texto) {
    size_t i; int found = 0;
    for (i = 0; i < v->len; i++) {
        if (contiene_ci(v->items[i].nombre, texto)) {
            const Persona *p = &v->items[i];
            printf("%-5d | %-25.25s | %-25.25s | %s\n", p->id, p->nombre, p->contacto, rol_str(p->rol));
            found++;
        }
    }
    return found;
}
