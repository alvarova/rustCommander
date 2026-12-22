# Roadmap y backlog

Estado de tareas al 2026-12-22. RC-001 a RC-004 congelados en `e775957`; RC-006
completado en código sobre ese commit. Ver [STATUS](STATUS.md),
[evidencia RC-001..004](../analysis/verification/rc-001-004-2026-12-22.md) y
[evidencia RC-006](../analysis/verification/rc-006-2026-12-22.md).

| ID | Prioridad | Estado | Tarea | Criterio de aceptación |
|---|---|---|---|---|
| [RC-001](tasks/RC-001.md) | P0 | Completada | Restaurar compilación y tests (`move`, ocultamiento de `plan`) | Build, test, fmt y Clippy del workspace pasan con toolchain fijada |
| [RC-002](tasks/RC-002.md) | P0 | Completada | Proteger operaciones de archivo | Rechazar `..`, identidad/alias origen-destino y destino dentro de origen; pruebas temporales sin pérdida de datos |
| [RC-003](tasks/RC-003.md) | P0 | Completada (alcance acotado) | Resolver sobrescritura y fallos parciales | Confirmación explícita de conflictos, no eliminar destino antes de asegurar operación; errores detallados y pruebas |
| [RC-004](tasks/RC-004.md) | P1 | Completada en código (GUI no verificada) | Corregir foco y panel activo | Clic cambia lado activo; escribir comandos no navega ni ejecuta operaciones accidentalmente |
| RC-005 | P1 | Pendiente | Ampliar pruebas | Navegación, orden, symlinks, INI, locks y operaciones con fixtures reproducibles |
| [RC-006](tasks/RC-006.md) | P1 | Completada en código (GUI no verificada) | E/S fuera del hilo UI | Progreso y cancelación definidos; interfaz no bloqueada por operaciones largas |
| RC-007 | P1 | Pendiente | CI reproducible | Checkout y toolchain fijada; fmt, Clippy, tests y comprobación documental |
| RC-008 | P2 | Pendiente | Completar administrador básico | Crear carpeta, renombrar, multiselección y apertura externa con pruebas |
| RC-009 | P2 | Pendiente | Funciones avanzadas | Diseñar búsqueda/comprimidos/plugins por unidades; ADR y contrato antes de implementar |

## Cómo tomar una tarea

- Completar [plantilla de tarea](../development/TEMPLATES.md) con alcance y archivos.
- Resolver P0 antes de funciones nuevas; no confundir código existente con tarea terminada.
- Registrar evidencia y actualizar [STATUS](STATUS.md) al cerrar una tarea.
