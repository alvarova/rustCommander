# ADR-0008 — Conexión SSH asistida con herramientas del sistema
Fecha: 2026-12-29
Estado: aceptada para RC-025 (SSH/SFTP); SMB sigue en RC-019
## Contexto
RC-019 pide conectar recursos de red desde la GUI sin cliente propio y
con ADR previo a elegir adaptador. RC-022 ya resuelve URI `sftp://`/`smb://`
de montajes GVFS existentes en Linux (ADR-0007), pero el usuario debe
montar antes el recurso fuera de la app. Se necesita un asistente que pida
usuario, dirección, puerto y contraseña y abra el directorio en el panel
que lo invoca, en Linux, macOS y Windows.
## Decisión
1. Asistente modal en `rc-ui` (`connect.rs`) con esos cinco parámetros
   (ruta remota opcional; vacía = directorio home del servidor). La
   conexión corre en un hilo con canal de resultado; cancelar descarta el
   resultado y la interfaz no se bloquea.
2. Adaptadores con herramientas del sistema, sin dependencias nuevas:
   - Si `sshfs` está presente (los tres SO), montarlo en
     `$XDG_RUNTIME_DIR/rustcommander-ssh/<slug>` (o el temporal del SO).
     Con contraseña y `sshpass` presente, esta viaja solo por la variable
     de entorno `SSHPASS` (`sshpass -e`), nunca en argumentos, URI,
     logs ni estado. Sin contraseña se usa `sshfs` directo (clave/agente).
   - En Linux, sin sshfs: `gio mount sftp://usuario@servidor[:puerto]/ruta`
     (contraseña por stdin si el backend la pide) y resolución de la ruta
     local con la maquinaria de RC-022. Mac/Windows sin sshfs: error con
     la guía del sistema, sin mount falso.
3. La contraseña vive solo en memoria del asistente, se limpia al iniciar
   el intento y al cerrar, y no se persiste (ni INI, favoritos ni
   historial). Es «plana» a pedido del usuario para esta primera entrega;
   clave SSH/agente y llavero quedan como evolución.
4. Los montajes sshfs propios se registran y se desmontan al salir;
   los GVFS son del sistema y no se tocan. Al conectar, solo navega el
   panel solicitante.
## Alternativas consideradas
- Cliente SFTP propio (p. ej. russh) + FUSE: dependencias nuevas y una
  capa VFS; fuera del alcance acotado y de la regla de no agregar
  dependencias sin justificar.
- Solo abrir `ssh` en la terminal integrada: no expone el directorio en
  el panel, que es el objetivo.
- Contraseña en argumentos (`sshpass -p`, URI con `user:pass@`): visible
  en la lista de procesos; rechazada.
## Consecuencias y riesgos
- `sshfs`/`sshpass` suelen faltar (en el equipo de desarrollo Linux no
  están): el error guía a instalarlos o a montar con el explorador y
  pegar la URI en la barra de ruta (RC-022).
- El backend GVFS puede pedir la contraseña con un agente de escritorio
  en vez de stdin; si no hay agente, el fallback necesita sshfs.
- macOS/Windows quedan sin verificar hasta tener sshfs allí; el código
  es el mismo camino sshfs con punto de montaje del SO.
## Evidencia / aprobación
Solicitud expresa del usuario (2026-12-29): asistente por sistema con
usuario, dirección, puerto y contraseña inicialmente plana, abriendo el
directorio en el panel llamante. Tests de constructores y validación en
`connect.rs`; ver RC-025 y STATUS.
