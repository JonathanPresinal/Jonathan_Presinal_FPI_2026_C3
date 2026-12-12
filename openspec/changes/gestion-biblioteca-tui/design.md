# Design

## Context

Proyecto nuevo en `C:\FP1\TAREA 8 (GESTION DE UNA BIBLIOTECA)`, separado del proyecto de préstamos de vehículos. No hay código de aplicación ni pruebas previas; el comportamiento exigido está en `specs/`. Ver `proposal.md` para la motivación y el alcance.

Restricciones verificadas en el equipo:

- Windows 10+ con consola, gcc 8.1.0 de Code::Blocks MinGW y mingw32-make 4.2.1.
- `gcc` no está en el `PATH` global; `build.bat` antepone `C:\Program Files\CodeBlocks\MinGW\bin`.
- No se usarán ncurses ni bibliotecas JSON externas: la TUI y el parser se implementan en el proyecto.
- Aplicación local de un solo usuario, sin red, autenticación ni base de datos.
- El proyecto se subirá a GitHub como carpeta independiente dentro de `FP1`.

## Goals / Non-Goals

**Goals:**

- Aplicación didáctica en C11, modular y sin dependencias externas.
- TUI de pantalla completa con navegación por teclado, tablas, formularios, filtros y modales.
- CRUD de libros, estudiantes y empleados; préstamos y devoluciones con fechas.
- Disponibilidad y vencidos calculados, nunca almacenados de forma redundante.
- Memoria dinámica para todas las colecciones, el parser JSON y el búfer de dibujo.
- Persistencia en un único JSON plano con escritura atómica y carga estricta.
- Pruebas unitarias, de integración y lista de verificación manual de la TUI.

**Non-Goals:**

- Multiusuario, autenticación, roles, bloqueo de archivos o red.
- Multas, reservas, renovaciones automáticas, exportación a PDF/Excel o correo.
- Compatibilidad con Linux o macOS en este cambio; la capa de terminal queda aislada.
- Soporte de ratón.
- Importación de datos existentes.

## Decisions

### 1. C11, MinGW y construcción reproducible

Se usa C11 (`-std=c11 -Wall -Wextra -Wpedantic -O2`) y solo la biblioteca estándar más las APIs de consola de Windows en la capa de terminal. `Makefile` compila la aplicación y las pruebas; `build.bat` agrega el bin de Code::Blocks al `PATH` y llama a `mingw32-make`; `run.bat` ejecuta el binario desde la raíz del proyecto.

Alternativas descartadas:

- **ncursesw ya instalado:** requiere `TERMINFO` y falla al abrir el ejecutable con doble clic. Se prefiere una TUI ANSI propia.
- **cJSON u otra biblioteca:** agrega una dependencia y desvía el objetivo didáctico.
- **MSVC:** no está instalado; el toolchain disponible es MinGW.

### 2. TUI propia sobre ANSI y consola de Windows

La interfaz usa la pantalla alternativa (`ESC[?1049h`), oculta el cursor, emplea colores ANSI de 16 colores y bordes ASCII. Al salir restaura la pantalla, los colores y el cursor, incluso tras un error o `Ctrl+C`. La consola se configura con `SetConsoleOutputCP(CP_UTF8)`, `SetConsoleCP(CP_UTF8)` y `ENABLE_VIRTUAL_TERMINAL_PROCESSING`; si el modo VT no se puede activar, se muestra un error claro y se termina.

`terminal.c` encapsula tamaño, cursor, colores, limpieza, lectura de teclas y restauración. `ui.c` dibuja el marco, la barra lateral, las tablas, los formularios y los modales. La entrada se lee con `_getch()` y los prefijos 0/224 para flechas, Inicio, Fin, RePág y AvPág.

Cada evento redibuja la pantalla completa en un búfer dinámico y lo escribe con un solo `fwrite`; no se usa doble búfer. El tamaño mínimo es 80x24; con 100x30 o más se muestran columnas secundarias. Si la terminal es menor a 80x24, se muestra un mensaje y no se dibuja la interfaz.

Teclas:

