#include "tui.h"
#include "util.h"
#include "validacion.h"
#include "fecha.h"
#include "libros.h"
#include "personas.h"
#include "prestamos.h"
#include "store_json.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

static void leer_linea(const char *prompt, char *buf, size_t sz) {
    printf("%s", prompt);
    if (!fgets(buf, (int)sz, stdin)) { buf[0] = '\0'; return; }
    /* quitar newline */
    buf[strcspn(buf, "\r\n")] = '\0';
    str_trim(buf);
}

static int leer_int(const char *prompt, int *out) {
    char buf[64];
    char *end;
    long v;
    leer_linea(prompt, buf, sizeof(buf));
    if (buf[0] == '\0') return 0;
    v = strtol(buf, &end, 10);
    if (*end != '\0') return 0;
    *out = (int)v;
    return 1;
}

static void pausa(void) {
    char buf[8];
    printf("\nPresione Enter para continuar...");
    fgets(buf, sizeof(buf), stdin);
}

static void banner(const char *titulo) {
    printf("\n+------------------------------------------------------------------+\n");
    printf("| %-64s |\n", titulo);
    printf("+------------------------------------------------------------------+\n");
}

static void mostrar_msg(Resultado r, const char *ok_msg) {
    if (r == OK) printf("[OK] %s\n", ok_msg);
    else printf("[ERROR] %s\n", resultado_str(r));
}

static void menu_libros(Biblioteca *b, const char *data_path) {
    char op[16];
    for (;;) {
        banner("GESTION DE LIBROS");
        printf("|  [1] Registrar libro                                             |\n");
        printf("|  [2] Listar libros                                               |\n");
        printf("|  [3] Buscar libro (ID / titulo)                                  |\n");
        printf("|  [4] Modificar libro                                             |\n");
        printf("|  [5] Eliminar libro                                              |\n");
        printf("|  [0] Volver                                                      |\n");
        printf("+------------------------------------------------------------------+\n");
        leer_linea("Opcion: ", op, sizeof(op));
        if (strcmp(op, "0") == 0) return;
        else if (strcmp(op, "1") == 0) {
            char idbuf[32], titulo[MAX_TEXTO], autor[MAX_TEXTO], anio_buf[32];
            int id=0, anio=0; Resultado r;
            banner("REGISTRAR LIBRO");
            leer_linea("ID: ", idbuf, sizeof(idbuf)); id = atoi(idbuf);
            leer_linea("Titulo: ", titulo, sizeof(titulo));
            leer_linea("Autor: ", autor, sizeof(autor));
            leer_linea("Anio: ", anio_buf, sizeof(anio_buf)); anio = atoi(anio_buf);
            r = libros_registrar(&b->libros, id, titulo, autor, anio);
            mostrar_msg(r, "Libro registrado.");
            if (r == OK) { store_guardar(b, data_path); }
            pausa();
        } else if (strcmp(op, "2") == 0) {
            libros_listar(&b->libros); pausa();
        } else if (strcmp(op, "3") == 0) {
            char modo[16];
            leer_linea("Buscar por (1=ID, 2=Titulo): ", modo, sizeof(modo));
            if (strcmp(modo, "1") == 0) {
                int id; if (leer_int("ID: ", &id)) {
                    const Libro *l = libros_buscar_por_id_const(&b->libros, id);
                    if (l) printf("ID:%d | %s | %s | %d | %s\n", l->id, l->titulo, l->autor, l->anio, l->disponible?"DISPONIBLE":"PRESTADO");
                    else printf("No se encontraron resultados.\n");
                } else printf("ID invalido.\n");
            } else {
                char txt[MAX_TEXTO]; leer_linea("Titulo contiene: ", txt, sizeof(txt));
                if (libros_buscar_titulo(&b->libros, txt) == 0) printf("No se encontraron resultados.\n");
            }
            pausa();
        } else if (strcmp(op, "4") == 0) {
            int id; char titulo[MAX_TEXTO], autor[MAX_TEXTO], anio_buf[32]; Resultado r;
            if (!leer_int("ID del libro a modificar: ", &id)) { printf("ID invalido.\n"); pausa(); continue; }
            {
                const Libro *l = libros_buscar_por_id_const(&b->libros, id);
                if (!l) { printf("[ERROR] No encontrado.\n"); pausa(); continue; }
                printf("Actual: %s | %s | %d\n", l->titulo, l->autor, l->anio);
            }
            leer_linea("Nuevo titulo: ", titulo, sizeof(titulo));
            leer_linea("Nuevo autor: ", autor, sizeof(autor));
            leer_linea("Nuevo anio: ", anio_buf, sizeof(anio_buf));
            r = libros_actualizar(&b->libros, id, titulo, autor, atoi(anio_buf));
            mostrar_msg(r, "Libro actualizado.");
            if (r == OK) store_guardar(b, data_path);
            pausa();
        } else if (strcmp(op, "5") == 0) {
            int id; Resultado r;
            if (!leer_int("ID del libro a eliminar: ", &id)) { printf("ID invalido.\n"); pausa(); continue; }
            r = libros_eliminar(&b->libros, id);
            if (r == ERR_REGLA_NEGOCIO) printf("[ERROR] No se puede eliminar: el libro tiene un prestamo activo.\n");
            else mostrar_msg(r, "Libro eliminado.");
            if (r == OK) store_guardar(b, data_path);
            pausa();
        } else {
            printf("Opcion no valida.\n");
        }
    }
}

