# Funciones para Mario Kart Arcade GP y GP 2 (OpenGP: recompilación estática
# de la Triforce). Se carga desde el build.sh del juego, después de
# tools/lib.sh.
#
# La release de Linux es el paquete del instalador: el lanzador (OpenGP, Qt),
# opengp-cli y el runtime ya compilado (sdk/). opengp-cli convierte el
# main.dol del disco en C++ y lo compila y enlaza con el compilador del
# sistema (GCC >= 12 o Clang >= 16; SteamOS no tiene), así que aquí se hace
# en el contenedor (GCC 13). El juego lee el disco al jugar: va en ISO/, donde
# lo busca él solo. Partidas y ajustes en user/ (junto al ejecutable).

# opengp_build <id del juego> <ejecutable> <iso>  (tras prepare_build)
# Deja en build/ el ejecutable, ISO/<id>.iso, la documentación y las
# licencias. Fuera el lanzador (Qt), opengp-cli y sdk/: solo sirven para
# compilar.
opengp_build() {
    local id="$1" exe="$2" iso="$3"
    require_container_path "$iso"

    mkdir -p "$BUILD/ISO"
    if ! cmp -s "$iso" "$BUILD/ISO/$id.iso" 2>/dev/null; then
        log "Copiando el disco en build/ISO/$id.iso"
        rm -f "$BUILD/ISO/"*.iso
        cp --reflink=auto "$iso" "$BUILD/ISO/$id.iso"
    fi

    if [[ ! -x "$BUILD/$exe" ]]; then
        [[ -x "$BUILD/opengp-cli" ]] || die "No está opengp-cli en build/ (¿build a medias? usa -f)"
        log "Compilando $exe desde el disco (opengp-cli, en el contenedor)"
        # --only: solo este juego. Lo de images.toml (ruta del disco) se
        # quita después: el juego encuentra el disco en ISO/.
        run_in_container ./opengp-cli --only "$id" --jobs "$(nproc)" "ISO/$id.iso"
        [[ -x "$BUILD/$exe" ]] || die "opengp-cli no dejó $exe"
    fi

    log "Quitando lo que solo sirve para compilar (lanzador, Qt, opengp-cli, sdk/)"
    # De sdk/ solo symbols.txt: el juego lo lee para poner nombres en sus
    # informes de errores.
    local sym="sdk/games/${exe#opengp-}/config/symbols.txt"
    rm -rf "$BUILD/sdk"
    [[ -f "$LATEST/$sym" ]] && install -D -m 644 "$LATEST/$sym" "$BUILD/$sym"
    rm -rf "$BUILD/OpenGP" "$BUILD/qt" "$BUILD/qt.conf" "$BUILD/opengp-cli" \
        "$BUILD/recomplauncher.json" "$BUILD/build"
    # Guarda la ruta del disco con que se compiló (la del contenedor).
    rm -f "$BUILD/user/images.toml"

    # Ajustes iniciales para la Deck (el resto, los del juego; el juego
    # acepta el archivo a medias): pantalla completa y partidas gratis (sin
    # ellas, Back mete una moneda). Se cambian en el menú de opciones o en
    # el del juego (Esc, o Back+Start).
    mkdir -p "$BUILD/user"
    if [[ ! -f "$BUILD/user/settings.toml" ]]; then
        printf '[video]\nfullscreen = true\n\n[game]\nfree_play = true\n' > "$BUILD/user/settings.toml"
    fi
}

# opengp_deck_files: menú de opciones con mando (común: tools/deck/opciones.py)
# antes del juego, sobre user/settings.toml; lo arranca deck-launch.sh del
# juego (games/<id>/).
opengp_deck_files() {
    install -m 755 "$GAME_DIR/deck-launch.sh" "$BUILD/deck-launch.sh"
    install -m 755 "$ROOT/tools/deck/opciones.py" "$BUILD/opciones.py"
    install -m 644 "$GAME_DIR/opciones.json" "$BUILD/opciones.json"
}
