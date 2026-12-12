# Tasks

## 1. Estructura y compilación

- [ ] 1.1 Crear la estructura de carpetas `src/`, `tests/`, `tests/fixtures/` y `data/`, y los archivos base `Makefile`, `build.bat`, `run.bat`, `.gitignore` y `README.md`; verificar que `build.bat` compile un `main.c` mínimo y que `run.bat` lo ejecute.
- [ ] 1.2 Configurar el `Makefile` con C11, `-Wall -Wextra -Wpedantic`, objetivo `test` y objetivo `clean`; verificar que `build.bat` y `build.bat test` terminen sin errores.
- [ ] 1.3 Documentar en `README.md` los requisitos, la compilación, la ejecución y la estructura del proyecto; verificar que los comandos escritos funcionen tal como se documentan.

## 2. Núcleo: memoria, texto, fechas y validación

- [ ] 2.1 Implementar `vector.c` con crecimiento por duplicación, acceso, eliminación y liberación; verificar con `test_vector` que 10,000 altas y la liberación no fallen.
- [ ] 2.2 Implementar `mem.c` con contadores de asignación/liberación y `mem_balance()`; verificar que las pruebas detecten una fuga deliberada y que el caso correcto termine en 0.
- [ ] 2.3 Implementar `texto.c` para mayúsculas/minúsculas, normalización de acentos latinos, recorte UTF-8 y búsqueda; verificar con `test_texto` los casos "García"/"garcia", "José"/"jose" y textos de varios bytes.
- [ ] 2.4 Implementar `fechas.c` con parseo AAAA-MM-DD, años bisiestos, suma de días, diferencia y comparación; verificar con `test_fechas` los casos 2024-02-29, fin de mes y suma de 15/30 días.
- [ ] 2.5 Implementar `validacion.c` para ISBN-10/13, correo, teléfono, longitudes, año, ejemplares y fechas; verificar con `test_validacion` los valores válidos, inválidos y los límites.
- [ ] 2.6 Añadir al `README.md` una sección de módulos del núcleo y reglas de validación; verificar que las reglas documentadas coincidan con las pruebas.

## 3. JSON y almacenamiento

- [ ] 3.1 Implementar `json.c` con parser de objetos, arreglos, cadenas, enteros, booleanos y nulos, escapes y errores con línea/columna; verificar con `test_json` JSON válido, malformado, claves duplicadas y profundidad máxima.
- [ ] 3.2 Implementar el escritor JSON con indentación, escapes, UTF-8, nulos y números enteros; verificar ida y vuelta con acentos, comillas, barras invertidas y `fecha_devolucion` nula.
- [ ] 3.3 Implementar `storage.c` para mapear el árbol JSON a `Libro`, `Estudiante`, `Empleado` y `Prestamo`, con validación de esquema, tipos y claves desconocidas; verificar con `test_storage` un archivo válido y otro con campos faltantes o de tipo incorrecto.
- [ ] 3.4 Implementar la validación de integridad referencial, unicidad de IDs, contadores de `meta` y límites de préstamos al cargar; verificar con fixtures de referencias inválidas, contadores incorrectos y exceso de ejemplares.
- [ ] 3.5 Implementar el guardado atómico con archivo temporal, sincronización, reemplazo y recarga ante fallo; verificar que un fallo simulado conserve el archivo anterior y que el estado en memoria se recargue.
- [ ] 3.6 Crear `data/biblioteca.json` con datos de ejemplo válidos (libros, estudiantes, empleados, un préstamo activo y uno devuelto); verificar que la aplicación los cargue y que el guardado los preserve.
- [ ] 3.7 Documentar en `README.md` el formato JSON, el respaldo de `data/` y el comportamiento ante archivos corruptos; verificar que el ejemplo documentado sea JSON válido.

## 4. Dominio de libros

