# Spec Delta

## Purpose

Guarda y recupera todos los datos de la biblioteca en un archivo JSON plano, legible y consistente, con validación al cargar, escritura atómica y contadores de identificadores persistentes.

## ADDED Requirements

### Requirement: Archivo único de datos

El sistema SHALL persistir los libros, estudiantes, empleados y préstamos en un único archivo `data/biblioteca.json`. El archivo SHALL ser un objeto JSON con `version`, `meta` y los arreglos `libros`, `estudiantes`, `empleados` y `prestamos`.

#### Scenario: Estructura del archivo

- **WHEN** el sistema guarda los datos
- **THEN** `biblioteca.json` contiene un objeto con version, meta y los cuatro arreglos de datos

#### Scenario: Archivo inexistente

- **WHEN** el programa inicia y `data/biblioteca.json` no existe
- **THEN** el sistema crea el archivo con datos de ejemplo válidos sin pedir confirmación

#### Scenario: Lectura legible

- **WHEN** el usuario abre el archivo con un editor de texto
- **THEN** el JSON está indentado, usa UTF-8 y muestra las fechas como cadenas AAAA-MM-DD

### Requirement: Carga con validación estricta

Al iniciar, el sistema SHALL leer y validar el JSON, el esquema, la unicidad de identificadores, las referencias entre entidades, las fechas y los límites de préstamos. Si encuentra un error, SHALL mostrar el archivo, la línea y el problema, y SHALL terminar sin sobrescribir el archivo.

#### Scenario: Carga válida

- **WHEN** el archivo existe y todos los datos son válidos
- **THEN** el sistema carga libros, estudiantes, empleados y préstamos y continúa a la TUI

#### Scenario: JSON malformado

- **WHEN** el archivo tiene una coma, llave o cadena inválida
- **THEN** el sistema muestra el error con línea y columna y no modifica el archivo

#### Scenario: Esquema inválido

- **WHEN** falta un campo obligatorio, un tipo no coincide o aparece una clave desconocida en una entidad
- **THEN** el sistema rechaza la carga e indica la entidad y el campo problemático

#### Scenario: Referencia inválida

- **WHEN** un préstamo referencia un libro o lector que no existe, o el tipo de lector no coincide
- **THEN** el sistema rechaza la carga y muestra la referencia inválida

#### Scenario: Límites inconsistentes

- **WHEN** un libro tiene más préstamos activos que ejemplares o un lector supera su límite
- **THEN** el sistema rechaza la carga y no inicia con datos inconsistentes

### Requirement: Guardado atómico

Cada operación que modifica datos SHALL guardar el archivo completo mediante un archivo temporal en el mismo directorio, sincronización a disco y reemplazo atómico del archivo definitivo. Si el guardado falla, SHALL conservar el archivo anterior y devolver un error a la interfaz.

#### Scenario: Guardado exitoso

- **WHEN** el usuario crea, modifica o devuelve un registro
- **THEN** el archivo definitivo se reemplaza solo después de escribir y sincronizar el temporal

#### Scenario: Fallo de escritura

- **WHEN** no se puede escribir o reemplazar el temporal
- **THEN** el archivo anterior permanece intacto, se elimina el temporal y la interfaz muestra el error

#### Scenario: Reversión en memoria

- **WHEN** una operación modifica el estado en memoria pero el guardado falla
- **THEN** el sistema recarga el último estado válido del disco antes de continuar

### Requirement: Integridad referencial

El sistema SHALL garantizar que todo préstamo tenga un libro y un lector existentes, que el tipo de lector coincida con la colección correspondiente, que un lector no tenga dos préstamos activos del mismo libro y que la cantidad de préstamos activos de un libro no supere sus ejemplares.

#### Scenario: Préstamo con libro eliminado

- **WHEN** se intenta guardar un préstamo cuyo libro ya no existe
- **THEN** el sistema rechaza la operación e informa la referencia inválida

#### Scenario: Préstamo con lector eliminado

- **WHEN** se intenta guardar un préstamo cuyo estudiante o empleado ya no existe
- **THEN** el sistema rechaza la operación e informa la referencia inválida

#### Scenario: Dos préstamos activos del mismo libro

- **WHEN** un lector ya tiene un préstamo activo de un libro y se intenta guardar otro
- **THEN** el sistema rechaza el guardado e indica el conflicto

#### Scenario: Exceso de ejemplares

- **WHEN** los préstamos activos de un libro superan sus ejemplares totales
- **THEN** el sistema rechaza la operación y no deja disponibilidad negativa

### Requirement: Contadores de identificadores

El objeto `meta` SHALL guardar el siguiente identificador de cada colección. Los identificadores SHALL ser únicos, positivos y no SHALL reutilizarse después de borrar un registro. Al cargar, cada contador SHALL ser mayor que el máximo identificador existente.

#### Scenario: Alta con identificador nuevo

- **WHEN** se crea un libro, estudiante, empleado o préstamo
- **THEN** recibe el identificador indicado por su contador y el contador avanza

#### Scenario: Borrado y nuevo alta

- **WHEN** se borra un registro y luego se crea otro
- **THEN** el nuevo registro no reutiliza el identificador borrado

#### Scenario: Contador inválido

- **WHEN** `meta` falta o un contador no es mayor que el máximo identificador de su colección
- **THEN** el sistema rechaza la carga o inicializa el contador con el máximo actual más uno, según corresponda

### Requirement: Serialización de fechas y nulos

Las fechas SHALL serializarse como cadenas AAAA-MM-DD. La fecha de devolución de un préstamo activo SHALL serializarse como `null`. El sistema SHALL rechazar fechas inválidas y fechas de devolución anteriores al préstamo o posteriores a la fecha actual.

#### Scenario: Préstamo activo

- **WHEN** se guarda un préstamo sin devolución
- **THEN** `fecha_devolucion` se escribe como null

#### Scenario: Préstamo devuelto

- **WHEN** se guarda un préstamo devuelto
- **THEN** `fecha_devolucion` se escribe como una cadena AAAA-MM-DD válida

#### Scenario: Fecha inválida en el archivo

- **WHEN** el archivo contiene una fecha inexistente o con otro formato
- **THEN** el sistema rechaza la carga y muestra el campo y la línea

### Requirement: UTF-8 y escapes

El archivo SHALL escribirse en UTF-8 sin BOM. Las cadenas SHALL escapar comillas, barras invertidas y caracteres de control, y SHALL conservar los acentos y la letra ñ. El parser SHALL aceptar escapes `\uXXXX` y rechazar cadenas sin cerrar.

#### Scenario: Acentos y ñ

- **WHEN** se guarda un libro titulado "Programación en C" y se vuelve a cargar
- **THEN** el título se recupera exactamente igual

#### Scenario: Comillas y barras

- **WHEN** un campo contiene comillas o barras invertidas
- **THEN** el JSON las escapa y la carga las recupera sin cambios

#### Scenario: Cadena sin cerrar

- **WHEN** el archivo contiene una cadena sin comilla de cierre
- **THEN** el parser rechaza el archivo con un error de línea y columna
