#include "prestamos.h"
#include "util.h"
#include "validacion.h"
#include "fecha.h"
#include "libros.h"
#include "personas.h"
#include <stdio.h>
#include <string.h>

int prestamos_persona_tiene_activo(const PrestamoVec *v, int persona_id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].persona_id == persona_id && v->items[i].activo) return 1; return 0;
}
int prestamos_libro_tiene_activo(const PrestamoVec *v, int libro_id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].libro_id == libro_id && v->items[i].activo) return 1; return 0;
}
Prestamo *prestamos_buscar_por_id(PrestamoVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return &v->items[i]; return NULL;
}

Resultado prestamos_registrar(Biblioteca *b, int id, int libro_id, int persona_id, const char *fp, const char *fl) {
    Resultado r;
    Libro *lib;
    Persona *per;
    Prestamo p;
    if (!validar_id(id)) return ERR_VALIDACION;
    if (prestamo_id_existe(&b->prestamos, id)) return ERR_DUPLICADO;
    r = validar_prestamo_fechas(fp, fl, "", 0);
    if (r != OK) return r;
    lib = libros_buscar_por_id(&b->libros, libro_id);
    if (!lib) return ERR_NO_ENCONTRADO;
    per = personas_buscar_por_id(&b->personas, persona_id);
    if (!per) return ERR_NO_ENCONTRADO;
    if (!lib->disponible) return ERR_REGLA_NEGOCIO;
    p.id = id;
    p.libro_id = libro_id;
    p.persona_id = persona_id;
    strncpy(p.fecha_prestamo, fp, MAX_FECHA); p.fecha_prestamo[MAX_FECHA-1]='\0';
    strncpy(p.fecha_limite, fl, MAX_FECHA); p.fecha_limite[MAX_FECHA-1]='\0';
    p.fecha_devolucion[0] = '\0';
    p.activo = true;
    prestamos_push(&b->prestamos, p);
    lib->disponible = false;
    return OK;
}

Resultado prestamos_devolver(Biblioteca *b, int prestamo_id, const char *fecha_dev) {
    Prestamo *p = prestamos_buscar_por_id(&b->prestamos, prestamo_id);
    Libro *lib;
    Resultado r;
    if (!p) return ERR_NO_ENCONTRADO;
    if (!p->activo) return ERR_REGLA_NEGOCIO;
    r = validar_prestamo_fechas(p->fecha_prestamo, p->fecha_limite, fecha_dev, 1);
    if (r != OK) return r;
    lib = libros_buscar_por_id(&b->libros, p->libro_id);
    if (lib) lib->disponible = true;
    strncpy(p->fecha_devolucion, fecha_dev, MAX_FECHA); p->fecha_devolucion[MAX_FECHA-1]='\0';
    p->activo = false;
    return OK;
}

void prestamos_listar(const Biblioteca *b, int solo_activos, int solo_vencidos, const char *fecha_ref) {
    size_t i; int count = 0;
    printf("\n%-4s | %-20s | %-18s | %-10s | %-10s | %-10s | %s\n", "ID", "LIBRO", "PERSONA", "PRESTAMO", "LIMITE", "DEVOLUC.", "ESTADO");
    printf("-----+----------------------+--------------------+------------+------------+------------+--------\n");
    for (i = 0; i < b->prestamos.len; i++) {
        const Prestamo *p = &b->prestamos.items[i];
        const Libro *l = libros_buscar_por_id_const(&b->libros, p->libro_id);
        const Persona *per = personas_buscar_por_id_const(&b->personas, p->persona_id);
        int vencido = p->activo && fecha_valida(fecha_ref) && fecha_comparar(p->fecha_limite, fecha_ref) < 0;
        if (solo_activos && !p->activo) continue;
        if (solo_vencidos && !vencido) continue;
        printf("%-4d | %-20.20s | %-18.18s | %-10s | %-10s | %-10s | %s\n",
            p->id,
            l ? l->titulo : "(?)",
            per ? per->nombre : "(?)",
            p->fecha_prestamo, p->fecha_limite,
            p->fecha_devolucion[0] ? p->fecha_devolucion : "-",
            p->activo ? (vencido ? "VENCIDO" : "ACTIVO") : "DEVUELTO");
        count++;
    }
    if (count == 0) printf("(sin prestamos)\n");
}
