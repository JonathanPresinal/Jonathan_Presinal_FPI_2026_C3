# Spec Delta

## Purpose

Permite crear préstamos de libros para estudiantes y empleados, controlar vencimientos y registrar devoluciones, conservando el historial y la disponibilidad del catálogo.

## ADDED Requirements

### Requirement: Registrar préstamo

El sistema SHALL permitir crear un préstamo indicando libro, tipo de lector, lector, fecha de préstamo y fecha de vencimiento. El libro SHALL tener al menos un ejemplar disponible; el lector SHALL existir y estar activo; la fecha de préstamo no SHALL ser futura; el vencimiento SHALL ser posterior al préstamo y como máximo 60 días después. El préstamo SHALL crearse activo y sin fecha de devolución.

#### Scenario: Préstamo exitoso

- **WHEN** el bibliotecario elige un libro disponible, un lector activo y fechas válidas
- **THEN** el préstamo se guarda activo, la disponibilidad del libro disminuye en 1 y aparece en la lista

#### Scenario: Libro sin ejemplares

- **WHEN** se intenta prestar un libro cuya disponibilidad es 0
- **THEN** el sistema rechaza el préstamo e indica que no hay ejemplares disponibles

#### Scenario: Lector inactivo

- **WHEN** se intenta prestar a un estudiante o empleado inactivo
- **THEN** el sistema rechaza el préstamo e indica que el lector está inactivo

#### Scenario: Fecha de préstamo futura

- **WHEN** la fecha de préstamo es posterior a la fecha actual
- **THEN** el sistema rechaza el préstamo y señala la fecha

#### Scenario: Vencimiento inválido

- **WHEN** el vencimiento es anterior o igual al préstamo, o supera los 60 días
- **THEN** el sistema rechaza el préstamo y señala la fecha de vencimiento

#### Scenario: Libro o lector inexistente

- **WHEN** el libro o el lector indicado no existe
- **THEN** el sistema rechaza el préstamo e informa la referencia inválida

### Requirement: Límites de préstamo

Un estudiante SHALL tener como máximo 3 préstamos activos y un empleado como máximo 5. El sistema SHALL rechazar un préstamo que supere el límite. Un lector no SHALL tener dos préstamos activos del mismo libro.

#### Scenario: Límite de estudiante

- **WHEN** un estudiante con 3 préstamos activos intenta pedir otro libro
- **THEN** el sistema rechaza el préstamo e indica el límite alcanzado

#### Scenario: Límite de empleado

- **WHEN** un empleado con 5 préstamos activos intenta pedir otro libro
- **THEN** el sistema rechaza el préstamo e indica el límite alcanzado

#### Scenario: Libro repetido

- **WHEN** un lector ya tiene un préstamo activo de un libro e intenta pedir otro ejemplar del mismo libro
- **THEN** el sistema rechaza el préstamo e indica que ya tiene ese libro

#### Scenario: Préstamo después de devolver

- **WHEN** un lector devuelve un libro y luego solicita el mismo libro nuevamente
- **THEN** el sistema acepta el nuevo préstamo si hay disponibilidad y no se supera el límite

### Requirement: Plazos por tipo de lector

El vencimiento sugerido SHALL ser 15 días para estudiantes y 30 días para empleados desde la fecha de préstamo. El bibliotecario SHALL poder modificar la fecha de vencimiento entre 1 y 60 días después de la fecha de préstamo.

#### Scenario: Plazo por defecto de estudiante

- **WHEN** el bibliotecario elige un estudiante y no modifica el vencimiento
- **THEN** el vencimiento propuesto es la fecha de préstamo más 15 días

#### Scenario: Plazo por defecto de empleado

- **WHEN** el bibliotecario elige un empleado y no modifica el vencimiento
- **THEN** el vencimiento propuesto es la fecha de préstamo más 30 días

#### Scenario: Vencimiento personalizado

- **WHEN** el bibliotecario cambia el vencimiento a una fecha entre 1 y 60 días después del préstamo
- **THEN** el sistema acepta la fecha y la usa al guardar

#### Scenario: Vencimiento fuera de rango

