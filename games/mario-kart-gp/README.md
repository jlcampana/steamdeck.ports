# Mario Kart Arcade GP (Triforce) — `mario-kart-gp`

- Repo: https://github.com/OpenGP-dev/OpenGP (recompilación estática; trae
  también GP 2: [`mario-kart-gp2`](../mario-kart-gp2/README.md))
- Release usada: `OpenGP-<versión>-linux-x64.tar.gz` (el paquete del
  instalador: **sin el juego compilado**)
- Versión probada al descargar: v1.1.0
- Datos: `isos/Mario Kart Arcade GP (USA).iso` (`GGPE01`)
- En la Deck: Linux nativo

No hay versión específica para Steam Deck (ni en la release ni en la
documentación). RecompLauncher (que el README anuncia) solo instala GP 2 y
compila en el equipo del jugador: no nos sirve.

## Contenido de la release

El paquete del instalador: `OpenGP` (el lanzador, Qt, con `qt/`),
`opengp-cli` (el mismo instalador en línea de órdenes), `sdk/` (el runtime ya
compilado como librerías estáticas, con SDL3 e ImGui, y la configuración de
cada juego), `ISO/` (para los discos), documentación y licencias.

`opengp-cli` comprueba el disco (ID y SHA-1 del `main.dol`), convierte el
`main.dol` en C++ y lo compila y enlaza con el runtime **con el compilador
del sistema** (GCC ≥ 12 o Clang ≥ 16) en `opengp-mkgp1` / `opengp-mkgp2`,
junto al lanzador. SteamOS no tiene compilador: se hace aquí.

El ejecutable solo depende de `libstdc++`, `libm`, `libgcc_s` y `libc`
(GLIBC ≤ 2.38: compilado en Ubuntu 24.04); SDL3 va dentro. Vulkan.

## Datos del juego

`docs/game-files.md` del port: solo las versiones USA (`GGPE01` para GP,
`GGPE02` para GP 2), comprobadas por el SHA-1 del `main.dol`; ISO o GCM
sin comprimir. **El juego lee el disco al jugar**: lo busca en `ISO/` (o
`private/`) junto al ejecutable, o en `--iso`. `opengp-cli` guarda además la
ruta del disco en `user/images.toml` (absoluta): `build.sh` la borra y el
juego encuentra el disco en `ISO/`.

`isos/` tiene también `Mario Kart Arcade GP 2 (Japan).iso`: el port no la
admite.

## Build

```
games/mario-kart-gp/build.sh [-f] [iso]
```

Con [`tools/opengp.sh`](../../tools/opengp.sh) (común con GP 2): copia el
disco a `build/ISO/GGPE01.iso`, ejecuta `opengp-cli --only GGPE01` en el
contenedor (GCC 13; 78 archivos C++, ~8 min con 4 núcleos), quita lo que
solo sirve para compilar (lanzador, Qt, `opengp-cli`, `sdk/` salvo
`symbols.txt`, que el juego lee para sus informes) y deja
`user/settings.toml` con pantalla completa y partidas gratis. `build/`
363 MB (paquete 196 MB).

Probado desde otra ruta con `--headless --input …` (mando simulado):
encuentra el disco en `ISO/`, Vulkan, llega a «Do you have Mario card?» con
las partidas gratis del `settings.toml` (sin `--free-play`).

## Jugar

- **Instalar en la Deck:** `tools/package.sh mario-kart-gp` y «Ports por
  red» o el `.desktop` del paquete.
- **Usar `steamdeck.sh`** → `deck-launch.sh` → `opengp-mkgp1`. **Sin
  Proton.**
- **Menú de opciones** antes de jugar (`tools/deck/opciones.py` +
  `opciones.json`, con secciones de TOML): pantalla completa, proporción,
  resolución interna, VSync, volumen y partidas gratis, en
  `user/settings.toml` (el mismo archivo que el menú del juego). `MENU=0`
  en `opciones.conf` lo quita.
- Menú del juego: **Back+Start** en el mando (o Esc). F2: menú de pruebas
  de la recreativa.
- Todo en `user/` (tarjetas Mario, ajustes, controles, récords, capturas):
  `KEEP` de `game.conf`.
- Sin medir en la Deck. La resolución «según la pantalla» da ×2 a 800 de
  alto.

## Imagen Ubuntu 24.04 (contenedor de build)

La imagen común (`tools/docker/ubuntu-build.Dockerfile`, `build-essential`:
GCC 13), sin Dockerfile propio.
