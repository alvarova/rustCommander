# Bitácora — RustCommander / análisis de Total Commander 11.51 x64

> Archivo histórico: conserva rutas y afirmaciones de su etapa original.
> Consultar el [estado actual](../project/STATUS.md) y la [migración](../development/DOCUMENTATION.md).

Registro cronológico de interacciones, comandos relevantes y hallazgos.
Última actualización: 2026-12-21.

- Objetivo del proyecto: analizar `referencia/TOTALCMD64.EXE` (Total Commander 11.51 x64)
  y avanzar hacia un port en Rust (RustCommander).
- Directorio raíz: `/home/alvarova/Public/00.Personal/RustCommander`
- Binario sujeto: `referencia/TOTALCMD64.EXE`
  SHA-256 `cfb4e7f053f6db82d377831551e4fc7fdb7cde1b9d3e845c7528fe56e1cfd56a`
  (10 583 760 bytes)
- Herramientas instaladas: REA 6.7.0 (compilado), rust-anything 6.3.0,
  rizin 0.9.1, Rust 1.93.1 vía rustup.

---

## 1. Consulta inicial sobre `cargo`

**Interacción (usuario):**
> "estoy tratando de correr REA en este directorio pero no puedo revisar y corregir,
> no dispongo de cargo, es un compilador?"

**Acciones:**
- Revisión de `rea-rust/`: workspace Rust (`Cargo.toml`, `rust-toolchain.toml` → 1.93.1,
  `README.md`), sin `target/`.
- Comprobado: `cargo`, `rustc` y `rea` no estaban instalados.
- Lectura de `install.sh`, `docs/installation.md` y `.github/workflows/release.yml`.

**Hallazgos:**
- `cargo` es el gestor de paquetes/build de Rust; el compilador es `rustc`.
- El README indica que los releases precompilados no requieren toolchain de Rust.
- `install.sh` descarga `rea-rust-x86_64-linux-gnu.tar.gz` desde
  `github.com/nanashili/rea-rust/releases/latest/download/…`, pero ese endpoint
  devolvió **404**.
- La API de GitHub para `nanashili/rea-rust/releases` devolvió `[]`: **no hay
  releases ni tags publicados**; el binario precompilado no existe.

**Decisión (aprobada por el usuario):** instalar rustup a nivel de usuario y
compilar desde fuente.

---

## 2. Instalación de Rust y compilación de REA

**Interacción (usuario):** aprobó "Sí, rustup + build (Recomendado)".

**Acciones:**
- `curl -sSf https://sh.rustup.rs | sh /tmp/rustup-init.sh -y --default-toolchain 1.93.1 --profile minimal --no-modify-path`
- `cargo build --locked --release -p rea` en `rea-rust/` (9m 22s).
- `cargo build --manifest-path ghidra-rust-worker/Cargo.toml --locked --release` (2m 13s).
- Copia de `rea-ghidra-rust-worker` junto a `rea` en `target/release/`.

**Hallazgos:**
- Herramientas del sistema: gcc/g++ 14.2.0, Python 3.12.7, GNU Make 4.3;
  `cmake` ausente.
- rustup 1.29.4; `rustc 1.93.1` y `cargo 1.93.1`.
- Binarios resultantes:
  - `rea-rust/target/release/rea` (62 MB) → `rea --version` = `6.7.0`.
  - `rea-rust/target/release/rea-ghidra-rust-worker` (11 MB).
- `rea doctor`: `ghidra-rust-availability: ok` (provider healthy) tras colocar el worker.
- `rea --verify-installation` y el check `identity` de `rea doctor` fallan a propósito
  desde `target/release`: no es una instalación con manifiesto propio. No afecta el uso.
- Quedan fallos de doctor por herramientas externas opcionales no instaladas
  (jadx, rizin/radare2 en ese momento, etc.).
- `--no-modify-path`: `~/.cargo/bin` no queda en el PATH; hay que exportarlo por shell.

---

## 3. Instalación de rust-anything y triaje del EXE

**Interacción (usuario):**
> "tengo este repo https://github.com/erkamyaman/rust-anything y deje la copia del
> totalcommander en el nivel anterior, instala y comencemos con el proceso de
> analisis del exe para esa app"

