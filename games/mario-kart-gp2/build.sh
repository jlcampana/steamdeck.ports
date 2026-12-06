#!/usr/bin/env bash
# Mario Kart Arcade GP 2 (Triforce, OpenGP): el paquete de Linux de la release compila el
# juego desde el disco con opengp-cli y el compilador del sistema; aquí, en
# el contenedor (tools/opengp.sh). El disco va también en build/ISO/: el
# juego lo lee al jugar. Antes del juego, el menú de opciones
# (tools/deck/opciones.py) sobre user/settings.toml.
# Resultado: games/mario-kart-gp2/build (ejecutable: opengp-mkgp2).
#
# Uso: games/mario-kart-gp2/build.sh [-f] [iso]
#   -f          build limpio (el anterior pasa a build.old/)
#   -h, --help  muestra esta ayuda
#   iso         por defecto "isos/Mario Kart Arcade GP 2 (USA).iso" (GGPE02)
source "$(dirname "${BASH_SOURCE[0]}")/../../tools/lib.sh"
source "$ROOT/tools/opengp.sh"

FORCE=0
if [[ "${1:-}" == "-f" ]]; then FORCE=1; shift; fi
ISO="$(realpath "${1:-$ISOS/Mario Kart Arcade GP 2 (USA).iso}")"

require_latest
require_file "$ISO"

prepare_build "$FORCE"
opengp_build GGPE02 opengp-mkgp2 "$ISO"
opengp_deck_files opengp-mkgp2
check_absolute_paths
write_steamdeck_launcher deck-launch.sh
finish_build