| Contexto | Tecla | Acción |
|---|---|---|
| Global | `?` | Abrir ayuda |
| Global | `Ctrl+C` | Salir restaurando la terminal |
| Barra lateral | `↑` / `↓` | Cambiar sección |
| Barra lateral | `Enter` | Abrir sección |
| Listas | `↑` / `↓`, `RePág` / `AvPág`, `Inicio` / `Fin` | Mover selección |
| Listas | `Enter` | Abrir detalle o editar |
| Libros | `n`, `e`, `d`, `/`, `f` | Nuevo, editar, borrar, buscar, filtro |
| Lectores | `n`, `e`, `d`, `i`, `/`, `f` | Nuevo, editar, borrar, activar/desactivar, buscar, filtro |
| Préstamos | `n`, `r`, `/`, `f` | Nuevo, devolver, buscar, filtro |
| Formularios | `Tab` / `Shift+Tab` | Campo siguiente / anterior |
| Formularios | `Enter` | Confirmar |
| Formularios / detalle / reporte | `Esc` | Volver o cancelar sin guardar |
| Confirmación | `S` / `N` | Aceptar / cancelar |
| Modal de devolución | `Enter` / `Esc` | Confirmar / cancelar |

La fila seleccionada se marca con `>` e inversión de video, no solo con color. El binario acepta `--diagnostico`: imprime tamaño, VT, UTF-8 y colores, y termina sin cargar datos ni dibujar la TUI.

### 3. Arquitectura y módulos

```text
+------------------------------- TUI -------------------------------+
| terminal.c | ui.c | pantallas: libros, lectores, prestamos        |
+--------------------------------+----------------------------------+
                                 |
+--------------------------------v----------------------------------+
| app.c: estado, operaciones, mensajes de error, navegacion         |
+------+-------------+-------------+-------------+------------------+
| libros | lectores | prestamos | reportes | validacion | fechas    |
+------+-------------+-------------+-------------+------------------+
| vector.c | texto.c | json.c | storage.c                           |
+-------------------------------------------------------------------+
| data/biblioteca.json                                              |
+-------------------------------------------------------------------+
```

- `app.c` posee el estado (`App`) y coordina las operaciones; no hay variables globales de datos.
- `libros.c`, `estudiantes.c`, `empleados.c` y `prestamos.c` implementan reglas de dominio sobre las colecciones.
- `validacion.c` centraliza formatos y reglas de campos; `fechas.c` implementa aritmética civil de fechas.
- `storage.c` mapea el árbol JSON a las estructuras; `json.c` implementa el parser/escritor.
- La UI solo llama a `app.c` y muestra los mensajes; el dominio no llama a la UI ni a la terminal.
- Las funciones de dominio devuelven `bool` y llenan una estructura `Error` con campo y mensaje en español.

### 4. Memoria dinámica

Todas las colecciones usan un vector genérico:

```c
typedef struct {
    void *datos;
    size_t cantidad;
    size_t capacidad;
    size_t tam_elemento;
} Vector;
```

`vector_push` duplica la capacidad cuando hace falta, `vector_at` valida índices, `vector_remove_at` mueve los elementos con `memmove` y `vector_free` libera el bloque. `App` contiene un vector por colección y `app_free` libera todo al salir.

Los campos de texto son arreglos de tamaño fijo dentro de las estructuras (por ejemplo, `titulo[121]`); la validación impone la longitud máxima. Esto evita una capa de propiedad por cadena y hace segura la copia de registros. La memoria dinámica se usa en las colecciones, en el árbol JSON, en el búfer del escritor JSON y en el búfer de dibujo de la pantalla.

Para detectar fugas se usa `mem.c`, un asignador de depuración que cuenta `malloc`, `realloc` y `free`. Las pruebas llaman a `mem_balance()` y exigen 0. En release, `mem.c` se compila como una capa fina sobre las funciones estándar.

Alternativas descartadas:

- **Listas enlazadas:** más práctica de punteros, pero peor localidad y acceso O(n) para las tablas.
- **`malloc` por cada cadena:** mayor flexibilidad, pero más riesgo de fugas y de doble liberación para un proyecto didáctico.

### 5. Modelo de datos y reglas de dominio

```c
typedef struct {
    int id;
    char titulo[121];
    char autor[81];
    char isbn[18];
    char editorial[81];
    int anio;
    char categoria[41];
    int ejemplares;
} Libro;

typedef struct {
    int id;
    char matricula[21];
    char nombre[81];
    char apellido[81];
    char carrera[61];
    char correo[81];
    char telefono[21];
    bool activo;
} Estudiante;

typedef struct {
    int id;
    char codigo[21];
    char nombre[81];
    char apellido[81];
    char cargo[61];
    char correo[81];
    char telefono[21];
    bool activo;
} Empleado;

typedef enum { LECTOR_ESTUDIANTE, LECTOR_EMPLEADO } TipoLector;

typedef struct {
    int id;
    int libro_id;
    TipoLector tipo_lector;
    int lector_id;
    char fecha_prestamo[11];
    char fecha_vencimiento[11];
    char fecha_devolucion[11]; /* "" si sigue activo */
} Prestamo;
```

