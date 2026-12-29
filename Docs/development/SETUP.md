# Entorno, compilación y ejecución por plataforma

Todos los comandos parten de la raíz Git salvo donde se indica. Esta guía es la
fuente operativa; el estado verificado está en [STATUS](../project/STATUS.md) y los
gates en [verificación](VERIFICATION.md). Para empezar desde cero (instalar Rust,
clonar y lanzar con carpetas de prueba), seguir el [README](../../README.md).

## 1. Requisitos comunes

| Requisito | Detalle | Dónde se declara |
|---|---|---|
| Git | descargar el repositorio; soporte de symlinks para los aliases documentales | raíz Git |
| Rust / Cargo | vía `rustup`, toolchain **`1.100.1`** con `rustfmt` y `clippy` (`profile = minimal`) | `rustcommander/rust-toolchain.toml` |
| Python 3 | `Docs/development/check_docs.py` y `Docs/analysis/gen_rt_strings.py` | scripts en `Docs/` |
| `rust-anything` | **opcional**, solo para `spec-check`; se busca en `RUST_ANYTHING`, `~/.local/bin/rust-anything` o `PATH` | `rustcommander/crates/rc-verify/src/main.rs` |
| Red / caché | la primera compilación en una máquina nueva descarga crates; `--offline` exige `Cargo.lock` y `~/.cargo/registry` ya poblado | `rustcommander/Cargo.lock` |

No se añaden dependencias externas sin justificarlo en una tarea ni se instalan o
actualizan herramientas globales sin necesidad y aprobación.

### Qué librerías usa realmente el proyecto

- `rc-core` y `rc-verify`: **sin dependencias externas** (solo `std`).
- `rc-ui` (binario `rustcommander`): `eframe = 0.38` con `default-features = false`
  y features `glow`, `default_fonts`, `wayland`, `x11`, `clipboard`. No habilita
  `wgpu` (por tanto no requiere Vulkan/DX12/Metal).
- En cadena: `winit` (ventanas X11/Wayland), `glutin` (contexto OpenGL vía `glow`),
  `arboard` / `smithay-clipboard` (portapapeles) y `wayland-client` / `x11-dl`.
  Las bibliotecas de X11 y Wayland se cargan en tiempo de ejecución con `dlopen`,
  así que **deben estar instaladas aunque `ldd` no las muestre** como dependencias
  directas del binario.
- Apertura externa de archivos (RC-008): `xdg-open` en Linux, `open` en macOS y
  `cmd /C start` en Windows; la ruta se pasa como argumento, sin shell interpolado.
- Bloqueo de instancia única: archivo `rustcommander-<usuario>.lock` en
  `XDG_RUNTIME_DIR` (o directorio temporal si no está definido), con PID del
  proceso; ver [SPEC](../spec/SPEC.md).

## 2. Requisitos e instalación por plataforma

### Linux — Ubuntu / Debian

Cabeceras de compilación (lista de `eframe 0.38` para Linux):

```sh
sudo apt update
sudo apt install -y build-essential pkg-config \
  libxcb-render0-dev libxcb-shape0-dev libxcb-xfixes0-dev libxkbcommon-dev
```

Bibliotecas de ejecución para X11, Wayland, OpenGL/EGL y apertura externa:

```sh
sudo apt install -y libxcb1 libxcb-render0 libxcb-shape0 libxcb-xfixes0 \
  libx11-6 libxcursor1 libxi6 libxrandr2 libxkbcommon-x11-0 \
  libxkbcommon0 libwayland-client0 libwayland-cursor0 libwayland-egl1 \
  libgl1 libegl1 libglx-mesa0 xdg-utils
```

`libssl-dev` aparece en el README general de `eframe`, pero **no es necesario**
con el `Cargo.lock` actual (no hay `openssl-sys` en el grafo). Para un escritorio
mínimo o contenedor sin GPU, añadir `libgl1-mesa-dri` si hace falta render por software.

Comprobación rápida:

```sh
pkg-config --exists xkbcommon && echo "xkbcommon OK"
ldconfig -p | grep -E 'libwayland-client|libxcb|libGL'
command -v xdg-open
```

Secuencia completa (primera vez, con red):

