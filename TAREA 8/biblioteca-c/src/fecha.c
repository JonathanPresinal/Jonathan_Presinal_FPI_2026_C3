#include "fecha.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

static int es_bisiesto(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int fecha_valida(const char *iso) {
    int y, m, d, maxd;
    char extra;
    if (!iso) return 0;
    if (strlen(iso) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) { if (iso[i] != '-') return 0; }
        else if (!isdigit((unsigned char)iso[i])) return 0;
    }
    if (sscanf(iso, "%d-%d-%d%c", &y, &m, &d, &extra) != 3) return 0;
    if (y < 1900 || y > 2100) return 0;
    if (m < 1 || m > 12) return 0;
    if (m == 2) maxd = es_bisiesto(y) ? 29 : 28;
    else if (m == 4 || m == 6 || m == 9 || m == 11) maxd = 30;
    else maxd = 31;
    if (d < 1 || d > maxd) return 0;
    return 1;
}

int fecha_comparar(const char *a, const char *b) {
    int r = strcmp(a, b);
    if (r < 0) return -1;
    if (r > 0) return 1;
    return 0;
}

void fecha_hoy(char out[MAX_FECHA]) {
    time_t t = time(NULL);
    struct tm *tmv = localtime(&t);
    if (!tmv) {
        strncpy(out, "2000-01-01", MAX_FECHA);
        out[MAX_FECHA - 1] = '\0';
        return;
    }
    strftime(out, MAX_FECHA, "%Y-%m-%d", tmv);
}
