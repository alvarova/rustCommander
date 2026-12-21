# Triaje inicial — TOTALCMD64.EXE (Total Commander 11.51 x64)

> Archivo histórico: conserva rutas y afirmaciones de su etapa original.
> Consultar el [estado actual](../project/STATUS.md) y la [migración](../development/DOCUMENTATION.md).

Fecha: 2026-12-21
Herramientas: REA 6.7.0 (Ghidra Rust worker 2.1.0), objdump, GNU strings.

## Sujeto

| Campo | Valor |
|---|---|
| Archivo | `referencia/TOTALCMD64.EXE` |
| SHA-256 | `cfb4e7f053f6db82d377831551e4fc7fdb7cde1b9d3e845c7528fe56e1cfd56a` |
| Tamaño | 10 583 760 bytes (10.1 MiB) |
| Formato | PE32+ (PE32+ executable GUI, x86-64) |
| Subsistema | Windows GUI (2) |
| ImageBase | 0x400000 |
| Entry point | 0x41a6f0 |
| Linker | Major 2, Minor 51 (cadena de herramientas Delphi/Borland) |
| Versión | 11.51 (HISTORY.TXT: "19.02.25 Release Total Commander 11.51 official release"; strings `11.51`) |
| Firma debug | sección `.gnu_debuglink` apunta a `TOTALCMD64.dbg` (no presente en `referencia/`) |
| Exportaciones | ninguna (EXE GUI) |

Evidencia REA: `ev_43a20ba95a6a855d98e1fd72052744977432fe2f4974cebc7d85c2ea903163d6`.

## Secciones

| Nombre | Rango | Tamaño |
|---|---|---|
| .text | 0x401000–0xb96a80 | 7 953 024 |
| .data | 0xb97000–0xd5a2ac | 1 847 980 |
| .bss | 0xd5b000–0xda4020 | 299 040 |
| .CRT | 0xda5000–0xda5008 | 8 |
| .idata | 0xda6000–0xdac9e8 | 27 112 |
| .rsrc | 0xdad000–0xe3852c | 570 668 |
| .reloc | 0xe39000–0xe62768 | 169 832 |
| .gnu_debuglink | 0xe63000–0xe63014 | 20 |

## Importaciones (10 DLL)

`advapi32.dll`, `comctl32.dll`, `comdlg32.dll`, `gdi32.dll`, `imm32.dll`,
`kernel32.dll`, `ole32.dll`, `oleaut32.dll`, `shell32.dll`, `user32.dll`

## Recursos PE

516 recursos, 527 directorios; `coverage: complete` (1042 entradas examination).

- 59 icon groups, 201 iconos, 115 bitmaps
- 1376 recursos RT_STRING (textos de UI en UTF-16LE)
- 7 plantillas de diálogo, 1 manifiesto (asInvoker? ver manifiesto)
- 6 RCDATA con nombres de formularios Delphi:
  `TCALENDARPOPUPFORM`, `TDUPESELFORM`, `TFINDDIALOGFORM`,
  `THISTORYFORM`, `TPLUGINSELFORM`, `TREPLACEDIALOGFORM`
- `RT_VERSION` malformado para REA ("value for LegalCopyright exceeds block extent")

## Huella Delphi

- Nombres de clases RTTI visibles en strings UTF-8: ~270 (TApplication,
  TTOTAL_CMD, TLister, TMultiRename, TFindFile, TDriveSelBox, TProgressDialog,
  TQuickSearch, TDLGZIP, TDLGUNZIP, TFileCompForm, TConnect, TChmodForm, etc.).
- 286 nombres con forma `T...` en el inventario de strings de REA.
- No quedan nombres de unidades `.pas` ni símbolos de funciones.

## Salida de REA (estado actual)

- `rea analyze` / `rea inspect` OK: 8 secciones, 8031 strings UTF-8, `procedure_count = 1`.
- **Limitación clave**: el inventario del worker `ghidra-rust` no hace descubrimiento
  de funciones (solo loader/símbolos guardados). En este Delphi sin símbolos solo
  reconoce la entrada (0x41a6f0).
- `rea decompile <exe> 0x41a6f0` funciona por dirección:
  ```c
  void func_0x0041a6f0(void) {
    xRam0000000000d5b0e0 = 0;
    func_0x00419860();
    return;
  }
  ```
  Evidencia: `ev_52a9e5c14148ff822113d75dfcb717f14fd44ec160ce795c6099cad7abcaa149`.
- `rea xrefs` a una dirección de string devuelve `[]` (el pase lineal de
  p-code no resuelve referencias Delphi indirectas). Limitación esperada y documentada.

## Consecuencias para el plan

1. Hace falta recuperar inventario de funciones/call graph con una herramienta con
   análisis nativo (Ghidra headless con Java 17+/21, radare2/rizin, o IDA/Hopper),
   o alimentar direcciones a `rea decompile` a partir de un barrido de `call`.
2. El binario es Delphi 11.51 x64 con RTTI: se pueden recuperar nombres de clases,
   métodos publicados y formularios (DFM) como anclas de análisis.
3. `rust-anything` NO analiza PE nativos; es para verificar un port Rust contra el
   original a nivel de código fuente (TS/JS, Python, Go, C, Ruby, Java, C#, PHP,
   Kotlin, PowerShell, Swift). Se usará cuando exista el port RustCommander.
4. `wine 9.0` está instalado y hay sesión gráfica (`DISPLAY=:0`), así que más
   adelante se puede ejecutar el original para captura dinámica (con cautela,
   es una app GUI real del usuario).

## Siguientes pasos propuestos

- [ ] Decidir fuente del inventario de funciones (instalar Ghidra/rizin o barrido propio con REA).
- [ ] Extraer manifiesto y DFM (formularios) como inventario funcional.
- [ ] Construir lista de strings UTF-16 de UI (1376 RT_STRING + `.data`) por módulo/función.
- [ ] Primer objetivo de análisis vertical: arranque → ventana principal → panel de archivos.
- [ ] Scafold del proyecto RustCommander (workspace Rust) y enganche con rust-anything.
