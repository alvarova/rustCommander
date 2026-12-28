# ADR-0005 — Terminal integrada con PTY real
Estado: implementada en RC-016, revisión nativa pendiente.

El requisito de una shell interactiva dentro de un pane necesita una
pseudoterminal, no solo tuberías de entrada/salida. Se utiliza portable-pty
0.9 en rc-ui para crear y redimensionar el PTY y una emulación VT acotada
para dibujar salida en egui. No se añade dependencia al dominio.
La shell comienza en el directorio activo, se cierra al desactivar el pane
y Tab sin modificadores se reserva para el cambio de pane.
El parser no promete compatibilidad completa con aplicaciones TUI,
caracteres anchos o regiones de scroll. La validación actual es Linux.