Decisiones del modelo:

- **Disponibilidad derivada:** `ejemplares - préstamos activos del libro`; no se guarda en el JSON.
- **Vencido derivado:** un préstamo activo está vencido si `hoy > fecha_vencimiento`; no se guarda un campo de estado.
- **Límites:** 3 préstamos activos y 15 días para estudiantes; 5 y 30 días para empleados. El vencimiento se puede editar entre 1 y 60 días.
- **Unicidad:** ISBN normalizado (sin guiones/espacios, mayúsculas), matrícula y código de empleado sin distinguir mayúsculas.
- **Borrado seguro:** un libro o lector con préstamos activos o devueltos no se puede borrar; los lectores se pueden desactivar. Los préstamos nunca se eliminan.
- **Identificadores:** `meta` guarda `siguiente_libro`, `siguiente_estudiante`, `siguiente_empleado` y `siguiente_prestamo`; nunca se reutilizan.
- **Fechas:** `fechas.c` valida años bisiestos, suma días y compara fechas. Las funciones reciben la fecha actual como parámetro (`Fecha hoy`) para que las pruebas sean deterministas; solo `main`/`app` obtienen la fecha real con `time()`/`localtime()`.

### 6. Persistencia JSON

Archivo único `data/biblioteca.json`:

```json
{
  "version": 1,
  "meta": {
    "siguiente_libro": 2,
    "siguiente_estudiante": 2,
    "siguiente_empleado": 2,
    "siguiente_prestamo": 2
  },
  "libros": [
    {
      "id": 1,
      "titulo": "Clean Code",
      "autor": "Robert C. Martin",
      "isbn": "978-0132350884",
      "editorial": "Prentice Hall",
      "anio": 2008,
      "categoria": "Tecnologia",
      "ejemplares": 2
    }
  ],
  "estudiantes": [],
  "empleados": [],
  "prestamos": [
    {
      "id": 1,
      "libro_id": 1,
      "tipo_lector": "estudiante",
      "lector_id": 1,
      "fecha_prestamo": "2026-12-01",
      "fecha_vencimiento": "2026-12-16",
      "fecha_devolucion": null
    }
  ]
}
```

El parser implementa un subconjunto estricto de JSON: objetos, arreglos, cadenas UTF-8, números enteros, booleanos y nulo; escapes `\" \\ \/ \b \f \n \r \t` y `\uXXXX`; límite de profundidad 32; detección de claves duplicadas y errores con línea y columna. Los campos desconocidos se rechazan para detectar errores de escritura.

Carga:

1. Leer y parsear el archivo; si no existe, crearlo con datos de ejemplo válidos.
2. Validar esquema, tipos, unicidad de IDs y claves de negocio, referencias, fechas, límites de préstamos y contadores.
3. Si hay un error, mostrar archivo, línea y problema, y terminar sin modificar el archivo.

Guardado:

- Serializar el documento completo en un búfer dinámico.
- Escribir `biblioteca.json.tmp` en el mismo directorio; `fflush`, `_commit`, `fclose`.
- Reemplazar el definitivo con `MoveFileExA(tmp, destino, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)`.
- Si falla, eliminar el temporal, conservar el archivo anterior y recargar el último estado válido en memoria.

Alternativas descartadas:

- **Varios archivos:** la escritura atómica conjunta es más compleja y puede dejar referencias inconsistentes.
- **Guardar disponibilidad y estado:** se desincronizan con facilidad; se derivan al consultar.

### 7. Validación

La validación se aplica en tres capas:

1. **Campos:** obligatorios, longitudes, formatos de ISBN, correo, teléfono, año, ejemplares y fechas.
2. **Dominio:** unicidad, referencias, disponibilidad, límites, estados activos, reglas de borrado y transiciones de préstamo.
3. **Persistencia:** esquema JSON, tipos, claves duplicadas, integridad referencial, fechas y contadores.

`validacion.c` expone funciones puras que reciben el valor y el contexto necesario y devuelven un `Error` con `campo` y `mensaje`. La UI valida al confirmar un formulario, deja el formulario abierto y muestra el mensaje en la barra de estado. El almacenamiento reutiliza las mismas reglas al cargar, para que un archivo editado a mano no introduzca datos inválidos.

Reglas destacadas:

| Entidad | Regla | Mensaje esperado |
|---|---|---|
| Libro | ISBN-10/13 con dígito verificador y único | "ISBN inválido" / "El ISBN ya existe" |
| Libro | Año 1000..año actual; ejemplares 0..999 | "Año fuera de rango" / "Ejemplares fuera de rango" |
| Libro | Ejemplares >= préstamos activos | "Hay N préstamos activos" |
| Estudiante | Matrícula única; nombre/apellido/carrera obligatorios | "La matrícula ya existe" |
| Empleado | Código único; nombre/apellido/cargo obligatorios | "El código ya existe" |
| Lector | Correo válido si se informa | "Correo inválido" |
| Préstamo | Libro disponible; lector activo; límite; sin duplicado activo | "No hay ejemplares" / "Límite alcanzado" |
| Préstamo | Fecha préstamo <= hoy; vencimiento 1..60 días | "Fecha inválida" |
| Devolución | Préstamo activo; fecha entre préstamo y hoy | "La devolución ya fue registrada" |
| Borrado | Sin préstamos registrados | "Tiene préstamos registrados" |
| JSON | Esquema, referencias, unicidad, contadores | "Datos inválidos en línea X" |

### 8. Pruebas y verificación

Se agrega un objetivo `test` al `Makefile` y a `build.bat`. Las pruebas se compilan sin la TUI y usan un arnés mínimo con `ASSERT_TRUE`, `ASSERT_INT_EQ`, `ASSERT_STR_EQ` y conteo de fallos.

Suites:

- `test_fechas`: parseo, años bisiestos, fin de mes, suma de días, diferencia, comparación y fecha actual inyectada.
- `test_vector`: crecimiento, acceso, eliminación, liberación y 10,000 altas sin fugas.
- `test_texto`: mayúsculas/minúsculas, acentos latinos, recorte UTF-8 y búsqueda.
- `test_validacion`: ISBN, correo, longitudes, años, ejemplares y fechas.
- `test_libros`: CRUD, ISBN duplicado, ejemplares menores que activos, borrado con historial y disponibilidad derivada.
- `test_estudiantes` y `test_empleados`: CRUD, unicidad, activación/desactivación y borrado con historial.
- `test_prestamos`: disponibilidad, límites, duplicado activo, fechas, vencido derivado, devolución y doble devolución.
- `test_json`: ida y vuelta, escapes, UTF-8, nulos, claves duplicadas, JSON malformado y profundidad.
- `test_storage`: archivo faltante, corrupción sin sobrescritura, atomicidad, referencias inválidas, contadores y recarga.
- `test_reportes`: vencidos, totales por lector, inventario por categoría y movimiento del mes.

Verificación manual de la TUI:

- `--diagnostico`, arranque, navegación, búsqueda, filtros, alta/edición/borrado de libro, estudiante y empleado.
- Asistente de préstamo completo, devolución, validaciones y mensajes de error.
- Reportes y totales; terminal 80x24 y 120x40; acentos; textos largos; salida con `q` y `Ctrl+C`.
- JSON corrupto: la aplicación no sobrescribe el archivo y muestra el error.

Criterios de aceptación:

- `build.bat test` termina con 0 fallos.
- Compilación sin advertencias con `-Wall -Wextra -Wpedantic`.
- `mem_balance() == 0` al final de cada suite y de la aplicación.
- Ida y vuelta JSON preserva todos los datos.
- La lista de verificación manual de la TUI queda completa.

### 9. Estructura del proyecto

```text
TAREA 8 (GESTION DE UNA BIBLIOTECA)/
  Makefile
  build.bat
  run.bat
  README.md
  .gitignore
  src/
    main.c
    app.c / app.h
    modelo.h
    vector.c / vector.h
    mem.c / mem.h
    texto.c / texto.h
    fechas.c / fechas.h
    validacion.c / validacion.h
    libros.c / libros.h
    estudiantes.c / estudiantes.h
    empleados.c / empleados.h
    prestamos.c / prestamos.h
    reportes.c / reportes.h
    json.c / json.h
    storage.c / storage.h
    terminal.c / terminal.h
    ui.c / ui.h
    pantallas.c / pantallas.h
  tests/
    test_main.c
    test_fechas.c
    test_vector.c
    test_texto.c
    test_validacion.c
    test_libros.c
    test_estudiantes.c
    test_empleados.c
    test_prestamos.c
    test_json.c
    test_storage.c
    test_reportes.c
    fixtures/
  data/
    biblioteca.json
```

## Interface Plan

Estas son las hojas de papel que se entregan a la IA para implementar la TUI. Los dibujos usan ASCII para conservar la alineación; la aplicación muestra los textos en UTF-8 con acentos. La terminal objetivo es 80x24, con barra lateral de 16 columnas, panel principal de 61 columnas y barra de estado de 2 líneas. En 100x30 o más se agregan columnas secundarias.

### Mapa de navegación