**Acciones:**
- Inspección de `../referencia/` (19 MB): `TOTALCMD64.EXE`, `TCMDX32.EXE`,
  `TCMADM64.EXE`, `TCMDX32.EXE`, `TCUNIN64.EXE`, `TcUsbRun.exe`, `NOCLOSE64.EXE`,
  DLLs de plugins (`TC7Z64.DLL`, `TC7Z.SFX`, `TCBIT7Z64.DLL`, `TCLZMA64.DLL`,
  `TCZSTD64.DLL`, `WCMZIP64.DLL`, `WCMICON2.DLL`, `WCMICONS.DLL`, `LIBDEFLATE64.DLL`,
  `BLAKEX64.DLL`, `UNRAR64.DLL`, `TCshareWin10x64.dll`, etc.), `HISTORY.TXT`,
  `TOTALCMD.INC`, `LANGUAGE/WCMD_ESP.*`, `FILTER64/`, manifiesto.
- Descarga y verificación SHA-256 del release `rust-anything v6.3.0`
  (tarball x86_64-unknown-linux-gnu, `5222c9e8…b6b46`) → instalado en
  `~/.local/bin/rust-anything` (`rust-anything 6.3.0`).
- `rust-anything doctor`: OK en node/python3/cc/go/adb; `cargo` reportado
  "missing" porque `~/.cargo/bin` no está en PATH; java/javac 1.8 (<17, opcional).
- Triaje con REA: `rea inspect`, `rea analyze`, `rea search`,
  `rea inspect-pe-resources`, `rea decompile <exe> 0x41a6f0`, `rea xrefs`.
- Lectura de `HISTORY.TXT` y `strings` del binario.

**Hallazgos sobre `TOTALCMD64.EXE`:**

| Campo | Valor |
|---|---|
| Versión | 11.51 (HISTORY.TXT: "19.02.25 Release Total Commander 11.51 official release") |
| Formato | PE32+ GUI x86-64, ImageBase 0x400000 |
| Entry point | 0x41a6f0 |
| Tamaño | 10 583 760 bytes |
| Toolchain | Delphi/Borland (linker 2.51) |
| Secciones | `.text` 0x401000–0xb96a80 (7 953 024), `.data` 0xb97000–0xd5a2ac (1 847 980), `.bss` 299 040, `.CRT`, `.idata` 27 112, `.rsrc` 570 668, `.reloc` 169 832, `.gnu_debuglink` 20 |
| Imports (10 DLL) | advapi32, comctl32, comdlg32, gdi32, imm32, kernel32, ole32, oleaut32, shell32, user32 |
| Exports | ninguno |
| Recursos | 516 recursos (coverage complete, 1042 entradas examinadas); 59 icon groups, 201 iconos, 115 bitmaps, 1376 RT_STRING, 7 diálogos, 1 manifiesto, 6 RCDATA |
| Formularios RCDATA (DFM) | TCALENDARPOPUPFORM, TDUPESELFORM, TFINDDIALOGFORM, THISTORYFORM, TPLUGINSELFORM, TREPLACEDIALOGFORM |
| RTTI | ~270 nombres de clases Delphi `T*` (TTOTAL_CMD, TLister, TMultiRename, TQuickSearch, TFindFile, TDriveSelBox, TProgressDialog, TDLGZIP, TDLGUNZIP, TFileCompForm, TConnect, TChmodForm, TDLG2FILEACTIONMIN…) |
| Firma de debug | `.gnu_debuglink` → `TOTALCMD64.dbg` (no presente en `referencia/`) |
| RT_VERSION | malformado según REA ("LegalCopyright exceeds block extent") |
| Strings UTF-8 (REA) | 8031 |
| Environment | wine 9.0 instalado; DISPLAY=:0 / WAYLAND=wayland-0; Java 1.8; node v22.14.0; npm |

**Limitaciones detectadas en REA:**
- `rea analyze`: `procedure_count = 1` — el worker `ghidra-rust` no hace descubrimiento
  de funciones (solo loader symbols / exports / metadata de entrada). En este Delphi
  sin símbolos solo reconoce `entry0`.
- `rea decompile <exe> 0x41a6f0` funciona por dirección (entry):
  `xRam0000000000d5b0e0 = 0; func_0x00419860(); return;`
  Evidencia `ev_52a9e5c14148ff822113d75dfcb717f14fd44ec160ce795c6099cad7abcaa149`.
- `rea xrefs <exe> 0xb98f00` (string "Total Commander") devuelve `[]`: el pase lineal
  de p-code no resuelve referencias Delphi indirectas.
- `rea decompile <exe> 0x404030` falla con `invalid_request`:
  "selector is outside the frozen function inventory".

