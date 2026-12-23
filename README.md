# RustCommander

Prototipo de administrador de archivos de dos paneles en Rust, basado en el
comportamiento observable de Total Commander 11.51 x64.

**Estado:** prototipo v0.1.0, no release estable. Compilación y pruebas verificadas
en Linux; macOS y Windows aún no validados. **Usar carpetas de prueba:** el borrado
es permanente, sin papelera ni rollback. Ver [estado actual](Docs/project/STATUS.md).

## Requisitos

No hay instaladores ni binarios publicados en este repositorio: se compila desde
el código fuente. La primera compilación necesita conexión a Internet.

| Plataforma | Para compilar y abrir la interfaz |
|---|---|
| Todas | Git, Rust/Cargo mediante [rustup](https://rust-lang.org/tools/install/), compilador nativo y sesión gráfica con soporte OpenGL |
| Linux | Herramientas C/C++, pkg-config, bibliotecas X11/Wayland, xkbcommon, OpenGL/EGL; `xdg-utils` para abrir archivos externamente |
| macOS | Xcode Command Line Tools; Rust para la arquitectura del equipo (Apple Silicon o Intel) |
| Windows | Rust con host MSVC, Visual Studio Build Tools con **Desarrollo para el escritorio con C++**, herramientas MSVC y Windows SDK |

La versión fijada es **Rust 1.100.1**, con `rustfmt` y `clippy`, en
[`rust-toolchain.toml`](rustcommander/rust-toolchain.toml). No cambiarla por
`stable` para evitar un error de instalación: revisar primero el mensaje de rustup.

**Opcionales:** Python 3 para comprobar documentación o regenerar recursos;
`rust-anything` solo para `spec-check`. No hacen falta para ejecutar la aplicación.
No se requiere Vulkan/DX12/Metal: este proyecto usa el backend OpenGL (`glow`).

## Linux — paso a paso

### 1. Instalar herramientas y bibliotecas

En Ubuntu/Debian:

```sh
sudo apt update
sudo apt install -y git curl ca-certificates build-essential pkg-config \
  libxcb1 libxcb-render0-dev libxcb-shape0-dev libxcb-xfixes0-dev \
  libxkbcommon-dev libxkbcommon-x11-0 libx11-6 libxcursor1 libxi6 libxrandr2 \
  libwayland-client0 libwayland-cursor0 libwayland-egl1 \
  libgl1 libegl1 libglx-mesa0 libgl1-mesa-dri xdg-utils
```

Para Fedora/RHEL y Arch, consultar los paquetes equivalentes en
[SETUP](Docs/development/SETUP.md#2-requisitos-e-instalación-por-plataforma).
La GUI necesita una sesión X11 o Wayland activa; compilar por SSH no crea una.

### 2. Instalar Rust

Si ya tienes rustup, omite el instalador. El siguiente comando ejecuta el
instalador oficial; revisa su origen antes de usarlo:

```sh
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
. "$HOME/.cargo/env"
rustup --version
```

### 3. Descargar y compilar

Si ya estás en un checkout, omite `git clone` y entra en su carpeta
`rustcommander/`. No confundir la raíz del repositorio con el workspace Cargo.

```sh
git clone https://github.com/alvarova/rustCommander.git RustCommander
cd RustCommander/rustcommander
rustup show active-toolchain
cargo build -p rc-ui --locked
./target/debug/rustcommander --version
```

rustup resuelve la toolchain fijada al entrar en el workspace; acepta su descarga
si se solicita. El último comando debe imprimir la versión sin abrir ventana.

### 4. Abrir con dos carpetas de prueba

Desde `rustcommander/`:

```sh
demo="$(mktemp -d)"
mkdir "$demo/izquierda" "$demo/derecha"
cargo run -p rc-ui --locked -- "$demo/izquierda" "$demo/derecha"
```

Si Wayland falla y tienes una sesión X11 disponible, conserva su `DISPLAY` real:

```sh
env -u WAYLAND_DISPLAY ./target/debug/rustcommander "$demo/izquierda" "$demo/derecha"
```

No fuerces `DISPLAY=:0` si no es el servidor gráfico de tu sesión.

## macOS — paso a paso (aún no validado)

### 1. Instalar herramientas de Apple y Rust

Abre Terminal y ejecuta; espera a que termine el diálogo de instalación de Apple
antes de continuar:

```sh
xcode-select --install
```

Comprueba las herramientas e instala Rust si aún no tienes rustup:

```sh
xcode-select -p
git --version
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
. "$HOME/.cargo/env"
rustup --version
```

Usa una terminal nativa de tu arquitectura. No necesitas Homebrew ni instalar
bibliotecas X11/Wayland: la ventana usa las APIs del sistema.

### 2. Descargar y compilar

```sh
git clone https://github.com/alvarova/rustCommander.git RustCommander
cd RustCommander/rustcommander
rustup show active-toolchain
cargo build -p rc-ui --locked
./target/debug/rustcommander --version
```

### 3. Ejecutar con carpetas de prueba

Desde `rustcommander/`, dentro de una sesión gráfica:

```sh
demo="$(mktemp -d)"
mkdir "$demo/izquierda" "$demo/derecha"
cargo run -p rc-ui --locked -- "$demo/izquierda" "$demo/derecha"
```

Se genera un ejecutable de consola que abre una ventana, no un paquete `.app`.
La apertura externa de archivos usa `open`.

## Windows — paso a paso (aún no validado)

### 1. Preparar las herramientas

1. Instala [Git para Windows](https://git-scm.com/downloads/win).
2. Instala [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/)
   con **Desarrollo para el escritorio con C++**, herramientas MSVC para tu
   arquitectura y Windows SDK. Consulta los
   [requisitos oficiales de MSVC](https://rust-lang.github.io/rustup/installation/windows-msvc.html).
3. Descarga y ejecuta [rustup-init](https://rust-lang.org/tools/install/) para tu
   arquitectura. Elige el host **MSVC**, no GNU.
4. Abre una nueva **PowerShell** para cargar el PATH. Si no encuentra `link.exe`,
   usa **Developer PowerShell for VS** con el entorno C++ configurado.

Para comprobaciones documentales/spec-check que usan symlinks del repositorio,
habilita antes el modo de desarrollador de Windows y el soporte de symlinks en Git.
Esto no es requisito adicional de la GUI; ver [SETUP](Docs/development/SETUP.md).

### 2. Descargar y compilar en PowerShell

```powershell
$env:PATH = "$HOME\.cargo\bin;$env:PATH"
git --version
rustup --version
git clone https://github.com/alvarova/rustCommander.git RustCommander
Set-Location RustCommander\rustcommander
rustup show active-toolchain
cargo build -p rc-ui --locked
.\target\debug\rustcommander.exe --version
```

Si ya tienes el repositorio, omite el clone y entra en su subcarpeta
`rustcommander`. No mezcles comandos de Bash con PowerShell.

### 3. Ejecutar con carpetas de prueba

Desde `rustcommander\`:

```powershell
$demo = Join-Path $env:TEMP ("rustcommander-demo-" + [guid]::NewGuid().ToString())
$izquierda = Join-Path $demo "izquierda"
$derecha = Join-Path $demo "derecha"
New-Item -ItemType Directory -Path $izquierda, $derecha | Out-Null
cargo run -p rc-ui --locked -- "$izquierda" "$derecha"
```

El binario es `target\debug\rustcommander.exe`. La ventana necesita un controlador
gráfico con OpenGL; no se instalan paquetes X11/Wayland en Windows.

## Comprobación, uso y problemas frecuentes

Desde el workspace, `cargo run -p rc-ui --locked -- --version` comprueba el arranque
sin GUI. `cargo test --workspace --locked` ejecuta las pruebas; los gates completos
están en [VERIFICATION](Docs/development/VERIFICATION.md).

**Limitación conocida de macOS/Windows:** el bloqueo de instancia actual consulta
`/proc/<pid>`, propio de Linux. No garantiza instancia única en esas plataformas
y la prueba `instance::tests::second_acquire_sees_the_live_owner` no es portable.
No abrir instancias simultáneas ni interpretar una compilación correcta como
soporte multiplataforma validado.

| Problema | Qué revisar |
|---|---|
| No encuentra `cargo` o `rustup` | Reiniciar terminal; en Unix cargar `. "$HOME/.cargo/env"`; en PowerShell usar el PATH del ejemplo |
| No encuentra `cc`, `clang` o `link.exe` | Instalar el compilador/SDK del apartado de tu plataforma |
| Faltan bibliotecas o no abre ventana en Linux | Instalar los paquetes anteriores y abrir desde una sesión gráfica; revisar `DISPLAY` / `WAYLAND_DISPLAY` |
| Error al descargar Rust/crates | Revisar conexión, proxy y disponibilidad de la toolchain fijada; guardar el error para diagnóstico |
| `--offline` informa de un crate ausente | La primera compilación debe hacerse con red, sin `--offline` |
| Indica otra instancia abierta | Cerrar la instancia anterior; no eliminar locks de procesos vivos |
| Enter no abre un archivo | Revisar asociador por defecto; en Linux comprobar `xdg-open` (`xdg-utils`) |

**Uso básico:** `Tab` cambia de panel, flechas mueven el cursor, `Enter` entra en
carpetas o abre archivos, `F7` crea una carpeta, `F2` recarga, `Shift+F6` renombra,
`Insert`/`Espacio` marca entradas y `F5`/`F6`/`F8` copia/mueve/borra tras
confirmación. Probar las operaciones solo en las carpetas temporales creadas arriba.

Para un binario optimizado, usa `cargo build -p rc-ui --release --locked`; queda en
`target/release/rustcommander` (Windows: `target\release\rustcommander.exe`).
No hay instalador, firma ni empaquetado de distribución en estos pasos.

## Documentación y estructura

El README es la guía inicial; [SETUP](Docs/development/SETUP.md) es la referencia
operativa de dependencias, configuración INI y diagnóstico detallado.

- [Índice documental](Docs/README.md)
- [Estado real y límites de validación](Docs/project/STATUS.md)
- [Arquitectura](Docs/architecture/OVERVIEW.md)
- [Próximas tareas](Docs/project/ROADMAP.md)
- [Contrato funcional](Docs/spec/SPEC.md)
- [Instrucciones para agentes](AGENTS.md)

| Ruta | Contenido |
|---|---|
| `rustcommander/` | Workspace Cargo: `rc-core`, `rc-ui`, `rc-verify` |
| `Docs/` | Documentación canónica y evidencias |
| `analysis` | Alias de compatibilidad hacia `Docs/analysis` |
| `referencia/`, `rea-rust/` | Original y tooling externos, no versionados |
| `Docs/archive/install-rea.html` | Descarga histórica HTML; no es un instalador |
