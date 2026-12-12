# Proposal

## Why

La biblioteca necesita una herramienta local para registrar libros, estudiantes, empleados y préstamos, controlar las fechas de vencimiento y devolución, y consultar el estado del inventario sin depender de hojas de cálculo. Al mismo tiempo, el proyecto debe servir como ejercicio didáctico de C11: TUI de consola, memoria dinámica, archivos JSON y separación en módulos.

## What Changes

- Nueva aplicación de consola en C11 con una TUI de pantalla completa: barra lateral de navegación, panel principal, barra de estado y atajos de teclado.
- Gestión de libros: crear, listar, buscar, filtrar, modificar y borrar. Cada libro tiene título, autor, ISBN, editorial, año, categoría y cantidad de ejemplares.
- Gestión de estudiantes: crear, listar, buscar, modificar, activar/desactivar y borrar. Cada estudiante tiene matrícula, nombre, apellido, carrera, correo y teléfono.
- Gestión de empleados: crear, listar, buscar, modificar, activar/desactivar y borrar. Cada empleado tiene código, nombre, apellido, cargo, correo y teléfono.
- Gestión de préstamos: seleccionar un libro con ejemplares disponibles, seleccionar un estudiante o empleado activo, registrar la fecha de préstamo y la fecha de vencimiento, y consultar el detalle.
- Gestión de devoluciones: registrar la fecha real de devolución, actualizar la disponibilidad del libro y conservar el historial de préstamos.
- Cálculo derivado de vencidos: un préstamo activo está vencido cuando la fecha actual supera su fecha de vencimiento; el estado no se almacena de forma redundante.
- Reportes básicos: préstamos vencidos, préstamos por lector, inventario por categoría y movimiento del mes.
- Persistencia en un único archivo JSON plano y legible (`data/biblioteca.json`), con escritura atómica, validación de esquema, integridad referencial y contadores de identificadores.
- Memoria dinámica para todas las colecciones, sin límites fijos de libros, estudiantes, empleados o préstamos; el parser JSON y el búfer de dibujo también usan memoria dinámica.
- Validación en tres capas: campos de entrada, reglas de dominio y datos persistidos. Pruebas unitarias, de integración y lista de verificación manual de la TUI.
- Compilación con `Makefile` y `build.bat` usando el gcc de MinGW disponible; sin dependencias externas.
- Documentación didáctica en `README.md`: arquitectura, formato JSON, reglas de préstamo, atajos y guía de uso.

Supuestos de alcance: estudiantes y empleados son lectores y ambos pueden pedir prestado; el único operador es el bibliotecario; no hay autenticación, multiusuario, red, multas, reservas, renovaciones automáticas ni exportación a PDF/Excel. Los límites iniciales son 3 préstamos activos y 15 días para estudiantes, y 5 préstamos activos y 30 días para empleados; la fecha de vencimiento se puede editar entre 1 y 60 días.

## Capabilities

### New Capabilities

- `gestion-libros`: alta, consulta, búsqueda, modificación y borrado seguro de libros, con control de ejemplares y unicidad de ISBN.
- `gestion-estudiantes`: alta, consulta, búsqueda, modificación, activación y borrado seguro de estudiantes, con matrícula única.
- `gestion-empleados`: alta, consulta, búsqueda, modificación, activación y borrado seguro de empleados, con código único.
- `gestion-prestamos`: creación de préstamos, validación de disponibilidad y límites, cálculo de vencidos, registro de devoluciones e historial.
- `interfaz-tui`: experiencia de terminal de pantalla completa con navegación por teclado, tablas, formularios, filtros y mensajes.
- `persistencia-json`: almacenamiento en un archivo JSON plano, carga al iniciar, guardado atómico, recuperación ante errores y datos de ejemplo.
- `reportes-biblioteca`: reportes de vencidos, préstamos por lector, inventario por categoría y movimiento del mes.

### Modified Capabilities

Ninguna. El proyecto no tiene capacidades existentes.

## Impact

- Proyecto nuevo en `C:\FP1\TAREA 8 (GESTION DE UNA BIBLIOTECA)`, separado del proyecto de préstamos de vehículos.
- Código en `src/`, pruebas en `tests/`, datos en `data/`, documentación en `README.md`, `Makefile` y `build.bat`.
- Se compila con gcc 8.1 (MinGW, C11) ya instalado; no se agregan bibliotecas externas.
- La TUI depende de ANSI y del teclado de la consola de Windows; no hay servicios, APIs ni red.
- El archivo `data/biblioteca.json` se crea con datos de ejemplo y se conserva entre ejecuciones.
