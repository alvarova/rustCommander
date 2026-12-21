# Entorno y comandos

Todos los comandos parten de la raíz Git salvo donde se indica.

## Requisitos declarados por el repositorio

- Rust/Cargo vía rustup, toolchain `1.100.1` fijada en `rustcommander/rust-toolchain.toml`.
- Componentes rustfmt y Clippy; dependencias nativas Linux para eframe/glow/X11/Wayland.
- Sesión gráfica para probar GUI. La lista exacta de paquetes de sistema aún no está automatizada.
- `rust-anything` solo para verificación adicional; ruta opcional en `RUST_ANYTHING`.
- Python 3 para generación y comprobación documental.

```sh
export PATH="$HOME/.cargo/bin:$HOME/.local/bin:$PATH"
cd rustcommander
rustup show active-toolchain
cargo check -p rc-core --locked
cargo check -p rc-ui --locked
cargo run -p rc-ui -- "$HOME" /tmp
```

La GUI no puede reconstruirse hasta resolver [RC-001](../project/ROADMAP.md).
No instalar ni actualizar herramientas globales sin necesidad y aprobación.

## Modos headless

Desde `rustcommander/`, después de compilar el código actual:

```sh
cargo run -p rc-ui -- --version
cargo run -p rc-ui -- --rt-string 17
cargo run -p rc-ui -- --list /ruta/de/fixture
cargo run -p rc-ui -- --config /ruta/de/fixture.ini
```

`RUSTCOMMANDER_CONFIG` indica un INI para la GUI; `--config` solo imprime sus valores.
Atajos definidos en código: Tab, flechas, Intro, Ctrl+R; F5/F6/F8 preparan operaciones
no seguras todavía. No usar sobre datos reales.

## Regeneración de textos

Desde raíz:

```sh
python3 Docs/analysis/gen_rt_strings.py
(cd rustcommander && cargo fmt --all)
```

El generador escribe la tabla antes de aplicar rustfmt. Si fmt falla por errores
preexistentes de GUI, informar el fallo; no editar textos a mano.
La extracción desde el EXE tiene requisitos locales: [análisis](../analysis/README.md).
