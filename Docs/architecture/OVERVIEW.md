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
| `rustcommander/crates/rc-core/src/fs.rs` | Entradas, metadata y ordenamiento |
| `rustcommander/crates/rc-core/src/state.rs` | Dos paneles, selección, navegación y comandos |
| `rustcommander/crates/rc-core/src/ops.rs` | Planificar/ejecutar operaciones con validación de rutas y confirmación de sobrescritura |
| `rustcommander/crates/rc-core/src/config.rs` | Lectura/escritura INI |
| `rustcommander/crates/rc-core/src/instance.rs` | Lock de instancia por PID |
| `rustcommander/crates/rc-core/src/commands.rs` | Parser de subconjunto cm_*/em_* |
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

E/S y ejecución de planes son síncronas (RC-006 pendiente). Selección GUI de un
elemento. `plan` valida rutas y marca conflictos; `execute` exige confirmación
explícita y copia por fichero temporal, pero no es una transacción atómica global
ante fallos parciales. Ver [ADR-0002](../decisions/0002-ops-safety.md) y
[riesgos actuales](../project/STATUS.md) antes de extenderlos.
