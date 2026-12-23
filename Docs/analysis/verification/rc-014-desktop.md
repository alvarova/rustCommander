# RC-014 — Integración de escritorio Linux

Desde el workspace, `cargo test --workspace --locked --offline` (52 pruebas),
`cargo clippy --workspace --all-targets --locked --offline -- -D warnings` y
`cargo build -p rc-ui --locked --offline` completados. Desde raíz,
`python3 Docs/development/check_docs.py` y `git diff --check` OK.

Se probó el registro y el método Activate de StatusNotifier con Gio sobre un
bus aislado (`dbus-run-session`) y un anfitrión de prueba: el proceso emitió
ready y restore. No se probó el clic desde una bandeja de escritorio real:
el escritorio disponible no anuncia un anfitrión. El test de portapapeles
cubre formatos, rutas Unicode e importación local; no se sobrescribió el
portapapeles de la sesión del usuario.
