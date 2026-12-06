#!/usr/bin/env bash
# Tatsunoko vs. Capcom: Ultimate All-Stars (Wii, TvC Stars), versión Linux
# nuestra. El port solo publica el instalador de Windows (un .exe que es un
# zip con el código y las herramientas); su runtime es Win32 puro. Aquí:
#   1. el disco se extrae con dolphin-tool (el flatpak de Dolphin del PC,
#      como el instalador del port) a work/disc/ (sys/ y files/);
#   2. en el contenedor, tools/emit.py y postpatch.py del port pasan
#      sys/main.dol a C (gen/), y se compila con la capa de Win32 de
#      games/tatsunoko-vs-capcom/linux/ (POSIX, SDL2, cairo/pango; solo
#      Vulkan) y el parche patches/0001-linux.patch (work/src es un repo
#      git: commit «base» = código del port);
#   3. build/ = dist/ del port + tvc + juego/DATA/{sys,files} (enlaces duros
#      a work/disc) + el menú de opciones (tvc.ini).
# Solo vale el disco europeo STKP08 (tools/checkdol.py: SHA-1 de main.dol).
# Resultado: games/tatsunoko-vs-capcom/build (ejecutable: tvc).
#
# Uso: games/tatsunoko-vs-capcom/build.sh [-f] [iso]
#   -f          build limpio (el anterior pasa a build.old/)
#   -h, --help  muestra esta ayuda
#   iso         por defecto, la primera .iso de isos/ con id STKP08
source "$(dirname "${BASH_SOURCE[0]}")/../../tools/lib.sh"

FORCE=0
if [[ "${1:-}" == "-f" ]]; then FORCE=1; shift; fi
WORK="$GAME_DIR/work"
DOLPHIN=(flatpak run --filesystem="$ROOT" --filesystem="$ISOS_REAL" --command=dolphin-tool org.DolphinEmu.dolphin-emu)

disc_id() { head -c 6 "$1" 2>/dev/null; }
if [[ -n "${1:-}" ]]; then
    ISO="$(realpath "$1")"
else
    ISO=""
    for f in "$ISOS"/*.iso; do
        [[ "$(disc_id "$f")" == STKP08 ]] && { ISO="$(realpath "$f")"; break; }
    done
    [[ -n "$ISO" ]] || die "No hay en isos/ una .iso del disco europeo (STKP08). La americana (STKE08) y la japonesa no valen."
fi

require_latest
require_file "$ISO"
id="$(disc_id "$ISO")"
[[ "$id" == STKP08 || "$ISO" != *.iso ]] || die "$ISO es $id: el port solo admite el disco europeo STKP08"
flatpak info org.DolphinEmu.dolphin-emu >/dev/null 2>&1 \
    || die "Falta Dolphin (flatpak org.DolphinEmu.dolphin-emu): extrae el disco con dolphin-tool"

# 1. Disco -> work/disc/DATA (se rehace si cambia la ISO)
stamp="$(stat -c '%s %Y' "$ISO") $ISO"
if [[ "$(cat "$WORK/disc/.iso" 2>/dev/null)" != "$stamp" ]]; then
    log "Extrayendo el disco con dolphin-tool"
    rm -rf "$WORK/disc"; mkdir -p "$WORK/disc"
    "${DOLPHIN[@]}" extract -i "$ISO" -o "$WORK/disc" -g -q
    [[ -f "$WORK/disc/DATA/sys/main.dol" ]] || die "dolphin-tool no dejó DATA/sys/main.dol"
    echo "$stamp" > "$WORK/disc/.iso"
fi
python3 -I "$LATEST/fuente/tools/checkdol.py" "$WORK/disc/DATA/sys/main.dol" \
    || die "main.dol no es el del disco europeo STKP08"

# 2. Código: work/src = fuente/ de la release + nuestro parche
tag="$(release_tag)"
if [[ "$(cat "$WORK/src/.steamdeck-ports-tag" 2>/dev/null)" != "$tag" ]]; then
    log "Preparando work/src ($tag) con patches/0001-linux.patch"
    rm -rf "$WORK/src" "$WORK/build"
    cp -a "$LATEST/fuente" "$WORK/src"
    git -C "$WORK/src" init -q
    git -C "$WORK/src" add -A
    git -C "$WORK/src" -c user.name=steamdeck-ports -c user.email=steamdeck-ports@localhost commit -qm base
    git -C "$WORK/src" apply "$GAME_DIR/patches/0001-linux.patch"
    echo "$tag" > "$WORK/src/.steamdeck-ports-tag"
fi
cat > "$WORK/compile.sh" <<'EOF'
set -euo pipefail
src="$1" dol="$2" build="$3"
sum="$(sha1sum "$dol" | cut -d' ' -f1)"
if [[ "$(cat "$src/gen/.dol" 2>/dev/null)" != "$sum" ]]; then
    echo "[tvc] main.dol -> C (emit.py)"
    rm -rf "$src/gen"
    python3 "$src/tools/emit.py" "$dol" "$src/gen" > /dev/null
    python3 "$src/tools/postpatch.py" "$src/gen"
    echo "$sum" > "$src/gen/.dol"
fi
cmake -S "$src/../../linux" -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DTVC_SRC="$src" > /dev/null
cmake --build "$build" -j "$(nproc)"
EOF
CONTAINER_WORKDIR="$WORK" run_in_container bash "$WORK/compile.sh" "$WORK/src" "$WORK/disc/DATA/sys/main.dol" "$WORK/build"

# 3. build/
prepare_build "$FORCE"
rm -rf "$BUILD/fuente" "$BUILD/herramientas" "$BUILD/LEEME.txt" "$BUILD/Mejorar_videos.bat"
cp -a "$WORK/src/dist/." "$BUILD/"
rm -f "$BUILD"/*.bat
mv "$BUILD/LEEME.txt" "$BUILD/LEEME-port.txt"
install -m755 "$WORK/build/tvc" "$BUILD/tvc"
rm -rf "$BUILD/juego"; mkdir -p "$BUILD/juego/DATA"
cp -al "$WORK/disc/DATA/sys" "$WORK/disc/DATA/files" "$BUILD/juego/DATA/"
# tvc.ini para la Deck: pantalla completa y en español (al reinstalar, el
# instalador conserva el del jugador: KEEP en game.conf).
sed -i -e 's/^fullscreen=.*/fullscreen=1/' -e 's/^language=.*/language=5/' "$BUILD/tvc.ini"
install -m755 "$GAME_DIR/deck-launch.sh" "$BUILD/deck-launch.sh"
install -m644 "$ROOT/tools/deck/opciones.py" "$GAME_DIR/opciones.json" "$BUILD/"
check_absolute_paths
write_steamdeck_launcher deck-launch.sh
finish_build
