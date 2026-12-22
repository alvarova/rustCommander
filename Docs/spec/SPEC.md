# RustCommander

> Contrato del prototipo. Estado de validación: [STATUS](../project/STATUS.md).
> El workspace compila y pasa los gates; distinguir comportamiento verificado de
> intención no comprobada en GUI.

RustCommander reconstruye la superficie observable de Total Commander 11.51 x64,
partiendo de la rebanada vertical arranque → ventana principal → panel de archivos.
Expone una GUI nativa (eframe/egui) y un modo headless para verificar casos.

## Inputs

- GUI: dos rutas iniciales opcionales como argumentos (izquierda, derecha).
- `--version`: sin entradas.
- `--rt-string <id>`: ID decimal de un recurso RT_STRING del EXE original.
- `--list <dir>`: ruta a un directorio.
- `--config <ini>`: ruta a un INI con sección `[Configuration]`.
- Variable `RUSTCOMMANDER_CONFIG`: INI opcional leído al iniciar la GUI.
- Línea de comandos de la GUI: comandos `cm_*`/`em_*` ejecutados con `Intro`.
- Un único proceso por usuario: bloqueo en `$XDG_RUNTIME_DIR`.

## Outputs

- GUI: menú, dos paneles ordenados (directorios primero), línea de comandos y
  barra de estado; `Tab` cambia de panel, `↑/↓` selecciona, `Intro`/doble clic
  navega, el clic de selección activa el panel y `Ctrl+R` recarga. Mientras la
  línea de comandos tiene foco solo actúan `Intro` (ejecuta comando) y `Escape`.
  `F5`/`F6`/`F8` preparan copiar/mover/borrar con confirmación; rechazan `..`,
  alias origen-destino y destino descendiente, y exigen confirmación explícita
  para sobrescribir ([ADR-0002](../decisions/0002-ops-safety.md)).
  El plan confirmado se ejecuta en un hilo dedicado, con ventana de progreso por
  acción y botón `Cancelar` ([ADR-0003](../decisions/0003-async-ops.md)).
  Comportamiento verificado en dominio, no visualmente en GUI.
- `--version`: una línea con la versión del port y la del original.
- `--rt-string`: el texto del recurso o `<sin texto>` si el ID no existe.
- `--list`: `nombre\t.size` por entrada, ordenado como en Total Commander.
- `--config`: `FontQuality=… FontQualityMenu=… DpiPerScreen=… DarkMode=…` con los
  valores acotados como en el original (`FontQuality` en `[-1, 6]`).
- GUI: `DarkMode` 0/1/2 aplica tema claro/oscuro/del sistema. `cm_Refresh`,
  `cm_SwitchPanel`, `cm_SelectNext`, `cm_SelectPrevious`, `cm_Open`, `cm_Clear`
  y `cm_Exit` muestran su efecto en la barra de estado.
- Si ya hay una instancia viva, el segundo proceso imprime la ruta del bloqueo
  y termina sin abrir ventana.

## Errors

- `--rt-string` sin ID numérico: panics con mensaje explicativo.
- `--list` sobre una ruta ilegible: panics con mensaje explicativo.
- La GUI muestra errores de lectura de directorio en rojo dentro del panel.
- `F5`/`F6`/`F8` rechazan `..`, identidad/alias origen-destino y destino dentro
  del origen con un mensaje en la barra de estado; los fallos parciales informan
  del número de acciones fallidas y del primer error.

## Out of scope

- No analiza el PE: `rust-anything` no soporta binarios nativos. La verificación
  es de comportamiento observable del port, no de correspondencia de código.
- Solo un subconjunto de comandos `cm_*` está implementado; los demás se
  reportan como no implementados.
- Las operaciones de archivo validan rutas, identidad y sobrescritura con pruebas
  de dominio y se ejecutan en segundo plano con cancelación cooperativa sin rollback;
  el borrado es permanente (sin papelera) y copiar/mover enlaces simbólicos está
  rechazado. Ver [riesgos abiertos](../project/STATUS.md#riesgos-abiertos).
- Aún no hay diálogos de búsqueda/reemplazo, plugins ni duplicados.

## Open questions

- [x] ¿Se preservará la numeración de RT_STRING para todos los idiomas?: Los IDs numéricos son el contrato. Actualmente hay una tabla extraída del EXE;
  la carga de textos por idioma queda pendiente de implementar y verificar.