```text
[Inicio]
   |
   +--> [Libros] -----> [Detalle libro]
   |         |
   |         +-- N --> [Form libro] <-- E --+
   |
   +--> [Prestamos] --> [Detalle prestamo] -- R --> [Modal devolucion]
   |         |
   |         +-- N --> [Paso 1 Libro] --> [Paso 2 Lector] --> [Paso 3 Fechas] --> [Guardar]
   |
   +--> [Estudiantes] --> [Historial] --> [Form estudiante]
   +--> [Empleados]   --> [Historial] --> [Form empleado]
   +--> [Reportes]    --> [Reporte]
   +--> [Salir]
```

### Hoja 1: Inicio

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   2026-12-11 10:32      |
+----------------+-------------------------------------------------------------+
| > Inicio       |  RESUMEN                                                    |
|   Libros       |  +--------------+ +--------------+ +--------------+          |
|   Prestamos    |  | Libros       | | Prestamos    | | Vencidos     |          |
|   Estudiantes  |  | 128          | | 14 activos   | | 3            |          |
|   Empleados    |  +--------------+ +--------------+ +--------------+          |
|   Reportes     |                                                             |
|   Salir        |  ULTIMOS PRESTAMOS                                           |
|                |  +----+----------------------+-------------+------------+   |
|                |  | ID | Libro                | Lector      | Vence      |   |
|                |  +----+----------------------+-------------+------------+   |
|                |  | 14 | El principito        | Ana Perez   | 2026-12-18 |   |
|                |  | 13 | Clean Code           | Luis Gomez  | 2026-12-15 |   |
|                |  | 12 | Cien anos de soledad | Ana Perez   | 2026-12-10 |   |
|                |  +----+----------------------+-------------+------------+   |
|                |                                                             |
|                |  3 prestamos vencidos. 210 ejemplares disponibles.           |
+----------------+-------------------------------------------------------------+
| Listo.                                                                       |
| Flechas: mover   Enter: abrir   ?: ayuda   q: salir                          |
+------------------------------------------------------------------------------+
```

Notas: el panel de resumen se calcula al entrar; los vencidos se marcan en rojo; la fila seleccionada usa `>` e inversa.

### Hoja 2: Libros

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   LIBROS        3/128    |
+----------------+-------------------------------------------------------------+
|   Inicio       |  LIBROS                                    [/] Buscar        |
| > Libros       |  Filtro: [Todos] Disponibles Agotados      (F)               |
|   Prestamos    |  +----+----------------------+----------------+----------+  |
|   Estudiantes  |  | ID | Titulo               | Autor          | Disp     |  |
|   Empleados    |  +----+----------------------+----------------+----------+  |
|   Reportes     |  | >1 | Cien anos de soledad | G. Garcia M.   | 2/3      |  |
|   Salir        |  |  2 | Clean Code           | Robert C. M.   | 0/1      |  |
|                |  |  3 | El principito        | Saint-Exupery  | 1/1      |  |
|                |  |  4 | Sapiens              | Yuval N. H.    | 3/5      |  |
|                |  +----+----------------------+----------------+----------+  |
|                |                                                             |
|                |  [N] Nuevo   [E] Editar   [D] Borrar   [Enter] Detalle      |
|                |                                                             |
|                |                                                             |
|                |                                                             |
+----------------+-------------------------------------------------------------+
| 2 libros disponibles, 1 agotado.                                             |
| N: nuevo  E: editar  D: borrar  /: buscar  F: filtro                         |
+------------------------------------------------------------------------------+
```

Notas: `Disp` muestra disponibles/totales; los agotados se muestran atenuados; `F` cicla Todos -> Disponibles -> Agotados.

