# RustCommander

Prototipo de administrador de archivos en Rust, basado en el comportamiento
observable de Total Commander 11.51 x64.

**Estado:** prototipo v0.1.0; existen bloqueantes de compilación y riesgos en
operaciones de archivo. No usar con datos importantes. Ver [estado actual](Docs/project/STATUS.md).

## Puntos de entrada

- [Documentación y conocimiento](Docs/README.md)
- [Instrucciones para agentes IA](AGENTS.md)
- [Preparar el entorno](Docs/development/SETUP.md)
- [Arquitectura](Docs/architecture/OVERVIEW.md)
- [Próximas tareas](Docs/project/ROADMAP.md)
- [Contrato funcional](Docs/spec/SPEC.md)

## Estructura

| Ruta | Contenido |
|---|---|
| `rustcommander/` | Workspace Cargo: `rc-core`, `rc-ui`, `rc-verify` |
| `Docs/` | Documentación, conocimiento, recursos y evidencias |
| `analysis` | Alias de compatibilidad hacia `Docs/analysis` |
| `referencia/`, `rea-rust/` | Original y tooling externos, no versionados |
| `Docs/archive/install-rea.html` | Descarga histórica HTML; no es un instalador |

El repositorio no incluye compilaciones ni bases pesadas de análisis.
El primer snapshot es `cb66447`; esta organización no corrige la aplicación.
