#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include "modelos.h"
#include "util.h"
#include "fecha.h"
#include "validacion.h"
#include "libros.h"
#include "personas.h"
#include "prestamos.h"
#include "store_json.h"

static int tests_run = 0;
static int tests_pass = 0;

#define T(name, cond) do { tests_run++; if (cond) { tests_pass++; printf("[PASS] %s\n", name); } else { printf("[FAIL] %s\n", name); } } while(0)

static void test_fechas(void) {
    T("fecha valida 2026-05-10", fecha_valida("2026-05-10") == 1);
    T("fecha invalida formato", fecha_valida("10-05-2026") == 0);
    T("fecha invalida mes", fecha_valida("2026-13-01") == 0);
    T("fecha invalida dia", fecha_valida("2026-02-30") == 0);
    T("fecha bisiesta", fecha_valida("2024-02-29") == 1);
    T("comparar fechas menor", fecha_comparar("2026-05-01", "2026-05-10") < 0);
    T("comparar fechas mayor", fecha_comparar("2026-05-10", "2026-05-01") > 0);
}

static void test_validacion(void) {
    LibroVec lv; libros_init(&lv);
    T("id positivo", validar_id(1) == 1);
    T("id cero invalido", validar_id(0) == 0);
    T("texto vacio invalido", validar_texto("   ", 100) == 0);
    T("texto valido", validar_texto("Hola", 100) == 1);
    T("rol valido estudiante", validar_rol(ROL_ESTUDIANTE) == 1);
    T("rol invalido", validar_rol(99) == 0);
    T("anio valido", validar_anio(2020) == 1);
    T("anio invalido", validar_anio(1200) == 0);
    T("validar libro ok", validar_libro(&lv, 1, "Titulo", "Autor", 2020, 0) == OK);
    libros_push(&lv, (Libro){1, str_dup("T"), str_dup("A"), 2020, true});
    T("validar libro duplicado", validar_libro(&lv, 1, "Titulo", "Autor", 2020, 0) == ERR_DUPLICADO);
    libros_free(&lv);
}

static void test_libros(void) {
    LibroVec v; libros_init(&v);
    T("registrar libro ok", libros_registrar(&v, 1, "El Quijote", "Cervantes", 1605) == OK);
    T("registrar libro duplicado", libros_registrar(&v, 1, "Otro", "Autor", 2000) == ERR_DUPLICADO);
    T("buscar libro existe", libros_buscar_por_id(&v, 1) != NULL);
    T("actualizar libro ok", libros_actualizar(&v, 1, "Quijote", "Miguel", 1605) == OK);
    T("eliminar libro ok", libros_eliminar(&v, 1) == OK);
    T("eliminar libro no existe", libros_eliminar(&v, 1) == ERR_NO_ENCONTRADO);
    /* regla negocio: no eliminar prestado */
    libros_registrar(&v, 2, "C", "K&R", 1988);
    v.items[0].disponible = false;
    T("no eliminar libro prestado", libros_eliminar(&v, 2) == ERR_REGLA_NEGOCIO);
    libros_free(&v);
}

static void test_personas(void) {
    PersonaVec v; personas_init(&v);
    T("registrar estudiante ok", personas_registrar(&v, 1, "Ana", "ana@mail.com", ROL_ESTUDIANTE) == OK);
    T("registrar empleado ok", personas_registrar(&v, 2, "Luis", "luis@mail.com", ROL_EMPLEADO) == OK);
    T("duplicado persona", personas_registrar(&v, 1, "X", "x", ROL_ESTUDIANTE) == ERR_DUPLICADO);
    T("buscar persona", personas_buscar_por_id(&v, 2) != NULL);
    T("actualizar persona", personas_actualizar(&v, 1, "Ana Perez", "ana2@mail.com", ROL_ESTUDIANTE) == OK);
    T("no eliminar con prestamo activo", personas_eliminar(&v, 1, 1) == ERR_REGLA_NEGOCIO);
    T("eliminar persona ok", personas_eliminar(&v, 1, 0) == OK);
    personas_free(&v);
}

