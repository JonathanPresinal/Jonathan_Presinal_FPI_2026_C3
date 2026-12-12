#include "store_json.h"
#include "util.h"
#include "validacion.h"
#include "fecha.h"
#include "libros.h"
#include "personas.h"
#include "prestamos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Parser/serializer JSON minimo para el esquema conocido del proyecto. */

static void json_escape(const char *in, char *out, size_t out_sz) {
    size_t j = 0;
    while (*in && j + 2 < out_sz) {
        unsigned char c = (unsigned char)*in++;
        if (c == '"' || c == '\\') { out[j++]='\\'; out[j++]=(char)c; }
        else if (c == '\n') { out[j++]='\\'; out[j++]='n'; }
        else if (c == '\r') { out[j++]='\\'; out[j++]='r'; }
        else if (c == '\t') { out[j++]='\\'; out[j++]='t'; }
        else if (c >= 32) { out[j++]=(char)c; }
    }
    out[j] = '\0';
}

static void skip_ws(const char **p) { while (**p && isspace((unsigned char)**p)) (*p)++; }

static int parse_string(const char **p, char *out, size_t out_sz) {
    size_t j = 0;
    skip_ws(p);
    if (**p != '"') return 0;
    (*p)++;
    while (**p && **p != '"') {
        char c = **p;
        if (c == '\\') {
            (*p)++;
            if (**p == 'n') c='\n';
            else if (**p == 'r') c='\r';
            else if (**p == 't') c='\t';
            else c = **p;
        }
        if (j + 1 < out_sz) out[j++] = c;
        (*p)++;
    }
    if (**p != '"') return 0;
    (*p)++;
    out[j] = '\0';
    return 1;
}

static int parse_int(const char **p, int *out) {
    char *end;
    long v;
    skip_ws(p);
    v = strtol(*p, &end, 10);
    if (end == *p) return 0;
    *out = (int)v;
    *p = end;
    return 1;
}

static int parse_bool(const char **p, int *out) {
    skip_ws(p);
    if (strncmp(*p, "true", 4) == 0) { *out = 1; *p += 4; return 1; }
    if (strncmp(*p, "false", 5) == 0) { *out = 0; *p += 5; return 1; }
    return 0;
}

static int expect_char(const char **p, char c) {
    skip_ws(p);
    if (**p != c) return 0;
    (*p)++;
    return 1;
}

static int parse_object_key(const char **p, char *key, size_t key_sz) {
    skip_ws(p);
    if (**p == '}') return 0;
    if (!parse_string(p, key, key_sz)) return 0;
    if (!expect_char(p, ':')) return 0;
    return 1;
}

static void skip_value(const char **p); /* forward */
static void skip_array(const char **p) {
    (*p)++;
    skip_ws(p);
    if (**p == ']') { (*p)++; return; }
    while (**p) {
        skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == ']') { (*p)++; return; }
        break;
    }
}
static void skip_object(const char **p) {
    char key[128];
    (*p)++;
    skip_ws(p);
    if (**p == '}') { (*p)++; return; }
    while (**p) {
        if (!parse_string(p, key, sizeof(key))) return;
        if (!expect_char(p, ':')) return;
        skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; return; }
        break;
    }
}
static void skip_value(const char **p) {
    skip_ws(p);
    if (**p == '"') { char tmp[256]; parse_string(p, tmp, sizeof(tmp)); }
    else if (**p == '{') skip_object(p);
    else if (**p == '[') skip_array(p);
    else if (strncmp(*p, "true", 4)==0) *p+=4;
    else if (strncmp(*p, "false", 5)==0) *p+=5;
    else if (strncmp(*p, "null", 4)==0) *p+=4;
    else { while (**p && !strchr(",}] \t\r\n", **p)) (*p)++; }
}

