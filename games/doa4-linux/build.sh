#!/usr/bin/env bash
# Dead or Alive 4 Online, nativo de Linux: release oficial (desde la 0.4.x) + juego extraído de la ISO.
# Resultado: games/doa4-linux/build (en la Deck se lanza con steamdeck.sh, sin Proton).
#
# Uso: games/doa4-linux/build.sh [-f] [ruta.iso]
#   -f        build limpio (el anterior pasa a build.old/)
#   -h, --help  muestra esta ayuda
#   ruta.iso  por defecto isos/DOA4.iso
#
# Hasta la 0.3.8 no había release de Linux y se compilaba aquí (ver README).
source "$(dirname "${BASH_SOURCE[0]}")/../../tools/lib.sh"

XEX_SHA1="af8011945037b37c98fb8a78d5a4e844dd56c33f"   # docs/BUILDING.md del port, sección 1
FORCE=0
if [[ "${1:-}" == "-f" ]]; then FORCE=1; shift; fi
ISO="$(realpath "${1:-$ISOS/DOA4.iso}")"

require_latest
[[ -x "$LATEST/dead_or_alive_4" ]] || die "latest/ no trae dead_or_alive_4 (./update.sh -f doa4-linux)"
require_file "$ISO"
require_extract_xiso
(cd "$LATEST" && sha256sum -c --quiet SHA256SUMS.txt) || die "Los archivos de latest/ no cuadran con SHA256SUMS.txt"

prepare_build "$FORCE"

if [[ -f "$BUILD/game/default.xex" ]]; then
    log "game/ ya contiene default.xex"
else
    log "Extrayendo $(basename "$ISO") en game/ (unos 7 GB)"
    rm -rf "$BUILD/game"; mkdir -p "$BUILD/game"
    "$EXTRACT_XISO" -q -x "$ISO" -d "$BUILD/game"
fi
[[ "$(sha1sum "$BUILD/game/default.xex" | cut -d' ' -f1)" == "$XEX_SHA1" ]] \
    || die "game/default.xex no es el de DOA4 (USA, Europe) (Rev 1) (SHA-1 $XEX_SHA1)"
log "SHA-1 de default.xex correcto"

# Bañadores de DOAX2 (doax2-suits.sh): la caché solo vale para la versión de
# DOA4 con que se hizo.
SUITS="$GAME_DIR/work/doax2_suits"
if [[ -f "$SUITS/manifest.txt" && "$(cat "$SUITS/.release-tag" 2>/dev/null)" == "$(release_tag)" ]]; then
    log "Copiando los trajes de DOAX2 en user_data/doax2_suits"
    rm -rf "$BUILD/user_data/doax2_suits"
    mkdir -p "$BUILD/user_data"
    cp -a --reflink=auto "$SUITS" "$BUILD/user_data/doax2_suits"
    rm -f "$BUILD/user_data/doax2_suits/.release-tag"
else
    log "Sin trajes de DOAX2 de esta versión (games/doa4-linux/doax2-suits.sh y otro build)"
fi

check_absolute_paths
write_steamdeck_launcher dead_or_alive_4
# user_data/ y no user/ (lo normal del port desde la 0.4.25): ahí están ya las
# partidas de la Deck.
sed -i 's|^exec "$HERE/dead_or_alive_4"|exec "$HERE/dead_or_alive_4" --game_data_root="$HERE/game" --user_data_root="$HERE/user_data"|' \
    "$BUILD/steamdeck.sh"
grep -q -- '--game_data_root' "$BUILD/steamdeck.sh" || die "No se pudo añadir --game_data_root a steamdeck.sh"
finish_build
