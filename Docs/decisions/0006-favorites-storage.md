# ADR-0006 — Favoritos compartidos, persistidos fuera del INI
Fecha: 2026-12-28
Estado: implementada; validación multiplataforma pendiente.
## Contexto
RC-021 solicita guardar ubicaciones desde la barra de cada panel con nombre,
ruta y nota. Deben estar disponibles desde ambos paneles y tras reiniciar.
## Decisión
Modelo `Favorite` en rc-core, sin GUI. Archivo por usuario `favorites.tsv`
versionado y escapado (UTF-8) separado del INI: no se reescribe la configuración
de fuentes o tema. El archivo se carga al iniciar y se escribe mediante temporal
en el mismo directorio, sincronización y rename; en caso de error la lista en
memoria no cambia. Un archivo malformado no se sobreescribe desde la UI.
Las rutas se comparan de forma léxica, sin canonicalizar ni exigir que el
recurso esté montado. Si un destino guardado no se puede leer, el panel mantiene
su ubicación anterior. No se guardan credenciales ni conexiones.
## Alternativas consideradas
- INI existente: mezclar favoritos y configuración requeriría cambiar su contrato.
- JSON con nueva dependencia: innecesaria para tres campos simples.
## Consecuencias y riesgos
Archivo de usuario en XDG_CONFIG_HOME/~/.config (Linux), APPDATA (Windows) o
~/Library/Application Support (macOS), con override RUSTCOMMANDER_FAVORITES.
Permisos 0600 para nuevos temporales Unix; no se cifra contenido. No se admiten
rutas no Unicode. No hay sincronización entre múltiples instancias ni migración
de formatos externos. La navegación remota conserva el riesgo de I/O síncrona.
## Evidencia
[RC-021](../project/tasks/RC-021.md), pruebas de persistencia y UI.
