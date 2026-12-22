# Estado actual

Fecha de la última validación de aplicación: **2026-12-22** (commit `e775957` +
árbol de trabajo con RC-006, sin commit). Evidencia:
[rc-001-004-2026-12-22.md](../analysis/verification/rc-001-004-2026-12-22.md),
[rc-006-2026-12-22.md](../analysis/verification/rc-006-2026-12-22.md) y
[spec-check-1797950590.md](../analysis/verification/spec-check-1797950590.md).

## Resumen

Prototipo v0.1.0, no release estable. Workspace con tres crates y UI eframe/egui.
Dos paneles, navegación, ordenamiento, configuración INI, tema, bloqueo de instancia,
línea de comandos, confirmación de operaciones y ejecución asíncrona con progreso y
cancelación están implementados. RC-001 a RC-004 están congelados en `e775957` y
RC-006 está completado en código sobre ese commit; todo validado por gates y pruebas
de dominio. La interacción visual de la GUI no pudo verificarse en este entorno.
No existe aún equivalencia funcional completa con Total Commander.

## Validación observada

| Comando desde `rustcommander/` | Resultado 2026-12-22 |
|---|---|
| `cargo build --workspace --locked --offline` | OK |
| `cargo test --workspace --locked --offline` | OK — `rc-core`: 21/21 |
| `cargo fmt --all -- --check` | OK |
| `cargo clippy --workspace --all-targets --locked --offline -- -D warnings` | OK |
| `cargo run -p rc-verify --locked --offline -- spec-check` | OK — 2/2 casos aprobados |
| `python3 Docs/development/check_docs.py` (desde raíz) | OK — 27 documentos, 123 enlaces, 4 aliases |

El binario compilado respondió `--version`, `--rt-string 17`, `--list` y `--config`
sobre un fixture temporal. Arranque GUI: Wayland falla por `NoCompositor`; en X11
abrió y cerró la ventana sin error, pero egui no expone controles en AT-SPI y el
portal denegó la captura: **no se verificó visualmente** el clic de panel activo,
el foco de comandos, la casilla de sobrescritura ni la ventana de progreso/cancelación.

Los reportes anteriores a esta fecha son históricos: cubren versión y un RT_STRING,
no operaciones ni interacción de GUI.

## Cambios de esta iteración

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
- Referencia transcrita: [atajos de Total Commander 11.51](../analysis/shortcuts.md)
  con cobertura real del port.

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
- Lock depende de `/proc` y UID de entorno: no asumir portabilidad ni robustez completa.
- Interacción GUI no verificada visualmente en este entorno.

No se ejecutaron escenarios destructivos sobre datos reales.

## Pendiente funcional

RC-005 (ampliar pruebas), RC-007 (CI reproducible), RC-008 (crear carpeta, renombrar,
multiselección y apertura externa), RC-009 (búsqueda/comprimidos/plugins). No se ha validado soporte
multiplataforma. No hay CI ni remoto configurado al crear el primer snapshot.
