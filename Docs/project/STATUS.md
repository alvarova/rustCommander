# Estado actual

Fecha de la última validación de aplicación: **2026-12-29** (v0.1.2, RC-023
sobre `94e10f7` en `alvarova/fix/marked-commander-shortcuts`).
Evidencia actual:
[spec-check-1798469378.md](../analysis/verification/spec-check-1798469378.md),
[rc-016-2026-12-28.md](../analysis/verification/rc-016-2026-12-28.md),
[rc-005-2026-12-28.md](../analysis/verification/rc-005-2026-12-28.md),
[rc-015-2026-12-28.md](../analysis/verification/rc-015-2026-12-28.md) y
[spec-check-1798468333.md](../analysis/verification/spec-check-1798468333.md) y
[spec-check-1798548695.md](../analysis/verification/spec-check-1798548695.md).
Validación anterior:
[rc-013-2026-12-23.md](../analysis/verification/rc-013-2026-12-23.md) y
[spec-check-1798036597.md](../analysis/verification/spec-check-1798036597.md).
Correcciones previas de esta entrega:
[RC-012](../analysis/verification/rc-012-2026-12-23.md) y
[RC-011](../analysis/verification/rc-011-2026-12-23.md).
Evidencia histórica: [RC-010](../analysis/verification/rc-010-2026-12-23.md),
[RC-008](../analysis/verification/rc-008-2026-12-23.md) y
[RC-006](../analysis/verification/rc-006-2026-12-22.md).

## Resumen

Prototipo v0.1.2, no release estable. Workspace con tres crates y UI eframe/egui.
Dos paneles, navegación, ordenamiento, configuración INI, tema, bloqueo de instancia,
línea de comandos, confirmación de operaciones y ejecución asíncrona con progreso y
cancelación están implementados. RC-001 a RC-004 (`e775957`) y RC-006 (`d98b4ef`)
están commiteados y pusheados; RC-008 está incluido en `3f4febb`.
RC-010 y la guía multiplataforma están commiteados y pusheados en `7c0e03a`.
RC-011 corrige la deriva horizontal, el contraste del orden y la navegación
circular. RC-012 procesa teclas en orden y aísla foco/estado por panel. RC-013
aplica la estética de referencia grafito (título, toolbar, paneles, tabla y footer).
RC-011 a RC-014 quedaron pusheados en `1e4b944`; RC-015 (PgUp/PgDn por página
visible) y la iteración de RC-005 (selección Shift+ y cobertura de teclas º)
quedaron en esta rama en la entrega del 2026-12-28. La GUI está verificada parcialmente
en X11: además de las comprobaciones
anteriores, RC-011 se recorrió hasta ambos extremos en ambos paneles sobre un
fixture ancho, sin deriva horizontal ni salto circular. No existe aún
equivalencia funcional completa con Total Commander.

La discrepancia documental detectada el 2026-12-23 (STATUS/ROADMAP y evidencia de
RC-006 describían RC-006 como «sin commit sobre e775957») quedó resuelta en esta
actualización y se da por cerrada.

## Validación observada

| Comando desde `rustcommander/` (o raíz donde se indica) | Resultado 2026-12-23 |
|---|---|
| `cargo build --workspace --locked --offline` | OK |
| `cargo test --workspace --locked --offline` | OK — `rc-core`: 31/31; `rc-ui`: 16/16 |
| `cargo fmt --all -- --check` | OK |
| `cargo clippy --workspace --all-targets --locked --offline -- -D warnings` | OK |
| `cargo run -p rc-verify --locked --offline -- spec-check` | OK — 2/2 casos aprobados |
| `python3 Docs/development/check_docs.py` (desde raíz) | OK |
| RC-015 (2026-12-28): test workspace, fmt, Clippy, build y spec-check | OK — `rc-core`: 31/31; `rc-ui`: 22/22 (1 test nuevo de PgUp/PgDn) |
| RC-016 (2026-12-28): test workspace, fmt, Clippy, build y spec-check | OK — core 33/33, UI 40/40; spec 2/2 |
| RC-005 iteración (2026-12-28): ídem | OK — `rc-core`: 32/32; `rc-ui`: 31/31 (9 tests UI nuevos: Shift+selección —flecha/Pg/Fin/Inicio— y teclas º) |
| RC-023 v0.1.2 (2026-12-29): test workspace, fmt, Clippy, build, `--version` y spec-check | OK — `rc-core`: 38/38; `rc-ui`: 52/52 (1 live ignorado; 6 tests nuevos); `--version` → 0.1.2 |
| RC-024 (2026-12-29): test workspace, fmt, Clippy, build y spec-check | OK — `rc-core`: 39/39; `rc-ui`: 53/53 (1 test nuevo en cada crate) |
| RC-025 (2026-12-29): test workspace, fmt, Clippy, build y spec-check | OK — `rc-core`: 39/39; `rc-ui`: 58/58 (5 tests nuevos: constructores/validación del asistente y aislamiento); montaje real pendiente |