- [ ] 4.1 Implementar el alta y la edición de libros con ISBN único, año, ejemplares y longitudes válidas; verificar con `test_libros` los casos de alta, ISBN duplicado y campos inválidos.
- [ ] 4.2 Implementar la consulta, búsqueda por título/autor/ISBN y filtros de disponibilidad; verificar con `test_libros` las búsquedas con acentos, sin resultados y los filtros disponibles/agotados.
- [ ] 4.3 Implementar la disponibilidad derivada y la regla de ejemplares mayor o igual a préstamos activos; verificar que al prestar, devolver y editar ejemplares el valor sea correcto y nunca negativo.
- [ ] 4.4 Implementar el borrado seguro con confirmación y bloqueo si existen préstamos activos o devueltos; verificar con `test_libros` los casos borrado permitido, cancelado y bloqueado.
- [ ] 4.5 Documentar en `README.md` las reglas de libros y ejemplares; verificar que coincidan con las pruebas.

## 5. Dominio de estudiantes y empleados

- [ ] 5.1 Implementar el alta, edición, consulta y búsqueda de estudiantes con matrícula única y estado activo; verificar con `test_estudiantes` los casos de alta, matrícula duplicada, correo inválido y búsqueda por nombre.
- [ ] 5.2 Implementar el alta, edición, consulta y búsqueda de empleados con código único y estado activo; verificar con `test_empleados` los casos de alta, código duplicado, correo inválido y búsqueda por cargo.
- [ ] 5.3 Implementar activar/desactivar y el bloqueo de nuevos préstamos para lectores inactivos; verificar que un lector inactivo no pueda recibir un préstamo pero sí devolver uno activo.
- [ ] 5.4 Implementar el borrado seguro de estudiantes y empleados con bloqueo si tienen préstamos activos o devueltos; verificar con `test_estudiantes` y `test_empleados` los casos permitido, cancelado y bloqueado.
- [ ] 5.5 Documentar en `README.md` las reglas de estudiantes y empleados; verificar que coincidan con las pruebas.

## 6. Préstamos y devoluciones

- [ ] 6.1 Implementar la creación de préstamos con libro disponible, lector activo, fecha de préstamo no futura y vencimiento entre 1 y 60 días; verificar con `test_prestamos` los casos válidos y cada rechazo.
- [ ] 6.2 Implementar los límites de 3 préstamos para estudiantes y 5 para empleados, y la prohibición de dos préstamos activos del mismo libro por lector; verificar con `test_prestamos` los límites y el duplicado.
- [ ] 6.3 Implementar los plazos sugeridos de 15/30 días y el cálculo de vencidos con `Fecha hoy` inyectada; verificar que el día del vencimiento aún sea activo y el día siguiente sea vencido.
- [ ] 6.4 Implementar la devolución con fecha entre préstamo y hoy, actualización de disponibilidad y rechazo de doble devolución; verificar con `test_prestamos` los casos válido, duplicado, fecha anterior y fecha futura.
- [ ] 6.5 Implementar el historial por lector y por libro sin borrar préstamos; verificar que los devueltos permanezcan consultables con sus fechas.
- [ ] 6.6 Documentar en `README.md` las reglas de préstamo, los plazos y la devolución; verificar que coincidan con las pruebas.

## 7. Reportes

- [ ] 7.1 Implementar el reporte de vencidos con días de atraso, orden y total; verificar con `test_reportes` que excluya devueltos y que el día del vencimiento no cuente como atraso.
- [ ] 7.2 Implementar el reporte por lector con préstamos activos, devueltos y vencidos; verificar con `test_reportes` un lector con historial mixto y uno sin préstamos.
- [ ] 7.3 Implementar el inventario por categoría con títulos, ejemplares, disponibles y préstamos activos; verificar con `test_reportes` los totales y una categoría con disponibilidad 0.
- [ ] 7.4 Implementar el movimiento del mes con préstamos creados y devoluciones registradas; verificar con `test_reportes` registros del mes actual y de meses anteriores.
- [ ] 7.5 Documentar en `README.md` los reportes disponibles y cómo interpretarlos; verificar que coincidan con las pruebas.

## 8. TUI: terminal y componentes

