# 0023 — Automatización del editor y de Git por línea de comandos

- **Estado:** Aceptada
- **Fecha:** 2026-12-09
- **Tarea:** TAKT-46
- **Modifica:** el día a día de la [ADR 0009](0009-flujo-de-git.md) (el flujo de ramas y el formato de los commits no cambian)

## Contexto

En el sprint 05 no hubo sesiones de trabajo: no se mantuvo una frecuencia constante ([ADR 0022](0022-ritmo-por-hitos.md)). Con cuatro hitos hasta la Alpha, cambia también la forma de trabajar: hacer a mano con GitHub Desktop los commits, las PR y las fusiones es demasiado lento para ese ritmo.

UE 5.8 trae plugins oficiales para controlar el editor desde fuera (consultar el nivel, colocar actores, lanzar los tests de automatización). Si se activan en el `.uproject`, entran también en la build de las Quest 2.

## Decisión

- **Editor:** se abre con un lanzador local que activa los plugins oficiales de automatización de UE 5.8 por línea de comandos (`-EnablePlugins`), **no en el `.uproject`**, para que no entren en el APK.
- **Git:** commits, push y PR por línea de comandos (`git` y `gh`), con la identidad de siempre (`alvsheeesh`, correo noreply). El flujo de la [ADR 0009](0009-flujo-de-git.md) no cambia: ramas desde `develop`, PR a `develop` con merge commit y el hook `commit-msg`.
- **Fusión:** una PR a `develop` solo se fusiona con el OK explícito de Álvaro, después de revisarla.
- **Configuración personal** (el lanzador y los ficheros locales): fuera del repositorio, en `.git/info/exclude`.

**Prueba sin gafas:** con el editor abierto con el lanzador, una consulta de los actores de `L_Dev_Cinta` desde fuera devuelve la lista; el `.uproject` de `develop` no tiene los plugins; un commit de prueba en una rama sale solo a nombre de `alvsheeesh`. Que el APK no los lleva se comprueba en la build de TAKT-20.

## Alternativas descartadas

- **Plugins activados en el `.uproject`:** entrarían en la build de las Quest 2.
- **Plugins de automatización de terceros:** el oficial de UE 5.8 basta.
- **Seguir todo a mano con GitHub Desktop:** demasiado lento para el ritmo que piden los hitos.

## Consecuencias

- Las comprobaciones en el editor (capturas, lista de actores, tests) se pueden repetir sin hacerlas a mano.
- Si el editor se abre sin el lanzador, los plugins no se cargan: el proyecto funciona igual, pero sin automatización.
- La revisión de cada PR sigue siendo de Álvaro: nada llega a `develop` sin su OK.
