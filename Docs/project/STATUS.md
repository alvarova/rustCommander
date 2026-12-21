# Estado actual

Fecha de la última validación de aplicación: **2026-12-21**, auditoría previa a
la reorganización documental. Snapshot base: `cb66447`. Esta reorganización no
corrige los fallos listados. Actualizar fecha y evidencia al volver a validar.

## Resumen

Prototipo v0.1.0, no release estable. Workspace con tres crates y UI eframe/egui.
Dos paneles, navegación, ordenamiento, configuración INI, tema, bloqueo de instancia
y comandos básicos están implementados. Copiar/mover/borrar tienen código preliminar.
No existe aún equivalencia funcional completa con Total Commander.

## Validación observada

| Comando desde `rustcommander/` | Resultado de auditoría |
|---|---|
| `cargo build --workspace --locked` | Falla: variable `move` reservada en `rc-ui/src/app.rs` |
| `cargo test --workspace --locked` | Falla E0618: variable `plan` oculta función en tests de `rc-core/src/ops.rs` |
| `cargo fmt --all -- --check` | Falla por parseo de app.rs y diferencias de formato |
| `cargo clippy --workspace --all-targets --locked -- -D warnings` | Falla por los errores anteriores |
| Binario preexistente `--version` | Responde 0.1.0; no demuestra build de fuentes actuales |

Rutas anteriores relativas a `rustcommander/crates/`.
La auditoría se registró en la conversación; no hay log íntegro versionado de ella.
Los reportes 2/2 de [verification](../analysis/verification/README.md) son históricos:
solo cubren versión y un RT_STRING, no operaciones ni interacción de GUI.

## Riesgos abiertos (revisión estática)

- `ops::execute` elimina destino antes de copiar/renombrar, sin impedir origen = destino.
- `prepare_operation` puede aceptar `..`; debe impedir operaciones sobre navegación al padre.
- Borrado permanente con `remove_dir_all`, sin papelera ni recuperación.
- Fallos parciales, sobrescrituras y cambios entre plan y ejecución no están resueltos.
- El clic de selección no actualiza el panel activo para atajos.
- Atajos no discriminan foco de edición; E/S síncrona puede bloquear la GUI.
- Lock depende de `/proc` y UID de entorno: no asumir portabilidad ni robustez completa.

No se ejecutaron escenarios destructivos sobre datos reales.

## Pendiente funcional

Multiselección, búsqueda, reemplazo, comprimidos, plugins, duplicados, apertura externa,
progreso/cancelación de operaciones y persistencia de sesión. No se ha validado soporte
multiplataforma. No hay CI ni remoto configurado al crear el primer snapshot.
