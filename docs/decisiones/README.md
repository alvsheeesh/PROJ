# Registro de decisiones

Cada decisión relevante de arquitectura o de proceso se documenta en un fichero numerado (formato ADR ligero): contexto, decisión, alternativas descartadas y consecuencias. Una decisión no se edita cuando se cambia de idea: se crea una nueva que la sustituye.

| Nº | Decisión | Estado | Fecha |
|----|----------|--------|-------|
| [0001](0001-gestion-con-jira.md) | Gestión del proyecto con Jira (Scrum) | Aceptada | 2026-09-29 |
| [0002](0002-github-con-git-lfs.md) | Repositorio público en GitHub con Git LFS | Aceptada | 2026-09-29 |
| [0003](0003-politica-de-assets-repo-publico.md) | Política de assets en un repositorio público | Aceptada | 2026-09-29 |
| [0004](0004-unreal-5-7-launcher-meta-xr.md) | Unreal Engine 5.7 del Launcher con el Meta XR Plugin | Sustituida por 0005 | 2026-09-29 |
| [0005](0005-unreal-5-8-meta-xr-v207.md) | Unreal Engine 5.8 del Launcher con el Meta XR Plugin v207 | Aceptada (plugin aplazado por 0010) | 2026-10-01 |
| [0006](0006-alcance-del-prototipo.md) | Alcance del prototipo (19 nov 2026) | Aceptada | 2026-10-01 |
| [0007](0007-bitacora-por-sprint.md) | Documentación de avances: bitácora por sprint | Aceptada | 2026-10-01 |
| [0008](0008-toolchain-android-sin-android-studio.md) | Toolchain de Android con las command-line tools, sin Android Studio | Aceptada (aplazada por 0010, vuelve con 0019) | 2026-10-01 |
| [0009](0009-flujo-de-git.md) | Flujo de Git: ramas, pull requests y formato de los commits | Aceptada | 2026-10-08 |
| [0010](0010-prototipo-por-quest-link.md) | Prototipo por Quest Link con OpenXR | Aceptada | 2026-10-15 |
| [0011](0011-ritmo-de-trabajo.md) | Ritmo de trabajo: mínimo semanal y push por sesión | Sustituida por 0013 | 2026-10-15 |
| [0012](0012-cinta-por-fisica.md) | Cinta transportadora por física | Aceptada | 2026-10-21 |
| [0013](0013-ritmo-miercoles-y-sesion-elegida.md) | Ritmo de trabajo: miércoles fijo y una segunda sesión elegida cada semana | Sustituida por 0022 | 2026-10-22 |
| [0014](0014-estado-de-la-linea.md) | Estado de la línea: actor de control con modelo mixto | Aceptada | 2026-10-22 |
| [0015](0015-rendimiento-por-link.md) | Rendimiento por Link: luz movible con sombras en cascada y sin funciones que no se usan | Aceptada | 2026-10-29 |
| [0016](0016-interaccion-generica.md) | Interacción genérica: componentes en C++ para coger y soltar | Aceptada | 2026-10-29 |
| [0017](0017-averia-palanca-y-luz.md) | Avería de principio a fin: atasco aleatorio, palanca accionable y luz de estado | Aceptada | 2026-11-05 |
| [0018](0018-bucle-de-juego.md) | Bucle de juego mínimo para el prototipo | Aceptada (alcance sustituido por 0019) | 2026-11-19 |
| [0019](0019-alcance-de-la-alpha.md) | Alcance de la Alpha (28 de enero de 2027) | Aceptada | 2026-12-09 |
| [0020](0020-hibrido-cpp-blueprint-incidencias.md) | Arquitectura híbrida C++/Blueprint y sistema de incidencias | Aceptada | 2026-12-09 |
| [0021](0021-locomocion.md) | Locomoción: joystick, giro por pasos y una zona pequeña | Aceptada | 2026-12-09 |
| [0022](0022-ritmo-por-hitos.md) | Ritmo de trabajo por hitos | Aceptada | 2026-12-09 |
| [0023](0023-automatizacion-por-linea-de-comandos.md) | Automatización del editor y de Git por línea de comandos | Aceptada | 2026-12-09 |

## Plantilla

```markdown
# NNNN — Título

- **Estado:** Propuesta | Aceptada | Sustituida por NNNN | Aplazada por NNNN
- **Fecha:** AAAA-MM-DD

## Contexto
## Decisión
## Alternativas descartadas
## Consecuencias
```
