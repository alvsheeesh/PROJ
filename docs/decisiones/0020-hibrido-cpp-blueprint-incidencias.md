# 0020 — Arquitectura híbrida C++/Blueprint y sistema de incidencias

- **Estado:** Aceptada
- **Fecha:** 2026-12-09 (planteada el 2026-11-26)
- **Tarea:** TAKT-43
- **Amplía:** la [ADR 0017](0017-averia-palanca-y-luz.md) (avería, palanca y luz)

## Contexto

Todo el prototipo está en C++: la línea (`Source/TAKT/Line`), la interacción (`Interaction`) y el bucle de juego (`Game`). La Alpha necesita varias incidencias distintas ([ADR 0019](0019-alcance-de-la-alpha.md)), cada una con su forma de aparecer y de arreglarse, y muchas pruebas de ajuste (tiempos, distancias, fuerza del golpe). En C++, cada ajuste que toca una cabecera obliga a cerrar el editor y compilar. El tutor prefiere Blueprint.

Hoy la avería es una sola: «Averías aleatorias» (`URandomFaultComponent`) llama a `TriggerFault` del control de línea al cabo de un tiempo aleatorio, y la palanca llama a `Repair` al accionarla.

## Decisión

- **Lo que ya existe sigue en C++.** No se reescribe nada que funcione.
- **Lo nuevo tiene la base en C++ y lo concreto en Blueprint:**
  - **Incidencia base (C++):** al empezar, para la línea con `TriggerFault`; al resolverse, llama a `Repair` y `Start`. Expone sus eventos a Blueprint.
  - **Director de incidencias (C++):** generaliza «Averías aleatorias»: espera un tiempo aleatorio y elige una incidencia de una lista configurable.
  - **Incidencias concretas (Blueprint hijo):** cada una (el atasco, el NPC con bate, la diana, la canasta…) es un Blueprint que hereda de la base y decide cómo aparece y cuándo se ha resuelto.
  - **Piezas reutilizables (C++):** accionar (ya existe, `UActuatableComponent`), recibir un golpe fuerte (con la velocidad de la mano, `GetHandVelocity`) y recibir un objeto en una zona.
- **El ajuste y el montaje del nivel** se hacen en los Blueprints hijos y en *Detalles*, sin compilar.
- **Hecho cuando:** el atasco con la palanca funciona igual que ahora, pero como incidencia del nuevo sistema.

**Prueba sin gafas:** en el *Play* de `L_Dev_Cinta`, forzar una incidencia por consola (`ke *` con la función del director) y comprobar que la línea se para y la luz se pone roja; `ke * Actuate` sobre la palanca la resuelve y la línea vuelve a arrancar. Los cambios quedan en `LogTAKT`. Con gafas: los gestos físicos (golpe, lanzar a una zona).

## Alternativas descartadas

- **Todo en C++:** el tutor prefiere Blueprint, y ajustar cada incidencia obligaría a compilar.
- **Todo en Blueprint:** semanas reescribiendo lo que ya funciona.
- **Cada avería programada a mano en el control de línea:** no escala; el control de línea acabaría conociendo todas las incidencias.
- **StateTree o Gameplay Ability System:** desproporcionados para incidencias que solo empiezan y se resuelven.

## Consecuencias

- Añadir una incidencia es crear un Blueprint hijo y añadirlo a la lista del director, sin tocar C++.
- El control de línea no cambia: sigue sin saber qué ha causado la parada, como en la [ADR 0017](0017-averia-palanca-y-luz.md).
- Las clases base nuevas son C++ con cabeceras: se compilan con el editor cerrado (`Build.bat`), así que se hacen al principio de la tarea.
