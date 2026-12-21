# ADR-0001 — Conocimiento canónico en Docs

Fecha: 2026-12-21

Estado: aceptada para la reorganización solicitada por el usuario.

## Contexto

Conocimiento disperso entre analysis, README y spec; documentación histórica presentada
como estado vigente. El usuario pidió concentrar documentos en Docs y una entrada IA raíz.

## Decisión

- `Docs/` centraliza documentos y elementos de conocimiento.
- `AGENTS.md` raíz breve enlaza a contexto, comandos y normas; `CLAUDE.md` comparte contenido por symlink.
- Conservar `analysis` como alias a Docs/analysis y SPEC/RULES como aliases desde workspace.
- Mantener casos y aprobaciones de rust-anything en la ubicación operativa existente.
- Separar estado actual, contrato esperado y evidencia histórica; conservar el historial.

## Alternativas consideradas

- Duplicar documentos: descartado por divergencia de fuentes.
- Mover spec completo: descartado para no alterar descubrimiento de casos de la herramienta.
- Eliminar rutas anteriores: descartado por consumidores locales e informes históricos.

## Consecuencias

Conocimiento navegable con contexto progresivo. Symlinks requieren soporte del filesystem;
los consumidores de rutas nuevas se validan sin volver a analizar el binario original.
No se resuelven fallos funcionales ni de compilación de la aplicación en este cambio.
