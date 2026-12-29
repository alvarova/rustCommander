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

- GUI: menú desplegable (Archivo, Editar, Comandos, Opciones, Ayuda), dos paneles
  ordenados (directorios primero, con `..` siempre primera en cualquier modo de orden) con columnas `Nombre`, `Tamaño` y `Modificado`
  (fecha UTC `AAAA-MM-DD`) alineadas y ordenables por clic, con cabecera fija
  verticalmente. Orden por extensión disponible en Editar.
  Nombres largos truncados con elipsis, iconos de tipo y tooltip de ruta completa;
  nombres alineados a la izquierda y barras de desplazamiento visibles en ambos
  paneles. Al cambiar la fila bajo el cursor, el panel se desplaza lo necesario
  para mostrarla solo en vertical, conservando el desplazamiento horizontal
  manual; la rueda y la barra permiten explorar sin volver forzosamente
  al cursor mientras la selección no cambie. Cada panel conserva ruta, entradas,
  orden, cursor, marcas, error y scroll propios. Tab solo cambia el panel activo;
  una secuencia ↓×5, Tab, ↓×5, Tab, ↓×5 termina en índices izquierdo 10/derecho 5
  desde el índice 0, incluso si las pulsaciones llegan juntas en un frame.
  Los eventos de teclado se ejecutan en su orden original una sola vez, sin
  compartirlos con la navegación de foco de widgets. Menús/diálogos abiertos y
  edición de comandos aíslan el teclado de los paneles. Al mostrarse un diálogo,
  el foco va a sus botones (Aceptar en la confirmación de operaciones, Cancelar
  en la ventana de progreso); Tab/Shift+Tab los cicla sin salir del diálogo,
  Enter/Space activa el botón enfocado y Escape cancela. En el prompt de nombre
  y en la máscara el ciclo es texto → Aceptar/Aplicar → Cancelar.
  Se incluyen línea de comandos y barra de estado. `Tab` cambia de panel sin repetición de
  tecla; `↑/↓` mueve el cursor y se detiene en la primera/última fila, sin
  navegación circular (también `cm_SelectPrevious`/`cm_SelectNext`).
  La cabecera de orden activa usa texto blanco sobre grafito en oscuro o azul
  en claro, con caret visible.
  `Intro`/doble clic navega o abre externamente, el
  clic de selección activa el panel y `Ctrl+R` recarga. El cursor del panel activo
  se pinta azul (gris en el inactivo) y los elementos marcados verde, sin
  asteriscos. Mientras la línea de comandos tiene foco solo actúan `Intro`
  (ejecuta comando) y `Escape`.
  `F5`/`F6`/`F8` (Supr equivale a F8) preparan copiar/mover/borrar con confirmación; rechazan `..`,
  alias origen-destino y destino descendiente, y exigen confirmación explícita
  para sobrescribir ([ADR-0002](../decisions/0002-ops-safety.md)).
  El plan confirmado se ejecuta en un hilo dedicado, con ventana de progreso por
  acción y botón `Cancelar` ([ADR-0003](../decisions/0003-async-ops.md)).
  `F7` crea una carpeta y `Shift+F6` renombra la entrada bajo el cursor tras
  confirmar un diálogo de nombre, sin sobrescribir destinos existentes.
  `Insert`/`Espacio` marcan o desmarcan la fila bajo el cursor (en verde) y
  avanzan al siguiente sin sobrepasar la última fila, `Ctrl+A` marca todas y `Escape` desmarca (fuera de la
  línea de comandos); `..` nunca se marca ni es fuente, y
  `F5`/`F6`/`F8` operan sobre los elementos marcados. `Enter`/doble clic sobre un
  archivo lo abre con el asociador del sistema (`xdg-open`/`open`/`cmd /C start`)
  sin interpolación de shell. Comportamiento verificado en dominio y parcialmente
  en GUI (X11: diálogos de crear carpeta/renombrar y marcas).
- `--version`: una línea con la versión del port y la del original.
- `--rt-string`: el texto del recurso o `<sin texto>` si el ID no existe.
- `--list`: `nombre\t.size` por entrada, ordenado como en Total Commander.
- `--config`: `FontQuality=… FontQualityMenu=… DpiPerScreen=… DarkMode=…` con los
  valores acotados como en el original (`FontQuality` en `[-1, 6]`).
