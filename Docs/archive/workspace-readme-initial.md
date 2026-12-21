> Archivo histórico del README del workspace antes de organizar Docs/.
> No usar sus rutas ni estado como instrucciones actuales; ver [índice](../README.md).

# RustCommander

Port en Rust de Total Commander 11.51 x64, empezando por una rebanada vertical:
**arranque → ventana principal → panel de archivos**.

El análisis del original vive en `../analysis/` (`BITACORA.md`, `00-triage…`,
`01-function-inventory…`, `02-functional-surface…`, recursos y pseudocódigo de
Ghidra). Los DFM del original son Lazarus/LCL (`LCLVersion 0.9.27`), así que la
UI se reconstruye por comportamiento, no por herencia de clases.

## Estructura

| Crate | Función |
|---|---|
| `rc-core` | Dominio sin GUI: entradas, dos paneles, selección, orden, tabla `RT_STRING` (1070 textos) generada desde el EXE y nombres de anclas. |
| `rc-ui` | Binario `rustcommander`: app eframe/egui con barra de menú, dos paneles, línea de comandos y estado. |
| `rc-verify` | Binario `rc-verify`: envuelve `rust-anything` y guarda la evidencia en `../analysis/verification/`. |

## Requisitos

- Rust 1.100.1 (fijado en `rust-toolchain.toml`; eframe 0.38 exige ≥1.95).
- Funciones/X11 para la ventana nativa.

## Comandos

```sh
cd ../rustcommander
cargo build
cargo test -p rc-core
cargo run -p rc-ui -- "$HOME" /tmp

# Rebanada en modo headless
./target/debug/rustcommander --version
./target/debug/rustcommander --rt-string 17
./target/debug/rustcommander --config /ruta/wcini.cfg

# Verificación diferencial (rust-anything no analiza PE nativo)
cargo run -p rc-verify -- doctor
cargo run -p rc-verify -- map
```

Atajos de la rebanada: `Tab` cambia de panel, `↑/↓` selecciona, `Intro` entra
en el directorio, `F5` recarga.

## Origen de los datos

`rc-core/src/rt_strings.rs` se regenera con:

```sh
python3 ../analysis/gen_rt_strings.py
```

Los nombres y direcciones de `rc_core::anchors` salen de
`../analysis/ghidra/decompiled_anchors.c` y `../analysis/02-functional-surface.md`.
