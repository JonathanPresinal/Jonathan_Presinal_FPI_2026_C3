# Spec Delta

## Purpose

Permite administrar los estudiantes que pueden solicitar préstamos, con matrícula única, datos de contacto, estado activo o inactivo e historial de préstamos asociado.

## ADDED Requirements

### Requirement: Registrar estudiante

El sistema SHALL permitir registrar un estudiante con matrícula, nombre, apellido, carrera, correo y teléfono. Matrícula, nombre, apellido y carrera son obligatorios; la matrícula SHALL ser única ignorando mayúsculas y espacios; el correo, si se informa, SHALL tener formato válido. El estudiante SHALL crearse activo.

#### Scenario: Alta exitosa

- **WHEN** el bibliotecario completa los campos obligatorios con una matrícula única
- **THEN** el estudiante se guarda activo y aparece en la lista

#### Scenario: Matrícula duplicada

- **WHEN** se intenta registrar una matrícula que ya existe, aunque cambien mayúsculas o espacios
- **THEN** el sistema rechaza el alta y muestra un error de matrícula duplicada

#### Scenario: Correo inválido

- **WHEN** se informa un correo sin formato válido
- **THEN** el sistema rechaza el alta y señala el campo correo

#### Scenario: Campos obligatorios vacíos

- **WHEN** falta la matrícula, el nombre, el apellido o la carrera
- **THEN** el sistema no guarda el estudiante y muestra los campos faltantes

### Requirement: Consultar y buscar estudiantes

El sistema SHALL listar los estudiantes con matrícula, nombre completo, carrera, cantidad de préstamos activos y estado. SHALL permitir buscar por matrícula, nombre, apellido o carrera sin distinguir mayúsculas ni acentos latinos, y filtrar entre todos, activos e inactivos. La lista SHALL ordenarse por apellido y nombre.

#### Scenario: Listado de estudiantes

- **WHEN** el bibliotecario abre la sección Estudiantes
- **THEN** el sistema muestra la tabla ordenada por apellido y nombre con los préstamos activos de cada estudiante

#### Scenario: Búsqueda por matrícula o nombre

- **WHEN** el bibliotecario busca una matrícula, un nombre o un apellido
- **THEN** la lista muestra solo los estudiantes que coinciden

#### Scenario: Filtro de estado

- **WHEN** el bibliotecario selecciona el filtro Activos o Inactivos
- **THEN** la lista muestra solo los estudiantes con ese estado

#### Scenario: Sin estudiantes

- **WHEN** no hay estudiantes registrados
- **THEN** el sistema muestra un mensaje y la indicación de cómo crear el primero

### Requirement: Modificar estudiante

El sistema SHALL permitir modificar los datos de un estudiante existente. La matrícula SHALL seguir siendo única. La modificación de datos personales no SHALL alterar sus préstamos ni su estado salvo que el cambio de estado se solicite explícitamente.

#### Scenario: Edición exitosa

- **WHEN** el bibliotecario modifica datos válidos y confirma
- **THEN** el estudiante se actualiza y la lista refleja los cambios

#### Scenario: Matrícula de otro estudiante

- **WHEN** el bibliotecario intenta asignar una matrícula que pertenece a otro estudiante
- **THEN** el sistema rechaza la edición y muestra un error

#### Scenario: Correo inválido en edición

- **WHEN** el bibliotecario introduce un correo con formato inválido
- **THEN** el sistema rechaza la edición y señala el campo correo

### Requirement: Activar o desactivar estudiante

El sistema SHALL permitir activar o desactivar un estudiante. Un estudiante inactivo no SHALL poder recibir nuevos préstamos, pero sus préstamos activos SHALL poder devolverse y su historial SHALL conservarse.

#### Scenario: Desactivar estudiante

- **WHEN** el bibliotecario desactiva un estudiante
- **THEN** el estudiante queda marcado como inactivo y no aparece disponible para nuevos préstamos

#### Scenario: Estudiante inactivo intenta pedir prestado

- **WHEN** se intenta crear un préstamo para un estudiante inactivo
- **THEN** el sistema rechaza el préstamo e indica que el estudiante está inactivo

#### Scenario: Devolución de estudiante inactivo

- **WHEN** un estudiante inactivo tiene un préstamo activo y se registra la devolución
- **THEN** el sistema acepta la devolución y actualiza la disponibilidad del libro

### Requirement: Borrar estudiante

El sistema SHALL permitir borrar un estudiante solo si no tiene préstamos registrados, ni activos ni devueltos. Antes de borrar SHALL pedir confirmación explícita. Si tiene préstamos, SHALL rechazar la operación y sugerir desactivarlo.

#### Scenario: Borrado confirmado

- **WHEN** el bibliotecario confirma el borrado de un estudiante sin préstamos
- **THEN** el estudiante desaparece de la lista y no se reutiliza su identificador

#### Scenario: Borrado cancelado

- **WHEN** el bibliotecario rechaza la confirmación de borrado
- **THEN** el estudiante permanece sin cambios

#### Scenario: Estudiante con historial

- **WHEN** el bibliotecario intenta borrar un estudiante con préstamos activos o devueltos
- **THEN** el sistema rechaza el borrado y sugiere desactivarlo para conservar el historial
