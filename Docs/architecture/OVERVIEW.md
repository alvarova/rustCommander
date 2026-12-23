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
| `rustcommander/crates/rc-core/src/config.rs` | Lectura/escritura INI |
| `rustcommander/crates/rc-core/src/instance.rs` | Lock de instancia por PID |
| `rustcommander/crates/rc-core/src/commands.rs` | Parser de subconjunto cm_*/em_* |
| `rustcommander/crates/rc-core/src/external.rs` | Construcción del comando externo sin shell |
| `rustcommander/crates/rc-core/src/rt_strings.rs` | Tabla generada, no editar manualmente |
| `rustcommander/crates/rc-ui/src/main.rs` | CLI headless y arranque GUI |
| `rustcommander/crates/rc-ui/src/app.rs` | Atajos, comandos y confirmación de operaciones |
| `rustcommander/crates/rc-ui/src/panel.rs` | Render de paneles |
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
