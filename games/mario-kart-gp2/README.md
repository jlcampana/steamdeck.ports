# Mario Kart Arcade GP 2 (Triforce) — `mario-kart-gp2`

- Repo: https://github.com/OpenGP-dev/OpenGP (recompilación estática; trae
  también GP 1: [`mario-kart-gp`](../mario-kart-gp/README.md))
- Release usada: `OpenGP-<versión>-linux-x64.tar.gz` (el paquete del
  instalador: **sin el juego compilado**)
- Versión probada al descargar: v1.1.0
- Datos: `isos/Mario Kart Arcade GP 2 (USA).iso` (`GGPE02`; la japonesa no
  la admite)
- En la Deck: Linux nativo

Es el mismo port y el mismo build que GP 1 con el otro disco: release,
datos del juego, `opengp-cli` y lo que se quita están en el
[README de `mario-kart-gp`](../mario-kart-gp/README.md). Dos ids para tener
dos juegos en Steam (decisión del usuario, 2026-12-06).

## Build

```
games/mario-kart-gp2/build.sh [-f] [iso]
```

Con [`tools/opengp.sh`](../../tools/opengp.sh): disco en
`build/ISO/GGPE02.iso`, `opengp-cli --only GGPE02` en el contenedor
(~8 min con 4 núcleos), `opengp-mkgp2`. `build/` 509 MB.

Probado desde otra ruta con `--headless --input …`: Vulkan, llega a la
elección de clase («Grand Prix Mode class select») con partidas gratis, y
acepta el `settings.toml` que escribe el menú de opciones.

## Jugar

- **Instalar en la Deck:** `tools/package.sh mario-kart-gp2` y «Ports por
  red» o el `.desktop` del paquete.
- **Usar `steamdeck.sh`** → `deck-launch.sh` → `opengp-mkgp2`. **Sin
  Proton.**
- **Menú de opciones** antes de jugar: como en GP 1 y además «el freno
  vuelve atrás en los menús» (solo GP 2). `MENU=0` en `opciones.conf` lo
  quita.
- Menú del juego: **Back+Start** (o Esc). Time Attack: mantener B (cancelar)
  al elegir la clase. Fantasmas en `user/ghosts/GGPE02/`.
- Todo en `user/`: `KEEP` de `game.conf`.
- Sin medir en la Deck.

## Imagen Ubuntu 24.04 (contenedor de build)

La imagen común (`tools/docker/ubuntu-build.Dockerfile`, GCC 13), sin
Dockerfile propio.
