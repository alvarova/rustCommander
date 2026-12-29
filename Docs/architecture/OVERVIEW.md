# Arquitectura y mapa de conocimiento

## Objetivo y límites

Reconstrucción por comportamiento observable de un administrador de archivos de dos
paneles. La implementación es Rust nuevo: no hereda clases LCL ni traduce automáticamente
el pseudocódigo del original. Referencia: Total Commander 11.51 x64.

## Componentes actuales

```text
rc-ui (eframe/egui) ──► rc-core (dominio y filesystem)
rc-verify ──► proceso rust-anything ──► spec/cases del workspace
                                  └─► Docs/analysis/verification
```

| Código desde raíz | Responsabilidad |
|---|---|
| `rustcommander/crates/rc-core/src/fs.rs` | Entradas, metadata, extensión, fecha UTC y ordenamiento |
| `rustcommander/crates/rc-core/src/state.rs` | Dos paneles, selección, navegación y comandos |
| `rustcommander/crates/rc-core/src/ops.rs` | Planificar/ejecutar operaciones, crear carpeta y renombrar con validación de rutas y sin sobrescritura |
| `rustcommander/crates/rc-core/src/jobs.rs` | Ejecución en hilo dedicado, progreso y cancelación cooperativa |
| `rustcommander/crates/rc-core/src/favorites.rs` | Persistencia de favoritos por usuario, independiente del INI ([ADR-0006](../decisions/0006-favorites-storage.md)) |
| `rustcommander/crates/rc-core/src/config.rs` | Lectura/escritura INI |
| `rustcommander/crates/rc-core/src/instance.rs` | Lock de instancia por PID |
| `rustcommander/crates/rc-core/src/commands.rs` | Parser de subconjunto cm_*/em_* |
| `rustcommander/crates/rc-core/src/location.rs` | Resolución de ubicación introducida; GIO → ruta FUSE de montaje existente Linux ([ADR-0007](../decisions/0007-gvfs-location.md)) |
| `rustcommander/crates/rc-core/src/external.rs` | Construcción del comando externo sin shell |
| `rustcommander/crates/rc-core/src/rt_strings.rs` | Tabla generada, no editar manualmente |
| `rustcommander/crates/rc-ui/src/main.rs` | CLI headless y arranque GUI |
| `rustcommander/crates/rc-ui/src/app.rs` | Atajos, comandos y confirmación de operaciones |
| `rustcommander/crates/rc-ui/src/favorites.rs` | Menú anclado a ubicación, editor modal y gestor compartido |
| `rustcommander/crates/rc-ui/src/connect.rs` | Asistente SSH (RC-025): parámetros, adaptadores sshfs/GVFS por SO y montaje en el panel solicitante ([ADR-0008](../decisions/0008-ssh-connection.md)) |
| `rustcommander/crates/rc-ui/src/panel.rs` | Marco, ruta y tabla de paneles; cabecera fija y nombres truncados |
| `rustcommander/crates/rc-ui/src/theme.rs` | Paleta, iconos vectoriales y tipografía de RC-013 |
| `rustcommander/crates/rc-verify/src/main.rs` | Invocación y evidencia de rust-anything |

## Datos y evidencia

- [Recursos extraídos](../analysis/resources/rt_string.json) →
  [generador](../analysis/gen_rt_strings.py) → tabla Rust.
- [Pseudocódigo de anclas](../analysis/ghidra/decompiled_anchors.c) e
  [inventario](../analysis/ghidra/ghidra_functions.csv): evidencia de análisis, no contrato.
- IDs RT_STRING se preservan; carga multilingüe aún no implementada.
- `rust-anything` no analiza PE nativo ni demuestra equivalencia binaria.

## Restricciones actuales

Los planes confirmados se ejecutan en un hilo dedicado (`jobs::spawn`) con sondeo
no bloqueante desde la UI; el refresco de directorios sigue siendo síncrono.
Selección GUI de uno o varios elementos (marcados con `Insert`/`Espacio`, `Ctrl+A`).
Crear carpeta y renombrar son operaciones puntuales síncronas sin sobrescritura; la
apertura externa construye un `Command` con la ruta como argumento, sin shell.
`plan` valida rutas y marca conflictos; `execute_one`
exige confirmación explícita y copia por fichero temporal, pero no hay rollback ni
transacción global ante fallos parciales o cancelación. Ver
[ADR-0002](../decisions/0002-ops-safety.md), [ADR-0003](../decisions/0003-async-ops.md)
y [riesgos actuales](../project/STATUS.md) antes de extenderlos.

## Enrutado de entrada (RC-012)

Cada `PanelState` posee ruta, entradas, cursor, marcas, orden y error; la UI usa
IDs por lado para conservar scroll. No hay un índice de selección global.
`app::take_shortcuts` reserva pulsaciones antes de dibujar widgets y detiene
la navegación de foco implícita de egui. `app::shortcuts` ejecuta la cola en orden
después de resolver clics y texto: no agrega flechas ni Tab de un mismo frame.
Las flechas admiten repeats; Tab no. Menús, diálogos y línea de comandos conservan
su ámbito de teclado. Los planes toman fuentes del activo y destino del otro
panel; no se ejecutan operaciones al probar este enrutado.


## Presentación de referencia (RC-013)

El tema centralizado define tokens y dibuja iconos sin dependencias nuevas.
La ventana usa título propio; las acciones de toolbar/footer reutilizan el
enrutado existente, sin duplicar estado del dominio. La tabla de tres columnas
trunca nombres, mantiene cabecera fija y conserva un scroll por lado. Las pruebas
de teclado usan rectángulos de widgets de test, no coordenadas del layout previo.
Ver [ADR-0004](../decisions/0004-reference-ui.md).
