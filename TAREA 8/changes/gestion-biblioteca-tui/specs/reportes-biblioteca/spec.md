# Spec Delta

## Purpose

Ofrece reportes de solo lectura sobre préstamos vencidos, actividad por lector, inventario por categoría y movimiento mensual, calculados a partir del estado actual de la biblioteca.

## ADDED Requirements

### Requirement: Reporte de préstamos vencidos

El sistema SHALL mostrar un reporte de préstamos activos vencidos con identificador, libro, lector, fecha de vencimiento y días de atraso. El reporte SHALL ordenarse de mayor a menor atraso y SHALL mostrar el total de vencidos.

#### Scenario: Vencidos existentes

- **WHEN** hay préstamos activos cuya fecha de vencimiento es anterior a la fecha actual
- **THEN** el reporte los lista con sus días de atraso y el total

#### Scenario: Sin vencidos

- **WHEN** no hay préstamos vencidos
- **THEN** el reporte muestra un mensaje de que no hay atrasos

#### Scenario: Préstamo devuelto

- **WHEN** un préstamo con vencimiento pasado ya tiene fecha de devolución
- **THEN** no aparece en el reporte de vencidos

### Requirement: Reporte por lector

El sistema SHALL permitir seleccionar un estudiante o empleado y mostrar sus préstamos activos y devueltos, la cantidad de préstamos activos, devueltos y vencidos, y las fechas de cada préstamo.

#### Scenario: Historial de un estudiante

- **WHEN** el bibliotecario selecciona un estudiante con préstamos
- **THEN** el reporte muestra sus préstamos con libro, fechas y estado, y los totales por estado

#### Scenario: Historial de un empleado

- **WHEN** el bibliotecario selecciona un empleado con préstamos
- **THEN** el reporte muestra sus préstamos con libro, fechas y estado, y los totales por estado

#### Scenario: Lector sin préstamos

- **WHEN** el lector seleccionado no tiene préstamos
- **THEN** el reporte muestra ceros y un mensaje de historial vacío

### Requirement: Reporte de inventario por categoría

El sistema SHALL agrupar los libros por categoría y mostrar por categoría la cantidad de títulos, la suma de ejemplares totales, la disponibilidad actual y la cantidad de préstamos activos. Al final SHALL mostrar los totales generales.

#### Scenario: Inventario con varias categorías

- **WHEN** existen libros de varias categorías
- **THEN** el reporte muestra una fila por categoría con títulos, ejemplares, disponibles y préstamos activos

#### Scenario: Categoría sin disponibilidad

- **WHEN** todos los ejemplares de una categoría están prestados
- **THEN** la fila de esa categoría muestra disponibilidad 0

#### Scenario: Sin libros

- **WHEN** no hay libros registrados
- **THEN** el reporte muestra totales en cero y un mensaje de inventario vacío

### Requirement: Reporte de movimiento del mes

El sistema SHALL mostrar los préstamos creados y las devoluciones registradas en el mes actual, con sus totales. El mes SHALL determinarse con la fecha local del equipo y las fechas de préstamo y devolución.

#### Scenario: Movimiento con registros

- **WHEN** existen préstamos creados o devoluciones registradas en el mes actual
- **THEN** el reporte muestra la cantidad de cada tipo y el detalle de los registros

#### Scenario: Mes sin movimiento

- **WHEN** no hay préstamos ni devoluciones en el mes actual
- **THEN** el reporte muestra ambos totales en cero

#### Scenario: Registros de otros meses

- **WHEN** un préstamo o devolución pertenece a un mes anterior
- **THEN** no se incluye en el movimiento del mes actual

### Requirement: Navegación de reportes

El sistema SHALL presentar un menú con los reportes disponibles y SHALL permitir abrirlos con Enter y volver con Esc. Los reportes SHALL ser de solo lectura y no SHALL modificar libros, lectores ni préstamos.

#### Scenario: Abrir un reporte

- **WHEN** el bibliotecario selecciona un reporte y presiona Enter
- **THEN** se muestra el reporte con sus tablas y totales

#### Scenario: Volver al menú

- **WHEN** el bibliotecario presiona Esc dentro de un reporte
- **THEN** vuelve al menú de reportes sin modificar datos

#### Scenario: Reporte de solo lectura

- **WHEN** el bibliotecario intenta editar o borrar desde un reporte
- **THEN** el sistema no ofrece esas acciones y los datos permanecen sin cambios