- [ ] 8.1 Implementar `terminal.c` con pantalla alternativa, colores ANSI, tamaño, lectura de teclas, restauración y `--diagnostico`; verificar manualmente que `--diagnostico` reporte VT, UTF-8 y tamaño, y que la terminal se restaure al salir.
- [ ] 8.2 Implementar el marco, la barra lateral, el encabezado y la barra de estado con búfer dinámico; verificar que la pantalla se dibuje en 80x24 y 120x40 sin desbordes.
- [ ] 8.3 Implementar el componente de tabla con selección, scroll, encabezado fijo, indicador de posición y recorte UTF-8; verificar con pruebas de ancho/recorte y con una lista de más filas que el espacio visible.
- [ ] 8.4 Implementar el componente de formulario con etiquetas, campos obligatorios, Tab/Shift+Tab, edición de texto y errores; verificar manualmente alta válida, error de campo y cancelación con Esc.
- [ ] 8.5 Implementar modales de confirmación, devolución y ayuda, y los mensajes de éxito/error en la barra de estado; verificar que S/N, Enter y Esc se comporten como indican las specs.
- [ ] 8.6 Implementar el mapa de teclas global y por pantalla, incluida la búsqueda con `/` y el filtro con `F`; verificar que `q` solo salga desde la pantalla principal y que `Ctrl+C` restaure la terminal.
- [ ] 8.7 Documentar en `README.md` el mapa de teclas y el tamaño mínimo de terminal; verificar que los atajos documentados funcionen en la TUI.

## 9. TUI: pantallas

- [ ] 9.1 Implementar la pantalla Inicio con contadores de libros, préstamos activos, vencidos y últimos préstamos; verificar que los valores coincidan con los datos cargados.
- [ ] 9.2 Implementar las pantallas de Libros: lista, búsqueda, filtros, formulario de alta/edición, detalle y borrado; verificar el flujo completo con un libro nuevo y editado.
- [ ] 9.3 Implementar las pantallas de Estudiantes y Empleados: lista, búsqueda, filtros, formulario, activar/desactivar, historial y borrado; verificar el flujo completo con un lector de cada tipo.
- [ ] 9.4 Implementar las pantallas de Préstamos: lista, filtros, detalle y modal de devolución; verificar que un préstamo vencido se marque y que la devolución actualice la disponibilidad.
- [ ] 9.5 Implementar el asistente de nuevo préstamo de tres pasos con selección de libro, selección de lector y confirmación de fechas; verificar que no se pueda avanzar con un libro sin ejemplares o un lector inactivo.
- [ ] 9.6 Implementar las pantallas de Reportes: menú, vencidos, por lector, inventario y movimiento del mes; verificar que Enter abra el reporte y Esc vuelva al menú.
- [ ] 9.7 Añadir al `README.md` una guía de uso de cada pantalla y actualizar la lista de verificación manual; verificar que la guía coincida con la TUI implementada.

## 10. Integración y verificación final

- [ ] 10.1 Ejecutar un flujo completo: crear libro, crear estudiante, crear empleado, prestar, devolver, consultar reportes y reiniciar la aplicación; verificar que todos los datos persistan en `data/biblioteca.json`.
- [ ] 10.2 Probar un JSON corrupto y uno con referencias inválidas; verificar que la aplicación muestre el error, no sobrescriba el archivo y no inicie con datos inconsistentes.
- [ ] 10.3 Ejecutar `build.bat test` y comprobar 0 fallos, 0 advertencias de compilación y `mem_balance() == 0` en todas las suites.
- [ ] 10.4 Completar la lista manual de la TUI en 80x24 y 120x40: navegación, búsqueda, filtros, formularios, asistente, devolución, reportes, acentos, textos largos, `q` y `Ctrl+C`.
- [ ] 10.5 Revisar `README.md` completo: requisitos, compilación, ejecución, JSON, reglas, atajos, reportes, respaldo y limitaciones; verificar que no haya instrucciones obsoletas.

## Workflow follow-up

- Archivar el cambio `gestion-biblioteca-tui` cuando la revisión y las pruebas estén completas.
- Verificar el resultado archivado y subir la carpeta a GitHub.
