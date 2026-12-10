# 0019 — Alcance de la Alpha (28 de enero de 2027)

- **Estado:** Aceptada
- **Fecha:** 2026-12-09 (planteada el 2026-11-26, al cerrar el prototipo)
- **Tareas:** TAKT-15, TAKT-19, TAKT-20, TAKT-43, TAKT-44, TAKT-45
- **Sustituye:** el alcance de la [ADR 0006](0006-alcance-del-prototipo.md) y de la [ADR 0018](0018-bucle-de-juego.md); vuelve a aplicar la [ADR 0008](0008-toolchain-android-sin-android-studio.md), aplazada por la [0010](0010-prototipo-por-quest-link.md)

## Contexto

El prototipo se entregó el 26 de noviembre por Quest Link, con el bucle de la [ADR 0018](0018-bucle-de-juego.md): bandeja, parejas que puntúan, marcador y una avería con palanca. Valoración del tutor: no bastaba como prototipo, y los compañeros que lo probaron no entendían qué tenían que hacer. Ya antes de la entrega (24 de noviembre) había pedido que el juego transmitiera su idea, **la tranquilidad después de la tormenta**: las averías y la presión de la línea son la tormenta; la calma es la línea otra vez en marcha.

La Alpha se entrega el **jueves 28 de enero de 2027 a las 15:00**.

## Decisión

La Alpha es un **turno de trabajo en una fábrica absurda**, con tono cómico, que funciona **en las Quest 2 sin cable (APK)**:

1. **Turno con pedido:** se ficha para empezar, una pantalla encima de la cinta enseña el pedido, lo hecho y el tiempo, y el turno acaba con una sirena y los resultados (parejas e incidencias resueltas). Se puede volver a empezar. Sustituye a la partida contrarreloj (TAKT-40).
2. **Incidencias absurdas** que paran la línea y se arreglan con un gesto físico: un NPC con un bate, una diana, una canasta, un dinosaurio, una ventana. El atasco con la palanca pasa a ser la primera. Arquitectura en la [ADR 0020](0020-hibrido-cpp-blueprint-incidencias.md).
3. **Armario de herramientas:** cada herramienta vuelve a su sitio si se cae o se aleja, como el producto del dispensador.
4. **Bot guía con un primer turno de tutorial:** una guía que reacciona a lo que hace el jugador, no un texto fijo.
5. **Locomoción con joystick y giro por pasos** en una zona pequeña ([ADR 0021](0021-locomocion.md)).
6. **Criterio de aceptación:** alguien que no lo ha jugado entiende qué hacer en un minuto sin que nadie se lo explique. Se comprueba con compañeros antes del 20 de enero.

El orden y los recortes están en los hitos de la [ADR 0022](0022-ritmo-por-hitos.md). Lo primero es el APK (TAKT-15, TAKT-19 y TAKT-20).

**Prueba sin gafas:** el turno se empieza con `ke * Actuate` sobre el reloj de fichar y se acorta su duración en *Detalles*; las incidencias se fuerzan por consola. El APK, el tutorial y el criterio del primer minuto solo se pueden probar con gafas.

## Alternativas descartadas

- **Alpha por Quest Link y el APK al final:** el rendimiento y el render en las Quest 2 se descubrirían tarde, sin margen para arreglarlos.
- **Seguir sin un objetivo de partida:** es lo que falló en la prueba del prototipo; los compañeros no sabían qué hacer.
- **Tutorial con texto fijo:** menos claro que una guía que reacciona a lo que haces.
- **Doblaje de voz:** coste.

## Consecuencias

- El APK pasa delante de todo: si falla en las Quest 2, hay que saberlo en diciembre.
- La avería única del prototipo se convierte en un sistema de incidencias; el atasco con la palanca se migra sin cambiar cómo se juega.
- TAKT-40 (partida contrarreloj con récord) queda sustituida por TAKT-44.