Nota de entorno: `cargo` requiere anteponer `$HOME/.cargo/bin` al `PATH` del shell.

Validaciones históricas previas a RC-013: el binario compilado respondió `--version`, `--rt-string 17`, `--list` y `--config`
en validaciones previas. Arranque GUI (2026-12-23): con `WAYLAND_DISPLAY=wayland-0`
sin compositor el proceso quedó sin ventana y se reinició forzando X11
(`env -u WAYLAND_DISPLAY DISPLAY=:0`); la captura de la ventana por X11 (`import
-window`) permitió verificar visualmente los diálogos de crear carpeta (`F7`) y
renombrar (`F2`), la cancelación con `Escape`, los menús desplegables, el
cambio de panel con `Tab` sin repetición (cursor azul en el activo, gris en el
inactivo), el marcado en verde con `Insert`/`Espacio` con avance de cursor, el
borrado de marcas con `Escape` y las cuatro columnas alineadas (`Nombre`, `Ext`,
`Tamaño`, `Fecha`). egui no expone controles en AT-SPI y el portal denegó la
captura, por lo que **siguen sin verificarse visualmente** el foco de comandos,
la creación/renombrado efectivos, la casilla de sobrescritura, la ventana de
progreso/cancelación ni la apertura externa.

Los reportes anteriores al 2026-12-22 son históricos: cubren versión y un RT_STRING,
no operaciones ni interacción de GUI.

Validación nativa RC-011 (misma fecha, binario actualizado): 100 archivos de
nombres largos por panel en fixture temporal, teclas ↑/↓ repetidas hasta los
extremos y capturas X11. Se observaron ambos cursores detenidos en archivo-099
al bajar y en `..` al subir, nombres sin deriva horizontal y cabecera legible
en tema claro. Tema oscuro y scroll horizontal manual se verificaron solo con
egui headless. No se ejecutaron operaciones destructivas.

## Cambios de esta iteración

- RC-025: asistente de conexión SSH/SFTP para el panel activo (usuario, dirección, puerto, contraseña solo en memoria y ruta remota opcional), con adaptadores sshfs/sshpass o GVFS en Linux y sshfs donde exista en macOS/Windows; primera entrega de RC-019. [ADR-0008](../decisions/0008-ssh-connection.md). 97 pruebas (39 core, 58 UI), fmt, Clippy, build y spec-check OK; la verificación contra un servidor real sigue pendiente (en este equipo no hay sshfs/sshpass ni credenciales aportadas).

- RC-024: la entrada `..` queda siempre primera en cualquier modo de orden (antes el refresco tras una operación la hundía al final de los directorios al ordenar por tamaño o fecha) y Supr equivale a F8 para borrar la selección o las marcas, nunca sobre `..`. [Tarea](tasks/RC-024.md). 92 pruebas (39 core, 53 UI; 1 nueva en cada crate), fmt, Clippy, build y spec-check OK; cotejo visual nativo pendiente.

- RC-023 (v0.1.2): foco TAB dentro de los diálogos (confirmación sobre los botones, con Escape para cancelar; prompt y máscara texto→botones; progreso enfoca Cancelar), terminal con tipeo exclusivo salvo texto en edición y botón × de cierre pegado a ACTIVO. [Tarea](tasks/RC-023.md). 90 pruebas (38 core, 52 UI; 6 nuevas), fmt, Clippy, build, `--version` 0.1.2 y [spec-check 2/2](../analysis/verification/spec-check-1798548695.md) OK; cotejo visual nativo pendiente.

- RC-022: resolver URI SFTP/SMB mediante GIO a montajes GVFS/FUSE existentes en Linux. Entrada por barra de ruta probada con el SFTP autorizado del usuario (solo lectura, carpeta `C:` visible). [Tarea](tasks/RC-022.md). 84 pruebas regulares + 1 live, fmt, Clippy, build y [spec-check 2/2](../analysis/verification/spec-check-1798475159.md) OK. El botón de conexión RC-019 sigue pendiente.

- RC-021: menú de favoritos en ambas barras de ubicación, guardado con nombre/ruta/nota, editor y gestor compartidos con persistencia por usuario. [Tarea](tasks/RC-021.md); menú y formulario verificados visualmente en fixture X11. 80 pruebas (35 core, 45 UI), fmt, Clippy, build y [spec-check 2/2](../analysis/verification/spec-check-1798474016.md) OK. Windows/macOS pendientes.

