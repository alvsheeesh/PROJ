# 0022 — Ritmo de trabajo por hitos

- **Estado:** Aceptada
- **Fecha:** 2026-12-09
- **Sustituye a:** [0013](0013-ritmo-miercoles-y-sesion-elegida.md)
- **Tarea:** TAKT-42

## Contexto

La [ADR 0013](0013-ritmo-miercoles-y-sesion-elegida.md) fijaba un mínimo de 6 horas a la semana, con el miércoles fijo y una segunda sesión elegida. No se cumplió: las semanas del sprint 03 y del sprint 04 se quedaron por debajo del mínimo, y en el sprint 05 (26 de noviembre a 9 de diciembre) no hubo ninguna sesión. Un mínimo semanal que no se cumple no sirve para controlar el avance.

## Decisión

El control pasa de las horas a lo entregado: **cuatro hitos con fecha y contenido** hasta la Alpha ([ADR 0019](0019-alcance-de-la-alpha.md)).

| Hito | Fecha | Contenido |
|------|-------|-----------|
| H1 | 9 dic | APK en las Quest 2, turno con pedido, base de incidencias y zona en gris con el armario. **No cumplido.** |
| H2 | 23 dic | Lo de H1 y, si da tiempo: locomoción, NPC con bate, canasta y diana, sonido y vibración. Se enseña al tutor antes de las vacaciones. |
| H3 | 6 ene | Bot guía y turno de tutorial; un segundo turno más difícil. |
| H4 | 20 ene | Prueba del primer minuto con compañeros y arreglos. Si sobra tiempo, el dinosaurio y un pase visual *low-poly*. |
| Congelación | 21–27 ene | Nada nuevo: APK final, documentación y PR. |
| Entrega | mié 27 ene | Un día antes de la Alpha (jueves 28, 15:00). |

- Ya no hay mínimo de horas ni sesión fija. Las horas se siguen apuntando en los commits.
- **En cada hito** se comprueba qué está hecho. Si un hito falla, se decide en ese momento si se recorta o se meten más horas.
- El sprint 06 de Jira (10–23 dic) acaba en H2.

**Prueba:** en cada hito, la bitácora del sprint dice qué está hecho y probado (en el editor o con gafas) y qué no.

## Alternativas descartadas

- **Seguir con la [ADR 0013](0013-ritmo-miercoles-y-sesion-elegida.md):** ya no se cumplía, y el sprint 05 se quedó sin sesiones.

## Consecuencias

- El avance se mide por lo que funciona en cada fecha, no por las horas.
- H1 ya se ha incumplido: su contenido pasa a H2, que es el hito más cargado.
- Del 21 al 27 de enero no entra nada nuevo, aunque sobre tiempo.