static int parse_libro_obj(const char **p, Libro *out) {
    char key[64];
    char titulo[MAX_TEXTO*2] = ""; char autor[MAX_TEXTO*2] = "";
    int id = -1, anio = 0, disp = 1;
    if (!expect_char(p, '{')) return 0;
    skip_ws(p);
    if (**p == '}') { (*p)++; return 0; }
    while (**p) {
        if (!parse_object_key(p, key, sizeof(key))) break;
        if (strcmp(key, "id") == 0) { if (!parse_int(p, &id)) return 0; }
        else if (strcmp(key, "titulo") == 0) { if (!parse_string(p, titulo, sizeof(titulo))) return 0; }
        else if (strcmp(key, "autor") == 0) { if (!parse_string(p, autor, sizeof(autor))) return 0; }
        else if (strcmp(key, "anio") == 0) { if (!parse_int(p, &anio)) return 0; }
        else if (strcmp(key, "disponible") == 0) { if (!parse_bool(p, &disp)) return 0; }
        else skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; break; }
        return 0;
    }
    if (**p != '}') return 0;
    (*p)++;
    if (!validar_id(id) || str_vacio(titulo) || str_vacio(autor) || !validar_anio(anio)) return 0;
    out->id = id; out->titulo = str_dup(titulo); out->autor = str_dup(autor); out->anio = anio; out->disponible = disp ? true : false;
    return 1;
}

static int parse_persona_obj(const char **p, Persona *out) {
    char key[64];
    char nombre[MAX_TEXTO*2] = ""; char contacto[MAX_TEXTO*2] = ""; char rol_s[32] = "";
    int id = -1; Rol rol = ROL_ESTUDIANTE;
    if (!expect_char(p, '{')) return 0;
    skip_ws(p);
    if (**p == '}') { (*p)++; return 0; }
    while (**p) {
        if (!parse_object_key(p, key, sizeof(key))) break;
        if (strcmp(key, "id") == 0) { if (!parse_int(p, &id)) return 0; }
        else if (strcmp(key, "nombre") == 0) { if (!parse_string(p, nombre, sizeof(nombre))) return 0; }
        else if (strcmp(key, "contacto") == 0) { if (!parse_string(p, contacto, sizeof(contacto))) return 0; }
        else if (strcmp(key, "rol") == 0) { if (!parse_string(p, rol_s, sizeof(rol_s))) return 0; }
        else skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; break; }
        return 0;
    }
    if (**p != '}') return 0;
    (*p)++;
    if (!rol_desde_texto(rol_s, &rol)) return 0;
    if (!validar_id(id) || str_vacio(nombre) || str_vacio(contacto)) return 0;
    out->id = id; out->nombre = str_dup(nombre); out->contacto = str_dup(contacto); out->rol = rol;
    return 1;
}

static int parse_prestamo_obj(const char **p, Prestamo *out) {
    char key[64], fp[MAX_FECHA*2]="", fl[MAX_FECHA*2]="", fd[MAX_FECHA*2]="";
    int id=-1, libro_id=-1, persona_id=-1, activo=1;
    if (!expect_char(p, '{')) return 0;
    skip_ws(p);
    if (**p == '}') { (*p)++; return 0; }
    while (**p) {
        if (!parse_object_key(p, key, sizeof(key))) break;
        if (strcmp(key, "id") == 0) { if (!parse_int(p, &id)) return 0; }
        else if (strcmp(key, "libro_id") == 0) { if (!parse_int(p, &libro_id)) return 0; }
        else if (strcmp(key, "persona_id") == 0) { if (!parse_int(p, &persona_id)) return 0; }
        else if (strcmp(key, "fecha_prestamo") == 0) { if (!parse_string(p, fp, sizeof(fp))) return 0; }
        else if (strcmp(key, "fecha_limite") == 0) { if (!parse_string(p, fl, sizeof(fl))) return 0; }
        else if (strcmp(key, "fecha_devolucion") == 0) { if (!parse_string(p, fd, sizeof(fd))) return 0; }
        else if (strcmp(key, "activo") == 0) { if (!parse_bool(p, &activo)) return 0; }
        else skip_value(p);
        skip_ws(p);
        if (**p == ',') { (*p)++; continue; }
        if (**p == '}') { (*p)++; break; }
        return 0;
    }
    if (**p != '}') return 0;
    (*p)++;
    if (!validar_id(id) || !validar_id(libro_id) || !validar_id(persona_id)) return 0;
    if (!fecha_valida(fp) || !fecha_valida(fl) || fecha_comparar(fl, fp) < 0) return 0;
    if (fd[0] != '\0' && (!fecha_valida(fd) || fecha_comparar(fd, fp) < 0)) return 0;
    if (activo && fd[0] != '\0') return 0;
    if (!activo && fd[0] == '\0') return 0;
    out->id=id; out->libro_id=libro_id; out->persona_id=persona_id;
    strncpy(out->fecha_prestamo, fp, MAX_FECHA); out->fecha_prestamo[MAX_FECHA-1]='\0';
    strncpy(out->fecha_limite, fl, MAX_FECHA); out->fecha_limite[MAX_FECHA-1]='\0';
    strncpy(out->fecha_devolucion, fd, MAX_FECHA); out->fecha_devolucion[MAX_FECHA-1]='\0';
    out->activo = activo ? true : false;
    return 1;
}