- RC-020: regresar al padre directo conserva el cursor sobre la carpeta de procedencia, incluso si cambia de índice; el scroll vuelve a revelar la fila. [Tarea](tasks/RC-020.md). 77 pruebas (34 core, 43 UI), fmt, Clippy, build y [spec-check 2/2](../analysis/verification/spec-check-1798472716.md) OK; visual nativa pendiente.

- RC-018: casilla global Mostrar archivos ocultos, combinada con RC-017, y guía de acceso a recursos de red montados. [Tarea](tasks/RC-018.md). 75 pruebas (33 core, 42 UI), fmt, Clippy, build y [spec-check 2/2](../analysis/verification/spec-check-1798471924.md) OK. Validación visual nativa y servidor real pendientes.

- RC-017: filtro rápido independiente por panel, caja inferior temporal y navegación/operaciones sobre coincidencias; prueba headless aprobada. [Tarea](tasks/RC-017.md). Validación visual nativa pendiente.

- RC-016 (implementada, `12449ae`): cursor inicial en primera fila, ruta
  editable por panel y terminal PTY integrada a la derecha, con barra horizontal,
  Tab cíclico y cierre mediante el mismo botón. Validación headless; cotejo
  visual nativo pendiente. Ver [evidencia RC-016](../analysis/verification/rc-016-2026-12-28.md).
- RC-005 (iteración): Shift+↑/↓, Shift+PgUp/PgDn y Shift+Inicio/Fin alternan
  por elemento la marca del grupo que parte del cursor en la dirección del
  salto y mueven el cursor (`..` exento, clamp RC-011); tests UI nuevos para
  la selección Shift+ y para las teclas º sin cobertura (Ctrl+U, Ctrl+←/→,
  F2/Ctrl+R, `+`/`-`, `*`,
  Ctrl+F3–F6, Enter a carpeta). RC-005 sigue en curso.
  Ver [evidencia RC-005](../analysis/verification/rc-005-2026-12-28.md).
- RC-015: PgUp/PgDn mueven el cursor una página visible del panel activo
  (filas del área visible por panel, clamp sin salto circular, repetición
  como las flechas) y auditoría de las teclas º: todas tienen handler; las
  sin test UI dedicado quedan en RC-005 (cubiertas en la iteración siguiente).
  Ver [evidencia RC-015](../analysis/verification/rc-015-2026-12-28.md).
- RC-013: restyling fiel a [referencia](../design/rustcommander-reference.webp):
  grafito oscuro por defecto sin INI, título propio, toolbar vectorial, tarjetas
  con ACTIVO, ruta, Nombre/Tamaño/Modificado, elipsis y cabecera fija, selección
  de fila completa, comandos y footer. Tema claro e INI respetados; sin crates
  nuevos. Controles sin backend deshabilitados. Ver [ADR-0004](../decisions/0004-reference-ui.md).
  Capturas actuales de fixtures en [oscuro](../analysis/verification/rc-013-dark.png)
  y [claro](../analysis/verification/rc-013-light.png).
- RC-012: eventos reservados antes de widgets y ejecutados en orden; la secuencia
  ↓×5, Tab, ↓×5, Tab, ↓×5 termina 10/5, incluso acumulada en un frame.
  Diez tests de UI completa y uno de dominio cubren foco, marcas, fuentes de
  planes, estados y scroll independientes, edición de comandos y menús/diálogos.
- RC-011: seguimiento con delta exclusivamente vertical para no desplazar X al
  navegar por listas anchas, conservación de scroll horizontal manual, texto blanco
  en cabecera ordenada (contraste ~8,3:1 sobre su fondo azul), cursor detenido en
  primera/última fila, incluido el avance al marcar. Cuatro tests nuevos
  reproducen los fallos anteriores y verifican ambos paneles y temas.

- RC-010: nombres alineados a la izquierda con padding uniforme; barras sólidas
  visibles en ambos paneles y viewport acotado; seguimiento vertical del cursor
  solo al cambiar ruta/selección, sin anular el scroll manual. Tres pruebas
  headless de egui cubren alineación, desplazamiento independiente y rueda.
  No se verificó visualmente esta corrección en una ventana nativa.

- RC-001: restaurada la compilación y los tests (`move` reservado, `plan` sombreado).
- RC-002: rechazo de `..`, identidad/alias origen-destino (rutas canónicas) y
  destino descendiente; `..` solo navega; enlaces simbólicos rechazados en copias.
