# Base de conocimiento de RustCommander

## Lectura inicial para personas y agentes

1. [STATUS: estado real y bloqueantes](project/STATUS.md).
2. [Arquitectura y mapa del código](architecture/OVERVIEW.md).
3. [ROADMAP: tareas priorizadas](project/ROADMAP.md).
4. [Flujo de desarrollo con IA](development/AI-WORKFLOW.md).
5. [Setup](development/SETUP.md) y [verificación](development/VERIFICATION.md).

## Catálogo

| Área | Fuente canónica |
|---|---|
| Instrucciones IA | [AGENTS.md raíz](../AGENTS.md) |
| Comportamiento esperado | [SPEC](spec/SPEC.md), [RULES](spec/RULES.md) |
| Diseño visual | [Referencia y tema](design/README.md) |
| Decisiones | [Índice ADR](decisions/README.md) |
| Mantenimiento documental | [Convenciones y migración](development/DOCUMENTATION.md) |
| Tareas y handoff | [Plantillas](development/TEMPLATES.md) |
| Análisis del original | [Índice de análisis](analysis/README.md) |
| Historia de sesiones | [Bitácora histórica](analysis/BITACORA.md) |
| Evidencia histórica | [Verificación](analysis/verification/README.md) |
| Archivo | [Índice del archivo](archive/README.md) |

## Autoridad y límites

- El código describe lo implementado; la especificación describe el contrato esperado.
- STATUS registra qué se verificó y qué falla; no reemplaza una ejecución actual.
- Informes, bitácora y archivo conservan contexto histórico: no certifican estado actual.
- Ante discrepancias, registrar la diferencia con evidencia; no asumir paridad con el original.
- `Docs` respeta mayúscula inicial: las rutas en Linux son sensibles a mayúsculas.
