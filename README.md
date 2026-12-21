# RustCommander

Prototipo de administrador de archivos en Rust, basado en el comportamiento
observable de Total Commander 11.51 x64.

## Estructura

- `rustcommander/`: workspace de la aplicación (`rc-core`, `rc-ui`, `rc-verify`).
- `analysis/`: bitácora, informes, scripts y evidencias del análisis.
- `install-rea.sh`: descarga local histórica; contiene HTML, no un script ejecutable válido.
- `referencia/` y `rea-rust/`: dependencias locales externas, excluidas de Git.

Las compilaciones, bases de Ghidra/rizin e inventarios JSON de mayor tamaño
también quedan excluidos. Este repositorio conserva los informes, scripts y
extractos de análisis; no constituye una copia completa del entorno local.

## Estado del primer snapshot

Snapshot del 21 de diciembre de 2026, **no una versión estable**.

Existe una interfaz eframe/egui con dos paneles, navegación, configuración INI,
temas y comandos internos básicos. Copiar/mover/borrar están en desarrollo.

La revisión previa al snapshot detectó:

- `cargo build --workspace --locked`: falla por usar `move` como variable en
  `rustcommander/crates/rc-ui/src/app.rs`.
- `cargo test --workspace --locked`: falla por variables `plan` que ocultan la
  función homónima en `rustcommander/crates/rc-core/src/ops.rs`.
- Las comprobaciones de formato y Clippy no pasan.
- Las operaciones de archivo necesitan protecciones frente a origen y destino
  idénticos y frente a operar sobre `..`. No usar con datos importantes.

Los reportes históricos de verificación no certifican este snapshot. Parte de
la documentación interna todavía describe una etapa anterior de desarrollo.

Consultar [la documentación de la aplicación](rustcommander/README.md) y
[la bitácora](analysis/BITACORA.md) para el contexto y los comandos de trabajo.
