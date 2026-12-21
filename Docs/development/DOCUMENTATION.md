# Convenciones documentales y migración

## Estructura canónica

| Ruta | Tipo y mantenimiento |
|---|---|
| `Docs/project/` | Estado y backlog; actualizar al cerrar tareas |
| `Docs/architecture/` | Arquitectura implementada, no aspiracional |
| `Docs/spec/` | Contrato esperado y reglas |
| `Docs/development/` | Setup, flujo IA, validación y plantillas |
| `Docs/decisions/` | ADR numerados con estado explícito |
| `Docs/analysis/` | Evidencia y herramientas de análisis del original |
| `Docs/archive/` | Documentos retirados, marcados como históricos |

## Reglas

- Español para documentación nueva; conservar textos de evidencia sin traducciones silenciosas.
- Enlaces relativos al archivo; rutas de comandos relativas a raíz Git salvo aviso.
- Un tema tiene una fuente canónica. README y AGENTS son entradas, no copias extensas.
- Estado con fecha y procedencia; separar intención, implementación y verificación.
- No editar evidencia generada para hacerla pasar por evidencia actual.
- Documentación de dependencias externas sigue en sus repositorios; no copiar `rea-rust/docs/`.
- No versionar secretos, `target`, proyectos Ghidra ni bases/inventarios pesados.

## Mapa de migración (2026-12-21)

| Ubicación anterior | Canónica actual | Compatibilidad |
|---|---|---|
| `analysis/` | `Docs/analysis/` | Symlink raíz para rutas históricas y herramientas locales |
| `rustcommander/README.md` extenso | `Docs/archive/workspace-readme-initial.md` | README del workspace ahora apunta al índice |
| `rustcommander/spec/SPEC.md` | `Docs/spec/SPEC.md` | Symlink conservado para rust-anything |
| `rustcommander/spec/RULES.md` | `Docs/spec/RULES.md` | Symlink conservado para rust-anything |
| `install-rea.sh` (HTML) | `Docs/archive/install-rea.html` | Sin alias ejecutable; no era un script válido |
| Instrucciones IA | `AGENTS.md` raíz | `CLAUDE.md` es symlink al mismo archivo |

`rustcommander/spec/cases/` y `approved.json` permanecen como datos operativos.
Los scripts de análisis y `rc-verify` usan rutas nuevas. Los reportes históricos
mantienen rutas antiguas deliberadamente y llevan aviso. Los symlinks requieren
checkout con soporte de enlaces simbólicos; no retirar sin migrar consumidores.

## Validar un cambio documental

- Ejecutar `python3 Docs/development/check_docs.py`.
- Revisar `git diff --stat`, enlaces y archivos ignorados.
- No ejecutar extractores PE ni regenerar evidencia para validar solo una mudanza.
- Si se cambia un consumidor de rutas, compilarlo o probarlo de forma acotada.