**Rol de rust-anything:** es una herramienta de verificación diferencial para ports
Rust contra código fuente (TS/JS, Python, Go, C, Ruby, Java, Kotlin, PHP, C#,
PowerShell, Swift), **no analiza PE nativos**. Se usará cuando exista el port.

**Artefacto:** `analysis/00-triage-totalcmd64.md` (informe de triaje completo).

---

## 4. Instalación de rizin e inventario de funciones ("vamos")

**Interacción (usuario):** "vamos" — continuar con la opción 1: inventario de
funciones (rizin/Ghidra headless) y volcado del call graph.

**Acciones:**
- Sin sudo disponible. `apt` no tiene rizin; radare2 5.5 sólo vía apt.
- Descarga de `rizin-v0.9.1-static-x86_64.tar.xz` (132 MB) desde GitHub Releases;
  extraído y reubicado en `~/.local/opt/rizin/{bin,lib,include,share}`.
- `rizin -e anal.timeout=900 -q -c 'aaa; aflc'` → 11 481 funciones en 67 s.
- Script `analysis/rizin/dump.rz` con `aaa`, `aflj`, `agC json`, `izj`, `iSj`,
  `iij`, `Ps analysis/rizin/totalcmd.rzdb` → corrida 1m 13s.
  (Nota: en rizin 0.9.1 `agCj` no existe; se usa `agC json`. El `q` final dentro
  del script reporta un error de sintaxis inofensivo.)
- Post-proceso con Python: `string_refs.json` (función → strings referenciados)
  y `callers.json` (destino → llamadores).

**Hallazgos del grafo:**

| Métrica | Valor |
|---|---|
| Funciones | 11 481 (`fcn.*` 9 833, `sub.*` thunks de import 738, `reloc.*` 910, `entry0`) |
| Aristas de llamada | 175 769 |
| Funciones con refs a strings | 1 437 (4 505 strings distintas) |
| Strings totales (rizin) | 45 054 |
| Imports | 761 |
| Tamaño mediano / p90 | 165 B / 1 125 B |
| Funciones ≥ 10 KB | 49 |
| Funciones < 64 B | 2 973 |

- Funciones gigantes como `fcn.00b5b990` (7,7 MB, 2 bloques) son artefactos de
  rizin; filtrar por tamaño/bloques.
- Cadena de arranque:
  `entry0 0x41a6f0 -> fcn.00419860 -> {0x419dc0, 0x4198ba, fcn.00404030, fcn.00419760}`.
- **Ancla principal `0x404030`** (3 066 B, 18 callers, 105 callees): función de
  inicialización principal; referencia strings `INSTALLDRIVER`, `REMOVEDRIVER`,
  `FontQuality`, `FontQualityMenu`, `ghisler.default`, `ghisler.defaultmenu`,
  `Total Commander`, `TApplication`, `Window`, `11.51`, `DpiPerScreen`.
- Helpers de runtime más llamados: `0x409cf0` (5 401 callers; refcount de
  AnsiString, patrón `[rcx]-0x10`), `0x410430` (3 703), `0x410030` (3 326),
  `0x412d70` (3 326), `0x410620` (2 795), `0x8fce90` (2 342), `0x431630` (2 007),
  `0x431920` (1 852), `0x410730` (1 757), `0x845aa0` (1 745), `0x929750` (1 234),
  `0x8e11b0` (1 218), `0x929690` (1 216).
- Anclas de módulos por densidad de strings:
  - `0xa102a0` — USB / DLLs SSL (libeay32, libssl, U3_DEVICE_EXEC_PATH)
  - `0xa95bf0` — FTP/FTPS (`ftps://`, `ftpes://`, `ftpis://`)
  - `0x955670` — temas uxtheme (`OpenThemeData`, `DrawThemeBackground`)
  - `0xad3990` — conversor TXT→HTML
  - `0x83a190` — comandos/atajos de usuario (`cm_`, `em_`, `%p%n`)
  - `0x87a980` — parser TIFF
  - `0x78a380` — cifrado (FsInit, FsSetCryptCallback)
  - `0x638bc0` — extensiones/diálogos de archivo (`*.bmp *.jpg…`)
  - `0x527bc0` — detección de versión de Windows
  - `0xaa9b10` — Winsock (ws2_32, wsock32)
  - `0x8533d0` — Variant; `0xa5ae30` — EOL2/BOLML/EOLML (parser de texto/RTF);
    `0x404030` no está en esta lista (tiene 14 strings).

