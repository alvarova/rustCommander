# Roadmap y backlog

Estado de tareas al organizar Docs/: propuestas, no implementadas en este cambio.

| ID | Prioridad | Tarea | Criterio de aceptación |
|---|---|---|---|
| RC-001 | P0 | Restaurar compilación y tests (`move`, ocultamiento de `plan`) | Build, test, fmt y Clippy del workspace pasan con toolchain fijada |
| RC-002 | P0 | Proteger operaciones de archivos | Rechazar `..`, identidad/alias origen-destino y destino dentro de origen; pruebas temporales sin pérdida de datos |
| RC-003 | P0 | Resolver sobrescritura y fallos parciales | Confirmación explícita de conflictos, no eliminar destino antes de asegurar operación; errores detallados y pruebas |
| RC-004 | P1 | Corregir foco y panel activo | Clic cambia lado activo; escribir comandos no navega ni ejecuta operaciones accidentalmente |
| RC-005 | P1 | Ampliar pruebas | Navegación, orden, symlinks, INI, locks y operaciones con fixtures reproducibles |
| RC-006 | P1 | E/S fuera del hilo UI | Progreso y cancelación definidos; interfaz no bloqueada por operaciones largas |
| RC-007 | P1 | CI reproducible | Checkout y toolchain fijada; fmt, Clippy, tests y comprobación documental |
| RC-008 | P2 | Completar administrador básico | Crear carpeta, renombrar, multiselección y apertura externa con pruebas |
| RC-009 | P2 | Funciones avanzadas | Diseñar búsqueda/comprimidos/plugins por unidades; ADR y contrato antes de implementar |

## Cómo tomar una tarea

- Completar [plantilla de tarea](../development/TEMPLATES.md) con alcance y archivos.
- Resolver P0 antes de funciones nuevas; no confundir código existente con tarea terminada.
- Registrar evidencia y actualizar [STATUS](STATUS.md) al cerrar una tarea.
