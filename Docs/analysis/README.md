# Análisis y evidencia del original

Este directorio contiene conocimiento histórico sobre Total Commander 11.51 x64.
No confundir el inventario de análisis con funcionalidades implementadas en RustCommander.
Estado actual: [STATUS](../project/STATUS.md).

## Recorrido

1. [Triaje](00-triage-totalcmd64.md).
2. [Inventario de funciones](01-function-inventory.md).
3. [Superficie funcional](02-functional-surface.md).
4. [Rebanada vertical](03-vertical-slice.md).
5. [Bitácora](BITACORA.md): cronología y decisiones originales.

## Artefactos

- [Atajos de teclado de Total Commander 11.51](shortcuts.md): tablas de referencia y cobertura real en el port.
- [RT_STRING](resources/rt_string.json), [formularios](resources/forms_summary.json),
  [diálogos](resources/dialogs.json) y [manifiesto](resources/manifest.xml).
- [Anclas descompiladas](ghidra/decompiled_anchors.c) e [inventario Ghidra](ghidra/ghidra_functions.csv).
- [Verificación histórica](verification/README.md).
- Scripts: [extracción](extract_surface.py), [generación Rust](gen_rt_strings.py),
  [Ghidra](ghidra/scripts/DumpAnchors.java) y [rizin](rizin/dump.rz).

## Reproducibilidad y límites

- Extracción requiere `referencia/TOTALCMD64.EXE` local (no versionado) y
  `/tmp/opencode/resources.json`, producido previamente por `iRj` de rizin.
- Inventarios grandes, base rizin y proyecto Ghidra están ignorados: un checkout no los trae.
- `gen_rt_strings.py` solo necesita el JSON versionado; ejecutarlo desde raíz como en SETUP.
- El script Java conserva una ruta absoluta de este entorno; adaptarla antes de usar otro checkout.
- Para Ghidra/rizin avanzados consultar bitácora, adaptando rutas con [mapa de migración](../development/DOCUMENTATION.md).
- No ejecutar instaladores ni herramientas externas por el solo hecho de leer estos documentos.
