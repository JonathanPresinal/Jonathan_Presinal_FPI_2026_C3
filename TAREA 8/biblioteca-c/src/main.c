#include "tui.h"
#include "store_json.h"
#include "util.h"
#include <stdio.h>

int main(void) {
    Biblioteca b;
    char err[256];
    Resultado r;
    const char *data_path = "data/biblioteca.json";

    biblioteca_init(&b);
    r = store_cargar(&b, data_path, err, sizeof(err));
    if (r == OK) {
        printf("Datos cargados desde %s\n", data_path);
    } else {
        printf("Aviso: no se pudo cargar %s: %s\n", data_path, err);
        printf("Se inicia con colecciones vacias. No se sobreescribira hasta guardar.\n");
    }

    tui_loop(&b, data_path);
    biblioteca_free(&b);
    return 0;
}