**Limitaciones de rizin:**
- El build estático **no trae descompilador** (`pdc` no existe; `pdg`/rz-ghidra
  tampoco). Solo desensamblado (`pdf`) y grafo.
- `rea decompile` sigue rechazando direcciones fuera de su inventario congelado
  (solo `entry0`).
- Para pseudocódigo de `0x404030`: instalar Java 17+/21 + Ghidra headless, o
  IDA/Hopper, o extender/parchear el worker.

**Artefactos:**
- `analysis/01-function-inventory.md` — informe de esta etapa.
- `analysis/rizin/totalcmd.rzdb` — proyecto rizin (95 MB).
- `analysis/rizin/functions.json`, `callgraph.json`, `strings.json`,
  `string_refs.json`, `callers.json`, `imports.json`, `sections.json`.
- `analysis/rizin/dump.rz`, `aaa.log`, `dump.log`.

---

## 5. Descompilador Ghidra headless + etapa 2 (superficie funcional)

**Interacción (usuario):** "lee el md Bitacora y retoma el proceso de conversion de
totalcommander a rustcomander".

**Acciones:**
- JDK 25 Temurin (`~/.local/opt/jdk-25`, `25.0.5.1+2-LTS`) y Ghidra 12.2
  (`~/.local/opt/ghidra_12.2_PUBLIC`) instalados sin sudo.
  Tarball verificado: SHA-256 `2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67`
  (oficial del release `Ghidra_12.2_build`). Script `analysis/ghidra/scripts/DumpAnchors.java`.
- `analyzeHeadless analysis/ghidra/project TotalCMD -import referencia/TOTALCMD64.EXE
  -postScript DumpAnchors.java -analysisTimeoutPerFile 3600 -max-cpu 4`: en curso
  (el primer intento falló porque el directorio del proyecto no existía; creado y relanzado).
- `analysis/extract_surface.py`: extrae RT_STRING (86 bloques → 1070 entradas),
  6 DFM (parser `TReader` propio con `TValueType`/prefijo `0xF1`), 7 diálogos
  (`DLGTEMPLATE` y `DLGTEMPLATEEX` con DS_SHELLFONT), manifiesto y mapa
  UI→funciones a partir de `string_refs.json`.

**Hallazgos:**
- Los 6 formularios RCDATA son **Lazarus/LCL** (`LCLVersion 0.9.27`), no Delphi VCL:
  `TMyLabel`, `TMyListBox`, `TMySpeedButton`, `TResolutionFix`, `TPage`.
  566 nombres RTTI `T*` en total.
- Manifiesto: `asInvoker`, `dpiAware=true`, comctl v6, `amd64`, sin elevación.
- 1548 strings UTF-16/UTF-8 de `.data`/`.rsrc` tienen al menos una función asociada;
  3658 textos distintos aparecen en `string_refs.json`.
- Nombres tentativos confirmados por strings: `0x404030`=InitApplication,
  `0xa102a0`=binding OpenSSL, `0xa95bf0`=FTP, `0x955670`=uxtheme,
  `0xad3990`=TXT→HTML, `0x83a190`=parser de comandos `cm_`/`em_`,
  `0x87a980`=TIFF, `0x78a380`=API de plugins FS, `0xa5ae30`=tokenizer,
  `0x638bc0`=asociaciones de archivo, `0x527bc0`=versión de Windows,
  `0xaa9b10`=Winsock.
- Parser de diálogos: `descriptor()` descartaba la primera palabra; corregido.
  `DOWNDLGLIST2` queda truncado 4 bytes al final del recurso.

**Artefacto:** `analysis/02-functional-surface.md`,
`analysis/resources/{rt_string,forms,forms_summary,dialogs,ui_strings,string_to_funcs}.json`,
`analysis/resources/dfm/`, `analysis/resources/dialogs/`, `analysis/resources/manifest.xml`.

---

## 6. Pseudocódigo Ghidra y rebanada vertical

**Interacción (usuario):** eligió **eframe/egui** como stack UI y pidió crear el
workspace RustCommander de inmediato ("Crearlo ya").

**Acciones:**
- `DumpAnchors.java` corregido dos veces para Ghidra 12.2: `getNumberOfCallers()`
  no existe; `getCallingFunctions(monitor)`/`getCalledFunctions(monitor)` devuelven
  `Set`, no `Iterator`. Ejecutado sobre el proyecto ya importado con
  `-process TOTALCMD64.EXE -noanalysis` (sin reanalizar, segundos).
