# Inventario de funciones — TOTALCMD64.EXE (etapa 1)

> Archivo histórico: conserva rutas y afirmaciones de su etapa original.
> Consultar el [estado actual](../project/STATUS.md) y la [migración](../development/DOCUMENTATION.md).

Fecha: 2026-12-21
Sujeto: `referencia/TOTALCMD64.EXE` (SHA-256 `cfb4e7f0…cfd56a`)

## Herramienta

- Rizin 0.9.1 static x86_64 instalado en `~/.local/opt/rizin/bin/` (sin sudo).
- Proyecto guardado: `analysis/rizin/totalcmd.rzdb` (95 MB) con las 11 481 funciones ya definidas.
- Regenerar todo: `~/.local/opt/rizin/bin/rizin -q -i analysis/rizin/dump.rz referencia/TOTALCMD64.EXE` (~70 s).

### Cómo consultar el proyecto

```sh
RZ=~/.local/opt/rizin/bin/rizin
EXE=referencia/TOTALCMD64.EXE
P=analysis/rizin/totalcmd.rzdb
$RZ -q -p $P -c 'afl @ 0x404030'   $EXE   # datos de una función
$RZ -q -p $P -c 'pdf @ 0x404030'   $EXE   # desensamblado
$RZ -q -p $P -c 'axt @ 0x404030'   $EXE   # quién la llama
$RZ -q -p $P -c 'axf @ 0x404030'   $EXE   # a qué llama
```

## Métricas del inventario

| Métrica | Valor |
|---|---|
| Funciones | 11 481 (9 833 `fcn.*`, 738 thunks de import `sub.*`, 910 `reloc.*`, + `entry0`) |
| Aristas de llamada | 175 769 |
| Funciones con referencias a strings | 1 437 (4 505 strings distintas referenciadas) |
| Tamaño mediano | 165 bytes |
| Tamaño p90 | 1 125 bytes |
| Funciones ≥ 10 KB | 49 |
| Funciones < 64 bytes | 2 973 (thunks/helpers) |

Advertencia: rizin marca como "función" algunas regiones gigantes (p. ej. `fcn.00b5b990`,
7,7 MB, 2 bloques) que son artefactos de análisis; usar `size` y `nbbs` para filtrarlos.

## Cadena de arranque

```
entry0 (0x41a6f0) -> fcn.00419860 (126 B, 4 llamadas)
   -> fcn.00419dc0   (27 B)   [InitExe / Época Delphi]
   -> 0x4198ba                 [sin función: thunk/retorno?]
   -> fcn.00404030   (3 066 B, 18 callers, 105 callees)   <-- ANCLA PRINCIPAL
   -> fcn.00419760   (253 B)
```

### Ancla `0x404030`

Función de inicialización principal (probable `WinMain`/`InitApplication` de Delphi):
contiene referencias directas a los strings:

`INSTALLDRIVER`, `REMOVEDRIVER`, `FontQuality`, `FontQualityMenu`,
`ghisler.default`, `ghisler.defaultmenu`, `Total Commander`, `TApplication`,
`Window`, `11.51`, `DpiPerScreen`, `Total Commander`.

También coincide con la entrada que antes REA no podía seleccionar, y es el punto
de partida natural para reconstruir la superficia de arranque y configuración.

## Helpers de runtime más llamados (call graph)

| Dirección | Callers | Nota |
|---|---|---|
| `0x409cf0` | 5 401 | helper de AnsiString/refcount (`[rcx] - 0x10`, `_LStr*`) |
| `0x410430` | 3 703 | runtime Delphi |
| `0x410030` | 3 326 | runtime Delphi |
| `0x412d70` | 3 326 | runtime Delphi |
| `0x410620` | 2 795 | runtime Delphi |
| `0x8fce90` | 2 342 | a clasificar |
| `0x431630` | 2 007 | runtime Delphi |
| `0x431920` | 1 852 | runtime Delphi |
| `0x410730` | 1 757 | runtime Delphi |
| `0x845aa0` | 1 745 | a clasificar |
| `0x929750` | 1 234 | a clasificar |
| `0x8e11b0` | 1 218 | a clasificar |
| `0x929690` | 1 216 | a clasificar |

Los helpers de runtime concentran las llamadas; las funciones de dominio de
Total Commander están en el resto del grafo.

## Funciones con más referencias a strings (anclas de módulos)

| Función | Tamaño | Strings | Módulo probable (por strings) |
|---|---|---|---|
| `0xa102a0` | 4 368 | 84 | USB / DLLs SSL (libeay32, libssl, U3_DEVICE_EXEC_PATH) |
| `0xa95bf0` | 24 782 | 82 | FTP/FTPS (ftps://, ftpes://, ftpis://) |
| `0x955670` | 2 056 | 74 | temas uxtheme (OpenThemeData, DrawThemeBackground) |
| `0xad3990` | 9 032 | 65 | conversor TXT→HTML (<!--, <style, <body) |
| `0x83a190` | 38 642 | 60 | comandos/atajos de usuario (`cm_`, `em_`, `%p%n`) |
| `0x8533d0` | 3 039 | 56 | variantes (`Variant`) |
| `0x87a980` | 11 008 | 50 | parser TIFF (PhotometricInterpretation, StripOffsets…) |
| `0x78a380` | 1 678 | 46 | cifrado/temas (FsInit, FsSetCryptCallback) |
| `0xa5ae30` | 2 288 | 46 | editor/parser RTF o similar (EOL2, BOLML, EOLML) |
| `0x638bc0` | 34 342 | 44 | extensiones/diálogos de archivos (`*.bmp *.jpg…`) |
| `0x527bc0` | 2 525 | 41 | detección de versión de Windows |
| `0xaa9b10` | 1 836 | 41 | Winsock (ws2_32, wsock32) |

## Datos clave para las siguientes etapas

- `analysis/rizin/functions.json` — inventario completo (offset, tamaño, bloques, callrefs, datarefs).
- `analysis/rizin/callgraph.json` — grafo de llamadas global (`agC json`).
- `analysis/rizin/strings.json` — 45 054 strings de rizin.
- `analysis/rizin/string_refs.json` — función → strings referenciados.
- `analysis/rizin/callers.json` — destino → llamadores.

## Limitaciones / decisiones pendientes

1. **Descompilador**: el rizin estático no incluye `pdc`/`pdg`; `rea decompile` rechaza
   direcciones fuera de su inventario congelado (solo `entry0`), porque el worker
   `ghidra-rust` no hace descubrimiento de funciones.
   Para pseudocódigo real de `0x404030` y demás: instalar Java 17+/21 y Ghidra headless,
   o usar IDA/Hopper. Rizin da `pdf` (desensamblado) y grafo mientras tanto.
2. Rizin es heurístico: puede haber funciones sin detectar o solapadas; validar
   anclas con strings cruzados.
3. REA sigue siendo útil para: evidencia de formato/PE, strings UTF-8, y
   desensamblado/pseudocódigo de `entry0`.

## Siguiente etapa propuesta (etapa 2 — superficie funcional)

- Parsear manifiesto completo y DFM (los 6 RCDATA + 7 diálogos).
- Extraer los 1 376 RT_STRING (UTF-16LE) y strings UTF-16 de `.data` con su dirección
  para mapear UI → funciones.
- Asignar nombres tentativos a las anclas (`0x404030` = InitApplication, etc.) y armar
  un mapa de módulos (FTP, archivo, UI, plugins, compresión).