static void menu_personas(Biblioteca *b, const char *data_path) {
    char op[16];
    for (;;) {
        banner("GESTION DE PERSONAS (ESTUDIANTES / EMPLEADOS)");
        printf("|  [1] Registrar estudiante                                        |\n");
        printf("|  [2] Registrar empleado                                          |\n");
        printf("|  [3] Listar estudiantes                                          |\n");
        printf("|  [4] Listar empleados                                            |\n");
        printf("|  [5] Buscar persona (ID / nombre)                                |\n");
        printf("|  [6] Modificar persona                                           |\n");
        printf("|  [7] Eliminar persona                                            |\n");
        printf("|  [0] Volver                                                      |\n");
        printf("+------------------------------------------------------------------+\n");
        leer_linea("Opcion: ", op, sizeof(op));
        if (strcmp(op, "0") == 0) return;
        else if (strcmp(op, "1") == 0 || strcmp(op, "2") == 0) {
            Rol rol = (strcmp(op, "2") == 0) ? ROL_EMPLEADO : ROL_ESTUDIANTE;
            char idbuf[32], nombre[MAX_TEXTO], contacto[MAX_TEXTO];
            Resultado r;
            banner(rol == ROL_EMPLEADO ? "REGISTRAR EMPLEADO" : "REGISTRAR ESTUDIANTE");
            leer_linea("ID: ", idbuf, sizeof(idbuf));
            leer_linea("Nombre: ", nombre, sizeof(nombre));
            leer_linea("Contacto: ", contacto, sizeof(contacto));
            r = personas_registrar(&b->personas, atoi(idbuf), nombre, contacto, rol);
            mostrar_msg(r, "Persona registrada.");
            if (r == OK) store_guardar(b, data_path);
            pausa();
        } else if (strcmp(op, "3") == 0) { personas_listar(&b->personas, ROL_ESTUDIANTE); pausa(); }
        else if (strcmp(op, "4") == 0) { personas_listar(&b->personas, ROL_EMPLEADO); pausa(); }
        else if (strcmp(op, "5") == 0) {
            char modo[16]; leer_linea("Buscar por (1=ID, 2=Nombre): ", modo, sizeof(modo));
            if (strcmp(modo, "1") == 0) {
                int id; if (leer_int("ID: ", &id)) {
                    const Persona *p = personas_buscar_por_id_const(&b->personas, id);
                    if (p) printf("ID:%d | %s | %s | %s\n", p->id, p->nombre, p->contacto, rol_str(p->rol));
                    else printf("No se encontraron resultados.\n");
                } else printf("ID invalido.\n");
            } else {
                char txt[MAX_TEXTO]; leer_linea("Nombre contiene: ", txt, sizeof(txt));
                if (personas_buscar_nombre(&b->personas, txt) == 0) printf("No se encontraron resultados.\n");
            }
            pausa();
        } else if (strcmp(op, "6") == 0) {
            int id; char nombre[MAX_TEXTO], contacto[MAX_TEXTO], rolbuf[32]; Rol rol; Resultado r;
            if (!leer_int("ID de persona a modificar: ", &id)) { printf("ID invalido.\n"); pausa(); continue; }
            {
                const Persona *p = personas_buscar_por_id_const(&b->personas, id);
                if (!p) { printf("[ERROR] No encontrado.\n"); pausa(); continue; }
                printf("Actual: %s | %s | %s\n", p->nombre, p->contacto, rol_str(p->rol));
            }
            leer_linea("Nuevo nombre: ", nombre, sizeof(nombre));
            leer_linea("Nuevo contacto: ", contacto, sizeof(contacto));
            leer_linea("Nuevo rol (ESTUDIANTE/EMPLEADO): ", rolbuf, sizeof(rolbuf));
            if (!rol_desde_texto(rolbuf, &rol)) { printf("[ERROR] Rol invalido.\n"); pausa(); continue; }
            r = personas_actualizar(&b->personas, id, nombre, contacto, rol);
            mostrar_msg(r, "Persona actualizada.");
            if (r == OK) store_guardar(b, data_path);
            pausa();
        } else if (strcmp(op, "7") == 0) {
            int id; Resultado r; int tiene_activo;
            if (!leer_int("ID de persona a eliminar: ", &id)) { printf("ID invalido.\n"); pausa(); continue; }
            tiene_activo = prestamos_persona_tiene_activo(&b->prestamos, id);
            r = personas_eliminar(&b->personas, id, tiene_activo);
            if (r == ERR_REGLA_NEGOCIO) printf("[ERROR] No se puede eliminar: la persona tiene prestamos activos.\n");
            else mostrar_msg(r, "Persona eliminada.");
            if (r == OK) store_guardar(b, data_path);
            pausa();
        } else {
            printf("Opcion no valida.\n");
        }
    }
}

