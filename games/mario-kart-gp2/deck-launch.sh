#!/usr/bin/env bash
# Mario Kart Arcade GP 2: arranque en la Deck (lo llama steamdeck.sh). Antes del juego,
# el menú de opciones (opciones.py, GTK con mando) salvo MENU=0 en
# opciones.conf; cambia user/settings.toml, el mismo archivo que el menú del
# juego (Esc, o Back+Start en el mando). El juego encuentra el disco en ISO/.
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

menu="$(sed -n 's/^[[:space:]]*MENU[[:space:]]*=[[:space:]]*\([01]\).*/\1/p' "$HERE/opciones.conf" 2>/dev/null | tail -1)"
if [[ "${menu:-1}" != 0 && -f "$HERE/opciones.py" ]] && command -v python3 >/dev/null; then
    rc=0
    env -u LD_LIBRARY_PATH python3 "$HERE/opciones.py" "$HERE/opciones.json" "$HERE" || rc=$?
    [[ $rc == 1 ]] && exit 0  # Salir: sin jugar (3 = no se pudo mostrar: se juega)
fi

# En el modo Juego, SDL puede creer que la ventana no tiene el foco y tirar
# los botones del mando (pasó en JSRF).
export SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1
cd "$HERE"
exec "$HERE/opengp-mkgp2" "$@"
