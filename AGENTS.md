# Instrucciones para agentes

## Entrada y contexto
- Leer [índice](Docs/README.md), [estado](Docs/project/STATUS.md) y [tareas](Docs/project/ROADMAP.md).
- Seguir [flujo IA](Docs/development/AI-WORKFLOW.md) y [arquitectura](Docs/architecture/OVERVIEW.md).
- Consultar [contrato](Docs/spec/SPEC.md) y [reglas](Docs/spec/RULES.md) antes de cambiar comportamiento.

## Gestor y comandos acotados
- Cargo; workspace en `rustcommander/`, toolchain fijada en `rust-toolchain.toml`.
- Ejecutar desde `rustcommander/`; setup en [desarrollo](Docs/development/SETUP.md).

| Objetivo | Comando |
|---|---|
| Dominio | `cargo check -p rc-core --locked` |
| Prueba filtrada | `cargo test -p rc-core --locked <filtro>` |
| Verificador | `cargo check -p rc-verify --locked` |
| GUI | `cargo check -p rc-ui --locked` |
| Lint de crate | `cargo clippy -p rc-core --all-targets --locked -- -D warnings` |

- Cargo no ofrece tests por archivo; filtrar por módulo/nombre. Gates completos en [verificación](Docs/development/VERIFICATION.md).

## Convenciones y límites
- `Docs/` es la fuente canónica de conocimiento; actualizar enlaces al mover archivos.
- `analysis` y los Markdown en `rustcommander/spec/` son aliases; ver [mapa documental](Docs/development/DOCUMENTATION.md).
- Dominio sin GUI en `rc-core`; presentación en `rc-ui`; evidencia en `rc-verify`.
- No editar a mano `rt_strings.rs`; regenerar con `python3 Docs/analysis/gen_rt_strings.py` y aplicar rustfmt.
- No modificar `referencia/` ni `rea-rust/` salvo pedido explícito.
- Operaciones destructivas: solo fixtures temporales; no datos reales. Leer riesgos en STATUS.
- No presentar evidencia histórica o un binario viejo como validación del código actual.
- No añadir dependencias, ampliar alcance ni cambiar contratos sin justificarlo en la tarea.

## Cierre y documentación
- Registrar comandos y resultados reales, pendientes y riesgos; usar [plantillas](Docs/development/TEMPLATES.md).
- Actualizar STATUS y ROADMAP cuando cambie el estado; ADR para decisiones duraderas.
- No crear commits ni hacer push sin solicitud del usuario.

## Atribución de commits
- Commits con aportes de IA: incluir `Co-Authored-By` con identidad real del agente.
- Para Codex: `Co-Authored-By: OpenAI Codex <noreply@openai.com>`.
