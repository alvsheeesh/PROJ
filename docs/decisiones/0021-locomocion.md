# 0021 — Locomoción: joystick, giro por pasos y una zona pequeña

- **Estado:** Aceptada
- **Fecha:** 2026-12-09 (planteada el 2026-11-26)
- **Tarea:** TAKT-45

## Contexto

En el prototipo el jugador estaba quieto delante de la cinta. Las incidencias de la Alpha ([ADR 0019](0019-alcance-de-la-alpha.md)) piden moverse: ir a por el NPC del bate según viene, cerrar una ventana, coger una herramienta del armario. La locomoción en VR puede marear, y en las Quest 2 cualquier espacio grande cuesta rendimiento.

## Decisión

- **Desplazamiento con el joystick**, de forma continua, como en Blade and Sorcery.
- **Giro por pasos** por defecto, por el mareo, y **viñeta opcional** al moverse.
- **Zona pequeña:** un taller, no una nave. Todo lo que importa (cinta, dispensadores, reloj de fichar, pantalla del pedido, armario, puerta y ventana) queda a pocos pasos.
- **Giro suave:** no se ha discutido; si sobra tiempo, como opción.

**Prueba sin gafas:** ninguna que sirva para el mareo. Sin gafas solo se comprueba que el *Play* arranca y que la zona se ve completa en el editor; la prueba de verdad (mareo, velocidad, alcance) es con gafas.

## Alternativas descartadas

- **Puesto fijo sin locomoción, como en Job Simulator:** lo más barato y sin mareo, pero no deja ir a por el NPC según viene ni cerrar una ventana.
- **Teletransporte a puntos fijos:** corta esa persecución.
- **Teletransporte libre de la plantilla:** también la corta.

## Consecuencias

- El diseño de la zona tiene que caber en pocos pasos: menos geometría, mejor para el rendimiento en las Quest 2.
- El pawn de la plantilla (`BP_XRPawn`, en `Content/XRFramework/Blueprints/`) ya gira por pasos: la acción `IA_Turn` llama a `SnapTurn`, de 45° (`SnapTurnDegrees` = −45). La acción `IA_Move` no desplaza al jugador: lanza el teletransporte. No tiene desplazamiento continuo ni viñeta. Hay que añadir las dos cosas y quitar el teletransporte; el giro se reutiliza. (Comprobado en el editor el 9 de diciembre.)
- Quien se maree puede activar la viñeta.
