# ADR-0002 — Seguridad de operaciones de archivo

Fecha: 2026-12-22

Estado: aceptada (implementada en RC-002/RC-003; sin aprobación externa adicional).

## Contexto

`ops::plan` y `ops::execute` permitían operar sobre la entrada `..`, copiar o mover
un elemento sobre sí mismo (por ejemplo un archivo a su propio directorio) y eliminar
el destino antes de copiar o renombrar. No había confirmación explícita de
sobrescritura ni protección frente a destinos descendientes del origen.

## Decisión

- **Rutas:** `ops::plan` rechaza `..` en origen o destino, destinos no directorio y
  enlaces simbólicos como origen o destino de copia/mover. `AppState::prepare_operation`
  impide además usar la entrada `..` como fuente (solo navega).
- **Identidad y aliases:** se comparan rutas canónicas (`canonicalize`) de origen,
  destino y destino final; se rechaza origen = destino, destino dentro del origen y
  colisiones por symlink.
- **Sobrescritura:** `plan` solo *marca* conflictos (`PlannedAction.overwrite`);
  `execute(actions, allow_overwrite)` exige `true` tras confirmación explícita del
  usuario (casilla en el diálogo, desmarcada por defecto y mostrada solo si hay
  conflictos).
- **Ejecución:** `CopyFile` copia a un fichero temporal hermano y renombra sobre el
  destino; no se elimina el destino antes de asegurar la copia. `MoveFile` usa
  `rename` directo y rechaza reemplazar un directorio por un archivo. `CreateDir`
  fusiona directorios sin borrar contenido existente.
- **Errores:** `execute` devuelve un resultado por acción; la UI informa del número
  de fallos y del primer mensaje de error.

## Alternativas consideradas

- Eliminar `remove_file`/`remove_dir_all` previos sin temp: deja el destino truncado
  si la copia falla a mitad de camino; descartado.
- Copiar enlaces simbólicos siguiendo su objetivo: puede leer fuera del árbol
  seleccionado; descartado en favor de rechazo explícito.
- Confirmar cada conflicto individualmente: pospuesto; el diálogo actual confirmación
  global de todos los conflictos del plan.

## Consecuencias y riesgos

- Las operaciones sobre symlinks (copiar/mover) y el movimiento entre dispositivos
  (fallo de `rename` sin fallback) quedan rechazados o reportados como error, sin
  destrucción de datos.
- El borrado sigue siendo permanente (`remove_dir_all` / `remove_file`), sin papelera.
- `execute` sigue siendo síncrono en el hilo UI (RC-006 pendiente); un plan grande
  puede bloquear la interfaz.
- El fichero temporal se crea en el directorio destino; requiere permiso de escritura
  en ese directorio (ya necesario para copiar).