```sh
export PATH="$HOME/.cargo/bin:$HOME/.local/bin:$PATH"
cd rustcommander
rustup show active-toolchain          # debe resolver 1.100.1
cargo build --workspace --locked
cargo run -p rc-ui -- --version
./target/debug/rustcommander "$HOME" /tmp
```

En este entorno (Ubuntu 24.10) Wayland falla sin compositor (`NoCompositor`);
para X11 se lanza con `env -u WAYLAND_DISPLAY ./target/debug/rustcommander`
conservando el `DISPLAY` de la sesión (no asumir `:0`).

### Linux — Fedora / RHEL family

```sh
sudo dnf install -y gcc gcc-c++ make pkgconf-pkg-config \
  libxcb-devel libxkbcommon-devel wayland-devel
sudo dnf install -y libxcb libxkbcommon wayland-libs-client \
  mesa-libGL mesa-libEGL xdg-utils
```

Nota: el reparto de cabeceras XCB (`render`, `shape`, `xfixes`) entre
`libxcb-devel` y paquetes `libxcb-*-devel` varía según versión; si `cargo build`
informa que falta `xcb/*.h`, instalar el submódulo correspondiente.

### Linux — Arch Linux

```sh
sudo pacman -S --needed base-devel pkgconf libxcb libxkbcommon wayland mesa xdg-utils
```

### Windows (MSVC)

Antes de clonar, habilitar modo de desarrollador y soporte Git de symlinks si se
van a usar los aliases de documentación o `spec-check`. Una vez habilitado, se
puede clonar con `git -c core.symlinks=true clone <URL> <carpeta>`; sin permisos
para enlaces simbólicos, la comprobación documental fallará aunque la GUI compile.

1. `rustup` con el toolchain `1.100.1` y target host `x86_64-pc-windows-msvc`
   (se selecciona automáticamente al entrar en `rustcommander/` por
   `rust-toolchain.toml`). En ARM64 usar el host MSVC y herramientas C++
   correspondientes a esa arquitectura.
2. **Visual Studio Build Tools** → *Desktop development with C++*: compilador MSVC,
   enlazador `link.exe` y Windows SDK. Es imprescindible para los crates nativos de
   ventanas y portapapeles.
3. Opcional: *Microsoft Visual C++ Redistributable* si el equipo no lo incluye.
4. Sin paquetes adicionales para OpenGL: `glutin`/`glow` usan el driver de sistema;
   la apertura externa invoca `cmd /C start`.

En PowerShell:

```powershell
$env:PATH = "$HOME\.cargo\bin;$env:PATH"
Set-Location rustcommander
rustup show active-toolchain
cargo build --workspace --locked
cargo run -p rc-ui -- --version
.\target\debug\rustcommander.exe "$HOME" "$env:TEMP"
```

### macOS

1. Xcode Command Line Tools: `xcode-select --install` (clang, SDK, Make).
2. No requiere bibliotecas de terceros: `winit` usa Cocoa/AppKit, `glutin`/`glow`
   usan el framework OpenGL del sistema y la apertura externa usa `open`.

En zsh/bash:

```sh
export PATH="$HOME/.cargo/bin:$PATH"
cd rustcommander
rustup show active-toolchain
cargo build --workspace --locked
cargo run -p rc-ui -- --version
./target/debug/rustcommander "$HOME" /tmp
```

## 3. Secuencia completa de compilación y verificación

Desde `rustcommander/`, con `PATH="$HOME/.cargo/bin:$HOME/.local/bin:$PATH"`:

```sh
# 1. Toolchain fijada (1.100.1 + rustfmt + clippy)
rustup show active-toolchain

# 2. Compilación del workspace (quitar --offline en la primera carga de crates)
cargo build --workspace --locked [--offline]

# 3. Pruebas de dominio y de paneles egui (rc-core y rc-ui)
cargo test --workspace --locked [--offline]

# 4. Formato y lint
cargo fmt --all -- --check
cargo clippy --workspace --all-targets --locked -- -D warnings [--offline]

# 5. Verificación de especificación (requiere rust-anything instalado)
cargo run -p rc-verify --locked -- spec-check

# 6. Comprobación documental (desde la raíz Git)
cd ..
python3 Docs/development/check_docs.py
```

Los comandos admiten `--offline` una vez descargadas las dependencias; con red,
`--locked` respeta `Cargo.lock` sin actualizar versiones. Los reportes de
`spec-check` se escriben en `Docs/analysis/verification/`.