- **WHEN** el bibliotecario informa un vencimiento a 0 días o a más de 60 días
- **THEN** el sistema rechaza la fecha y muestra el rango permitido

### Requirement: Consultar y filtrar préstamos

El sistema SHALL listar los préstamos con identificador, libro, lector, fecha de préstamo, fecha de vencimiento y estado. SHALL permitir filtrar por todos, activos, vencidos y devueltos, buscar por libro o lector y abrir el detalle de cada préstamo.

#### Scenario: Listado de préstamos

- **WHEN** el bibliotecario abre la sección Préstamos
- **THEN** el sistema muestra la tabla de préstamos con su estado y fechas

#### Scenario: Filtro de vencidos

- **WHEN** el bibliotecario selecciona el filtro Vencidos
- **THEN** la lista muestra solo los préstamos activos cuya fecha de vencimiento ya pasó

#### Scenario: Búsqueda por libro o lector

- **WHEN** el bibliotecario busca por título de libro o nombre de lector
- **THEN** la lista muestra los préstamos que coinciden

#### Scenario: Sin préstamos

- **WHEN** no hay préstamos registrados
- **THEN** el sistema muestra un mensaje y la opción de crear uno

### Requirement: Estado vencido derivado

Un préstamo SHALL estar vencido cuando no tenga fecha de devolución y la fecha actual sea posterior a su vencimiento. El estado SHALL calcularse al consultar y no SHALL almacenarse. Un préstamo devuelto nunca SHALL mostrarse vencido.

#### Scenario: Préstamo activo no vencido

- **WHEN** la fecha actual es igual o anterior al vencimiento y no hay devolución
- **THEN** el préstamo se muestra como activo

#### Scenario: Préstamo vencido

- **WHEN** la fecha actual es posterior al vencimiento y no hay devolución
- **THEN** el préstamo se muestra como vencido e indica los días de atraso

#### Scenario: Préstamo devuelto

- **WHEN** el préstamo tiene fecha de devolución
- **THEN** se muestra como devuelto aunque su vencimiento haya pasado

#### Scenario: Vencimiento hoy

- **WHEN** la fecha actual es igual a la fecha de vencimiento y no hay devolución
- **THEN** el préstamo se muestra como activo, no como vencido

### Requirement: Registrar devolución

El sistema SHALL permitir registrar la devolución de un préstamo activo con una fecha entre la fecha de préstamo y la fecha actual. Al confirmar, SHALL guardar la fecha de devolución, aumentar la disponibilidad del libro y conservar el préstamo en el historial. No SHALL permitir devolver dos veces el mismo préstamo.

#### Scenario: Devolución exitosa

- **WHEN** el bibliotecario registra una fecha válida para un préstamo activo
- **THEN** el préstamo queda devuelto, la disponibilidad del libro aumenta en 1 y se muestra un mensaje de éxito

#### Scenario: Devolución duplicada

- **WHEN** se intenta devolver un préstamo que ya tiene fecha de devolución
- **THEN** el sistema rechaza la operación e indica que ya fue devuelto

#### Scenario: Fecha anterior al préstamo

- **WHEN** la fecha de devolución es anterior a la fecha de préstamo
- **THEN** el sistema rechaza la devolución y señala la fecha

#### Scenario: Fecha de devolución futura

- **WHEN** la fecha de devolución es posterior a la fecha actual
- **THEN** el sistema rechaza la devolución y señala la fecha

### Requirement: Historial de préstamos

Los préstamos no SHALL eliminarse. Los préstamos devueltos SHALL permanecer consultables por libro y por lector, con sus fechas. El detalle de un lector SHALL mostrar sus préstamos activos y devueltos.

#### Scenario: Historial por lector

- **WHEN** el bibliotecario abre el historial de un estudiante o empleado
- **THEN** el sistema muestra sus préstamos activos y devueltos con fechas y estado

#### Scenario: Historial por libro

- **WHEN** el bibliotecario abre el detalle de un libro
- **THEN** el sistema muestra sus préstamos activos y devueltos

#### Scenario: Sin borrado de préstamos

- **WHEN** el bibliotecario busca una acción para eliminar un préstamo
- **THEN** el sistema no ofrece esa acción y conserva el registro para auditoría
