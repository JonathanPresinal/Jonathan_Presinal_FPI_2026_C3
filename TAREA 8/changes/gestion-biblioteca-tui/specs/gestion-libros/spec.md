# Spec Delta

## Purpose

Permite registrar, consultar, buscar, modificar y dar de baja los libros del catálogo, controlando la cantidad de ejemplares, la unicidad del ISBN y la disponibilidad derivada de los préstamos.

## ADDED Requirements

### Requirement: Registrar libro

El sistema SHALL permitir registrar un libro con título, autor, ISBN, editorial, año, categoría y cantidad de ejemplares. Título, autor, ISBN y categoría son obligatorios; el año SHALL estar entre 1000 y el año actual; los ejemplares SHALL estar entre 0 y 999. El ISBN SHALL ser ISBN-10 o ISBN-13 con dígito verificador válido, ignorando guiones y espacios, y SHALL ser único.

#### Scenario: Alta exitosa

- **WHEN** el bibliotecario completa todos los campos obligatorios con un ISBN válido y único
- **THEN** el libro se guarda con un identificador nuevo y aparece en el catálogo

#### Scenario: ISBN duplicado

- **WHEN** se intenta registrar un libro con un ISBN que ya existe, aunque cambien guiones o espacios
- **THEN** el sistema rechaza el alta y muestra un error de ISBN duplicado

#### Scenario: Campos inválidos

- **WHEN** falta un campo obligatorio, el año está fuera de rango o los ejemplares están fuera de 0..999
- **THEN** el sistema no guarda el libro y señala el campo inválido

#### Scenario: ISBN con dígito verificador incorrecto

- **WHEN** se informa un ISBN de 10 o 13 dígitos cuyo dígito verificador no es válido
- **THEN** el sistema rechaza el alta y muestra un error de ISBN inválido

### Requirement: Consultar y buscar libros

El sistema SHALL listar los libros con título, autor, ISBN, categoría, ejemplares totales y disponibles. SHALL permitir buscar por título, autor o ISBN sin distinguir mayúsculas ni acentos latinos, y filtrar entre todos, disponibles y agotados. La lista SHALL ordenarse por título.

#### Scenario: Listado de libros

- **WHEN** el bibliotecario abre la sección Libros
- **THEN** el sistema muestra la tabla de libros ordenada por título con sus ejemplares disponibles y totales

#### Scenario: Búsqueda sin acentos

- **WHEN** el bibliotecario busca "garcia" y existe el autor "García"
- **THEN** el libro aparece en los resultados

#### Scenario: Filtro de disponibilidad

- **WHEN** el bibliotecario selecciona el filtro Disponibles o Agotados
- **THEN** la lista muestra solo los libros que cumplen ese filtro

#### Scenario: Sin resultados

- **WHEN** la búsqueda no coincide con ningún libro
- **THEN** el sistema muestra un mensaje de lista vacía y permite limpiar la búsqueda

### Requirement: Modificar libro

El sistema SHALL permitir modificar los datos de un libro existente. El ISBN SHALL seguir siendo único. La cantidad total de ejemplares SHALL ser mayor o igual que la cantidad de préstamos activos del libro; si se reduce, la disponibilidad SHALL recalcularse.

#### Scenario: Edición exitosa

- **WHEN** el bibliotecario modifica datos válidos y confirma
- **THEN** el libro se actualiza y la tabla refleja los cambios

#### Scenario: ISBN de otro libro

- **WHEN** el bibliotecario intenta asignar un ISBN que pertenece a otro libro
- **THEN** el sistema rechaza la edición y muestra un error

#### Scenario: Reducir ejemplares por debajo de los activos

- **WHEN** el libro tiene 3 préstamos activos y se intenta fijar 2 ejemplares totales
- **THEN** el sistema rechaza la edición e indica que hay préstamos activos

#### Scenario: Aumentar ejemplares

- **WHEN** el bibliotecario aumenta los ejemplares totales de un libro
- **THEN** la disponibilidad aumenta en la misma cantidad

### Requirement: Borrar libro

El sistema SHALL permitir borrar un libro solo si no tiene préstamos registrados, ni activos ni devueltos. Antes de borrar SHALL pedir confirmación explícita. Si tiene préstamos, SHALL rechazar la operación e indicar el motivo.

#### Scenario: Borrado confirmado

- **WHEN** el bibliotecario confirma el borrado de un libro sin préstamos
- **THEN** el libro desaparece del catálogo y no se reutiliza su identificador

#### Scenario: Borrado cancelado

- **WHEN** el bibliotecario rechaza la confirmación de borrado
- **THEN** el libro permanece sin cambios

#### Scenario: Libro con préstamos

- **WHEN** el bibliotecario intenta borrar un libro con préstamos activos o devueltos
- **THEN** el sistema rechaza el borrado y explica que debe conservarse el historial

### Requirement: Disponibilidad derivada

La disponibilidad de un libro SHALL calcularse como ejemplares totales menos préstamos activos, y nunca SHALL ser negativa. La disponibilidad SHALL actualizarse al crear un préstamo, al registrar una devolución y al modificar los ejemplares.

#### Scenario: Después de prestar

- **WHEN** se crea un préstamo de un libro con 1 ejemplar disponible
- **THEN** la disponibilidad del libro pasa a 0

#### Scenario: Después de devolver

- **WHEN** se registra la devolución de un préstamo activo
- **THEN** la disponibilidad del libro aumenta en 1

#### Scenario: Nunca negativa

- **WHEN** los datos cargados indican más préstamos activos que ejemplares
- **THEN** el sistema rechaza la carga y no continúa con datos inconsistentes
