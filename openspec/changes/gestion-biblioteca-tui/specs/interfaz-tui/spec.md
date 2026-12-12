# Spec Delta

## Purpose

Define la experiencia de terminal de pantalla completa de la biblioteca: navegación, paneles, tablas, formularios, filtros, modales, mensajes y atajos de teclado.

## ADDED Requirements

### Requirement: Pantalla completa con paneles

La aplicación SHALL ocupar toda la terminal con un encabezado, una barra lateral de navegación con Inicio, Libros, Prestamos, Estudiantes, Empleados, Reportes y Salir, un panel principal y una barra inferior de estado y atajos. Al salir o sufrir un error fatal SHALL restaurar la terminal a su estado normal.

#### Scenario: Inicio de la aplicación

- **WHEN** el usuario inicia el programa
- **THEN** se muestra la pantalla completa con la sección Inicio seleccionada por defecto

#### Scenario: Salida normal

- **WHEN** el usuario elige Salir o presiona q en la pantalla principal
- **THEN** el programa restaura la terminal y termina

#### Scenario: Restauración tras error

- **WHEN** ocurre un error fatal durante la ejecución
- **THEN** la terminal se restaura antes de mostrar el mensaje de error

### Requirement: Navegación por teclado

El usuario SHALL poder navegar con flechas arriba y abajo, abrir o seleccionar con Enter, volver o cancelar con Esc, cambiar de campo con Tab y salir con q desde la pantalla principal. La opción seleccionada SHALL resaltarse con el marcador `>` y video inverso, no solo con color.

#### Scenario: Cambio de sección

- **WHEN** el usuario mueve la selección en la barra lateral y presiona Enter
- **THEN** el panel principal muestra la sección elegida

#### Scenario: Volver sin guardar

- **WHEN** el usuario presiona Esc dentro de un formulario o de un detalle
- **THEN** vuelve a la pantalla anterior sin guardar cambios

#### Scenario: Salir con q

- **WHEN** el usuario presiona q en la pantalla principal y no está editando un campo de texto
- **THEN** el programa se cierra y restaura la terminal

#### Scenario: Ayuda contextual

- **WHEN** el usuario presiona ?
- **THEN** se muestra un modal con los atajos disponibles y Esc lo cierra

### Requirement: Tablas con desplazamiento

Las tablas SHALL alinear sus columnas, resaltar la fila seleccionada, mantener el encabezado fijo y desplazarse verticalmente cuando haya más filas que espacio visible. SHALL mostrar un indicador de posición cuando haya desplazamiento y un mensaje cuando la tabla esté vacía.

#### Scenario: Desplazamiento vertical

- **WHEN** la lista tiene más filas que las visibles y el usuario se mueve hacia abajo
- **THEN** la tabla se desplaza y el encabezado permanece visible

#### Scenario: Fila seleccionada

- **WHEN** el usuario selecciona una fila
- **THEN** la fila se resalta y las acciones se aplican al registro seleccionado

#### Scenario: Tabla vacía

- **WHEN** no hay registros en una sección
- **THEN** la tabla muestra un mensaje y una indicación de cómo crear el primero

#### Scenario: Columnas responsivas

- **WHEN** la terminal tiene 80 columnas o al menos 100 columnas
- **THEN** la tabla muestra las columnas esenciales en 80 y agrega columnas secundarias en 100 o más

### Requirement: Formularios con validación

Los formularios SHALL mostrar etiquetas, campos editables y la indicación de campos obligatorios. Al confirmar, SHALL validar los datos y mostrar el error sin cerrar el formulario. Esc SHALL cancelar la edición sin guardar.

#### Scenario: Error de validación

- **WHEN** el usuario intenta guardar un formulario con un campo obligatorio vacío o un valor inválido
- **THEN** el formulario permanece abierto y muestra el mensaje de error correspondiente

#### Scenario: Confirmación exitosa

- **WHEN** el usuario completa datos válidos y confirma
- **THEN** el formulario se cierra, la operación se guarda y se muestra un mensaje de éxito

#### Scenario: Cancelar formulario

- **WHEN** el usuario presiona Esc en un formulario
- **THEN** el formulario se cierra y no se guarda ningún cambio

#### Scenario: Navegación entre campos

- **WHEN** el usuario presiona Tab o Shift+Tab dentro de un formulario
- **THEN** el foco pasa al campo siguiente o anterior

### Requirement: Búsqueda y filtros

El sistema SHALL abrir un campo de búsqueda con la tecla `/` y SHALL permitir borrar la búsqueda con Esc. La tecla `F` SHALL ciclar los filtros de la lista activa. La búsqueda de libros y lectores SHALL ignorar mayúsculas y acentos latinos.

#### Scenario: Abrir búsqueda

- **WHEN** el usuario presiona / en una lista
- **THEN** aparece un campo de búsqueda y el foco se mueve a él