## 4. Ejecución

### Interfaz gráfica

```sh
# Desde rustcommander/: dos rutas iniciales opcionales (izquierda, derecha)
cargo run -p rc-ui -- [ruta_izquierda] [ruta_derecha]

# INI opcional (GUI sin INI: oscura; DarkMode 0 claro / 1 oscuro / 2 sistema)
RUSTCOMMANDER_CONFIG=/ruta/config.ini ./target/debug/rustcommander
```

En Linux se necesita una sesión gráfica: `DISPLAY` para X11 o `WAYLAND_DISPLAY`
con un compositor para Wayland. Si hay otra instancia viva del mismo usuario, el
segundo proceso imprime la ruta del bloqueo y termina sin abrir ventana.

### Modos headless (sin sesión gráfica)

```sh
./target/debug/rustcommander --version
./target/debug/rustcommander --rt-string 17
./target/debug/rustcommander --list /ruta/de/fixture
./target/debug/rustcommander --config /ruta/de/fixture.ini
```

En Windows usar `.\target\debug\rustcommander.exe` y en macOS la misma ruta Unix.

Los atajos y comandos `cm_*`/`em_*` soportados están en [SPEC](../spec/SPEC.md) y
[shortcuts](../analysis/shortcuts.md). No ejecutar F5/F6/F8 ni borrados sobre datos
reales: el borrado es permanente (sin papelera) y no hay rollback.

El restyling embebe DejaVu Sans Bold para títulos y usa iconos vectoriales:
no requiere fuentes del sistema ni paquetes extra. Licencia en
`rustcommander/crates/rc-ui/assets/fonts/LICENSE-DejaVu.txt`.

## 5. Problemas frecuentes

| Síntoma | Causa y solución |
|---|---|
| `cargo: command not found` | Añadir `$HOME/.cargo/bin` al `PATH` (`%USERPROFILE%\.cargo\bin` en Windows). |
| `error: linker 'cc' not found` / `link.exe not found` | Instalar `build-essential`, VS Build Tools (C++) o Xcode CLT según plataforma. |
| Falta `xcb/*.h` o `xkbcommon` al compilar en Linux | Instalar los `-dev` de XCB y `libxkbcommon-dev` del apartado 2. |
| `NoCompositor` al arrancar en Wayland | No hay compositor activo: usar sesión X11 (`env -u WAYLAND_DISPLAY`, conservando `DISPLAY`) o un compositor Wayland real. |
| «No se pudo abrir …» al pulsar Enter/doble clic | Falta `xdg-utils`/`xdg-open` (Linux) o asociador por defecto; instalar o configurar el asociador. |
| `spec-check` falla con `No se pudo ejecutar rust-anything` | Instalar `rust-anything` en `~/.local/bin` o definir `RUST_ANYTHING`; no alterar `approved.json` para ocultar fallos. |
| `--offline` dice que falta un crate | Compilar una vez sin `--offline` con red para poblar `~/.cargo/registry`. |
| «Ya hay otra instancia de RustCommander» | Cerrar la instancia viva; el lock se limpia solo si el PID registrado ya no existe. |

## 6. Límite de portabilidad conocido

`rc-core/src/instance.rs` comprueba procesos mediante `/proc/<pid>` sin una
implementación específica por plataforma. En macOS y Windows no garantiza
instancia única y la prueba `instance::tests::second_acquire_sees_the_live_owner`
no es portable. No ejecutar varias instancias simultáneas. Esto es una limitación
del código, no algo que resuelva instalar una dependencia. No se cambia el lock
como parte de esta guía.

## 7. Fuentes de instalación