static char *read_file_all(const char *path) {
    FILE *f = fopen(path, "rb");
    long sz; char *buf;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    fseek(f, 0, SEEK_SET);
    buf = (char *)xmalloc((size_t)sz + 1);
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); return NULL; }
    buf[sz] = '\0';
    fclose(f);
    return buf;
}

Resultado store_guardar(const Biblioteca *b, const char *path) {
    char tmp[512];
    FILE *f;
    size_t i;
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    f = fopen(tmp, "wb");
    if (!f) return ERR_IO;
    fprintf(f, "{\n  \"libros\": [\n");
    for (i = 0; i < b->libros.len; i++) {
        const Libro *l = &b->libros.items[i];
        char t[MAX_TEXTO*2], a[MAX_TEXTO*2];
        json_escape(l->titulo, t, sizeof(t));
        json_escape(l->autor, a, sizeof(a));
        fprintf(f, "    {\"id\": %d, \"titulo\": \"%s\", \"autor\": \"%s\", \"anio\": %d, \"disponible\": %s}%s\n",
            l->id, t, a, l->anio, l->disponible ? "true" : "false", (i + 1 < b->libros.len) ? "," : "");
    }
    fprintf(f, "  ],\n  \"personas\": [\n");
    for (i = 0; i < b->personas.len; i++) {
        const Persona *p = &b->personas.items[i];
        char n[MAX_TEXTO*2], c[MAX_TEXTO*2];
        json_escape(p->nombre, n, sizeof(n));
        json_escape(p->contacto, c, sizeof(c));
        fprintf(f, "    {\"id\": %d, \"nombre\": \"%s\", \"contacto\": \"%s\", \"rol\": \"%s\"}%s\n",
            p->id, n, c, rol_str(p->rol), (i + 1 < b->personas.len) ? "," : "");
    }
    fprintf(f, "  ],\n  \"prestamos\": [\n");
    for (i = 0; i < b->prestamos.len; i++) {
        const Prestamo *p = &b->prestamos.items[i];
        fprintf(f, "    {\"id\": %d, \"libro_id\": %d, \"persona_id\": %d, \"fecha_prestamo\": \"%s\", \"fecha_limite\": \"%s\", \"fecha_devolucion\": \"%s\", \"activo\": %s}%s\n",
            p->id, p->libro_id, p->persona_id, p->fecha_prestamo, p->fecha_limite, p->fecha_devolucion, p->activo ? "true" : "false", (i + 1 < b->prestamos.len) ? "," : "");
    }
    fprintf(f, "  ]\n}\n");
    if (fclose(f) != 0) { remove(tmp); return ERR_IO; }
    remove(path);
    if (rename(tmp, path) != 0) { remove(tmp); return ERR_IO; }
    return OK;
}