static void test_prestamos(void) {
    Biblioteca b; biblioteca_init(&b);
    libros_registrar(&b.libros, 10, "Libro A", "Autor", 2020);
    libros_registrar(&b.libros, 11, "Libro B", "Autor", 2021);
    personas_registrar(&b.personas, 20, "Ana", "c", ROL_ESTUDIANTE);

    T("prestamo ok", prestamos_registrar(&b, 100, 10, 20, "2026-05-01", "2026-05-10") == OK);
    T("libro queda no disponible", libros_buscar_por_id(&b.libros, 10)->disponible == false);
    T("rechaza libro no disponible", prestamos_registrar(&b, 101, 10, 20, "2026-05-02", "2026-05-12") == ERR_REGLA_NEGOCIO);
    T("rechaza persona inexistente", prestamos_registrar(&b, 102, 11, 999, "2026-05-02", "2026-05-12") == ERR_NO_ENCONTRADO);
    T("rechaza fecha limite invalida", prestamos_registrar(&b, 103, 11, 20, "2026-05-10", "2026-05-01") == ERR_VALIDACION);

    T("devolucion ok", prestamos_devolver(&b, 100, "2026-05-09") == OK);
    T("libro disponible tras devolucion", libros_buscar_por_id(&b.libros, 10)->disponible == true);
    T("no devolver dos veces", prestamos_devolver(&b, 100, "2026-05-10") == ERR_REGLA_NEGOCIO);

    /* vencido */
    prestamos_registrar(&b, 104, 11, 20, "2026-04-01", "2026-04-10");
    {
        Prestamo *p = prestamos_buscar_por_id(&b.prestamos, 104);
        int vencido = p && p->activo && fecha_comparar(p->fecha_limite, "2026-05-01") < 0;
        T("prestamo vencido detectado", vencido == 1);
    }

    /* no eliminar persona/libro con prestamo activo */
    T("no eliminar persona con prestamo activo", personas_eliminar(&b.personas, 20, prestamos_persona_tiene_activo(&b.prestamos, 20)) == ERR_REGLA_NEGOCIO);
    T("no eliminar libro con prestamo activo", libros_eliminar(&b.libros, 11) == ERR_REGLA_NEGOCIO);

    biblioteca_free(&b);
}

static void test_store_roundtrip(void) {
    Biblioteca b; Biblioteca b2; Resultado r; char err[256];
    const char *path = "tests/tmp_biblioteca.json";
    biblioteca_init(&b);
    libros_registrar(&b.libros, 1, "El Quijote", "Cervantes", 1605);
    personas_registrar(&b.personas, 2, "Ana", "ana@mail.com", ROL_ESTUDIANTE);
    prestamos_registrar(&b, 3, 1, 2, "2026-05-01", "2026-05-10");
    r = store_guardar(&b, path);
    T("guardar json ok", r == OK);

    biblioteca_init(&b2);
    r = store_cargar(&b2, path, err, sizeof(err));
    T("cargar json ok", r == OK);
    T("roundtrip libros", b2.libros.len == 1 && b2.libros.items[0].id == 1);
    T("roundtrip personas", b2.personas.len == 1 && b2.personas.items[0].id == 2);
    T("roundtrip prestamos", b2.prestamos.len == 1 && b2.prestamos.items[0].activo == true);
    T("roundtrip disponibilidad", b2.libros.items[0].disponible == false);

    /* JSON corrupto no debe romper carga a estado valido */
    {
        FILE *f = fopen(path, "wb");
        fprintf(f, "{ corrupto ");
        fclose(f);
    }
    r = store_cargar(&b2, path, err, sizeof(err));
    T("json corrupto reporta error", r != OK);
    /* b2 queda inicializado (vacio) tras fallo controlado por nuestra implementacion */
    T("estado seguro tras json corrupto", b2.libros.len == 0 && b2.personas.len == 0 && b2.prestamos.len == 0);

    remove(path);
    remove("tests/tmp_biblioteca.json.tmp");
    biblioteca_free(&b);
    biblioteca_free(&b2);
}

int main(void) {
    printf("== Pruebas dominio biblioteca ==\n");
    test_fechas();
    test_validacion();
    test_libros();
    test_personas();
    test_prestamos();
    test_store_roundtrip();
    printf("\nResultado: %d/%d pruebas pasaron\n", tests_pass, tests_run);
    return (tests_pass == tests_run) ? 0 : 1;
}
