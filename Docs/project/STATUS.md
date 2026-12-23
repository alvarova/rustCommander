# Estado actual

Fecha de la última validación de aplicación: **2026-12-23** (base `3f4febb` + RC-010,
validado antes del commit de esta entrega). RC-010 y la guía multiplataforma
se incluyen en el commit que contiene esta actualización. Evidencia actual:
[rc-010-2026-12-23.md](../analysis/verification/rc-010-2026-12-23.md) y
[spec-check-1798031223.md](../analysis/verification/spec-check-1798031223.md).
Evidencia anterior:
[rc-008-2026-12-23.md](../analysis/verification/rc-008-2026-12-23.md),
[spec-check-1798026005.md](../analysis/verification/spec-check-1798026005.md) y
[rc-006-2026-12-22.md](../analysis/verification/rc-006-2026-12-22.md) con nota de
actualización.

## Resumen

Prototipo v0.1.0, no release estable. Workspace con tres crates y UI eframe/egui.
Dos paneles, navegación, ordenamiento, configuración INI, tema, bloqueo de instancia,
línea de comandos, confirmación de operaciones y ejecución asíncrona con progreso y
cancelación están implementados. RC-001 a RC-004 (`e775957`) y RC-006 (`d98b4ef`)
están commiteados y pusheados; RC-008 está incluido en `3f4febb`.
RC-010 corrige alineación y scroll en ambos paneles; queda pendiente la
comprobación visual interactiva. La GUI renderizó visualmente en X11, pero la
interacción de sus controles no pudo verificarse en este entorno. No existe aún
equivalencia funcional completa con Total Commander.

La discrepancia documental detectada el 2026-12-23 (STATUS/ROADMAP y evidencia de
RC-006 describían RC-006 como «sin commit sobre e775957») quedó resuelta en esta
actualización y se da por cerrada.

## Validación observada

| Comando desde `rustcommander/` (o raíz donde se indica) | Resultado 2026-12-23 |
|---|---|
| `cargo build --workspace --locked --offline` | OK |
| `cargo test --workspace --locked --offline` | OK — `rc-core`: 28/28; `rc-ui`: 3/3 |
| `cargo fmt --all -- --check` | OK |
| `cargo clippy --workspace --all-targets --locked --offline -- -D warnings` | OK |
| `cargo run -p rc-verify --locked --offline -- spec-check` | OK — 2/2 casos aprobados |
| `python3 Docs/development/check_docs.py` (desde raíz) | OK |

Nota de entorno: `cargo` requiere anteponer `$HOME/.cargo/bin` al `PATH` del shell.

El binario compilado respondió `--version`, `--rt-string 17`, `--list` y `--config`
en validaciones previas. Arranque GUI (2026-12-23): con `WAYLAND_DISPLAY=wayland-0`
sin compositor el proceso quedó sin ventana y se reinició forzando X11
(`env -u WAYLAND_DISPLAY DISPLAY=:0`); la captura de la ventana por X11 (`import
-window`) permitió verificar visualmente los diálogos de crear carpeta (`F7`) y
renombrar (`F2`), la cancelación con `Escape`, los menús desplegables, el
cambio de panel con `Tab` sin repetición (cursor azul en el activo, gris en el
inactivo), el marcado en verde con `Insert`/`Espacio` con avance de cursor, el
borrado de marcas con `Escape` y las cuatro columnas alineadas (`Nombre`, `Ext`,
`Tamaño`, `Fecha`). egui no expone controles en AT-SPI y el portal denegó la
captura, por lo que **siguen sin verificarse visualmente** el foco de comandos,
la creación/renombrado efectivos, la casilla de sobrescritura, la ventana de
progreso/cancelación ni la apertura externa.

Los reportes anteriores al 2026-12-22 son históricos: cubren versión y un RT_STRING,
no operaciones ni interacción de GUI.

## Cambios de esta iteración

- RC-010: nombres alineados a la izquierda con padding uniforme; barras sólidas
  visibles en ambos paneles y viewport acotado; seguimiento vertical del cursor
  solo al cambiar ruta/selección, sin anular el scroll manual. Tres pruebas
  headless de egui cubren alineación, desplazamiento independiente y rueda.
  No se verificó visualmente esta corrección en una ventana nativa.