- Generados `analysis/ghidra/decompiled_anchors.c` (549 KB, 29 anclas) y
  `analysis/ghidra/ghidra_functions.csv` (11 273 funciones, cabecera
  `address,name,size,callers,callees,signature`).
- Instalada toolchain `stable` 1.100.1 vía rustup (eframe 0.38 exige Rust ≥1.95).
- Creado workspace `rustcommander/` con `rc-core`, `rc-ui` y `rc-verify`;
  `analysis/gen_rt_strings.py` generó 1070 entradas RT_STRING en
  `rc-core/src/rt_strings.rs`.

**Hallazgos de la cadena de arranque:**
- `entry0` → `0x419860` (instala VEH `0x419dc0`, prepara TEB/GS) → `0x404030`
  (inicialización) → `0x419760` (libera globales, `ExitProcess`).
- `0x404030`: `/INSTALLDRIVER` y `/REMOVEDRIVER`, `FontQuality` acotado a
  `[-1,6]`, instancia única con `FindWindowA("TApplication"|"Window",
  "Total Commander")`, versión `"11.51"`, `DpiPerScreen`, tema y
  `ForceDarkModeOptions`/`DarkMode` vía `GetPrivateProfileIntA`; llama a la tabla
  virtual de `TApplication` en `+0x1e8` y `+0x1b0`.
- La ventana principal no usa `CreateWindowExA` directo en esa función: se crea
  vía framework/RTTI (LCL) y los DFM ya inventariados.

**Artefactos:** `analysis/03-vertical-slice.md`, `rustcommander/README.md`,
`rustcommander/crates/{rc-core,rc-ui,rc-verify}/`.

---

## 7. Verificación con rust-anything y cierre de la rebanada

**Interacción (usuario):** aprobó los casos de `spec/` y confirmó que se preservan
los IDs numéricos de RT_STRING para todos los idiomas.

**Acciones:**
- Modo headless añadido a `rustcommander`: `--version`, `--rt-string <id>`,
  `--list <dir>`; permite verificar comportamiento sin abrir la GUI.
- `rustcommander/spec/` creado con `SPEC.md`, `RULES.md` y 2 casos
  (`version`, `rt_string`); `rust-anything spec approve` los aprobó y guardó
  `spec/approved.json`.
- Corregidos `fmt` y dos avisos de clippy (`collapsible_if`, `useless_conversion`).
- `cargo build`, `cargo test -p rc-core` (4 tests), `cargo clippy --all-targets
  -- -D warnings` y `rust-anything spec check`: todo OK.
- `rc-verify doctor` y `rc-verify spec-check` dejaron evidencia en
  `analysis/verification/`.

**Resultado `spec check`:** `rustcommander: done` — 2 de 2 casos aprobados y
passing, fmt/clippy/tests/unsafe/placeholders OK.

**Artefactos:** `rustcommander/spec/`, `analysis/verification/*.md`.

---

## 8. Preview de la GUI y capa de configuración

**Interacción (usuario):** "avanza, cuando se puede hacer un preview?".

**Acciones:**
- Preview ejecutado con `env -u WAYLAND_DISPLAY DISPLAY=:0 ./target/debug/rustcommander
  "$HOME" /tmp`: la ventana `RustCommander 0.1` aparece en X11 (Xwayland).
  Con `WAYLAND_DISPLAY` definido, winit eligió Wayland y no abrió ventana visible.
  Capturas: `/tmp/opencode/rustcommander-preview.png` y `-preview2.png`.
- Corregido el layout de las filas: `egui::Grid` de 2 columnas + `wrap_mode =
  Extend` para que los nombres no se envuelvan y el tamaño quede en su columna.
- Implementado `rc-core/src/config.rs`: INI `[Configuration]` con `FontQuality`,
  `FontQualityMenu` (acotados `[-1, 6]`), `DpiPerScreen` y `DarkMode` (0..2),
  según el pseudocódigo de `0x404030`. `AppState` lo incorpora y el CLI expone
  `--config <ini>` y la variable `RUSTCOMMANDER_CONFIG`.
- `SPEC.md` y `README.md` actualizados; `spec check` sigue en `done`.

**Hallazgos:**
- `agent-desktop` no ve la ventana porque winit/egui no publica AT-SPI; la
  captura se hizo con ImageMagick `import -window <id>` sobre X11.
- GNOME no permite `org.gnome.Shell.Screenshot` y `grim` no tiene
  `wlr-screencopy`, así que la vía fiable es X11 + `import` (con
  `WAYLAND_DISPLAY` sin definir).
