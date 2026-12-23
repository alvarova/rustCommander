# ADR-0004 — Identidad visual nativa de referencia

Fecha: 2026-12-23
Estado: implementada para RC-013; revisión visual del usuario pendiente.

## Contexto
El usuario pidió seguir fielmente una imagen de RustCommander antes de pushear.
[Referencia conservada](../design/rustcommander-reference.webp).
El frontend sigue siendo egui nativo; no se migra a web ni se añaden crates.

## Decisión
- Paleta centralizada en `rc-ui/src/theme.rs`: grafito (#1f1f1f/#252525/#2b2b2b),
  bordes #414141, texto #ebebeb, acento #508bba y cursor #2a6ca0.
- GUI oscura al iniciar sin INI válido. Un INI explícito conserva el contrato
  DarkMode 0/1/2 (claro/oscuro/sistema). El dominio y CLI conservan sus defaults.
- Barra de título propia con arrastre, doble clic/maximizar, minimizar y cierre.
  Ventana inicial 1240×830, mínimo 960×600; no depender del tema del compositor.
- Menús planos y toolbar con iconos vectoriales; paneles redondeados y badge ACTIVO.
- Tabla visible de tres columnas: Nombre, Tamaño, Modificado (fecha UTC).
  Nombre truncado sin ensanchar la tabla; ruta completa en tooltip. La cabecera
  queda fija verticalmente y comparte origen X con las filas. El orden por
  extensión sigue accesible desde Editar, sin columna Ext visible.
- Selección/cursor a lo ancho de la fila; semántica azul/gris y marcas verdes
  conservada. Scroll y estado siguen aislados por panel.
- Controles con backend existente reutilizan las mismas acciones. Buscar, Terminal,
  Dividir/Intercambiar, Ver y Editar se muestran deshabilitados, sin simulaciones.
  Los botones de operaciones se deshabilitan mientras hay diálogo/job.
- Fuente DejaVu Sans Bold embebida solo para títulos, con licencia incluida en
  `assets/fonts/LICENSE-DejaVu.txt`; iconos sin fuentes externas. Justifica un
  asset de ~692 KiB por fidelidad tipográfica; no requiere fuentes del host.

## Alternativas consideradas
Conservar decoraciones nativas no permite igualar la referencia en cada escritorio.
Añadir un toolkit web o una biblioteca de iconos amplía dependencias sin necesidad.

## Consecuencias y límites
Mantener controles propios de ventana y tema claro/oscuro, verificar geometría y
contraste. El restyling no certifica búsqueda, editor, terminal ni soporte
multiplataforma. Las pruebas RC-011/RC-012 siguen siendo gates de regresión.
La interacción nueva debe evaluarse con el binario actual, no capturas anteriores.
