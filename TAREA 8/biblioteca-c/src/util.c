#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void *xmalloc(size_t n) {
    void *p = malloc(n);
    if (!p) {
        fprintf(stderr, "Error: sin memoria\n");
        exit(1);
    }
    return p;
}

void *xrealloc(void *p, size_t n) {
    void *q = realloc(p, n);
    if (!q) {
        fprintf(stderr, "Error: sin memoria\n");
        exit(1);
    }
    return q;
}

char *str_dup(const char *s) {
    size_t n;
    char *p;
    if (!s) s = "";
    n = strlen(s);
    p = (char *)xmalloc(n + 1);
    memcpy(p, s, n + 1);
    return p;
}

void str_trim(char *s) {
    char *start;
    char *end;
    size_t len;
    if (!s) return;
    start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)*(end - 1))) end--;
    len = (size_t)(end - start);
    if (start != s) memmove(s, start, len);
    s[len] = '\0';
}

int str_vacio(const char *s) {
    if (!s) return 1;
    while (*s) {
        if (!isspace((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

const char *resultado_str(Resultado r) {
    switch (r) {
        case OK: return "OK";
        case ERR_VALIDACION: return "Datos invalidos";
        case ERR_DUPLICADO: return "ID duplicado";
        case ERR_NO_ENCONTRADO: return "No encontrado";
        case ERR_REGLA_NEGOCIO: return "Regla de negocio";
        case ERR_IO: return "Error de archivo";
        default: return "Error";
    }
}

static void ensure_cap(void **items, size_t *cap, size_t elem_size, size_t needed) {
    size_t new_cap;
    if (*cap >= needed) return;
    new_cap = (*cap == 0) ? 8 : (*cap * 2);
    while (new_cap < needed) new_cap *= 2;
    *items = xrealloc(*items, new_cap * elem_size);
    *cap = new_cap;
}

void libros_init(LibroVec *v) { v->items = NULL; v->len = 0; v->cap = 0; }
int libros_push(LibroVec *v, Libro item) {
    ensure_cap((void **)&v->items, &v->cap, sizeof(Libro), v->len + 1);
    v->items[v->len++] = item;
    return 1;
}
void libros_free(LibroVec *v) {
    size_t i;
    if (!v) return;
    for (i = 0; i < v->len; i++) {
        free(v->items[i].titulo);
        free(v->items[i].autor);
    }
    free(v->items);
    v->items = NULL; v->len = 0; v->cap = 0;
}

void personas_init(PersonaVec *v) { v->items = NULL; v->len = 0; v->cap = 0; }
int personas_push(PersonaVec *v, Persona item) {
    ensure_cap((void **)&v->items, &v->cap, sizeof(Persona), v->len + 1);
    v->items[v->len++] = item;
    return 1;
}
void personas_free(PersonaVec *v) {
    size_t i;
    if (!v) return;
    for (i = 0; i < v->len; i++) {
        free(v->items[i].nombre);
        free(v->items[i].contacto);
    }
    free(v->items);
    v->items = NULL; v->len = 0; v->cap = 0;
}

void prestamos_init(PrestamoVec *v) { v->items = NULL; v->len = 0; v->cap = 0; }
int prestamos_push(PrestamoVec *v, Prestamo item) {
    ensure_cap((void **)&v->items, &v->cap, sizeof(Prestamo), v->len + 1);
    v->items[v->len++] = item;
    return 1;
}
void prestamos_free(PrestamoVec *v) {
    if (!v) return;
    free(v->items);
    v->items = NULL; v->len = 0; v->cap = 0;
}

void biblioteca_init(Biblioteca *b) {
    libros_init(&b->libros);
    personas_init(&b->personas);
    prestamos_init(&b->prestamos);
    b->next_libro_id = 1;
    b->next_persona_id = 1;
    b->next_prestamo_id = 1;
}

void biblioteca_free(Biblioteca *b) {
    if (!b) return;
    libros_free(&b->libros);
    personas_free(&b->personas);
    prestamos_free(&b->prestamos);
}
