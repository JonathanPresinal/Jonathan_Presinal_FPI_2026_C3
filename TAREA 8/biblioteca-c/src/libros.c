#include "libros.h"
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

Libro *libros_buscar_por_id(LibroVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return &v->items[i]; return NULL;
}
const Libro *libros_buscar_por_id_const(const LibroVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return &v->items[i]; return NULL;
}

Resultado libros_registrar(LibroVec *v, int id, const char *titulo, const char *autor, int anio) {
    Resultado r;
    Libro l;
    r = validar_libro(v, id, titulo, autor, anio, 0);
    if (r != OK) return r;
    l.id = id;
    l.titulo = str_dup(titulo);
    l.autor = str_dup(autor);
    l.anio = anio;
    l.disponible = true;
    libros_push(v, l);
    return OK;
}

Resultado libros_actualizar(LibroVec *v, int id, const char *titulo, const char *autor, int anio) {
    Libro *l;
    Resultado r = validar_libro(v, id, titulo, autor, anio, 1);
    if (r != OK) return r;
    l = libros_buscar_por_id(v, id);
    if (!l) return ERR_NO_ENCONTRADO;
    free(l->titulo);
    free(l->autor);
    l->titulo = str_dup(titulo);
    l->autor = str_dup(autor);
    l->anio = anio;
    return OK;
}

Resultado libros_eliminar(LibroVec *v, int id) {
    size_t i;
    for (i = 0; i < v->len; i++) {
        if (v->items[i].id == id) {
            if (!v->items[i].disponible) return ERR_REGLA_NEGOCIO;
            free(v->items[i].titulo);
            free(v->items[i].autor);
            v->items[i] = v->items[v->len - 1];
            v->len--;
            return OK;
        }
    }
    return ERR_NO_ENCONTRADO;
}

void libros_listar(const LibroVec *v) {
    size_t i;
    printf("\n%-5s | %-28s | %-20s | %-4s | %s\n", "ID", "TITULO", "AUTOR", "ANIO", "ESTADO");
    printf("------+------------------------------+----------------------+------+-\n");
    for (i = 0; i < v->len; i++) {
        const Libro *l = &v->items[i];
        printf("%-5d | %-28.28s | %-20.20s | %-4d | %s\n", l->id, l->titulo, l->autor, l->anio, l->disponible ? "DISPONIBLE" : "PRESTADO");
    }
    if (v->len == 0) printf("(sin libros)\n");
}

int libros_buscar_titulo(const LibroVec *v, const char *texto) {
    size_t i; int found = 0;
    for (i = 0; i < v->len; i++) {
        if (contiene_ci(v->items[i].titulo, texto)) {
            const Libro *l = &v->items[i];
            printf("%-5d | %-28.28s | %-20.20s | %s\n", l->id, l->titulo, l->autor, l->disponible ? "DISPONIBLE" : "PRESTADO");
            found++;
        }
    }
    return found;
}
