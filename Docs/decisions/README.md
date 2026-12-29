# Decisiones de arquitectura

| ADR | Estado | Tema |
|---|---|---|
| [0001](0001-knowledge-layout.md) | Aceptada para esta reorganización | Docs canónico e instrucciones IA |
| [0002](0002-ops-safety.md) | Aceptada (2026-12-22) | Seguridad de operaciones: rutas, identidad, sobrescritura |
| [0003](0003-async-ops.md) | Aceptada (2026-12-22) | E/S asíncrona de operaciones: progreso y cancelación |
| [0004](0004-reference-ui.md) | Implementada; revisión visual pendiente | Restyling nativo según referencia RC-013 |
| [0005](0005-terminal-pty.md) | Implementada; revisión nativa pendiente | Terminal PTY integrada RC-016 |
| [0006](0006-favorites-storage.md) | Implementada; multiplataforma pendiente | Favoritos compartidos, persistencia separada del INI |
| [0007](0007-gvfs-location.md) | Implementada Linux; RC-019 pendiente | URI SFTP/SMB de montajes GVFS/FUSE existentes |
| [0008](0008-ssh-connection.md) | Aceptada para RC-025; SMB pendiente | Conexión SSH asistida con herramientas del sistema |

Las decisiones previas de stack (eframe/egui y tres crates) están documentadas en
[arquitectura](../architecture/OVERVIEW.md) y [bitácora](../analysis/BITACORA.md).
No se reconstruyen aprobaciones nuevas retroactivamente.
Plantilla: [TEMPLATES](../development/TEMPLATES.md).
