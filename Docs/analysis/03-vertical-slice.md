# Rebanada vertical: arranque → ventana principal → panel de archivos (etapa 3)

> Archivo histórico: conserva rutas y afirmaciones de su etapa original.
> Consultar el [estado actual](../project/STATUS.md) y la [migración](../development/DOCUMENTATION.md).

Fecha: 2026-12-21
Fuentes: `analysis/ghidra/decompiled_anchors.c` (Ghidra 12.2, JDK 25),
`analysis/ghidra/ghidra_functions.csv`, `02-functional-surface.md`.

## 1. Inventario Ghidra vs rizin

| Métrica | Ghidra 12.2 | rizin 0.9.1 |
|---|---|---|
| Funciones | 11 273 | 11 481 |
| Anclas descompiladas | 29 | — (solo `pdf`) |
| Tiempo de análisis | 291 s | 67 s |

Ghidra resuelve llamadas y firmas de imports (p. ej. `USER32.DLL::CreateWindowExA`)
y produce C legible; rizin aportó el barrido rápido y el grafo. Difieren en ~200
funciones por heurísticas distintas: usar Ghidra como verdad para la rebanada.

## 2. Cadena de arranque (pseudocódigo)

```
entry0 0x41a6f0
  DAT_00d5b0e0 = 0
  -> 0x419860            (126 B)
       AddVectoredExceptionHandler -> 0x419dc0 (27 B, handler en 0x419ac0)
       DAT_00b99320 = 0; configura TEB/GS y stack de exceptions
       -> 0x404030        (3066 B, 1 caller, 45 callees)   ANCLA DE INICIALIZACIÓN
       -> 0x419760        (251 B)
            si flag -> 0x419e00; libera 5 cadenas globales vía 0x416b20
            -> 0x419de0; ExitProcess(DAT_00d5b0c0)
```

`0x419860` equivale al *runtime start* de Delphi/Lazarus: instala el manejador
vectorizado de excepciones, prepara el entorno de hilos y llama a la inicialización
de la aplicación antes de delegar el cierre a `0x419760`.

## 3. `0x404030` — inicialización de la aplicación

Secuencia observada en el pseudocódigo (con nombres Ghidra):

1. `FUN_004121e0()` — runtime inicial (heap / RTL).
2. `FUN_00410030` + `FUN_00412d70` — lee la línea de comandos del proceso.
3. Parámetros `/INSTALLDRIVER` y `/REMOVEDRIVER` (`FUN_0040a820`,
   `FUN_0046ce60`, `FUN_0040a4f0`); activan `MessageBeep` y `FUN_00412670`.
4. `GetStartupInfoA`, `GetCurrentThreadId`, guardado de `DAT_00d5b0c0`.
5. Configuración: `FontQuality` y `FontQualityMenu`, acotados a `[-1, 6]`,
   con `ghisler.default` / `ghisler.defaultmenu` como fuentes.
6. **Instancia única**: `FindWindowA("TApplication", "Total Commander")` y, si
   falla, `FindWindowA("Window", "Total Commander")`. Si existe otra instancia,
   `FUN_004b6770` le reenvía el comando y esta termina.
7. `FUN_004758d0("11.51", 0xdf)` — registro/versión.
8. Configuración de DPI (`DpiPerScreen`), tema (`FUN_0047d160`, `FUN_004b7e80`,
   `FUN_004bc160`) y modo oscuro (`ForceDarkModeOptions`, `DarkMode`,
   `GetPrivateProfileIntA` con valores 0..5).
9. Llamadas por tabla virtual sobre `DAT_00ba0bf0` (objeto `TApplication`):
   desplazamientos `+0x1e8` y `+0x1b0` para inicializar y fijar el título
   `"Total Commander"`.
10. `FUN_00412650()` al finalizar.

Conclusión: la "ventana principal" no se crea con un `CreateWindowExA` directo en
esta función: se construye a través del framework de clases (RTTI/LCL) y de los
DFM ya documentados. El panel de archivos es un componente dentro de esa
jerarquía `TTOTAL_CMD`.

## 4. Mapa a RustCommander

| Original | RustCommander |
|---|---|
| `entry0 → 0x419860 → 0x404030 → 0x419760` | `main()` → `eframe::run_native` → `CommanderApp::ui` |
| Manejador VEH (`0x419dc0`) | Pendiente: `std::panic::set_hook` equivalente |
| Instancia única (`FindWindowA`) | Pendiente: archivo de bloqueo / IPC |
| Línea de comandos (`/INSTALLDRIVER`, `/REMOVEDRIVER`) | `std::env::args` en `main.rs`; solo rutas iniciales por ahora |
| `TApplication` + DFM `TTOTAL_CMD` | `eframe::App` + `AppState` con dos `PanelState` |
| `FontQuality`, `DpiPerScreen`, `DarkMode` | Pendiente: capa de configuración INI |
| Panel de archivos | `rc_core::PanelState` / `rc_ui::panel::draw` (sort, selección, doble clic, `<DIR>`) |
| RT_STRING (1070 textos) | `rc_core::rt_strings`, generado desde el EXE |

## 5. Estado de la rebanada

Implementado en `../rustcommander/`:

- ✅ `rc-core`: modelos `Entry`, `PanelState`, `AppState`, tabla RT_STRING, anclas.
- ✅ `rc-ui`: menú, dos paneles, orden por columna, selección, navegación con
  doble clic/Intro, línea de comandos y barra de estado; atajos `Tab`, `↑/↓`, `F5`.
- ✅ `rc-verify`: wrapper de `rust-anything` con salida a `analysis/verification/`.
- 🔲 Configuración INI, instancia única, atajos `cm_*`/`em_*`, operaciones
  de archivo y diálogos (buscar/reemplazar, plugins, duplicados).

## 6. Notas de verificación

`rust-anything` no analiza PE nativo: su rol empieza cuando exista código fuente
Rust que contradiga un caso observado. La estrategia es fijar casos observables
de la UI (orden, navegación, texto de RT_STRING) y usar `rc-verify` para dejar
evidencia de `spec check`/`map` a medida que se portan unidades.