Resultado store_cargar(Biblioteca *b, const char *path, char *err, size_t err_sz) {
    char *buf;
    const char *p;
    char key[64];
    Biblioteca tmp;
    FILE *fcheck;
    if (err && err_sz) err[0] = '\0';
    fcheck = fopen(path, "rb");
    if (!fcheck) {
        /* No existe: iniciar vacio */
        return OK;
    }
    fclose(fcheck);
    buf = read_file_all(path);
    if (!buf) { snprintf(err, err_sz, "No se pudo leer el archivo"); return ERR_IO; }
    biblioteca_init(&tmp);
    p = buf;
    skip_ws(&p);
    if (!expect_char(&p, '{')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: se esperaba '{'"); return ERR_VALIDACION; }
    while (*p) {
        skip_ws(&p);
        if (*p == '}') { p++; break; }
        if (!parse_object_key(&p, key, sizeof(key))) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: clave esperada"); return ERR_VALIDACION; }
        if (strcmp(key, "libros") == 0) {
            if (!expect_char(&p, '[')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: libros"); return ERR_VALIDACION; }
            skip_ws(&p);
            if (*p != ']') {
                for (;;) {
                    Libro l;
                    if (!parse_libro_obj(&p, &l)) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en libros"); return ERR_VALIDACION; }
                    if (libro_id_existe(&tmp.libros, l.id)) { free(l.titulo); free(l.autor); free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "ID de libro duplicado en JSON"); return ERR_DUPLICADO; }
                    libros_push(&tmp.libros, l);
                    skip_ws(&p);
                    if (*p == ',') { p++; continue; }
                    if (*p == ']') break;
                    free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en arreglo libros"); return ERR_VALIDACION;
                }
            }
            if (!expect_char(&p, ']')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: cierre libros"); return ERR_VALIDACION; }
        } else if (strcmp(key, "personas") == 0) {
            if (!expect_char(&p, '[')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: personas"); return ERR_VALIDACION; }
            skip_ws(&p);
            if (*p != ']') {
                for (;;) {
                    Persona per;
                    if (!parse_persona_obj(&p, &per)) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en personas"); return ERR_VALIDACION; }
                    if (persona_id_existe(&tmp.personas, per.id)) { free(per.nombre); free(per.contacto); free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "ID de persona duplicado en JSON"); return ERR_DUPLICADO; }
                    personas_push(&tmp.personas, per);
                    skip_ws(&p);
                    if (*p == ',') { p++; continue; }
                    if (*p == ']') break;
                    free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en arreglo personas"); return ERR_VALIDACION;
                }
            }
            if (!expect_char(&p, ']')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: cierre personas"); return ERR_VALIDACION; }
        } else if (strcmp(key, "prestamos") == 0) {
            if (!expect_char(&p, '[')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: prestamos"); return ERR_VALIDACION; }
            skip_ws(&p);
            if (*p != ']') {
                for (;;) {
                    Prestamo pr;
                    if (!parse_prestamo_obj(&p, &pr)) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en prestamos"); return ERR_VALIDACION; }
                    if (prestamo_id_existe(&tmp.prestamos, pr.id)) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "ID de prestamo duplicado en JSON"); return ERR_DUPLICADO; }
                    prestamos_push(&tmp.prestamos, pr);
                    skip_ws(&p);
                    if (*p == ',') { p++; continue; }
                    if (*p == ']') break;
                    free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido en arreglo prestamos"); return ERR_VALIDACION;
                }
            }
            if (!expect_char(&p, ']')) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "JSON invalido: cierre prestamos"); return ERR_VALIDACION; }
        } else {
            skip_value(&p);
        }
        skip_ws(&p);
        if (*p == ',') { p++; continue; }
        if (*p == '}') { p++; break; }
    }
    /* validaciones de referencias */
    for (size_t i = 0; i < tmp.prestamos.len; i++) {
        Prestamo *pr = &tmp.prestamos.items[i];
        Libro *l = libros_buscar_por_id(&tmp.libros, pr->libro_id);
        Persona *per = personas_buscar_por_id(&tmp.personas, pr->persona_id);
        if (!l || !per) { free(buf); biblioteca_free(&tmp); snprintf(err, err_sz, "Prestamo referencia libro/persona inexistente"); return ERR_VALIDACION; }
    }
    /* recomputar disponibilidad por prestamos activos */
    for (size_t i = 0; i < tmp.libros.len; i++) tmp.libros.items[i].disponible = true;
    for (size_t i = 0; i < tmp.prestamos.len; i++) {
        Prestamo *pr = &tmp.prestamos.items[i];
        Libro *l = libros_buscar_por_id(&tmp.libros, pr->libro_id);
        if (l && pr->activo) l->disponible = false;
    }
    /* next ids */
    for (size_t i = 0; i < tmp.libros.len; i++) if (tmp.libros.items[i].id >= tmp.next_libro_id) tmp.next_libro_id = tmp.libros.items[i].id + 1;
    for (size_t i = 0; i < tmp.personas.len; i++) if (tmp.personas.items[i].id >= tmp.next_persona_id) tmp.next_persona_id = tmp.personas.items[i].id + 1;
    for (size_t i = 0; i < tmp.prestamos.len; i++) if (tmp.prestamos.items[i].id >= tmp.next_prestamo_id) tmp.next_prestamo_id = tmp.prestamos.items[i].id + 1;

    free(buf);
    /* swap into b */
    biblioteca_free(b);
    *b = tmp;
    /* avoid double free of tmp internals */
    tmp.libros.items = NULL; tmp.personas.items = NULL; tmp.prestamos.items = NULL;
    tmp.libros.len = tmp.libros.cap = 0; tmp.personas.len = tmp.personas.cap = 0; tmp.prestamos.len = tmp.prestamos.cap = 0;
    biblioteca_free(&tmp);
    return OK;
}