- GUI: piel grafito oscura por defecto sin INI válido; `DarkMode` 0/1/2 en un
  INI explícito aplica tema claro/oscuro/del sistema. Título propio con arrastre,
  minimizar, maximizar y cerrar. Toolbar y footer conectan crear/copiar/mover/
  borrar/recargar con las acciones existentes; `F10` cierra la ventana.
  Buscar, Dividir/Intercambiar, `F3 Ver` y `F4 Editar` no están
  implementados: sus controles permanecen deshabilitados. `cm_Refresh`,
  `cm_SwitchPanel`, `cm_SelectNext`, `cm_SelectPrevious`, `cm_SelectAll`,
  `cm_SelectNone`, `cm_Open`, `cm_Clear` y `cm_Exit` muestran su efecto en la barra
  de estado.
- Si ya hay una instancia viva, el segundo proceso imprime la ruta del bloqueo
  y termina sin abrir ventana.

## Errors

- `--rt-string` sin ID numérico: panics con mensaje explicativo.
- `--list` sobre una ruta ilegible: panics con mensaje explicativo.
- La GUI muestra errores de lectura de directorio en rojo dentro del panel.
- `F5`/`F6`/`F8` rechazan `..`, identidad/alias origen-destino y destino dentro
  del origen con un mensaje en la barra de estado; los fallos parciales informan
  del número de acciones fallidas y del primer error.
- Crear carpeta y renombrar rechazan nombres vacíos, `.`, `..`, separadores de ruta
  y destinos existentes sin sobrescribir; el error se muestra en el diálogo y en la
  barra de estado.
- Si el asociador del sistema falta o falla al abrir un archivo, el error se
  muestra en la barra de estado sin afectar a los paneles.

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

## Atajos marcados con º
Ver [lista de referencia](../atajos_de_total_commander.md). Home/End seleccionan
los extremos; PgDn/PgUp avanzan/retroceden una página visible del panel activo
(sin salto circular). Shift+↑/↓ y Shift+PgUp/PgDn alternan la marca de cada
elemento del grupo que parte de la fila bajo el cursor en la dirección del
salto (1 fila o la página visible) y mueven el cursor; Shift+Fin/Inicio
alternan desde el cursor hasta el último/primer elemento y llevan el cursor
allí; `..` nunca se marca.
Al cargar o recargar un panel, el cursor queda en la primera fila, excepto
cuando se navega al padre directo (RC-020): se selecciona y revela la carpeta
que se acaba de abandonar, por nombre y no por índice, aunque cambie su posición.
Si ya no existe o está oculta, se usa la primera fila disponible. La caja de
ruta superior de cada panel es editable: Enter navega a la ruta escrita si es
un directorio existente (si no, muestra error sin navegar) y Escape cancela;
mientras se edita, los atajos de panel no actúan.
El botón Terminal abre/cierra un tercer panel con la shell del sistema sobre
un PTY en el directorio del panel activo al abrir. El pane lleva además un
botón de cierre (×) en la esquina superior derecha, pegado al distintivo
ACTIVO, equivalente al botón Terminal de la toolbar. Con la terminal activa,
todo el teclado va exclusivamente a la shell: texto (letras, números y
caracteres generados con AltGr u otras combinaciones, como `@` o `|`), teclas
de control y combinaciones; solo un texto en edición (ruta, línea de comandos
o diálogo) conserva su propio ámbito y le cede el foco. Una barra horizontal sobre
la línea de comandos permite desplazar los tres paneles. Tab (sin modificadores)
cicla izquierdo → derecho → terminal → izquierdo y revela el panel activo;
sin terminal, alterna los dos paneles de archivos. La emulación VT es parcial,
no garantiza compatibilidad con todas las aplicaciones de pantalla completa.
Backspace/Ctrl+Backspace suben al padre/raíz. Ctrl+U intercambia
rutas y Ctrl+←/→ replica la ruta activa en el otro panel. F2/Ctrl+R recargan.
Ctrl+F3/F4/F5/F6 ordenan por nombre/extensión/fecha/tamaño. + y - abren una
máscara (* y ?); * invierte las marcas sin incluir el padre. egui no distingue
el origen numérico de estos símbolos en todos los eventos.
En Linux, Ctrl+C/X/V usan el portapapeles de archivos del sistema (formato
GNOME copiar/cortar; también se importa `text/uri-list` como copia). Pegar usa
el diálogo de confirmación. Fuera de Linux se conserva el portapapeles interno.
F8 usa la política elegida en Opciones; Shift+F8 usa la contraria. En Linux
la papelera usa `gio trash`, sin fallback destructivo; fuera de Linux la papelera
no está disponible. Las dos acciones requieren confirmación.
Shift+Esc oculta la ventana en Linux tras registrar un icono StatusNotifier;
activar el icono restaura la ventana. Si no hay anfitrión de bandeja la ventana
permanece visible y se informa el motivo.

