# README multiplataforma — 2026-12-23

## Alcance
Solicitud: requisitos y pasos para instalar, compilar y ejecutar en Linux, macOS
y Windows desde el README. Base Git `3f4febb`, conservando los cambios RC-010
ya presentes. Solo documentación en esta tarea; sin instalaciones globales,
operaciones destructivas, commit ni push.

## Cambios
- README raíz: requisitos, instalación de herramientas, clone, workspace correcto,
  build y versión, lanzamiento con carpetas temporales por plataforma, diagnóstico,
  release y límites. Se retiró la afirmación obsoleta de compilación bloqueada.
- SETUP canónico: referencias de instalación, runtime X11, symlinks Windows,
  estado de tests actualizado y límite del lock basado en `/proc`.
- README del workspace enlaza al inicio multiplataforma.
- STATUS recoge alcance documental y límite de portabilidad; no cambia contratos.

## Comprobaciones realizadas
Desde raíz, salvo indicación:

| Comando | Resultado |
|---|---|
| `git diff --check` | exit 0 |
| `python3 Docs/development/check_docs.py` | exit 0; enlaces locales y aliases OK |
| `bash -n` sobre cada bloque sh de README y SETUP (extraído con Python) | exit 0; 9 y 10 bloques, respectivamente; solo sintaxis |
| `rustup show active-toolchain` desde workspace | exit 0; 1.100.1-x86_64-unknown-linux-gnu |
| `rustc --version`, `cargo --version` desde workspace | exit 0; ambos 1.100.1 |
| `pkg-config --exists xkbcommon` | exit 0 |
| `cargo build -p rc-ui --locked --offline` desde workspace | exit 0 |
| `./target/debug/rustcommander --version` desde workspace | exit 0; RustCommander 0.1.0, referencia 11.51 |

Fuentes de instalación consultadas: [Rust](https://rust-lang.org/tools/install/),
[MSVC](https://rust-lang.github.io/rustup/installation/windows-msvc.html) y
[Apple](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools/).
La toolchain y features concretas se contrastaron con los archivos del repositorio.

## Límites
No se ejecutaron los instaladores, las listas de paquetes ni un clone limpio;
la compilación observada usa caché local en Linux, no certifica una instalación
desde cero. No se ejecutó PowerShell, Windows, macOS ni una ventana GUI nueva.
La consulta a `/proc/<pid>` y la prueba de instancia única no son portables;
la guía lo explicita sin modificar el código. No se promete soporte validado
de esas plataformas ni se ocultan fallos de tests.