- 6 tests en `rc-core`, fmt/clippy limpios, 2/2 casos aprobados.

---

## 9. Tema, instancia única y comandos `cm_*`

**Interacción (usuario):** "continuar".

**Acciones:**
- `cc.egui_ctx.set_theme` aplica `DarkMode`: 0 claro, 1 oscuro, 2 preferencia
  del sistema (verificado con `ThemePreference::System` en egui 0.38).
- `rc-core/src/instance.rs`: bloqueo `create_new` en `$XDG_RUNTIME_DIR` con el
  PID; limpia bloqueos huérfanos comprobando `/proc/<pid>`. Equivale al
  `FindWindowA("TApplication", "Total Commander")` de `0x404030`.
- `rc-core/src/commands.rs`: parser de `cm_*`/`em_*` (`Refresh`, `SwitchPanel`,
  `SelectNext/Previous`, `Open`, `Clear`, `Exit`, desconocidos); `AppState::
  run_command` y la línea de comandos de la GUI los ejecutan con `Intro`.
- Preview con tema: `/tmp/opencode/rustcommander-preview-theme.png`.

**Hallazgos:**
- Segunda instancia: `Ya hay otra instancia de RustCommander
  (bloqueo: /run/user/1000/rustcommander-1000.lock)` y termina sin ventana.
- 10 tests en `rc-core`, fmt/clippy limpios, `spec check` sigue `done` (2/2).

**Artefactos:** `rustcommander/crates/rc-core/src/{commands,instance}.rs`,
`spec/SPEC.md`, `analysis/verification/`.

---

## Estado actual

- ✅ REA compilado y funcionando (`rea-rust/target/release/rea`, 6.7.0).
- ✅ rust-anything 6.3.0 instalado (a la espera del port Rust).
- ✅ Triaje PE de TOTALCMD64.EXE documentado.
- ✅ Rizin instalado; inventario de 11 481 funciones, call graph y mapa de
  referencias a strings generados.
- ✅ JDK 25 + Ghidra 12.2 headless instalados y verificados.
- ✅ Etapa 2: superficie funcional documentada (manifiesto, 6 DFM, 7 diálogos,
  1070 RT_STRING, mapa UI→funciones, nombres tentativos de anclas).
- ✅ Descompilación con pseudocódigo de 29 anclas + inventario de 11 273 funciones.
- ✅ Rebanada vertical documentada (arranque → ventana principal → panel).
- ✅ Workspace RustCommander creado (eframe/egui, `rc-core`/`rc-ui`/`rc-verify`).
- ✅ Workspace compilado: build, 4 tests, fmt y clippy limpios.
- ✅ `rust-anything spec check`: `done` (2/2 casos aprobados).
- ✅ Preview de la GUI verificado (X11) y capa de configuración INI implementada.
- ✅ `DarkMode` aplicado al tema, instancia única y comandos `cm_*` básicos.
- 🔲 Operaciones de archivo (copiar/mover/borrar) y diálogos de búsqueda, plugins y duplicados.

## Comandos frecuentes

```sh
export PATH="$HOME/.cargo/bin:$HOME/.local/bin:$HOME/.local/opt/rizin/bin:$PATH"

# REA
cd /home/alvarova/Public/00.Personal/RustCommander/rea-rust
./target/release/rea analyze ../referencia/TOTALCMD64.EXE --format json
./target/release/rea decompile ../referencia/TOTALCMD64.EXE 0x41a6f0 --format json

# Rizin sobre el proyecto guardado
RZ=~/.local/opt/rizin/bin/rizin
EXE=/home/alvarova/Public/00.Personal/RustCommander/referencia/TOTALCMD64.EXE
P=/home/alvarova/Public/00.Personal/RustCommander/analysis/rizin/totalcmd.rzdb
$RZ -q -p "$P" -c 'pdf @ 0x404030' "$EXE"
$RZ -q -p "$P" -c 'axt @ 0x404030' "$EXE"

# Ghidra headless (JDK 25)
source ~/.local/opt/ghidra-env.sh
analyzeHeadless analysis/ghidra/project TotalCMD \
  -import referencia/TOTALCMD64.EXE \
  -scriptPath analysis/ghidra/scripts -postScript DumpAnchors.java \
  -analysisTimeoutPerFile 3600 -max-cpu 4

# Reextraer superficie funcional (requiere /tmp/opencode/resources.json de iRj)
python3 analysis/extract_surface.py

# rust-anything
rust-anything doctor
```