#### Scenario: Cambiar filtro

- **WHEN** el usuario presiona F en una lista con filtros
- **THEN** el filtro avanza al siguiente valor y la lista se actualiza

#### Scenario: Limpiar búsqueda

- **WHEN** el usuario presiona Esc mientras busca
- **THEN** la búsqueda se limpia y se muestran todos los registros del filtro actual

### Requirement: Asistente de nuevo préstamo

El alta de un préstamo SHALL usar tres pasos: elegir libro, elegir lector y confirmar fechas. El usuario no SHALL poder avanzar si el paso actual no tiene una selección válida. El paso final SHALL mostrar un resumen antes de confirmar. Enter SHALL avanzar o confirmar y Esc SHALL cancelar todo el asistente.

#### Scenario: Paso de libro

- **WHEN** el usuario inicia un nuevo préstamo
- **THEN** se muestra la búsqueda y la tabla de libros con ejemplares disponibles

#### Scenario: Libro no disponible

- **WHEN** el usuario intenta elegir un libro con disponibilidad 0
- **THEN** el sistema no permite avanzar e indica que no hay ejemplares

#### Scenario: Paso de lector

- **WHEN** el usuario elige un libro válido
- **THEN** se muestran las pestañas Estudiantes y Empleados con búsqueda y cantidad de préstamos activos

#### Scenario: Resumen y confirmación

- **WHEN** el usuario completa las fechas válidas
- **THEN** se muestra un resumen con libro, lector, fechas y disponibilidad restante antes de guardar

#### Scenario: Cancelar asistente

- **WHEN** el usuario presiona Esc en cualquier paso
- **THEN** el asistente se cierra y no se crea ningún préstamo

### Requirement: Modal de devolución

El sistema SHALL mostrar un modal para registrar la devolución con la fecha actual como valor inicial. Enter SHALL confirmar y Esc SHALL cancelar. Si la fecha es inválida, el modal SHALL permanecer abierto y mostrar el error.

#### Scenario: Devolución confirmada

- **WHEN** el usuario abre el modal de devolución y confirma con una fecha válida
- **THEN** el préstamo queda devuelto y se muestra el mensaje de éxito

#### Scenario: Devolución cancelada

- **WHEN** el usuario presiona Esc en el modal de devolución
- **THEN** el préstamo permanece activo sin cambios

#### Scenario: Fecha inválida en el modal

- **WHEN** el usuario informa una fecha futura o anterior al préstamo
- **THEN** el modal permanece abierto y muestra el error correspondiente

### Requirement: Confirmaciones y mensajes

El sistema SHALL pedir confirmación explícita con las opciones S y N para operaciones destructivas. Los mensajes de éxito y de error SHALL mostrarse en la barra de estado y permanecer hasta la siguiente acción del usuario.

#### Scenario: Confirmación de borrado

- **WHEN** el usuario intenta borrar un libro o lector
- **THEN** el sistema pide confirmación y solo ejecuta la operación si el usuario responde S

#### Scenario: Mensaje de éxito

- **WHEN** una operación termina correctamente
- **THEN** la barra de estado muestra el mensaje hasta la siguiente acción del usuario

#### Scenario: Mensaje de error

- **WHEN** una operación falla
- **THEN** la barra de estado muestra el motivo del error y la pantalla anterior permanece disponible

### Requirement: Presentación de datos

La interfaz SHALL estar en español y mostrar las fechas en formato AAAA-MM-DD, los textos UTF-8 correctamente alineados, la disponibilidad como `disponibles/totales`, los vencidos con una marca visible y los textos largos recortados sin desbordar las columnas.

#### Scenario: Formato de fecha

- **WHEN** se muestra la fecha 2026-12-15
- **THEN** la interfaz la presenta como 2026-12-15

#### Scenario: Nombres con acentos

- **WHEN** un lector se llama José Pérez
- **THEN** el nombre se muestra correctamente y las columnas conservan su alineación

#### Scenario: Texto largo

- **WHEN** un título supera el ancho de su columna
- **THEN** se recorta con puntos suspensivos y no desplaza las demás columnas

#### Scenario: Disponibilidad

- **WHEN** un libro tiene 2 ejemplares disponibles de 3
- **THEN** la interfaz muestra 2/3

### Requirement: Tamaño mínimo de terminal

Si la terminal es menor a 80 columnas por 24 filas, la aplicación SHALL mostrar un mensaje y esperar a que se ajuste o se salga, sin dibujar una interfaz corrupta.

#### Scenario: Terminal demasiado pequeña

- **WHEN** la terminal tiene menos de 80x24
- **THEN** el sistema muestra un mensaje de tamaño insuficiente y no dibuja la interfaz normal

#### Scenario: Terminal adecuada

- **WHEN** la terminal tiene al menos 80x24
- **THEN** el sistema dibuja la interfaz completa
