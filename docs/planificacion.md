# Planificación

## Hitos

| Fecha | Hito |
|-------|------|
| 2026-10-01 | Arranque del desarrollo |
| 2026-10-08 | Control del motor: superado sin plan B ([ADR 0005](decisiones/0005-unreal-5-8-meta-xr-v207.md)) |
| 2026-10-14 | Cierre del sprint 1: objetivo no cumplido, sin proyecto de Unreal ([revisión](sprints/sprint-01.md#revisión)) |
| 2026-10-15 | Replanificación: prototipo por Quest Link ([ADR 0010](decisiones/0010-prototipo-por-quest-link.md)) y ritmo semanal ([ADR 0011](decisiones/0011-ritmo-de-trabajo.md)) |
| 2026-10-22 | Nuevo ritmo: miércoles fijo y una segunda sesión elegida cada semana, con los recortes previstos ya aplicados ([ADR 0013](decisiones/0013-ritmo-miercoles-y-sesion-elegida.md)) |
| 2026-10-28 | Cierre del sprint 02: objetivo cumplido; el rendimiento por Link (TAKT-26) pasa al sprint 03 ([revisión](sprints/sprint-02.md#revisión)) |
| 2026-11-11 | Cierre del sprint 03: objetivo cumplido con el recorte de la pila ([revisión](sprints/sprint-03.md#revisión)) |
| 2026-11-12 | Congelación de funcionalidades: a partir de aquí solo correcciones |
| 2026-11-12 | El tutor pide un bucle de juego: amplía el alcance ([ADR 0018](decisiones/0018-bucle-de-juego.md)) |
| 2026-11-19 | La entrega se aplaza al 26 de noviembre; el sprint 04 se alarga hasta el 25 |
| 2026-11-25 | Build de entrega |
| 2026-11-26 15:00 | Entrega del prototipo y release `prototipo`. Plan de la Alpha ([ADR 0019](decisiones/0019-alcance-de-la-alpha.md)) |
| 2026-12-09 | H1: no cumplido; el sprint 05 se queda sin sesiones ([revisión](sprints/sprint-05.md#revisión)). Ritmo por hitos ([ADR 0022](decisiones/0022-ritmo-por-hitos.md)) |
| 2026-12-23 | H2: APK en las Quest 2, turno con pedido, incidencias y zona en gris. Se enseña al tutor |
| 2027-01-06 | H3: bot guía, turno de tutorial y segundo turno |
| 2027-01-20 | H4: prueba del primer minuto con compañeros y arreglos |
| 2027-01-21 → 01-27 | Congelación: nada nuevo |
| 2027-01-27 | Entrega |
| **2027-01-28 15:00** | **Alpha** |

## Ritmo de trabajo

Desde el 9 de diciembre el ritmo se controla **por hitos**, no por horas ([ADR 0022](decisiones/0022-ritmo-por-hitos.md)): en cada hito se comprueba qué está hecho y, si falla, se decide en ese momento si se recorta o se meten más horas. Las horas se siguen apuntando en los commits. Lo que sigue es el ritmo anterior, vigente hasta el 9 de diciembre.

Mínimo de **6 horas a la semana** en dos sesiones: el **miércoles por la mañana**, fijo y de 4 horas o más, y una **segunda sesión** que se elige en el control de cada miércoles para la semana siguiente. Cada sesión acaba con push. Si la segunda sesión se pierde, se recupera antes del miércoles siguiente. Detalle en la [ADR 0013](decisiones/0013-ritmo-miercoles-y-sesion-elegida.md), que sustituye a la [ADR 0011](decisiones/0011-ritmo-de-trabajo.md) (tres sesiones fijas y 9 h a la semana, vigente hasta el 21 de octubre).

Cada sesión:

1. *Fetch* y *Pull* de `develop`; la tarea de Jira pasa a *En curso*; rama `tipo/TAKT-NN-…` si es una tarea nueva.
2. Commits pequeños con las horas reales y el impacto ([`CONTRIBUTING.md`](../CONTRIBUTING.md)).
3. Push antes de cerrar, y una línea en la bitácora del sprint.

Cada miércoles: horas de la semana con `git log`, comprobación del objetivo y día de la segunda sesión de la semana siguiente. Si el objetivo no se ha cumplido, se decide qué más se recorta en lugar de arrastrarlo.

## Sprints hasta el prototipo

El alcance está fijado en la [ADR 0006](decisiones/0006-alcance-del-prototipo.md): base técnica con interacción, por Quest Link ([ADR 0010](decisiones/0010-prototipo-por-quest-link.md)).

| Sprint | Fechas | Objetivo |
|--------|--------|----------|
| [01](sprints/sprint-01.md) · Pipeline Quest 2 | 1–14 oct | Entorno instalado y flujo de trabajo definido. **Sin proyecto:** pasa al sprint 02. |
| [02](sprints/sprint-02.md) · Proyecto y línea | 15–28 oct | ✅ TAKT corre por Link desde el repositorio, se coge un objeto con los mandos y un tramo de cinta en C++ transporta objetos, con estado de la máquina (marcha/parada). |
| [03](sprints/sprint-03.md) · Avería | 29 oct–11 nov | ✅ (pila sin reponer: recorte). Rendimiento por Link (TAKT-26, viene del sprint 02). Coger de una pila y colocar en la cinta. Una avería de principio a fin: aparece, para la máquina, se repara con una interacción física y la máquina vuelve a funcionar. Indicador mínimo de estado. |
| [04](sprints/sprint-04.md) · Estabilización | 12–26 nov | ✅ Build de Windows, bucle de juego ([ADR 0018](decisiones/0018-bucle-de-juego.md)) sin la partida contrarreloj (recorte), iluminación, documentación y release `prototipo`. Sin APK autónomo. |

## Semana a semana

Semanas de jueves a miércoles; la sesión del miércoles queda justo antes de la clase del jueves. Desde la semana 2 rige la [ADR 0013](decisiones/0013-ritmo-miercoles-y-sesion-elegida.md): los recortes que antes estaban previstos ya forman parte del objetivo, y la última columna dice qué se recorta si aun así no se llega.

| Semana | Sesiones | Objetivo (subido el miércoles) | Recorte si no se llega |
|--------|----------|-------------------------------|------------------------|
| 1 · 15–21 oct | 16, 19, 21 | Pendientes del 8 de octubre subidos. Proyecto C++ `TAKT/` desde la plantilla VR, con LFS, en el repositorio. Funciona por Link y se coge un objeto con los mandos. | Ninguno: es la base de todo lo demás. Se recupera el jueves o el fin de semana. |
| 2 · 22–28 oct | vie 23 (perdida), mié 28 | Cinta en C++ ✅ (adelantada al 21 oct). Rendimiento por Link a la frecuencia de las Quest 2 (TAKT-26) ❌: pasa a la semana 3. Estado de la máquina (marcha/parada) en C++ que para y arranca la cinta (TAKT-25) ✅. Cierre del sprint 02 y release `sprint-02` ✅. | Estado de la máquina conmutado desde un botón de depuración. |
| 3 · 29 oct–4 nov | jue 29, mié 4 | Rendimiento por Link a la frecuencia de las Quest 2 (TAKT-26, viene de la semana 2) ✅. Interacción genérica ✅ (TAKT-29). Pila que se repone ❌: recorte aplicado y colocar en la cinta (TAKT-30) pasa a la semana 4. Plan original: pila de objetos que se repone. Interacción genérica (agarrar y soltar) separada de la entrada. Colocar en la cinta desde la pila. `Accionar` pasa a la semana 4, con la avería. | La pila no se repone: objetos colocados a mano en el nivel. |
| 4 · 5–11 nov | jue 5 (sin gafas), mié 11 | Avería ✅, palanca ✅ y luz ✅ (TAKT-31/32/33). Colocar en la cinta ✅ con cubos colocados a mano (TAKT-30). Cierre del sprint 03 ✅. Plan original: una avería (atasco) que para la máquina y se repara con una palanca (`accionar`); la máquina vuelve a arrancar. Indicador de estado con una luz de color. Cierre del sprint 03 y release `sprint-03`. | La avería se provoca con un botón de depuración en vez de aparecer sola. |
| 5 · 12–18 nov | jue 12 (sin gafas); dom 15, lun 16 y mié 18 no se hicieron | Primera build de Windows ✅ (TAKT-36). Plan original: correcciones, rendimiento, documentación y release `prototipo`. | Solo correcciones bloqueantes y documentación. |
| 6 · 19–25 nov | jue 19 (sin gafas), dom 22, mié 25 | Bucle de juego ✅ (TAKT-37/38/39), iluminación ✅ y build de entrega ✅. Partida contrarreloj ❌ (TAKT-40, recortada). | Sin reloj; si tampoco, bucle sin marcador. |

Total previsto: unas 24 horas de mínimo (4 semanas × 6 h) desde el 22 de octubre. Con los recortes ya aplicados, el alcance cabe justo: las horas de más son el colchón.

## Hasta la Alpha

Alcance en la [ADR 0019](decisiones/0019-alcance-de-la-alpha.md): un turno de trabajo con pedido en las Quest 2 sin cable (APK), incidencias absurdas que se arreglan con un gesto físico ([ADR 0020](decisiones/0020-hibrido-cpp-blueprint-incidencias.md)), armario de herramientas, bot guía con un turno de tutorial y locomoción con joystick ([ADR 0021](decisiones/0021-locomocion.md)). Criterio: alguien que no lo ha jugado entiende qué hacer en un minuto sin que nadie se lo explique.

| Hito | Fecha | Contenido | Sprint |
|------|-------|-----------|--------|
| H1 | 9 dic | APK en las Quest 2, turno con pedido, base de incidencias y zona en gris con el armario. ❌ Sin sesiones: pasa entero a H2. | [05](sprints/sprint-05.md) |
| H2 | 23 dic | Lo de H1 y, si da tiempo: locomoción, NPC con bate, canasta y diana, sonido y vibración. Se enseña al tutor antes de las vacaciones. | [06](sprints/sprint-06.md) |
| H3 | 6 ene | Bot guía y turno de tutorial; un segundo turno más difícil. | — |
| H4 | 20 ene | Prueba del primer minuto con compañeros y arreglos. Si sobra tiempo, el dinosaurio y un pase visual *low-poly*. | — |
| Congelación | 21–27 ene | Nada nuevo: APK final, documentación y PR. Entrega el miércoles 27. | — |

| Sprint | Fechas | Objetivo |
|--------|--------|----------|
| [05](sprints/sprint-05.md) · Quest y turno | 26 nov–9 dic | ❌ H1. No hubo sesiones; todas las tareas pasan al sprint 06. |
| [06](sprints/sprint-06.md) · Quest y turno | 10–23 dic | H2: APK (TAKT-15, 19 y 20), sistema de incidencias (TAKT-43), turno con pedido (TAKT-44) y zona en gris con el armario (TAKT-45). |