- RC-003: sobrescritura solo tras confirmación explícita (`allow_overwrite`), copia
  con fichero temporal + `rename`, sin borrar destino antes de asegurar la copia,
  y reporte de fallos parciales. Ver [ADR-0002](../decisions/0002-ops-safety.md).
- RC-004: el clic activa el panel para los atajos; la línea de comandos aísla el
  teclado mientras tiene foco.
- RC-006: ejecución de planes en hilo dedicado (`jobs::spawn`), progreso por acción
  y cancelación cooperativa; ver [ADR-0003](../decisions/0003-async-ops.md).
- RC-008: crear carpeta (`F7`), renombrar (`F2` / `Shift+F6`), multiselección
  (`Insert`/`Espacio`, `Ctrl+A`, `Escape`) y apertura externa de archivos (`Enter` o
  doble clic) sin shell; menús desplegables reales, columnas `Nombre`/`Ext`/
  `Tamaño`/`Fecha` alineadas en un `Grid`, marcas en verde y cursor azul/gris
  según panel activo, y teclas discretas sin repetición de `Tab`; 7 pruebas nuevas
  de dominio y alineación documental con `d98b4ef`.
- Referencia transcrita: [atajos de Total Commander 11.51](../analysis/shortcuts.md)
  con cobertura real del port.

## Guía de instalación

El [README](../../README.md) incluye ahora requisitos y pasos Linux, macOS y
Windows; [SETUP](../development/SETUP.md) conserva la referencia operativa.
Se comprobó build y versión en Linux, enlaces y sintaxis de ejemplos Unix, no
una instalación desde cero ni ejecución en macOS/Windows. Ver
[evidencia documental](../analysis/verification/readme-platforms-2026-12-23.md).

## Riesgos abiertos

- Borrado permanente con `remove_file`/`remove_dir_all`, sin papelera ni recuperación.
- Copiar/mover enlaces simbólicos está rechazado; `rename` entre dispositivos falla
  sin fallback (no destruye datos).
- Diálogo de sobrescritura es global al plan (sin decisión por archivo ni política de
  fecha/tamaño).
- Sin rollback: cancelar o fallar a mitad de un plan deja las acciones completadas
  aplicadas; la cancelación se comprueba antes de cada acción (una `fs::copy`
  iniciada no se interrumpe).
- Progreso por acción, no por bytes; refresco de directorios grandes aún síncrono.
- `create_dir` y `rename` se ejecutan en el hilo UI (operaciones locales puntuales,
  sin recorrido recursivo) y no sobrescriben destinos existentes; la multiselección
  se limpia al recargar el panel.
- La apertura externa depende de `xdg-open` (Linux), `open` (macOS) o
  `cmd /C start` (Windows); si el asociador falta o falla, se informa en la barra de
  estado. Nunca interpola la ruta en un comando de shell.
- Lock depende de `/proc` y UID de entorno: en macOS/Windows no garantiza
  instancia única; la prueba `second_acquire_sees_the_live_owner` no es portable.
  No asumir robustez completa tampoco en Linux.
- Interacción GUI verificada solo parcialmente (menús, Tab, columnas, colores,
  diálogos F7/F2 y Escape en X11); operaciones efectivas, confirmación, progreso y
  apertura externa siguen sin verificación visual.

No se ejecutaron escenarios destructivos sobre datos reales.

## Pendiente funcional

RC-005 (ampliar pruebas), RC-007 (CI reproducible), RC-009 (búsqueda/comprimidos/plugins)
y [RC-019](tasks/RC-019.md) (botón Conectar a red en Windows, Linux y macOS).
Actualmente se admiten rutas de recursos ya montados y URI SFTP/SMB en Linux con GVFS/FUSE (RC-022); el botón de conexión todavía no existe.
No se ha validado soporte multiplataforma. No hay CI ni remoto configurado al crear el
primer snapshot; `origin` está configurado. Consultar `git log` y `git status -sb`
para identificar la entrega y su sincronización con el remoto.

## Atajos de la referencia

RC-014 incorpora los atajos marcados con º; ver [alcance y límites](../spec/SPEC.md#atajos-marcados-con-º). Validación actual: 52 pruebas, build Linux y Clippy OK; integración de bandeja probada con anfitrión D-Bus simulado. El clic con bandeja de escritorio real queda pendiente.

RC-014 (continuación): portapapeles nativo de archivos y bandeja StatusNotifier
en Linux. Validación automatizada: 52 pruebas, build rc-ui y Clippy del workspace.
El escritorio de prueba no anuncia un anfitrión StatusNotifier; queda por
validar el ciclo gráfico real de ocultar/restaurar con un anfitrión activo.
