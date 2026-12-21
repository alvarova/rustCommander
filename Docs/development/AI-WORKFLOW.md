# Flujo de desarrollo con IA

## 1. Recuperar contexto

- Leer [AGENTS](../../AGENTS.md), [STATUS](../project/STATUS.md) y [ROADMAP](../project/ROADMAP.md).
- Revisar `git status --short`; preservar cambios ajenos.
- Consultar arquitectura y contrato según el área; leer análisis histórico solo cuando aporte evidencia.

## 2. Acotar una unidad

- Elegir un ID de tarea o definir uno nuevo en ROADMAP.
- Escribir objetivo, no objetivos, archivos y criterios con [plantilla](TEMPLATES.md).
- Separar observado, inferido y propuesto. No afirmar paridad con Total Commander sin comparación.
- Ante ambigüedad que cambie comportamiento o destruya datos, pedir decisión al usuario.

## 3. Implementar y verificar

- Cambios pequeños por capa; evitar refactor ajeno a la tarea.
- Skills específicas cuando correspondan; no cargar catálogos enteros como contexto permanente.
- Decisiones duraderas: [ADR](../decisions/README.md), distinguiendo propuesta de aceptada.
- Pruebas acotadas primero y gates completos al cerrar; registrar bloqueos preexistentes.
- Datos reales prohibidos en operaciones destructivas de prueba.

## 4. Cerrar y transferir

- Actualizar contrato si cambia el comportamiento acordado; STATUS y ROADMAP si cambia el estado.
- Registrar evidencia verificable y un handoff: hecho, pruebas, pendiente, riesgos y siguiente paso.
- No convertir una sesión en "terminada" por ausencia de `todo!` o por reportes viejos.
- Commit/push solo a pedido; revisar exclusiones y diff antes de guardar.

## Dónde guardar

- Conocimiento durable: arquitectura, spec o ADR; una sola fuente canónica.
- Tareas actuales: ROADMAP; detalles de cada tarea en `Docs/project/tasks/` cuando se necesiten.
- Evidencia: `Docs/analysis/verification/`; resultados fechados e identificados.
- Historia: archivo/bitácora; no mezclar con instrucciones vigentes.