- [Rust y rustup](https://rust-lang.org/tools/install/).
- [Requisitos MSVC oficiales](https://rust-lang.github.io/rustup/installation/windows-msvc.html).
- [Command Line Tools de Apple](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools/).
- Dependencias y features concretas: `rustcommander/crates/rc-ui/Cargo.toml`
  y `Cargo.lock`; no se usa la lista genérica de otros backends.

## 8. Estado verificado en este entorno

- Ubuntu 24.10, toolchain `1.100.1`, `cargo` en `$HOME/.cargo/bin`,
  `rust-anything` en `$HOME/.local/bin`, `xdg-open` y `python3` disponibles.
- `cargo build`, `cargo test` (`rc-core` 31/31, `rc-ui` 16/16; evidencia en STATUS), `cargo fmt --check`,
  `cargo clippy -D warnings`, `spec-check` (2/2) y `check_docs.py` OK.
- La GUI renderizó en X11; Wayland sin compositor no muestra ventana; la
  interacción está verificada visualmente solo en parte (menús, `Tab`, columnas,
  colores de cursor/marcas, diálogos `F7`/`F2` y `Escape`); el resto no está
  verificado (egui sin AT-SPI y portal de captura denegado).
- Windows y macOS: **no validados** en este entorno; los pasos corresponden a los
  requisitos declarados por `eframe`/`winit` y `rustup`.

### Integración de atajos en Linux

- Portapapeles de archivos: `xclip` en X11, o `wl-copy` y `wl-paste` del
  paquete `wl-clipboard` en Wayland. La lectura usa `timeout` (coreutils).
- Papelera: `gio` (en Debian/Ubuntu, `libglib2.0-bin`).
- Bandeja: `/usr/bin/python3` con PyGObject (`python3-gi`), bus de sesión y un
  anfitrión StatusNotifier activo. GNOME puede requerir una extensión que
  ofrezca ese anfitrión. No se oculta la ventana si falta la bandeja.

### Acceso a recursos de red

La caja de ruta superior de cada panel acepta una ruta de directorio accesible
por el sistema operativo. Haz clic en ella, escribe o pega la ruta y pulsa
Enter. RustCommander no establece conexiones SMB/SFTP/NFS directamente ni
solicita credenciales de red. Desde RC-022, en Linux también se aceptan las URI
`sftp://usuario@servidor/` y `smb://servidor/recurso` si ya existe un montaje
GVFS/FUSE. Pega la URI del explorador del sistema y pulsa Enter: GIO resuelve
la ruta local que RustCommander mostrará en la barra. Se requieren `gio`,
`timeout` (coreutils), el backend GVFS correspondiente y FUSE. Si no hay montaje,
conéctalo primero desde el explorador; no se solicitan credenciales en la app.

- **Linux (GNOME/GVFS):** desde Archivos → Otras ubicaciones → Conectar al
  servidor, introduce por ejemplo `smb://192.168.1.50/Compartida` e inicia
  sesión si hace falta. Alternativamente, en una terminal de la sesión gráfica:

  ```sh
  gio mount 'smb://192.168.1.50/Compartida'
  ls "$XDG_RUNTIME_DIR/gvfs"
  ```

  Si GVFS expone el montaje mediante FUSE, copia la ruta real de ese directorio
  a RustCommander. Ejemplo (la ruta exacta depende del usuario y del servidor):
  `/run/user/1000/gvfs/smb-share:server=192.168.1.50,share=compartida`.
  Se requiere el backend SMB de GVFS y su integración FUSE. Si no está disponible,
  usa un montaje de sistema CIFS/NFS existente, por ejemplo `/mnt/compartida`.
- **Windows:** para un recurso SMB autorizado y accesible, pega una ruta UNC
  como `\\192.168.1.50\Compartida` o una unidad de red asignada, por ejemplo
  `Z:\`. Autentícate primero en Windows si corresponde.
- **macOS:** conecta desde Finder (Ir → Conectarse al servidor) con una dirección
  SMB y luego usa el directorio montado, por ejemplo `/Volumes/Compartida`.

Sustituye los nombres/IP por los de tu red; no incluyas contraseñas en las rutas.
Estas instrucciones describen el acceso a montajes del sistema, no una prueba de
conectividad a un servidor real. Un montaje lento o desconectado puede demorar el
refresco de listas, actualmente síncrono.

### Favoritos de ubicación

Los favoritos se guardan por usuario fuera del INI: `favorites.tsv` bajo
`$XDG_CONFIG_HOME/rustcommander` o `~/.config/rustcommander` (Linux),
`%APPDATA%\rustcommander` (Windows) o
`~/Library/Application Support/rustcommander` (macOS).
Usar `RUSTCOMMANDER_FAVORITES=/ruta/favorites.tsv` para un archivo alternativo.
No guardar contraseñas en las notas; el archivo no está cifrado. Ver
[ADR-0006](../decisions/0006-favorites-storage.md).