### Hoja 3: Formulario de libro

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   LIBROS > NUEVO          |
+----------------+-------------------------------------------------------------+
|   Inicio       |  NUEVO LIBRO                                                |
| > Libros       |                                                             |
|   Prestamos    |  Titulo *    [___________________________________________]  |
|   Estudiantes  |                                                             |
|   Empleados    |  Autor *     [___________________________________________]  |
|   Reportes     |                                                             |
|   Salir        |  ISBN *      [__________________]  Editorial [____________]  |
|                |                                                             |
|                |  Anio *      [______]              Categoria [____________]  |
|                |                                                             |
|                |  Ejemplares * [______]                                      |
|                |                                                             |
|                |  * Obligatorio                                              |
|                |                                                             |
|                |  [Tab] Siguiente   [Enter] Guardar   [Esc] Cancelar          |
+----------------+-------------------------------------------------------------+
| Error: el ISBN ya existe en otro libro.                                      |
| Tab: campo siguiente   Enter: guardar   Esc: cancelar                        |
+------------------------------------------------------------------------------+
```

Notas: el formulario es el mismo para alta y edición; el título cambia a "EDITAR LIBRO"; el error se muestra en la barra de estado y el campo inválido se resalta.

### Hoja 4: Préstamos

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   PRESTAMOS     14       |
+----------------+-------------------------------------------------------------+
|   Inicio       |  PRESTAMOS                                                 |
|   Libros       |  Filtro: [Todos] Activos Vencidos Devueltos   (F)            |
| > Prestamos    |  +----+--------------+-------------+------------+---------+ |
|   Estudiantes  |  | ID | Libro        | Lector      | Vence      | Estado  | |
|   Empleados    |  +----+--------------+-------------+------------+---------+ |
|   Reportes     |  | >14| El principito| Ana Perez   | 2026-12-18 | Activo  | |
|   Salir        |  |  13| Clean Code   | Luis Gomez  | 2026-11-20 | Venc.   | |
|                |  |  12| Cien anos... | Ana Perez   | 2026-12-10 | Dev.    | |
|                |  |  11| Sapiens      | Maria Diaz  | 2026-12-20 | Activo  | |
|                |  +----+--------------+-------------+------------+---------+ |
|                |                                                             |
|                |  [N] Nuevo  [Enter] Detalle  [R] Devolver  [F] Filtro       |
|                |                                                             |
|                |                                                             |
+----------------+-------------------------------------------------------------+
| 3 prestamos vencidos.                                                        |
| N: nuevo  Enter: detalle  R: devolver  /: buscar  F: filtro                  |
+------------------------------------------------------------------------------+
```

Notas: `Venc.` y `Dev.` abrevian Vencido y Devuelto en 80 columnas; en 100+ se muestran completos. La fecha de vencimiento de un préstamo vencido se muestra en rojo.

### Hoja 5: Asistente de nuevo préstamo

Paso 1, pantalla completa:

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   PRESTAMOS > NUEVO      |
+----------------+-------------------------------------------------------------+
|   Inicio       |  Paso 1 de 3: Elegir libro                                  |
|   Libros       |  Buscar: [clean code_____________________________]           |
| > Prestamos    |  +----+----------------------+----------------+----------+  |
|   Estudiantes  |  |    | Titulo               | Autor          | Disp     |  |
|   Empleados    |  +----+----------------------+----------------+----------+  |
|   Reportes     |  | >  | Clean Code           | Robert C. M.   | 1/1      |  |
|   Salir        |  |    | Cien anos de soledad | G. Garcia M.   | 2/3      |  |
|                |  |    | El principito        | Saint-Exupery  | 1/1      |  |
|                |  |    | Sapiens              | Yuval N. H.    | 0/4      |  |
|                |  +----+----------------------+----------------+----------+  |
|                |                                                             |
|                |  Solo se pueden elegir libros con ejemplares disponibles.   |
|                |                                                             |
|                |  [Enter] Elegir   [Esc] Cancelar                            |
+----------------+-------------------------------------------------------------+
| Seleccione el libro a prestar.                                               |
| Enter: elegir   Esc: cancelar                                                |
+------------------------------------------------------------------------------+
```

Paso 2, panel emergente:

```text
+----------------------------------------------------------+
| Paso 2 de 3: Elegir lector                               |
| [Estudiantes]  Empleados                                 |
| Buscar: [ana______________________]                      |
| +---+------------+--------------------------+---------+  |
| |   | Codigo     | Nombre                   | Activos |  |
| +---+------------+--------------------------+---------+  |
| | > | 2026-0001  | Ana Perez                | 2/3     |  |
| |   | 2026-0002  | Luis Gomez               | 5/5     |  |
| |   | EMP-001    | Maria Diaz               | 1/5     |  |
| +---+------------+--------------------------+---------+  |
| [Enter] Elegir   [Esc] Cancelar                          |
+----------------------------------------------------------+
```

Paso 3, panel emergente:

```text
+----------------------------------------------------------+
| Paso 3 de 3: Confirmar fechas                            |
| Libro:   Clean Code                                      |
| Lector:  Ana Perez (Estudiante, 2026-0001)               |
|                                                          |
| Fecha prestamo  [2026-12-11]                             |
| Fecha vence     [2026-12-26]  (15 dias)                  |
|                                                          |
| 1 ejemplar disponible. Lector con 2 de 3 prestamos.      |
|                                                          |
| [Enter] Confirmar   [Esc] Cancelar                       |
+----------------------------------------------------------+
```

Notas: los lectores inactivos o con el límite alcanzado se muestran atenuados y no se pueden elegir; el resumen del paso 3 se actualiza al cambiar las fechas.

### Hoja 6: Detalle del préstamo y devolución

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   PRESTAMO #14            |
+----------------+-------------------------------------------------------------+
|   Inicio       |  PRESTAMO #14                                               |
|   Libros       |                                                             |
| > Prestamos    |  Libro:      El principito                                  |
|   Estudiantes  |  Autor:      Antoine de Saint-Exupery                       |
|   Empleados    |  ISBN:       978-0156012195                                 |
|   Reportes     |  Lector:     Ana Perez (Estudiante, 2026-0001)              |
|   Salir        |  Prestamo:   2026-12-01                                     |
|                |  Vence:      2026-12-16                                     |
|                |  Estado:     ACTIVO (5 dias restantes)                      |
|                |                                                             |
|                |  [R] Registrar devolucion    [Esc] Volver                   |
+----------------+-------------------------------------------------------------+
| Prestamo activo.                                                             |
| R: devolver   Esc: volver                                                    |
+------------------------------------------------------------------------------+
```

