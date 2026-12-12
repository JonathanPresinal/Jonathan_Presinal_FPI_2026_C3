#include "validacion.h"
#include "fecha.h"
#include "util.h"
#include <string.h>
#include <ctype.h>
#include <time.h>

int validar_id(int id) { return id > 0; }

int validar_texto(const char *s, size_t max_len) {
    size_t len;
    if (str_vacio(s)) return 0;
    len = strlen(s);
    return len <= max_len;
}

int validar_anio(int anio) {
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    int actual = tmv ? (tmv->tm_year + 1900) : 2026;
    return anio >= 1450 && anio <= actual + 1;
}

int validar_rol(int rol) {
    return rol == ROL_ESTUDIANTE || rol == ROL_EMPLEADO;
}

const char *rol_str(Rol rol) {
    return rol == ROL_EMPLEADO ? "EMPLEADO" : "ESTUDIANTE";
}

int rol_desde_texto(const char *s, Rol *out) {
    char buf[32];
    size_t i, n;
    if (!s || !out) return 0;
    n = strlen(s);
    if (n >= sizeof(buf)) n = sizeof(buf) - 1;
    for (i = 0; i < n; i++) buf[i] = (char)toupper((unsigned char)s[i]);
    buf[n] = '\0';
    if (strcmp(buf, "ESTUDIANTE") == 0 || strcmp(buf, "E") == 0 || strcmp(buf, "1") == 0) { *out = ROL_ESTUDIANTE; return 1; }
    if (strcmp(buf, "EMPLEADO") == 0 || strcmp(buf, "EMP") == 0 || strcmp(buf, "2") == 0) { *out = ROL_EMPLEADO; return 1; }
    return 0;
}

int libro_id_existe(const LibroVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return 1; return 0;
}
int persona_id_existe(const PersonaVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return 1; return 0;
}
int prestamo_id_existe(const PrestamoVec *v, int id) {
    size_t i; for (i = 0; i < v->len; i++) if (v->items[i].id == id) return 1; return 0;
}

Resultado validar_libro(const LibroVec *v, int id, const char *titulo, const char *autor, int anio, int permitir_mismo_id) {
    if (!validar_id(id)) return ERR_VALIDACION;
    if (!validar_texto(titulo, MAX_TEXTO)) return ERR_VALIDACION;
    if (!validar_texto(autor, MAX_TEXTO)) return ERR_VALIDACION;
    if (!validar_anio(anio)) return ERR_VALIDACION;
    if (!permitir_mismo_id && libro_id_existe(v, id)) return ERR_DUPLICADO;
    return OK;
}

Resultado validar_persona(const PersonaVec *v, int id, const char *nombre, const char *contacto, int rol, int permitir_mismo_id) {
    if (!validar_id(id)) return ERR_VALIDACION;
    if (!validar_texto(nombre, MAX_TEXTO)) return ERR_VALIDACION;
    if (!validar_texto(contacto, MAX_TEXTO)) return ERR_VALIDACION;
    if (!validar_rol(rol)) return ERR_VALIDACION;
    if (!permitir_mismo_id && persona_id_existe(v, id)) return ERR_DUPLICADO;
    return OK;
}

Resultado validar_prestamo_fechas(const char *fp, const char *fl, const char *fd, int requiere_fd) {
    if (!fecha_valida(fp)) return ERR_VALIDACION;
    if (!fecha_valida(fl)) return ERR_VALIDACION;
    if (fecha_comparar(fl, fp) < 0) return ERR_VALIDACION;
    if (requiere_fd) {
        if (!fecha_valida(fd)) return ERR_VALIDACION;
        if (fecha_comparar(fd, fp) < 0) return ERR_VALIDACION;
    } else {
        if (fd && fd[0] != '\0' && !fecha_valida(fd)) return ERR_VALIDACION;
    }
    return OK;
}