- RC-001: restaurada la compilación y los tests (`move` reservado, `plan` sombreado).
- RC-002: rechazo de `..`, identidad/alias origen-destino (rutas canónicas) y
  destino descendiente; `..` solo navega; enlaces simbólicos rechazados en copias.
- RC-003: sobrescritura solo tras confirmación explícita (`allow_overwrite`), copia
  con fichero temporal + `rename`, sin borrar destino antes de asegurar la copia,
  y reporte de fallos parciales. Ver [ADR-0002](../decisions/0002-ops-safety.md).
- RC-004: el clic activa el panel para los atajos; la línea de comandos aísla el
  teclado mientras tiene foco.
- RC-006: ejecución de planes en hilo dedicado (`jobs::spawn`), progreso por acción
  y cancelación cooperativa; ver [ADR-0003](../decisions/0003-async-ops.md).
- RC-008: crear carpeta (`F7`), renombrar (`F2` / `Shift+F6`), multiselección
  (`Insert`/`Espacio`, `Ctrl+A`, `Escape`) y apertura externa de archivos (`Enter` o
  doble clic) sin shell; menús desplegables reales, columnas `Nombre`/`Ext`/
  `Tamaño`/`Fecha` alineadas en un `Grid`, marcas en verde y cursor azul/gris
  según panel activo, y teclas discretas sin repetición de `Tab`; 7 pruebas nuevas
  de dominio y alineación documental con `d98b4ef`.
- Referencia transcrita: [atajos de Total Commander 11.51](../analysis/shortcuts.md)
  con cobertura real del port.

## Guía de instalación

El [README](../../README.md) incluye ahora requisitos y pasos Linux, macOS y
Windows; [SETUP](../development/SETUP.md) conserva la referencia operativa.
Se comprobó build y versión en Linux, enlaces y sintaxis de ejemplos Unix, no
una instalación desde cero ni ejecución en macOS/Windows. Ver
[evidencia documental](../analysis/verification/readme-platforms-2026-12-23.md).

## Riesgos abiertos

- Borrado permanente con `remove_file`/`remove_dir_all`, sin papelera ni recuperación.
- Copiar/mover enlaces simbólicos está rechazado; `rename` entre dispositivos falla
  sin fallback (no destruye datos).
- Diálogo de sobrescritura es global al plan (sin decisión por archivo ni política de
  fecha/tamaño).
- Sin rollback: cancelar o fallar a mitad de un plan deja las acciones completadas
  aplicadas; la cancelación se comprueba antes de cada acción (una `fs::copy`
  iniciada no se interrumpe).
- Progreso por acción, no por bytes; refresco de directorios grandes aún síncrono.
- `create_dir` y `rename` se ejecutan en el hilo UI (operaciones locales puntuales,
  sin recorrido recursivo) y no sobrescriben destinos existentes; la multiselección
  se limpia al recargar el panel.
- La apertura externa depende de `xdg-open` (Linux), `open` (macOS) o
  `cmd /C start` (Windows); si el asociador falta o falla, se informa en la barra de
  estado. Nunca interpola la ruta en un comando de shell.
- Lock depende de `/proc` y UID de entorno: en macOS/Windows no garantiza
  instancia única; la prueba `second_acquire_sees_the_live_owner` no es portable.
  No asumir robustez completa tampoco en Linux.
- Interacción GUI verificada solo parcialmente (menús, Tab, columnas, colores,
  diálogos F7/F2 y Escape en X11); operaciones efectivas, confirmación, progreso y
  apertura externa siguen sin verificación visual.

No se ejecutaron escenarios destructivos sobre datos reales.

## Pendiente funcional

RC-005 (ampliar pruebas), RC-007 (CI reproducible), RC-009 (búsqueda/comprimidos/plugins).
No se ha validado soporte multiplataforma. No hay CI ni remoto configurado al crear el
primer snapshot; `origin` está configurado. Consultar `git log` y `git status -sb`
para identificar la entrega y su sincronización con el remoto.
