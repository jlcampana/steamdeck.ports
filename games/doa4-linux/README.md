# Dead or Alive 4 Online, Linux nativo — `doa4-linux`

El port de Dead or Alive 4 (Xbox 360) en su **versión oficial para Linux**,
sin Proton. Sustituye a [`doa4`](../doa4/README.md) (la de Windows).

- Repo: https://github.com/dwreckgg/doa4-online (recompilación estática con el
  ReXGlue SDK)
- Release usada: `DOA4-alpha-v…-Linux-x64.tar.gz` (prerelease; `update.sh`
  coge la más reciente). Lleva sus bibliotecas y pide glibc ≥ 2.35.
- ISO: `isos/DOA4.iso` (Rev 1, `default.xex` con SHA-1
  `af8011945037b37c98fb8a78d5a4e844dd56c33f`).
- **Online:** con todos los de la misma release, en Windows o Linux.

Hasta la alpha-v0.3.8 no había release de Linux y se compilaba aquí, con dos
parches del SDK. Se quitó el 2026-12-25, al pasar a la 0.4.47 (el script y
los parches están en el historial de git).

## Build

```
games/doa4-linux/build.sh            # isos/DOA4.iso
```

Comprueba `SHA256SUMS.txt`, copia la release en `build/` y extrae la ISO en
`build/game` (unos 7 GB). Sin contenedor.

## Jugar

- `steamdeck.sh` lanza `dead_or_alive_4 --game_data_root=<carpeta>/game
  --user_data_root=<carpeta>/user_data` (rutas de la instalación, calculadas
  al arrancar; el port usa `user/` por defecto, pero las partidas de la Deck
  ya estaban en `user_data/`): no sale la pantalla de configuración ni hace falta
  `post-install.sh`.
- Ajustes: `dead_or_alive_4.toml` y `logs/` junto al ejecutable.
- Instalar: `tools/package.sh doa4-linux` y el instalador, como los demás.
  En Steam sale como «Dead or Alive 4 (Linux)», con las mismas imágenes que
  `doa4`. Notas del paquete: `deck-notes.md`.

## Bañadores de DOAX2

La versión actual importa 367 (~575 MB). No van en el paquete: se importan una
vez en la Deck desde el juego (Esc → Extras → «Import DOAX2 swimsuits…», con la
carpeta `~/Games/doax2-linux/game`) y se conservan al actualizar. Desde SSH, ver
`CLAUDE.md`, 2026-12-25. Si `doax2-suits.sh` los ha generado en el PC para esa
misma versión, `build.sh` los mete en el paquete.

## Probado con la versión compilada aquí (2026-11-25, alpha-v0.3.8)

- `ldd` desde otra ruta: `librexruntime.so` y `libTracyClient.so` salen de
  la carpeta del juego (RUNPATH `$ORIGIN`); el resto es del sistema (glibc
  ≥ 2.38, GLIBCXX ≥ 3.4.32, X11/xcb/wayland; SDL3 va dentro de
  `librexruntime.so`). Vulkan y el audio se abren con `dlopen`.
- Arranca con Vulkan (RADV, RX 6400): vídeo de intro, título, «PRESS START»
  y la demo, a 60 fps.
- **Congelaciones al arrancar en este PC:** 2 de cada 5 arranques se quedan
  parados (antes del vídeo o justo después; el log repite `FREEZE: no fiber
  progress`); con `taskset -c 0,1` (2 núcleos), 4 de 4. El SDK solo fija
  cada hilo del juego a un núcleo (como en la Xbox 360) si hay **6 o más
  procesadores lógicos** (`src/system/xthread.cpp`, `SetActiveCpu`: «Too few
  processor cores - scheduling will be wonky»); este PC tiene 4. La Deck
  tiene 8, como los equipos donde upstream lo probó sin problemas (también
  una Deck). La versión de Windows con Proton no se congela en este PC.
- **En la Deck funciona bien** (prueba del usuario, 2026-11-26).
- `/dev/shm`: cada partida dejaba `xenia_memory_*` (4,8 GB, en RAM hasta
  reiniciar). Arreglado con `patches/rexglue-sdk/0001-linux-shm.patch`
  (`shm_unlink` al crearla; `build.sh` lo aplica al SDK).
- **Espera activa** (2026-11-27): `WaitMultiple` del SDK
  (`src/core/threading_posix.cpp`) truncaba a milisegundos el tiempo que
  quedaba; las esperas «alertables» van en tramos de 1 ms, así que dormía
  0 y daba vueltas: un núcleo entero (el hilo `Audio Worker`), que en la
  Deck (límite de 15 W) quita potencia a la GPU. Arreglado con
  `patches/rexglue-sdk/0002-linux-espera-activa.patch` (duerme el tiempo
  exacto). doax2-linux y tekken6 ya lo traen arreglado por su port;
  lollipop-chainsaw (SDK v0.11) espera de otra forma.