### Filtro rápido por panel (RC-017)

Con foco en una lista de archivos, escribir letras o números filtra por
subcadena del nombre completo (sin distinguir mayúsculas). Cada panel mantiene
su propio filtro y muestra una caja inferior con texto y cantidad de resultados.
Backspace elimina el último carácter; Escape limpia el filtro. Al quedar vacío
se restaura la lista y desaparece la caja. Cambiar de carpeta limpia el filtro;
ordenar o refrescar conserva el texto. Navegación, marcado y operaciones usan
solo las filas visibles; las marcas que dejan de coincidir se descartan.
La edición de ruta, comandos, terminal y diálogos conserva su propio teclado.

### Archivos ocultos (RC-018)

Opciones → Mostrar archivos ocultos activa/desactiva la visibilidad en ambos
paneles durante la sesión (marcada al iniciar, para conservar el listado
anterior). Son ocultos los nombres que empiezan con punto y, en Windows,
también las entradas con atributo Hidden. La entrada padre `..` permanece
disponible cuando no hay filtro rápido. La opción se aplica antes de dicho
filtro y se conserva al navegar, ordenar o refrescar. Las marcas de entradas
que dejan de verse se descartan; las restantes se conservan por ruta.
La CLI `--list` no cambia. No se modifica la configuración INI.

La barra de ruta acepta directorios accesibles mediante el sistema de archivos,
incluidos recursos de red previamente montados. RC-022 permite también
`sftp://usuario@servidor/ruta` y `smb://servidor/recurso` en Linux si GVFS
expone una ruta local FUSE: consulta GIO y abre esa ruta en el panel, conservando
el otro. Ante error conserva la ruta y selección existentes. No acepta
contraseñas en la URI ni crea montajes. No implementa un cliente SMB, SFTP, FTP
o NFS integrado; en Windows/macOS se mantienen las rutas accesibles por el SO. Ver [acceso a recursos de red](../development/SETUP.md#acceso-a-recursos-de-red).

### Favoritos de ubicación (RC-021)

Al pulsar el grupo estrella/flecha/carpeta a la derecha de cada barra de ruta se
abre un menú anclado con Guardar ubicación actual, lista de favoritos (nombre,
ruta y nota accesible al pasar el mouse) y Administrar favoritos. El formulario
propone el nombre de la carpeta y su ubicación, permite editar nombre y nota
opcional y cancelar; si ya existe la misma ruta abre su edición. El gestor
permite editar nombre, ruta y nota o quitar el favorito sin tocar el recurso.
Los dos paneles comparten favoritos persistentes ([ADR-0006](../decisions/0006-favorites-storage.md)).
Seleccionar uno abre solo el panel solicitante; ante error de lectura, conserva
su ubicación previa. Los diálogos de favoritos aíslan los atajos de panel.

### Conexión SSH asistida (RC-025)

El botón SSH de la toolbar y Archivo → Conectar por SSH… abren un asistente
para el panel activo: usuario, dirección, puerto (22 por defecto),
contraseña y ruta remota opcional (vacía = home). La conexión corre en
segundo plano con cancelación; al éxito solo navega el panel solicitante.
En Linux se usa sshfs si está instalado (la contraseña viaja por entorno
a `sshpass -e`) o, en su defecto, el montaje GVFS `sftp://` del sistema
(resuelto como en RC-022). En macOS/Windows se usa sshfs si está presente;
sin herramientas se muestra una guía accionable. La contraseña vive solo
en memoria del asistente: nunca en argumentos, URI, logs ni disco, y los
montajes sshfs propios se desmontan al salir.
