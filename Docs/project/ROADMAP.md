# Roadmap y backlog

Estado de tareas al 2026-12-29. RC-001 a RC-004 (`e775957`) y RC-006 (`d98b4ef`)
están commiteados y pusheados a `origin/main`; RC-008 está incluido en `3f4febb`.
RC-010 y la guía multiplataforma están incluidos en `7c0e03a`. RC-011 corrige
scroll horizontal involuntario, contraste del orden y navegación circular sobre
esa base. RC-012 aísla el enrutado de teclado y RC-013 aplica el restyling de
referencia. RC-011 a RC-014 quedaron en `1e4b944`; RC-015/RC-016 en
`785b733`/`12449ae`; RC-017 a RC-022 en `94e10f7`; RC-023 abre la v0.1.2. Ver [STATUS](STATUS.md),
[evidencia RC-001..004](../analysis/verification/rc-001-004-2026-12-22.md),
[evidencia RC-006](../analysis/verification/rc-006-2026-12-22.md) (con nota de
actualización) y [evidencia RC-008](../analysis/verification/rc-008-2026-12-23.md).

| ID | Prioridad | Estado | Tarea | Criterio de aceptación |
|---|---|---|---|---|
| [RC-001](tasks/RC-001.md) | P0 | Completada | Restaurar compilación y tests (`move`, ocultamiento de `plan`) | Build, test, fmt y Clippy del workspace pasan con toolchain fijada |
| [RC-002](tasks/RC-002.md) | P0 | Completada | Proteger operaciones de archivo | Rechazar `..`, identidad/alias origen-destino y destino dentro de origen; pruebas temporales sin pérdida de datos |
| [RC-003](tasks/RC-003.md) | P0 | Completada (alcance acotado) | Resolver sobrescritura y fallos parciales | Confirmación explícita de conflictos, no eliminar destino antes de asegurar operación; errores detallados y pruebas |
| [RC-004](tasks/RC-004.md) | P1 | Completada en código (GUI no verificada) | Corregir foco y panel activo | Clic cambia lado activo; escribir comandos no navega ni ejecuta operaciones accidentalmente |
| [RC-005](tasks/RC-005.md) | P1 | En curso (iteración 2026-12-28 en esta rama: selección Shift+flecha/Pg/Fin/Inicio y teclas º con test; no cerrada) | Ampliar pruebas | Navegación, orden, symlinks, INI, locks y operaciones con fixtures reproducibles |
| [RC-006](tasks/RC-006.md) | P1 | Completada (`d98b4ef`; GUI no verificada) | E/S fuera del hilo UI | Progreso y cancelación definidos; interfaz no bloqueada por operaciones largas |
| RC-007 | P1 | Pendiente | CI reproducible | Checkout y toolchain fijada; fmt, Clippy, tests y comprobación documental |
| [RC-008](tasks/RC-008.md) | P2 | Completada (`3f4febb`; GUI parcialmente verificada) | Completar administrador básico | Crear carpeta, renombrar, multiselección y apertura externa con pruebas |
| RC-009 | P2 | Pendiente | Funciones avanzadas | Diseñar búsqueda/comprimidos/plugins por unidades; ADR y contrato antes de implementar |
| [RC-010](tasks/RC-010.md) | P1 | Completada en código (3 tests egui; validación visual pendiente) | Corregir alineación y scroll en ambos paneles | Nombres a la izquierda, barras visibles, cursor visible al navegar y scroll manual independiente |
| [RC-011](tasks/RC-011.md) | P1 | Completada (4 tests nuevos, GUI parcial X11) | Corregir deriva horizontal, contraste y límites del cursor | Flechas conservan X, cabecera legible en ambos temas y cursor sin salto circular |
| [RC-012](tasks/RC-012.md) | P1 | Completada (11 pruebas nuevas) | Aislar teclado/estado por panel | Secuencia 10/5 correcta, eventos ordenados, foco y estados independientes |
| [RC-013](tasks/RC-013.md) | P1 | Completada (47 tests y cotejo X11; revisión del usuario pendiente) | Aplicar estética de referencia | Piel grafito fiel, temas, toolbar/footer reales y regresiones preservadas |
| [RC-015](tasks/RC-015.md) | P1 | Implementada en esta rama (headless; cotejo visual pendiente) | Avanzar/retroceder página (PgUp/PgDn) y auditoría de teclas º | PgUp/PgDn saltan una página visible del panel activo con clamp y panel inactivo intacto; auditoría º registrada en evidencia |
| [RC-016](tasks/RC-016.md) | P1 | Implementada en código (validación nativa pendiente) | Cursor inicial, ruta editable y pane de terminal | Cursor en la primera fila al cargar; ruta ingresable por panel; tercer pane terminal con Tab cíclico y scroll inferior |
| [RC-017](tasks/RC-017.md) | P1 | Implementada (headless; visual pendiente) | Filtro rápido por panel | Letras/números, caja inferior temporal, navegación y selección sobre coincidencias |
| [RC-018](tasks/RC-018.md) | P1 | Implementada (headless; visual pendiente) | Mostrar/ocultar archivos ocultos y documentar acceso de red | Casilla global, filtro combinado seguro, guía de montajes |
| [RC-019](tasks/RC-019.md) | P1 | En curso (SSH en RC-025; SMB pendiente) | Botón Conectar a red multiplataforma | Conectar y abrir recurso en el panel activo en Windows, Linux y macOS, con errores y cancelación seguros |
| [RC-020](tasks/RC-020.md) | P1 | Implementada (headless; visual pendiente) | Restaurar cursor al subir al padre | Seleccionar carpeta de procedencia por nombre y hacerla visible en ambos paneles |
| [RC-021](tasks/RC-021.md) | P1 | Implementada (headless; visual X11 parcial) | Favoritos de ubicación por panel | Menú, guardar nombre/ruta/nota, persistencia, abrir y administrar favoritos |
| [RC-022](tasks/RC-022.md) | P1 | Implementada (Linux/GVFS, SFTP real de solo lectura) | Aceptar URI SFTP/SMB montadas desde la barra de ruta | Resolver el montaje local y abrir panel solicitante sin alterar el otro |
| [RC-023](tasks/RC-023.md) | P1 | Implementada (headless; visual pendiente) | Foco TAB en diálogos, terminal exclusiva y botón cerrar pane (v0.1.2) | Confirmación enfoca botones y Tab cicla Aceptar/Cancelar; terminal activa recibe todo el teclado salvo textos en edición; × junto a ACTIVO |
| [RC-024](tasks/RC-024.md) | P1 | Implementada (tests; visual pendiente) | `..` siempre primero y Supr = F8 | `..` primera en todo modo de orden tras refrescar; Supr prepara el borrado igual que F8 y nunca sobre `..` |
| [RC-025](tasks/RC-025.md) | P1 | Implementada (headless; servidor real pendiente) | Asistente SSH por panel | Parámetros por SO, contraseña solo en memoria, conexión asíncrona y apertura en el panel solicitante (primera entrega de RC-019) |

## Cómo tomar una tarea

- Completar [plantilla de tarea](../development/TEMPLATES.md) con alcance y archivos.
- Resolver P0 antes de funciones nuevas; no confundir código existente con tarea terminada.
- Registrar evidencia y actualizar [STATUS](STATUS.md) al cerrar una tarea.

## RC-014 — Atajos marcados con º

Incluido en esta entrega local. Papelera, portapapeles de archivos y bandeja StatusNotifier implementados en Linux. Pendientes la validación nativa con anfitrión y las integraciones equivalentes fuera de Linux.