static void menu_prestamos(Biblioteca *b, const char *data_path) {
    char op[16];
    for (;;) {
        banner("PRESTAMOS Y DEVOLUCIONES");
        printf("|  [1] Registrar prestamo                                          |\n");
        printf("|  [2] Registrar devolucion                                        |\n");
        printf("|  [3] Listar prestamos activos                                    |\n");
        printf("|  [4] Listar historial de prestamos                               |\n");
        printf("|  [5] Ver prestamos vencidos                                      |\n");
        printf("|  [0] Volver                                                      |\n");
        printf("+------------------------------------------------------------------+\n");
        leer_linea("Opcion: ", op, sizeof(op));
        if (strcmp(op, "0") == 0) return;
        else if (strcmp(op, "1") == 0) {
            char buf[64], fp[MAX_FECHA], fl[MAX_FECHA]; int id, libro_id, persona_id; Resultado r;
            banner("REGISTRAR PRESTAMO");
            leer_linea("ID prestamo: ", buf, sizeof(buf)); id = atoi(buf);
            leer_linea("ID libro: ", buf, sizeof(buf)); libro_id = atoi(buf);
            {
                const Libro *l = libros_buscar_por_id_const(&b->libros, libro_id);
                if (l) printf("  -> %s (%s)\n", l->titulo, l->disponible?"DISPONIBLE":"PRESTADO");
                else printf("  -> Libro no encontrado\n");
            }
            leer_linea("ID persona: ", buf, sizeof(buf)); persona_id = atoi(buf);
            {
                const Persona *p = personas_buscar_por_id_const(&b->personas, persona_id);
                if (p) printf("  -> %s (%s)\n", p->nombre, rol_str(p->rol));
                else printf("  -> Persona no encontrada\n");
            }
            leer_linea("Fecha prestamo (YYYY-MM-DD): ", fp, sizeof(fp));
            leer_linea("Fecha limite (YYYY-MM-DD): ", fl, sizeof(fl));
            r = prestamos_registrar(b, id, libro_id, persona_id, fp, fl);
            if (r == OK) { mostrar_msg(r, "Prestamo registrado."); store_guardar(b, data_path); }
            else if (r == ERR_NO_ENCONTRADO) printf("[ERROR] Libro o persona no existe.\n");
            else if (r == ERR_REGLA_NEGOCIO) printf("[ERROR] El libro no esta disponible.\n");
            else mostrar_msg(r, "");
            pausa();
        } else if (strcmp(op, "2") == 0) {
            int id; char fd[MAX_FECHA]; Resultado r;
            banner("REGISTRAR DEVOLUCION");
            if (!leer_int("ID prestamo a devolver: ", &id)) { printf("ID invalido.\n"); pausa(); continue; }
            leer_linea("Fecha devolucion (YYYY-MM-DD): ", fd, sizeof(fd));
            r = prestamos_devolver(b, id, fd);
            if (r == OK) { mostrar_msg(r, "Devolucion registrada."); store_guardar(b, data_path); }
            else if (r == ERR_NO_ENCONTRADO) printf("[ERROR] Prestamo no encontrado.\n");
            else if (r == ERR_REGLA_NEGOCIO) printf("[ERROR] El prestamo no esta activo.\n");
            else mostrar_msg(r, "");
            pausa();
        } else if (strcmp(op, "3") == 0) {
            char ref[MAX_FECHA]; fecha_hoy(ref);
            prestamos_listar(b, 1, 0, ref); pausa();
        } else if (strcmp(op, "4") == 0) {
            char ref[MAX_FECHA]; fecha_hoy(ref);
            prestamos_listar(b, 0, 0, ref); pausa();
        } else if (strcmp(op, "5") == 0) {
            char ref[MAX_FECHA]; fecha_hoy(ref);
            printf("Fecha de referencia: %s\n", ref);
            prestamos_listar(b, 1, 1, ref); pausa();
        } else {
            printf("Opcion no valida.\n");
        }
    }
}

