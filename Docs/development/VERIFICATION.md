# Verificación y evidencia

## Validación acotada

Desde `rustcommander/`:

```sh
cargo check -p rc-core --locked
cargo test -p rc-core --locked config::tests
cargo check -p rc-verify --locked
```

Incluso un filtro de tests compila todo el binario de tests: los errores de ops.rs
pueden bloquear pruebas de otros módulos. No presentar un filtro como aislamiento total.

## Gates del workspace

```sh
cargo build --workspace --locked
cargo test --workspace --locked
cargo fmt --all -- --check
cargo clippy --workspace --all-targets --locked -- -D warnings
cargo run -p rc-verify -- spec-check
```

El último gate requiere rust-anything instalado. No aprobar casos nuevos ni reescribir
`approved.json` para ocultar fallos. Los reportes se escriben en `Docs/analysis/verification/`.
Estado previo: [STATUS](../project/STATUS.md); no se esperan todos verdes todavía.

## Documentación

Desde raíz:

```sh
python3 Docs/development/check_docs.py
```

Comprueba enlaces Markdown locales y aliases requeridos. Excluye contenido histórico
que conserva rutas originales. No verifica URLs externas ni equivalencia funcional.

## Operaciones de archivos y GUI

- Usar directorio temporal único por prueba, sin rutas personales y con cleanup acotado.
- Cubrir identidad de rutas, symlinks, sobrescritura, permisos, destino descendiente,
  fallos parciales y borrado del padre antes de habilitar operaciones reales.
- Para GUI, registrar versión de fuente, fixture y pasos; distinguir inspección manual
  de automatización. No reusar capturas antiguas como prueba de cambios nuevos.
- Cada evidencia debe incluir fecha, comando, cwd, resultado y límites.
