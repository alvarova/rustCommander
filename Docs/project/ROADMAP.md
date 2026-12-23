# Roadmap y backlog

Estado de tareas al 2026-12-23. RC-001 a RC-004 (`e775957`) y RC-006 (`d98b4ef`)
están commiteados y pusheados a `origin/main`; RC-008 está incluido en `3f4febb`.
RC-010 está completado en código sobre `3f4febb` e incluido en el commit de esta
entrega junto con la guía multiplataforma; queda pendiente validación visual
interactiva. Ver [STATUS](STATUS.md),
[evidencia RC-001..004](../analysis/verification/rc-001-004-2026-12-22.md),
[evidencia RC-006](../analysis/verification/rc-006-2026-12-22.md) (con nota de
actualización) y [evidencia RC-008](../analysis/verification/rc-008-2026-12-23.md).

| ID | Prioridad | Estado | Tarea | Criterio de aceptación |
|---|---|---|---|---|
| [RC-001](tasks/RC-001.md) | P0 | Completada | Restaurar compilación y tests (`move`, ocultamiento de `plan`) | Build, test, fmt y Clippy del workspace pasan con toolchain fijada |
| [RC-002](tasks/RC-002.md) | P0 | Completada | Proteger operaciones de archivo | Rechazar `..`, identidad/alias origen-destino y destino dentro de origen; pruebas temporales sin pérdida de datos |
| [RC-003](tasks/RC-003.md) | P0 | Completada (alcance acotado) | Resolver sobrescritura y fallos parciales | Confirmación explícita de conflictos, no eliminar destino antes de asegurar operación; errores detallados y pruebas |
| [RC-004](tasks/RC-004.md) | P1 | Completada en código (GUI no verificada) | Corregir foco y panel activo | Clic cambia lado activo; escribir comandos no navega ni ejecuta operaciones accidentalmente |
| RC-005 | P1 | Pendiente | Ampliar pruebas | Navegación, orden, symlinks, INI, locks y operaciones con fixtures reproducibles |
| [RC-006](tasks/RC-006.md) | P1 | Completada (`d98b4ef`; GUI no verificada) | E/S fuera del hilo UI | Progreso y cancelación definidos; interfaz no bloqueada por operaciones largas |
| RC-007 | P1 | Pendiente | CI reproducible | Checkout y toolchain fijada; fmt, Clippy, tests y comprobación documental |
| [RC-008](tasks/RC-008.md) | P2 | Completada (`3f4febb`; GUI parcialmente verificada) | Completar administrador básico | Crear carpeta, renombrar, multiselección y apertura externa con pruebas |
| RC-009 | P2 | Pendiente | Funciones avanzadas | Diseñar búsqueda/comprimidos/plugins por unidades; ADR y contrato antes de implementar |
| [RC-010](tasks/RC-010.md) | P1 | Completada en código (3 tests egui; validación visual pendiente) | Corregir alineación y scroll en ambos paneles | Nombres a la izquierda, barras visibles, cursor visible al navegar y scroll manual independiente |

## Cómo tomar una tarea

- Completar [plantilla de tarea](../development/TEMPLATES.md) con alcance y archivos.
- Resolver P0 antes de funciones nuevas; no confundir código existente con tarea terminada.
- Registrar evidencia y actualizar [STATUS](STATUS.md) al cerrar una tarea.
