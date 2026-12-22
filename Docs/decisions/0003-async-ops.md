# ADR-0003 — Ejecución asíncrona de operaciones, progreso y cancelación

Fecha: 2026-12-22

Estado: aceptada (implementada en RC-006; sin aprobación externa adicional).

## Contexto

`ops::execute` recorre el plan en el mismo hilo que `eframe::App::ui`: una copia
o un borrado grande congela la ventana, impide ver avance y no permite cancelar.
El workspace no tiene runtime async ni debe añadir dependencias sin justificación.

## Decisión

- **Sin dependencias nuevas:** `std::thread` + `std::sync::mpsc` + `Arc<AtomicBool>`.
- **Núcleo en `rc-core` (`jobs.rs`):**
  - `run_plan(actions, allow_overwrite, cancel, on_progress) -> JobProgress` ejecuta
    una acción por iteración llamando a `ops::execute_one` y emitiendo `JobProgress`
    (`done`, `total`, `current`, `errors`, `status`).
  - `spawn(actions, allow_overwrite) -> JobHandle` lanza `run_plan` en un hilo
    dedicado y expone `poll()`, `progress()`, `cancel()` e `is_finished()`.
- **Cancelación cooperativa:** se comprueba antes de cada acción. Una acción ya
  iniciada (por ejemplo un `fs::copy` grande) no se interrumpe a mitad; la
  cancelación surte efecto en el siguiente límite de acción.
- **Sin rollback:** las acciones completadas permanecen aplicadas, igual que ante
  fallos parciales; el estado `Cancelled` informa de `done` de `total`.
- **UI (`rc-ui`):** al aceptar el diálogo se lanza un único job; cada frame sondea
  `try_recv`, muestra una ventana con `ProgressBar`, contador, acción actual y
  botón `Cancelar`, y al terminar recarga ambos paneles y reporta fallos o
  cancelación en la barra de estado. Mientras hay un job activo no se procesan
  atajos ni se admite otro job.
- `ops::execute` permanece sincrónico y disponible para pruebas y usos headless.

## Alternativas consideradas

- Añadir `tokio`/`smol`: descartado; nueva dependencia y runtime sin otros usos.
- Cancelación con `JoinHandle::abort`/kill del hilo: descartado; no aborta E/S del
  SO y puede dejar ficheros temporales huérfanos.
- Transacción con rollback completo: descartado por ahora; requiere journal y
  restauración de destinos sobrescritos, fuera del alcance de RC-006.
- Progreso por bytes y estimación de velocidad: pospuesto; el progreso actual es
  por acción del plan.

## Consecuencias y riesgos

- La GUI deja de bloquearse durante operaciones largas, pero la copia de un
  fichero muy grande sigue ocupando su hilo de trabajo hasta completarse.
- No hay reanudación ni deshacer; cancelar puede dejar una copia parcial del
  directorio destino.
- El progreso es por acciones, no por bytes; un plan de una sola acción muestra
  0 % hasta que termina.
- Queda pendiente mover también la lectura/refresco de directorios grandes fuera
  del hilo UI.
