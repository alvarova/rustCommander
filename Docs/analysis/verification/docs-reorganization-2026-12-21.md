# Verificación de reorganización documental — 2026-12-21

Base: `cb66447` más cambios de organización sin commit. No certifica la aplicación completa.

## Comprobaciones ejecutadas

| Comando / comprobación | Resultado |
|---|---|
| `python3 Docs/development/check_docs.py` desde raíz | OK: 19 documentos, 83 enlaces locales y 4 aliases |
| Parseo AST de los dos scripts de análisis y check_docs.py | OK, sintaxis Python válida |
| `python3 Docs/analysis/gen_rt_strings.py` | 1070 entradas generadas |
| `rustfmt +1.100.1 --edition 2024 rustcommander/crates/rc-core/src/rt_strings.rs` | OK; diff solo modifica dos comentarios de procedencia |
| `cargo check -p rc-verify --locked` desde rustcommander | OK |
| Comparación contra HEAD de los 43 archivos de analysis | Todos presentes: 34 byte a byte, 9 con avisos/rutas adaptados |
| Comparación de install-rea.sh contra archivo HTML trasladado | Idéntico byte a byte |
| `git check-ignore` para proyectos Ghidra, inventarios, base rizin y target | Exclusiones conservadas |
| `git diff --check` acotado a entradas y fuentes modificadas | OK |

## Límites

- No se ejecutaron extractores PE ni Ghidra; necesitan entradas locales externas.
- No se volvieron a ejecutar build/tests completos ni GUI: los bloqueantes anteriores
  están documentados en [STATUS](../../project/STATUS.md) y no se corrigieron aquí.
- Los avisos de whitespace de artefactos históricos se conservan; no se reformateó evidencia.
- Los enlaces externos y rutas escritas en prosa histórica no forman parte del checker.
