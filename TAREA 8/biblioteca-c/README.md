# Sistema de Gestión de Biblioteca (C + TUI)

Aplicación de consola en C para gestionar una biblioteca con interfaz tipo TUI (menús y formularios por consola). Permite administrar libros, personas (estudiantes/empleados) y préstamos/devoluciones, con persistencia en un archivo JSON de texto plano.

## Características

- **Libros**: registrar, listar, buscar (ID/título), modificar y eliminar.
- **Personas**: registrar estudiantes/empleados, listar por rol, buscar, modificar y eliminar.
- **Préstamos**: registrar préstamo, registrar devolución, listar activos/historial y ver vencidos.
- **Persistencia**: archivo JSON `data/biblioteca.json` (texto plano). Carga al iniciar y guarda al confirmar cambios / al salir.
- **Memoria dinámica**: colecciones con `malloc`/`realloc` y liberación con `free`.
- **Validación**: IDs únicos/positivos, campos obligatorios, rol válido, año válido, fechas ISO `YYYY-MM-DD`.

## Estructura del proyecto

```text
.
├── build.bat
├── Makefile
├── README.md
├── data/
│   └── biblioteca.json        (se crea/actualiza al guardar)
├── include/
│   ├── fecha.h
│   ├── libros.h
│   ├── modelos.h
│   ├── personas.h
│   ├── prestamos.h
│   ├── store_json.h
│   ├── tui.h
│   ├── util.h
│   └── validacion.h
├── src/
│   ├── fecha.c
│   ├── libros.c
│   ├── main.c
│   ├── personas.c
│   ├── prestamos.c
│   ├── store_json.c
│   ├── tui.c
│   ├── util.c
│   └── validacion.c
└── tests/
    └── test_dominio.c
```

## Compilación

### Windows (MinGW / GCC)
```bat
build.bat
```

O manualmente:
```bat
gcc -Wall -Wextra -pedantic -std=c11 -Iinclude -o biblioteca.exe src\main.c src\util.c src\fecha.c src\validacion.c src\libros.c src\personas.c src\prestamos.c src\store_json.c src\tui.c
```

### Linux / macOS (GCC o Clang)
```bash
make
# o
gcc -Wall -Wextra -pedantic -std=c11 -Iinclude -o biblioteca src/main.c src/util.c src/fecha.c src/validacion.c src/libros.c src/personas.c src/prestamos.c src/store_json.c src/tui.c
```

## Ejecución

```bat
biblioteca.exe
```

Linux/macOS:
```bash
./biblioteca
```

Al iniciar, el programa intenta cargar `data/biblioteca.json`. Si no existe, comienza con colecciones vacías.

## Controles TUI

- Menús: ingresar el número de opción y presionar Enter.
- Formularios: escribir el valor solicitado y presionar Enter.
- Volver: opción `0` en submenús.
- Guardar: opción `4` en el menú principal (también se guarda al confirmar operaciones y al salir si se elige `s`).

## Modelo de datos (JSON)

```json
{
  "libros": [
    { "id": 1, "titulo": "El Quijote", "autor": "Cervantes", "anio": 1605, "disponible": true }
  ],
  "personas": [
    { "id": 1, "nombre": "Ana Perez", "contacto": "ana@correo.com", "rol": "ESTUDIANTE" }
  ],
  "prestamos": [
    { "id": 1, "libro_id": 1, "persona_id": 1, "fecha_prestamo": "2026-05-10", "fecha_limite": "2026-05-20", "fecha_devolucion": "", "activo": true }
  ]
}
```

## Reglas de validación

- **IDs**: enteros positivos y únicos por entidad.
- **Texto obligatorio**: título, autor, nombre, contacto (no vacío; se recortan espacios).
- **Rol**: `ESTUDIANTE` o `EMPLEADO`.
- **Año libro**: rango razonable (1450 a año actual + 1).
- **Fechas**: formato ISO `YYYY-MM-DD` y fecha real válida.
- **Préstamo**: `fecha_limite >= fecha_prestamo`; libro y persona deben existir; libro debe estar disponible.
- **Devolución**: préstamo debe existir y estar activo; `fecha_devolucion >= fecha_prestamo`.
- **Eliminación**: no se elimina libro/persona con préstamo activo.

## Estrategia de pruebas

### Pruebas automatizadas (lógica de dominio)
Compilar y ejecutar:
```bat
build.bat test
```

O manualmente:
```bat
gcc -Wall -Wextra -pedantic -std=c11 -Iinclude -o tests\test_dominio.exe tests\test_dominio.c src\util.c src\fecha.c src\validacion.c src\libros.c src\personas.c src\prestamos.c src\store_json.c
tests\test_dominio.exe
```

Las pruebas cubren:
- Validación de fechas, IDs, texto, rol y años.
- CRUD de libros y rechazo de duplicados.
- CRUD de personas y filtrado por rol.
- Préstamos: registro, bloqueo por libro no disponible, devolución, detección de vencidos.
- Reglas de negocio: no eliminar libro/persona con préstamo activo.
- Persistencia JSON: round-trip (guardar y recargar conserva datos).

### Pruebas manuales TUI (checklist)
- Navegar por todos los menús y volver/salir.
- Intentar altas con datos inválidos (ID duplicado, fecha inválida, rol inválido) y verificar mensaje de error.
- Flujo completo: crear libro + estudiante + préstamo + devolución; confirmar estados.
- Verificar que un préstamo vencido aparece como `VENCIDO`.
- Guardar, cerrar y reabrir: confirmar persistencia en `data/biblioteca.json`.

## Notas

- El proyecto usa un parser/serializer JSON mínimo propio, limitado al esquema de la aplicación.
- La TUI usa consola estándar (compatible con Windows CMD/PowerShell y terminales Unix).