Modal de devolución:

```text
+------------------------------------------+
| REGISTRAR DEVOLUCION                     |
|                                          |
| Prestamo #14 - El principito             |
| Lector: Ana Perez                        |
|                                          |
| Fecha: [2026-12-11]                      |
|                                          |
| [Enter] Confirmar    [Esc] Cancelar      |
+------------------------------------------+
```

Notas: la fecha se inicializa con hoy; si el préstamo está vencido, el estado muestra los días de atraso en rojo; al confirmar, la disponibilidad del libro aumenta en 1.

### Hoja 7: Estudiantes y empleados

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   ESTUDIANTES   2/24      |
+----------------+-------------------------------------------------------------+
|   Inicio       |  ESTUDIANTES                                                |
|   Libros       |  Filtro: [Todos] Activos Inactivos   (F)                    |
|   Prestamos    |  +----+------------+-----------------+--------------+------+ |
| > Estudiantes  |  | ID | Matricula  | Nombre          | Carrera      | Act. | |
|   Empleados    |  +----+------------+-----------------+--------------+------+ |
|   Reportes     |  | >1 | 2026-0001  | Ana Perez       | Ing. Software| 2    | |
|   Salir        |  |  2 | 2026-0002  | Luis Gomez      | Contabilidad | 0    | |
|                |  |  3 | 2025-0010  | Maria Diaz      | Medicina     | 1    | |
|                |  +----+------------+-----------------+--------------+------+ |
|                |                                                             |
|                |  [N] Nuevo [E] Editar [D] Borrar [I] Activar/Desactivar      |
|                |  [Enter] Historial                                          |
|                |                                                             |
|                |                                                             |
+----------------+-------------------------------------------------------------+
| 2 estudiantes activos.                                                       |
| N: nuevo  E: editar  D: borrar  I: activar  Enter: historial                 |
+------------------------------------------------------------------------------+
```

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   EMPLEADOS     1/8       |
+----------------+-------------------------------------------------------------+
|   Inicio       |  EMPLEADOS                                                  |
|   Libros       |  Filtro: [Todos] Activos Inactivos   (F)                    |
|   Prestamos    |  +----+------------+-----------------+--------------+------+ |
|   Estudiantes  |  | ID | Codigo     | Nombre          | Cargo        | Act. | |
| > Empleados    |  +----+------------+-----------------+--------------+------+ |
|   Reportes     |  | >1 | EMP-001    | Luis Gomez      | Bibliotecario| 1    | |
|   Salir        |  |  2 | EMP-002    | Maria Diaz      | Auxiliar     | 0    | |
|                |  +----+------------+-----------------+--------------+------+ |
|                |                                                             |
|                |  [N] Nuevo [E] Editar [D] Borrar [I] Activar/Desactivar      |
|                |  [Enter] Historial                                          |
|                |                                                             |
|                |                                                             |
+----------------+-------------------------------------------------------------+
| 1 empleado activo.                                                           |
| N: nuevo  E: editar  D: borrar  I: activar  Enter: historial                 |
+------------------------------------------------------------------------------+
```

Notas: `Act.` es la cantidad de préstamos activos; los inactivos se muestran atenuados. `I` desactiva o reactiva; no se puede borrar un lector con historial.