void tui_loop(Biblioteca *b, const char *data_path) {
    char op[16];
    for (;;) {
        banner("SISTEMA DE GESTION DE BIBLIOTECA");
        printf("|  [1] Gestion de libros                                           |\n");
        printf("|  [2] Gestion de personas (estudiantes / empleados)               |\n");
        printf("|  [3] Gestion de prestamos y devoluciones                         |\n");
        printf("|  [4] Guardar datos                                               |\n");
        printf("|  [5] Salir                                                       |\n");
        printf("|------------------------------------------------------------------|\n");
        printf("|  Datos: %s                                          |\n", data_path);
        printf("+------------------------------------------------------------------+\n");
        leer_linea("Seleccione una opcion: ", op, sizeof(op));
        if (strcmp(op, "1") == 0) menu_libros(b, data_path);
        else if (strcmp(op, "2") == 0) menu_personas(b, data_path);
        else if (strcmp(op, "3") == 0) menu_prestamos(b, data_path);
        else if (strcmp(op, "4") == 0) {
            Resultado r = store_guardar(b, data_path);
            mostrar_msg(r, "Datos guardados en JSON.");
            pausa();
        } else if (strcmp(op, "5") == 0) {
            char s[16];
            leer_linea("Guardar antes de salir? (s/n): ", s, sizeof(s));
            if (s[0] == 's' || s[0] == 'S') {
                Resultado r = store_guardar(b, data_path);
                mostrar_msg(r, "Datos guardados.");
            }
            printf("Hasta luego.\n");
            return;
        } else {
            printf("Opcion no valida.\n");
        }
    }
}
