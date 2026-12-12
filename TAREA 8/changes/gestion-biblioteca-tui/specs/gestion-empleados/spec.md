# Spec Delta

## Purpose

Permite administrar los empleados que pueden solicitar préstamos, con código único, cargo, datos de contacto, estado activo o inactivo e historial de préstamos asociado.

## ADDED Requirements

### Requirement: Registrar empleado

El sistema SHALL permitir registrar un empleado con código, nombre, apellido, cargo, correo y teléfono. Código, nombre, apellido y cargo son obligatorios; el código SHALL ser único ignorando mayúsculas y espacios; el correo, si se informa, SHALL tener formato válido. El empleado SHALL crearse activo.

#### Scenario: Alta exitosa

- **WHEN** el bibliotecario completa los campos obligatorios con un código único
- **THEN** el empleado se guarda activo y aparece en la lista

#### Scenario: Código duplicado

- **WHEN** se intenta registrar un código que ya existe, aunque cambien mayúsculas o espacios
- **THEN** el sistema rechaza el alta y muestra un error de código duplicado

#### Scenario: Correo inválido

- **WHEN** se informa un correo sin formato válido
- **THEN** el sistema rechaza el alta y señala el campo correo

#### Scenario: Campos obligatorios vacíos

- **WHEN** falta el código, el nombre, el apellido o el cargo
- **THEN** el sistema no guarda el empleado y muestra los campos faltantes

### Requirement: Consultar y buscar empleados

El sistema SHALL listar los empleados con código, nombre completo, cargo, cantidad de préstamos activos y estado. SHALL permitir buscar por código, nombre, apellido o cargo sin distinguir mayúsculas ni acentos latinos, y filtrar entre todos, activos e inactivos. La lista SHALL ordenarse por apellido y nombre.

#### Scenario: Listado de empleados

- **WHEN** el bibliotecario abre la sección Empleados
- **THEN** el sistema muestra la tabla ordenada por apellido y nombre con los préstamos activos de cada empleado

#### Scenario: Búsqueda por código o nombre

- **WHEN** el bibliotecario busca un código, un nombre o un apellido
- **THEN** la lista muestra solo los empleados que coinciden

#### Scenario: Filtro de estado

- **WHEN** el bibliotecario selecciona el filtro Activos o Inactivos
- **THEN** la lista muestra solo los empleados con ese estado

#### Scenario: Sin empleados

- **WHEN** no hay empleados registrados
- **THEN** el sistema muestra un mensaje y la indicación de cómo crear el primero

### Requirement: Modificar empleado

El sistema SHALL permitir modificar los datos de un empleado existente. El código SHALL seguir siendo único. La modificación de datos personales no SHALL alterar sus préstamos ni su estado salvo que el cambio de estado se solicite explícitamente.

#### Scenario: Edición exitosa

- **WHEN** el bibliotecario modifica datos válidos y confirma
- **THEN** el empleado se actualiza y la lista refleja los cambios

#### Scenario: Código de otro empleado

- **WHEN** el bibliotecario intenta asignar un código que pertenece a otro empleado
- **THEN** el sistema rechaza la edición y muestra un error

#### Scenario: Correo inválido en edición

- **WHEN** el bibliotecario introduce un correo con formato inválido
- **THEN** el sistema rechaza la edición y señala el campo correo

### Requirement: Activar o desactivar empleado

El sistema SHALL permitir activar o desactivar un empleado. Un empleado inactivo no SHALL poder recibir nuevos préstamos, pero sus préstamos activos SHALL poder devolverse y su historial SHALL conservarse.

#### Scenario: Desactivar empleado

- **WHEN** el bibliotecario desactiva un empleado
- **THEN** el empleado queda marcado como inactivo y no aparece disponible para nuevos préstamos

#### Scenario: Empleado inactivo intenta pedir prestado

- **WHEN** se intenta crear un préstamo para un empleado inactivo
- **THEN** el sistema rechaza el préstamo e indica que el empleado está inactivo

#### Scenario: Devolución de empleado inactivo

- **WHEN** un empleado inactivo tiene un préstamo activo y se registra la devolución
- **THEN** el sistema acepta la devolución y actualiza la disponibilidad del libro

### Requirement: Borrar empleado

El sistema SHALL permitir borrar un empleado solo si no tiene préstamos registrados, ni activos ni devueltos. Antes de borrar SHALL pedir confirmación explícita. Si tiene préstamos, SHALL rechazar la operación y sugerir desactivarlo.

#### Scenario: Borrado confirmado

- **WHEN** el bibliotecario confirma el borrado de un empleado sin préstamos
- **THEN** el empleado desaparece de la lista y no se reutiliza su identificador

#### Scenario: Borrado cancelado

- **WHEN** el bibliotecario rechaza la confirmación de borrado
- **THEN** el empleado permanece sin cambios

#### Scenario: Empleado con historial

- **WHEN** el bibliotecario intenta borrar un empleado con préstamos activos o devueltos
- **THEN** el sistema rechaza el borrado y sugiere desactivarlo para conservar el historial
