# Sprint 06 — Quest y turno

- **Fechas:** 2026-12-10 → 2026-12-23 (se planifica el 9)
- **Objetivo:** hito H2 ([ADR 0022](../decisiones/0022-ritmo-por-hitos.md)). TAKT corre en las Quest 2 sin cable (APK). La partida es un turno con pedido, con principio y final. Las averías pasan a un sistema de incidencias (base en C++ e incidencias en Blueprint) con el atasco migrado. Puesto en gris con el armario de herramientas. Si da tiempo: locomoción, NPC con bate, canasta y diana, sonido y vibración. Se enseña al tutor antes de las vacaciones.
- **Release:** `sprint-06`, al cierre de H2 (23 de diciembre), sobre `main`, como el resto de sprints ([ADR 0001](../decisiones/0001-gestion-con-jira.md)). Si el APK ya existe, va adjunto.

## Planificación

Es el objetivo de H1, que no se cumplió en el sprint 05, más lo de H2 si da tiempo. Alcance en la [ADR 0019](../decisiones/0019-alcance-de-la-alpha.md).

| Orden | Tarea | Qué |
|-------|-------|-----|
| 1 | TAKT-42 | Revisión de los sprints 04 y 05, ADR 0019-0023 y planificación por hitos |
| 2 | TAKT-15 → TAKT-19 → TAKT-20 | APK en las Quest 2 sin cable: SDK y NDK, firma, build y despliegue |
| 3 | TAKT-43 | Sistema de incidencias con el atasco migrado ([ADR 0020](../decisiones/0020-hibrido-cpp-blueprint-incidencias.md)) |
| 4 | TAKT-44 | Turno con pedido |
| 5 | TAKT-45 | Zona en gris con el armario de herramientas ([ADR 0021](../decisiones/0021-locomocion.md)) |
| — | TAKT-46 | Entorno de desarrollo ([ADR 0023](../decisiones/0023-automatizacion-por-linea-de-comandos.md)) |

Riesgos:
- Nunca se ha hecho un APK de TAKT: el rendimiento y el render en las Quest 2 están sin probar. Por eso va primero.
- Es el hito más cargado: arrastra todo H1.
- Las incidencias necesitan clases nuevas en C++, que se compilan con el editor cerrado.

## Bitácora

### 2026-12-09 (miércoles)
- Sesión desde las 16:14. Sprint 05 cerrado en Jira sin ninguna tarea hecha y sprint 06 creado con TAKT-15, 19, 20, 42, 43, 44, 45 y 46.
- TAKT-42: revisión y retrospectiva de los sprints 04 y 05, ADR 0019 a 0023 y planificación por hitos hasta la Alpha.
- Comprobado en el editor: `BP_XRPawn` ya gira por pasos (45°), pero `IA_Move` hace teletransporte y no hay desplazamiento continuo ni viñeta ([ADR 0021](../decisiones/0021-locomocion.md)).

### 2026-12-10 (jueves)
- Sesión desde las 18:00, sin gafas. TAKT-43: incidencia base `AIncident` (para la línea al empezar y la arranca al resolverse) y `UIncidentDirectorComponent`, que provoca una incidencia al azar cada 15-30 s mientras la línea va. Primera incidencia en Blueprint: `BP_Incidencia_Atasco`, que se arregla con la palanca. En `L_Dev_Cinta` el director sustituye a «Averías aleatorias» y la palanca ya no repara la línea por su cuenta ([ADR 0020](../decisiones/0020-hibrido-cpp-blueprint-incidencias.md)).
- Pruebas: 4 tests de automatización `TAKT.Incidencias` en verde (empieza y se arregla, no empieza con la línea parada, la palanca arregla el atasco y el director las provoca). En el Play del editor, el director paró la línea a los 21,7 s (luz roja) y `ke * Actuate` la arrancó; con la línea en marcha, la palanca solo deja un aviso en el log.
- El mapa estaba en solo lectura porque los `.umap` son bloqueables en LFS ([ADR 0002](../decisiones/0002-github-con-git-lfs.md)): se bloquea con `git lfs lock` antes de guardar y se libera al fusionar.