### Hoja 8: Reportes y ayuda

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   REPORTES               |
+----------------+-------------------------------------------------------------+
|   Inicio       |  REPORTES                                                   |
|   Libros       |                                                             |
|   Prestamos    |  > Prestamos vencidos (3)                                    |
|   Estudiantes  |    Prestamos por lector                                      |
|   Empleados    |    Inventario por categoria                                  |
| > Reportes     |    Movimiento del mes                                        |
|   Salir        |                                                             |
|                |  [Enter] Abrir   [Esc] Volver                                |
+----------------+-------------------------------------------------------------+
| Seleccione un reporte.                                                       |
| Enter: abrir   Esc: volver                                                   |
+------------------------------------------------------------------------------+
```

Ejemplo de reporte de vencidos:

```text
+------------------------------------------------------------------------------+
| BIBLIOTECA CENTRAL                                   VENCIDOS       3/3      |
+----------------+-------------------------------------------------------------+
|   Inicio       |  VENCIDOS (3)                                               |
|   Libros       |  +----+--------------+-------------+------------+-------+   |
|   Prestamos    |  | ID | Libro        | Lector      | Vence      | Dias  |   |
|   Estudiantes  |  +----+--------------+-------------+------------+-------+   |
|   Empleados    |  | 13 | Clean Code   | Luis Gomez  | 2026-11-20 | 21    |   |
| > Reportes     |  |  9 | Sapiens      | Maria Diaz  | 2026-12-01 | 10    |   |
|   Salir        |  |  7 | El principito| Ana Perez   | 2026-12-05 | 6     |   |
|                |  +----+--------------+-------------+------------+-------+   |
|                |                                                             |
|                |  3 prestamos vencidos.                                      |
|                |                                                             |
|                |  [Enter] Abrir prestamo   [Esc] Volver                       |
+----------------+-------------------------------------------------------------+
| Reporte de solo lectura.                                                     |
| Enter: abrir   Esc: volver                                                   |
+------------------------------------------------------------------------------+
```

Modal de ayuda:

```text
+------------------------------------+
| AYUDA                              |
|                                    |
| Flechas     mover                  |
| Enter       abrir / confirmar      |
| Esc         volver / cancelar      |
| N / E / D   nuevo / editar / borrar|
| I           activar / desactivar   |
| R           devolver               |
| /           buscar                 |
| F           cambiar filtro         |
| ?           ayuda                  |
| q           salir (solo inicio)    |
|                                    |
| [Esc] Cerrar                       |
+------------------------------------+
```

Notas de entrega: cada pantalla usa el mismo marco (encabezado, barra lateral, panel, estado). Las tablas comparten componente de selección/scroll; los formularios comparten componente de campo y validación; los modales comparten componente de confirmación. Los colores son una ayuda, pero la selección y los estados también se distinguen con `>`, `!`, `OK:` y `ERROR:`.

## Risks / Trade-offs

| Riesgo | Mitigación |
|---|---|
| La TUI ANSI no funciona en consolas antiguas | Validar VT y UTF-8 al iniciar; `--diagnostico`; documentar Windows 10+. |
| Acentos mal alineados o recortados por bytes | Configurar CP_UTF8; medir y recortar por puntos de código; pruebas con acentos y ñ. |
| Fugas de memoria en vectores o parser | Asignador de depuración, `mem_balance()` y pruebas de estrés. |
| Parser JSON propio con casos límite | Subconjunto estricto, límite de profundidad, claves duplicadas y fixtures de error. |
| Pérdida de datos al guardar | Escritura temporal + reemplazo atómico; recarga del último estado válido si falla. |
| Archivo JSON editado a mano con referencias inválidas | Carga estricta con integridad referencial y límites; no se sobrescribe el archivo. |
| Dos instancias modificando el archivo | Documentar un solo usuario/una instancia; no se agrega bloqueo en este cambio. |
| Tablas estrechas en 80 columnas | Diseño responsivo: columnas esenciales en 80, secundarias en 100+. |
| Fechas y zona horaria | Fechas civiles AAAA-MM-DD, sin horas; fecha actual inyectada en pruebas. |

## Migration Plan

- Proyecto nuevo: no hay datos ni usuarios que migrar.
- Primer arranque: si falta `data/biblioteca.json`, se crea con datos de ejemplo; si existe y es válido, se carga.
- Para empezar limpio: borrar el contenido de `data/` con el programa cerrado y volver a iniciar.
- Respaldo: copiar `data/biblioteca.json` con el programa cerrado.
- Despliegue: copiar la carpeta, ejecutar `build.bat` y luego `run.bat`.
- Rollback: conservar una copia del ejecutable y del archivo de datos anterior.

## Open Questions

Ninguna. Las decisiones de alcance (lectores estudiantes/empleados, archivo único, límites y política de borrado) quedaron registradas en las specs y en este diseño.
