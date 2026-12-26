# steamdeck.ports

Scripts para descargar, preparar y empaquetar ports nativos (recompilaciones
estáticas) de juegos de Xbox / Xbox 360 (y algunos de PS2, PS3 y
recreativa) para jugarlos en una Steam Deck.

El proyecto **no incluye ningún archivo de juego**. Las ISOs y paquetes se
aportan desde copias propias y quedan fuera de git (`isos/`).

## Juegos

| id (`games/<id>`)  | Juego | Repo | Archivo de release | Plataforma en la Deck | ISO / assets |
|---|---|---|---|---|---|
| `doaxtreme`        | Dead or Alive Xtreme Beach Volleyball | [NoRain211/doaxbv-re](https://github.com/NoRain211/doaxbv-re/releases) | `DOAXBV-<v>-Linux.zip` | Linux nativo (compilar) | `isos/DOAXtreme.iso` |
| `doa3`             | Dead or Alive 3 | [NoRain211/doa3-re](https://github.com/NoRain211/doa3-re/releases) | `DOA3-<v>-Linux.tar.gz` | Linux nativo (compilar) | `isos/DOA3.iso` |
| `doa2u`            | Dead or Alive 2 Ultimate | [NoRain211/doa2u-re](https://github.com/NoRain211/doa2u-re/releases) | `DOA2U-<v>-Alpha-Linux.zip` | Linux nativo (compilar) | `isos/DOA2U.iso` |
| `doa1u`            | Dead or Alive 1 Ultimate | [vini1264/DOA1U-XBERecomp](https://github.com/vini1264/DOA1U-XBERecomp/releases) | `DOA1U-XBERecomp.zip` | Windows → **Proton** | `isos/DOA2U.iso` (*) |
| `castlevania-son`  | Castlevania: Symphony of the Night (XBLA) | [birabittoh/NocturneRecomp](https://github.com/birabittoh/NocturneRecomp/releases) | `nocturnerecomp-<v>-linux-amd64.tar.gz` | Linux nativo (binario) | `isos/Castlevania SON/` (paquetes STFS) |
| `doa4`             | Dead or Alive 4 Online (**obsoleto**: lo sustituye `doa4-linux`) | [dwreckgg/doa4-online](https://github.com/dwreckgg/doa4-online/releases) | `DOA4-alpha-v<v>-win64.zip` (solo prereleases) | Windows → **Proton** (+ arreglo del puerto 1000 hasta 0.3.7) | `isos/DOA4.iso` |
| `doa4-linux`       | Dead or Alive 4 Online (Linux nativo) | [dwreckgg/doa4-online](https://github.com/dwreckgg/doa4-online/releases) | `…-Linux-x64.tar.gz` (prerelease) | Linux nativo, release oficial; online con todos los de la misma versión | `isos/DOA4.iso` |
| `doax2`            | Dead or Alive Xtreme 2 Recomp (**obsoleto**: lo sustituye `doax2-linux`) | [hibikifukui22/Dead-or-Alive-Xtreme-2-Recompilation](https://github.com/hibikifukui22/Dead-or-Alive-Xtreme-2-Recompilation/releases) | `DOAX2-Recomp-v<v>-win64.zip` | Windows → **Proton** (con su lanzador) | `isos/DOAX2.iso` |
| `doax2-linux`      | Dead or Alive Xtreme 2 Recomp (Linux nativo) | [hibikifukui22/Dead-or-Alive-Xtreme-2-Recompilation](https://github.com/hibikifukui22/Dead-or-Alive-Xtreme-2-Recompilation/releases) | `DOAX2-Recomp-v<v>-source.zip` | Linux nativo **compilado aquí** (SDK + codegen + juego, ~18 min; sin lanzador) | `isos/DOAX2.iso` (o el juego de doax2) |
| `drakengard3`      | Drakengard 3 (PS3) | [soyjxck/dod3-recomp](https://github.com/soyjxck/dod3-recomp/releases) | `dod3-recomp-<v>-linux-x86_64.tar.gz` (solo prereleases) | Linux nativo (binario; instala el juego en el PC) | `isos/Drakengard3.iso` (descifrada) + update 1.01 `.pkg` |
| `vf3tb`            | Virtua Fighter 3 Team Battle (arcade Model 3) | [mr-finster/vf3-recomp](https://github.com/mr-finster/vf3-recomp/releases) | `VirtuaFighter3Recomp-deck.tar.gz` (**versión para Steam Deck**) | Linux nativo (binario) | `isos/VF33tb.zip` (set de MAME vf3tb completo) |
| `urban-reign`      | Urban Reign (PS2) | [thiagordsfx/urban-reign-recomp](https://github.com/thiagordsfx/urban-reign-recomp/releases) | `UrbanReignPC-<v>-linux-x86_64.tar.gz` | Linux nativo (binario) | `isos/UrbanReign.chd` (→ `.iso`) |
| `soulcalibur`      | SoulCalibur (Dreamcast) | [enrique363/voldorium](https://github.com/enrique363/voldorium/releases) | `Voldorium-<v>-linux.tar.gz` | Linux nativo (binario + `sc_game.so` generado del disco) | `isos/SoulCalibur.chd` (→ `.gdi`) |
| `soulcalibur2`     | Soulcalibur II (Xbox) | [tmcleroy/soulcalibur2-recomp](https://github.com/tmcleroy/soulcalibur2-recomp/releases) | `Soulcalibur2Recomp-linux-x86_64.tar.gz` | Linux nativo (binario, con su launcher) | `isos/Soulcalibur2.iso` (USA) |
| `jsrf`             | Jet Set Radio Future (Xbox) | [spriteice/JSRF-PC](https://github.com/spriteice/JSRF-PC/releases) | `JSRF-PC-<v>-linux-x86_64.tar.gz` | Linux nativo (motor **compilado aquí** del disco con sus herramientas, sin contenedor) | `isos/JSRF.iso` (USA suelto) |
| `hyrule-warriors` | Hyrule Warriors: Definitive Edition (Switch) | [blocker-3/HWDER](https://github.com/blocker-3/HWDER/releases) | `HWDER-linux-x86_64-<v>.tar.gz` | Linux nativo (**compilado aquí** con el Setup del port, sin contenedor) | `isos/HyruleWarriors/` (`.nsp` base + update 1.0.1 + `prod.keys`) |
| `lollipop-chainsaw` | Lollipop Chainsaw (Xbox 360) | [kxrxh/lollipop-chainsaw-recomp](https://github.com/kxrxh/lollipop-chainsaw-recomp/releases) | código fuente de la última release (`@source`) | Linux nativo **compilado aquí** (SDK + codegen + juego con un parche nuestro para Linux, ~20 min) | `isos/LollipopChainsaw.iso` |
| `bayonetta2` | Bayonetta 2 (Switch) | [K0NL/B2recomp](https://github.com/K0NL/B2recomp/releases) | `B2recomp-linux-builder-*.zip` (prerelease `linux-test-N`; la estable es de Windows) | Linux nativo **compilado aquí** con el builder del port (exefs/romfs sacados de los `.nsp` con hactool y tus claves, ~30 min) | `isos/Bayonetta 2/` (`.nsp` base + update 1.2) y `prod.keys` |
| `bayonetta3` | Bayonetta 3 (Switch) | [LuvAbyss/B3-Express](https://github.com/LuvAbyss/B3-Express/releases) | código fuente de la última release (`@source`) | Linux nativo **compilado aquí** con ScarletNX (el recompilador del port; su lanzador es solo de Windows) | `isos/Bayonetta 3/` (`.xci` + update 1.2.0) y `prod.keys` |
| `bomberman64` | Bomberman 64 (N64) | [RevoSucks/BM64Recomp](https://github.com/RevoSucks/BM64Recomp/releases) | `BM64Recompiled-Linux-X64-Release.zip` | Linux nativo (binario; N64Recomp + RT64) | `isos/Bomberman64.z64` (USA 1.0 sin modificar) |
| `bomberman-hero` | Bomberman Hero (N64) | [RevoSucks/BMHeroRecomp](https://github.com/RevoSucks/BMHeroRecomp/releases) | `BMHeroRecompiled-Linux-X64-Release.zip` (solo prereleases) | Linux nativo (binario; N64Recomp + RT64) | `isos/BombermanHero.z64` (USA) |
| `tekken6` | Tekken 6 (Xbox 360) | [mahmoud-mess/tekken6-recomp](https://github.com/mahmoud-mess/tekken6-recomp) | último commit de `main` (`@branch:main`: la versión Linux aún no está en ninguna release) | Linux nativo **compilado aquí** con sus scripts de Linux (SDK + codegen + juego, clang 19, ~20 min) | `isos/Tekken6.iso` (Europa/USA Rev 1) |
| `rumble-roses-xx` | Rumble Roses XX (Xbox 360) | [360recomper/RumbleRosesReX](https://github.com/360recomper/RumbleRosesReX/releases) | código fuente de la última release (`@source`) | Linux nativo **compilado aquí** (SDK v0.10.0 + codegen + juego, clang 20, ~15 min; renderizador emulado Vulkan) | `isos/RumbleRosesXX.iso` |
| `mario-kart-gp` | Mario Kart Arcade GP (Triforce) | [OpenGP-dev/OpenGP](https://github.com/OpenGP-dev/OpenGP/releases) | `OpenGP-<v>-linux-x64.tar.gz` | Linux nativo (**compilado aquí** del disco con `opengp-cli` del port, GCC 13, ~8 min) | `isos/Mario Kart Arcade GP (USA).iso` (`GGPE01`) |
| `mario-kart-gp2` | Mario Kart Arcade GP 2 (Triforce) | [OpenGP-dev/OpenGP](https://github.com/OpenGP-dev/OpenGP/releases) | `OpenGP-<v>-linux-x64.tar.gz` (el mismo port) | Linux nativo (**compilado aquí** del disco con `opengp-cli` del port, GCC 13, ~8 min) | `isos/Mario Kart Arcade GP 2 (USA).iso` (`GGPE02`) |
| `tatsunoko-vs-capcom` | Tatsunoko vs. Capcom: Ultimate All-Stars (Wii) | [kensaiken/TvC-Stars](https://github.com/kensaiken/TvC-Stars/releases) | `TvC_Stars_Instalador_v<v>.exe` (el instalador de Windows: un zip con el código) | Linux nativo (**versión nuestra**: runtime Win32 portado con `linux/` + un parche; compilado aquí del disco europeo STKP08). **Sin probar jugando: falta el disco europeo** |

(*) DOA1U no tiene ISO propia: el disco de DOA2U trae los dos juegos
(`Doa1.xbe` y `DOA2.xbe` en la raíz, comprobado con `extract-xiso -l`).

La lista de juegos que usa `update.sh` está en [`ports.tsv`](ports.tsv);
[`ports.md`](ports.md) es la lista original en texto.

## Estructura

```
update.sh            descarga la última release de cada port y la descomprime
clean-old-builds.sh  borra los builds anteriores (games/<id>/build.old)
clean-builds.sh      borra build.old y también los build/ ya empaquetados
ports.tsv            id, repo de GitHub y regex del archivo de release a descargar
ports.db             SQLite con el histórico de versiones (no va a git)
latest/<id>/         archivo de release descargado, tal cual (no va a git)
games/<id>/
  README.md          notas del port: qué pide, cómo se construye, cómo se juega
  build.sh           genera games/<id>/build a partir de latest/ + la ISO
  latest/            release descomprimida (no va a git)
  build/             resultado final listo para copiar a la Deck (no va a git)
  game.conf          nombre en Steam, ejecutable, Proton y enlace de SteamGridDB
  art/               imágenes para Steam (no va a git)
tools/
  install.sh         instala paquetes del sistema y extract-xiso
  lib.sh             funciones comunes de los build.sh
  package.sh         empaqueta games/<id>/build + instalador para la Deck
  serve.sh           sirve los paquetes por HTTP (+ mDNS) para instalar por red
  fetch-art.sh       descarga imágenes candidatas de SteamGridDB (games/<id>/art)
  pick-art.sh        elige una candidata (y guarda su id en game.conf)
  art-lib.sh         funciones comunes de fetch-art.sh y pick-art.sh
  deck/              lo que se ejecuta en la Deck (instalar.sh, steam-art.py,
                     steamdeck-ports.sh = «Ports por red»)
dist/                paquetes para la Deck, si no se cambia el destino (no va a git)
local.conf           configuración local: destino, API key (no va a git)
local.conf.template  plantilla de local.conf
  docker/ubuntu-build.Dockerfile   imagen única de compilación (Ubuntu 24.04)
  bin/               extract-xiso (no va a git)
isos/                ISOs y paquetes de los juegos (no va a git)
```

## Flujo de trabajo

1. `tools/install.sh` — instala dependencias del PC (una vez).
2. `./update.sh` — comprueba las releases y descarga lo nuevo.
3. `games/<id>/build.sh [-f] [iso]` — genera `games/<id>/build`.
4. `tools/fetch-art.sh` (opcional) — imágenes de Steam desde SteamGridDB.
5. `tools/package.sh` — crea el paquete y su instalador; en la Deck, doble clic
   en `Instalar <juego>.desktop` (ver [Distribución](#distribución-a-la-steam-deck)).
6. `tools/serve.sh` (opcional) — sirve los paquetes por la red y en la Deck se
   instalan con «Ports por red», sin copiar carpetas (ver [Por red](#por-red)).

Los pasos 2, 3 y 5 de una vez: **`./update.sh --build`** (descarga, compila y
empaqueta solo lo que ha cambiado), o `./update.sh` a secas desde una terminal,
que al final pregunta en un menú qué juegos compilar y empaquetar.

Los builds anteriores que quedan al cambiar de versión (`games/<id>/build.old/`)
se borran con **`./clean-old-builds.sh`** (`-n` para ver cuánto ocupan, `-y`
para no preguntar) cuando la versión nueva funcione en la Deck.

Para liberar espacio, **`./clean-builds.sh`** borra además los
`games/<id>/build/` que ya tengan paquete **de la misma versión** en el
destino (`DEST` de `local.conf`); los que no, los salta y avisa (`-f` los
borra igualmente). Se rehacen con su `build.sh`. Con `--work`, también los
temporales de `games/<id>/work/`. `clean-old-builds.sh` es
`clean-builds.sh --old-only`.

**`update.sh` lo hace solo** (`--work` incluido) en cuanto termina el paquete de
cada juego y antes de pasar al siguiente. Si el build o el paquete fallan, no
borra nada de ese juego. Con `-k` (`--keep`) conserva todo.

Cada `build.sh` y cada paquete terminado lanza un **aviso de escritorio**
(`notify-send`, `tools/notify.sh`), también si un build falla.
`STEAMDECK_PORTS_NOTIFY=0` los quita.

Todos los scripts tienen ayuda con **`-h` o `--help`** (es la cabecera de
comentarios de cada script; `tools/help.sh`).

## Añadir un juego

Añadirlo a `ports.md` y, en Claude Code, ejecutar `/add-game [nombre]`. La skill
([`.claude/skills/add-game/SKILL.md`](.claude/skills/add-game/SKILL.md)) añade
la entrada a `ports.tsv`, investiga el port, escribe `games/<id>/build.sh`, lo
prueba y lo documenta.

## `update.sh`

```
./update.sh            # actualiza todos los juegos
./update.sh doa3 doa2u # solo esos
./update.sh -f doa3    # vuelve a descargar y descomprimir aunque esté al día
./update.sh --build    # además compila y empaqueta lo que se haya quedado atrás
./update.sh -M         # sin el menú de builds del final
./update.sh --help     # ayuda
```

Al final resume qué ha descargado y qué se ha quedado atrás:

```
Versiones nuevas: doa3 (v0.7.1 -> v0.8.0)
Builds atrasados: doa3 (v0.7.1 -> v0.8.0)
Paquetes atrasados (/run/media/pandi/tmp): doa3 (v0.7.1 -> v0.8.0)
Para generarlos: ./update.sh --build [id …]  (o games/<id>/build.sh y tools/package.sh <id>)
```

Después, si se ejecuta desde una terminal y sin `--build`, sale un **menú de
builds** con todos los juegos (nombre, versión y estado: `al día`,
`UPDATE desde <vieja>`, `falta el paquete` o `nuevo`), con **solo los
UPDATE marcados**; se puede marcar cualquier otro. Un juego con paquete de su
versión está al día aunque su `build/` se haya borrado (`clean-builds.sh`). De
cada juego elegido ejecuta `build.sh` si su `build/` no es de esa versión y
**siempre** `tools/package.sh`: así se regeneran los paquetes si se pierde el
disco de destino (con `build/` borrado, lo recompila). Usa `whiptail` si está
y si no una lista numerada (`UPDATE_MENU=text` la fuerza). `-m` lo saca sin
terminal (lee la respuesta de stdin) y `-M` lo quita.

```
Build y paquete para la Deck (paquetes en /run/media/pandi/tmp):
   1) [ ] Dead or Alive Xtreme Beach Volleyball  v0.8.0              al día
   2) [x] Dead or Alive 3                        v0.8.1              UPDATE desde v0.8.0
   …
   9) [ ] Urban Reign                            v1.4.1              al día
Números separados por espacios, 'a' = todos, Intro = los marcados [x], 'n' = ninguno:
```

Si una release trae un archivo específico para Steam Deck o SteamOS (en el
nombre: `steamdeck`, `steam_deck`, `steamos`…), lo avisa: podría sustituir a la
versión de Linux o de Windows que se usa ahora.

Compara la versión de `games/<id>/latest`, la de `games/<id>/build`
(`.release-tag`, que solo existe si el build terminó bien) y la del paquete en
el destino (`VERSION` de su `game.conf`). Con `--build` ejecuta
`games/<id>/build.sh` de los builds atrasados y `tools/package.sh <id>` de los
paquetes atrasados; si un build falla, no lo empaqueta, sigue con los demás y
termina con error.

- Consulta `https://api.github.com/repos/<repo>/releases/latest` y elige el
  archivo cuyo nombre cumple la regex de `ports.tsv`. Si el repo no tiene
  release «latest» o no trae ese archivo (doa4 solo publica prereleases), usa
  la release más reciente, sin contar borradores, que lo tenga. Con
  `@source` (código fuente, para compilarlo aquí), lo mismo sin mirar archivos.
  Con `@branch:<rama>`, el último commit de esa rama (versión
  `<rama>-<sha7>`), para ports cuya versión Linux aún no está en una release
  (tekken6).
- Lo descarga en `latest/<id>/` (borra las descargas anteriores de ese juego) y
  comprueba el SHA-256 con el `digest` que publica GitHub cuando existe.
- Lo descomprime en `games/<id>/latest/` (zip, tar.gz, tar.xz, tar.zst y 7z).
  Si el archivo tiene una sola carpeta raíz, la aplana. Escribe la versión en
  `games/<id>/latest/.release-tag`.
- Si la versión instalada ya es la última, no hace nada.
- Sin token, la API de GitHub permite 60 peticiones/hora (cada juego gasta 1
  o 2). `update.sh` usa `GITHUB_TOKEN` (del entorno o de `local.conf`) o, si
  no hay, el token de `gh` si tiene sesión: 5000/hora. Antes de empezar
  comprueba cuántas quedan y, si no llegan, para y dice a qué hora se liberan
  (antes daba cada juego por «sin release» con un 403).

Dependencias: `curl`, `jq`, `sqlite3`, `unzip`, `tar`, `sha256sum`.

### Base de datos `ports.db`

| Tabla | Columnas | Contenido |
|---|---|---|
| `releases`  | `game, tag, asset, url, size, sha256, published_at, downloaded_at` | todas las versiones descargadas |
| `installed` | `game, tag, installed_at` | la versión que hay ahora en `games/<id>/latest` |

```
sqlite3 -header -column ports.db "SELECT * FROM installed"
```

## `tools/install.sh`

Comprueba `curl jq sqlite3 unzip tar python3 sha256sum git` y un motor de
contenedores (`podman` o `docker`), e instala lo que falte con dnf, apt o
pacman (`--print` solo enseña el comando). Descarga `extract-xiso` (release
oficial de XboxDev/extract-xiso, verificada por SHA-256) en `tools/bin/`.

## `games/<id>/build.sh`

Todos comparten `tools/lib.sh` y funcionan igual:

```
games/doa3/build.sh            # ISO por defecto (isos/DOA3.iso)
games/doa3/build.sh otra.iso   # otra ISO
games/doa3/build.sh -f         # build limpio
```

- Copian `games/<id>/latest` en `games/<id>/build` (con `--reflink`, sin
  gastar espacio en btrfs). Si `build/` ya es de esa versión, se reutiliza; si
  es de otra (o con `-f`), el anterior se mueve a `build.old/` para no perder
  partidas ni ajustes. Solo se guarda un `build.old/`.
- Al terminar escriben `build/.release-tag` con la versión construida. Mientras
  el build no termina, solo hay `build/.building-tag`: si falla y se relanza
  con la misma versión, se continúa; si entretanto sale otra versión, el build
  a medias se borra (no pisa `build.old/`).
- Los que compilan (doaxtreme, doa3, doa2u) construyen la imagen
  `steamdeck-ports/ubuntu-build:24.04` (una sola imagen para los tres, desde
  `tools/docker/ubuntu-build.Dockerfile`) y ejecutan
  `build_game.sh <iso> --extractor tools/bin/extract-xiso` dentro. Usan
  **podman** (rootless, `--userns=keep-id`) o docker si su daemon está activo.
  El proyecto se monta en la misma ruta que en el host. Si `isos` es un enlace
  a otro disco, su carpeta real se monta también (solo lectura, misma ruta):
  la ISO tiene que estar en el proyecto o en `isos/`. Después avisan si algún `.json`/`.txt`/`.toml`
  del build guarda rutas absolutas del PC.

| Juego | Qué hace `build.sh` | Tiempo aprox. | Tamaño de `build/` |
|---|---|---|---|
| castlevania-son | descarga `scripts/extract_game.py` del mismo tag, instala World y Japón en `assets/`, crea `portable.txt` | segundos | ~300 MB |
| doa4 | extrae `isos/DOA4.iso` en `game/` y comprueba `SHA256SUMS.txt` | ~45 s | 6,8 GB |
| doa4-linux | extrae la ISO en `game/` junto a la release oficial | un par de minutos | ~7 GB |
| doax2 | extrae `isos/DOAX2.iso` en `extracted game files here/` | ~40 s | 6,3 GB |
| doax2-linux | compila SDK parcheado, genera el código del xex y compila el juego (podman, clang 23) | ~18 min (1.ª vez) | 6,3 GB |
| doa1u | extrae `isos/DOA2U.iso` en `assets/` con extract-xiso | ~20 s | ~4,3 GB |
| doa3 | compila en Ubuntu 24.04 (podman) | ~6-9 min | 4,4 GB |
| doaxtreme | compila en Ubuntu 24.04 (podman) | ~6-7 min | 4,4 GB |
| doa2u | crea `private/venv` y compila en Ubuntu 24.04 (podman) | ~12 min | 4,9 GB |
| vf3tb | copia `isos/VF33tb.zip` a `roms/vf3tb.zip`, crea `portable.txt` | segundos | 87 MB |
| urban-reign | convierte `isos/UrbanReign.chd` a `game/UrbanReign.iso` (`chdman`) | ~1 min | 3,8 GB |
| drakengard3 | `dod3 --install <iso> <update> [DLC…]` en el PC (instala en `game/`) | ~2 min | 16 GB |
| soulcalibur | CHD → `.gdi` (`chdman`) y genera `sc_game.so` desde el disco (podman, Zig) | ~3 min | 1,3 GB |
| soulcalibur2 | comprueba el `Default.xbe` de `isos/Soulcalibur2.iso`, la copia a `disc/`, crea `portable.txt` | ~20 s | 1,4 GB |
| jsrf | extrae `isos/JSRF.iso` en `game/` y compila el motor con las herramientas de la release (`kit/build_engine.py`) | ~6 min | 2,4 GB |
| hyrule-warriors | compila el juego del `.nsp` con el Setup del port (`linux_setup.py prepare`; herramientas en `work/`) y copia `.nsp`, claves y update | ~30 min | 14 GB |
| lollipop-chainsaw | compila SDK parcheado, genera el código del xex y compila el juego con nuestro parche de Linux (podman, clang 20) | ~20 min (1.ª vez) | 5,2 GB |
| bayonetta2 | extrae el juego de los `.nsp` (hactool) y lo traduce y compila con `scripts/setup.py` del port (Zig propio, sin contenedor) | ~30 min (1.ª vez) | 14 GB |
| bayonetta3 | extrae el juego (`tools/switch-dump.sh`), compila ScarletNX (podman, clang/LLVM 23) y traduce el código del juego | ~45 min (1.ª vez) | 15 GB |
| bomberman64, bomberman-hero | comprueban la ROM (XXH3), descomprimen la release y copian la ROM como `<game_id>.z64` con `portable.txt` (`tools/n64recomp.sh`) | segundos | 34-49 MB |
| tekken6 | lo mismo que `tools/build_linux.sh` del port: SDK en su commit con su parche y los nuestros, codegen y juego (podman, clang 19) | ~20 min (1.ª vez) | 6,7 GB |
| rumble-roses-xx | compila el SDK v0.10.0 parcheado, genera el código del xex y compila el juego sin el renderizador nativo, solo D3D12 (podman, clang 20) | ~15 min (1.ª vez) | 3,7 GB |
| mario-kart-gp, mario-kart-gp2 | copian el disco a `ISO/` y compilan el juego con `opengp-cli` del port en el contenedor (`tools/opengp.sh`; GCC 13); fuera el lanzador Qt y el SDK | ~8 min | 363-509 MB |
| tatsunoko-vs-capcom | extrae el disco con `dolphin-tool` (flatpak de Dolphin), lo pasa a C con `emit.py` del port y compila en el contenedor (clang, `linux/CMakeLists.txt`) | ~6 min (sin probar con el disco bueno) | — |

Casi todo el tamaño de los DOA es el disco extraído (`private/`).

### `build/steamdeck.sh`: punto de entrada común en la Deck

Todos los juegos Linux (doa3, doa2u, doaxtreme, castlevania-son,
drakengard3, vf3tb, urban-reign, soulcalibur, soulcalibur2, jsrf, hyrule-warriors, lollipop-chainsaw, bayonetta2, bayonetta3, doa4-linux, doax2-linux, bomberman64, bomberman-hero, tekken6, rumble-roses-xx, mario-kart-gp, mario-kart-gp2, tatsunoko-vs-capcom) tienen `build/steamdeck.sh`, así que en la
Deck se añaden a Steam igual. En los binarios listos solo lanza el ejecutable
desde su carpeta (`write_steamdeck_launcher <ejecutable> [args…]`; p. ej.
`urban-reign --game`). En los DOA hace además esto:


Los ejecutables compilados en el contenedor guardan un RUNPATH absoluto a la
ruta de este PC para encontrar `libSDL3.so.0`, y los scripts del port no
ajustan `LD_LIBRARY_PATH` (upstream asume compilar y jugar en la misma ruta).
No se pueden parchear con `patchelf` porque `run_game.py` verifica el SHA-256
del runner. Por eso cada `build.sh` genera `build/steamdeck.sh`, que añade a
`LD_LIBRARY_PATH` (con rutas relativas) las carpetas con `.so` del build y
lanza `launcher.sh`. **En la Deck, el acceso de Steam debe apuntar a
`steamdeck.sh`.** `run_game.py` solo usa la librería estándar de Python, así
que funciona con el Python de SteamOS.

## Distribución a la Steam Deck

En la Deck nunca se compila: se empaqueta en el PC el `build/` ya hecho.

```
tools/package.sh                       # todos los juegos con build/
tools/package.sh doa3 castlevania-son  # solo esos
tools/package.sh -o /otra/carpeta doa3 # otro destino
tools/package.sh -m                    # solo README, instalador e imágenes (sin recomprimir)
```

El destino por defecto es `DEST` en `local.conf` o, si no está, `dist/`.
`local.conf` no va a git; se crea a partir de la plantilla
(`cp local.conf.template local.conf`) y guarda también la API key de
SteamGridDB. Por cada juego crea `<destino>/<id>/`:

| Archivo | Qué es |
|---|---|
| `<id>.tar.zst` (+ `.sha256`) | `games/<id>/build` como carpeta `<id>/` |
| `Instalar <Nombre>.desktop` | doble clic en el modo escritorio de la Deck |
| `instalar.sh` | el instalador (`tools/deck/instalar.sh`); también vale desde una terminal |
| `steam-art.py` | pone las imágenes en la ficha de Steam |
| `game.conf` | id, nombre, ejecutable, Proton, versión y tamaño |
| `post-install.sh` | paso propio del juego tras descomprimir, si lo hay (`games/<id>/deck-post-install.sh`; p. ej. doa4 escribe sus rutas en el `.toml`) |
| `art/` | imágenes elegidas (de `games/<id>/art`) |
| `README.md` | cómo se instala en la Deck, dónde queda, partidas, actualizar y desinstalar, con las imágenes del juego (plantilla `tools/deck/README.md.in`; `SAVES` de `game.conf` y notas de `games/<id>/deck-notes.md`, si hay) |

Del paquete se quitan `private/venv` (es el Python del contenedor;
`run_game.sh` usa `python3` del sistema si falta), los logs, `__pycache__` y
la caché de shaders (es de cada GPU). Los enlaces duros se conservan (en doa2u,
`private/play-disc` son enlaces a `private/imported-disc`).

**Por qué no AppImage:** un AppImage solo se puede leer (squashfs montado) y
estos ports escriben en su carpeta: DOA1U compila el juego en el primer
arranque, los DOA de NoRain guardan partidas y ajustes en `private/` y
Castlevania en la suya (`portable.txt`). `tar.zst` conserva permisos y enlaces,
y `zstd` viene en SteamOS.

### En la Deck

Copiar la carpeta del juego (USB, tarjeta…) y, en el modo escritorio, doble clic en
`Instalar <Nombre>.desktop` (o, sin copiar nada, ver [Por red](#por-red)) (KDE puede pedir confirmar que se ejecute). Se abre
una terminal y el instalador:

1. Pregunta dónde instalar: `~/Games` (interna) o `<tarjeta SD>/Games`, con el
   espacio libre de cada uno. Comprueba que cabe.
2. Si el juego ya estaba, lo mueve a `<id>.old` (se borra el `.old`
   previo) y, tras descomprimir, copia de ahí las partidas y ajustes: `KEEP`
   de `game.conf` (rutas o patrones relativos a la carpeta del juego; en las
   carpetas se salta `KEEP_EXCLUDE`, p. ej. los trajes de doa3, que trae el
   paquete). `package.sh -m` regenera los metadatos aunque ya no haya
   `build/`.
3. Descomprime en `<base>/<id>` y crea `<id>.desktop` (nombre, ejecutable e
   icono `art/icon.*`).
4. Lo añade a Steam, salvo que ya haya un acceso directo a esa carpeta (al
   reinstalar no se duplica). Con Steam abierto, con
   `steamos-add-to-steam <id>.desktop`. Con Steam cerrado, escribiendo
   `shortcuts.vdf` (`steam-art.py add`, como en un PC; aparece al abrir
   Steam): `steamos-add-to-steam` abriría Steam y no volvería hasta que se
   cerrara, y el instalador se quedaba parado con los mensajes de Steam.
5. Busca el appid del acceso en `userdata/*/config/shortcuts.vdf` y copia las
   imágenes a `config/grid/`: `cover` → `<appid>p`, `header` → `<appid>`,
   `hero` → `<appid>_hero`, `logo` → `<appid>_logo`.
6. DOA1U (Windows): avisa de que hay que forzar Proton en Propiedades →
   Compatibilidad.

Sin teclado físico: Steam + X abre el teclado en pantalla.

### Por red

En vez de copiar la carpeta del paquete a la Deck, el PC la sirve por la red
y la Deck la descarga y la descomprime **a la vez**: no se guarda el
`.tar.zst` en la Deck (solo hace falta el espacio del juego instalado) y no
hay que llevar nada en un USB.

**En el PC**, con los paquetes ya hechos (`tools/package.sh`):

```
tools/serve.sh            # puerto 8765, paquetes de DEST (local.conf)
tools/serve.sh -p 9000    # otro puerto
tools/serve.sh -o /otra/carpeta
```

Se queda en marcha hasta Ctrl+C. Al arrancar hace el índice de los paquetes
(si empaquetas algo nuevo, reinícialo), anuncia el servicio por mDNS
(`_steamdeck-ports._tcp`, con `avahi-publish`) y escribe las direcciones y el
comando para instalar el cliente en la Deck. La carpeta de los paquetes no se
toca: lo que sirve está en una carpeta temporal de `$XDG_RUNTIME_DIR` que se
borra al parar.

| Ruta servida | Qué es |
|---|---|
| `index.tsv` | un juego por línea: id, nombre, versión, KB instalado, Proton (0/1), bytes del `.tar.zst` |
| `listas/<id>.lst` | archivos pequeños del paquete que baja la Deck (`game.conf`, `.sha256`, `art/`, `README.md`…) |
| `comun/` | `instalar.sh`, `steam-art.py` y `proton-dpi.sh` **del repo** (`tools/deck/`): la Deck usa siempre estos y no los del paquete, así que un cambio en el instalador no obliga a reempaquetar |
| `steamdeck-ports.sh` | el cliente de la Deck (se actualiza solo desde aquí) |
| `<id>/` | la carpeta del paquete (enlace) |

En Fedora, la zona `FedoraWorkstation` de firewalld ya deja entrar los
puertos TCP 1025–65535; con otra zona: `sudo firewall-cmd --add-port=8765/tcp`.

**En la Deck, una vez**: instalar el cliente «Ports por red». En el modo
escritorio, en Konsole, el comando que escribe `serve.sh` al arrancar:

```
curl -fsSL http://<ip-del-pc>:8765/steamdeck-ports.sh | bash -s -- --instalar http://<ip-del-pc>:8765
```

Queda en `~/.local/share/steamdeck-ports/steamdeck-ports.sh`, con un
`Ports por red.desktop` en el escritorio y en el menú de aplicaciones
(Juegos).

**Para instalar o actualizar** (modo escritorio, con Steam abierto): doble
clic en «Ports por red». El cliente:

1. Busca el PC: la URL que se le pase (`steamdeck-ports.sh http://…:8765`);
   si no, por mDNS (prefiere la dirección por cable a la de Wi-Fi); si no, la
   última que funcionó (`~/.config/steamdeck-ports/servidor`); si no, la
   pide.
2. Se actualiza solo si la copia del PC es distinta, y vuelve a arrancar.
3. Enseña los juegos con la versión del PC, la instalada (`.release-tag` en
   `~/Games/<id>` o `<tarjeta SD>/Games/<id>`) y el tamaño; `*` marca los
   que tienen versión nueva.
4. Se eligen por número (varios separados por espacios) o con `a` todos los
   marcados. Por cada uno baja los archivos pequeños a
   `~/.cache/steamdeck-ports/<id>` y lanza `instalar.sh` con
   `PKG_URL=<servidor>/<id>/<id>.tar.zst`: el mismo instalador de siempre
   (destino, `.old`, partidas, Steam, imágenes), pero el juego llega por
   `curl | tee | zstd -d | tar -x`.
5. La suma SHA-256 se calcula mientras se descarga (`tee` a un fifo que lee
   `sha256sum`) y se compara con el `.sha256` del paquete. **Si la descarga
   falla o la suma no coincide**, se borra lo descomprimido y la
   instalación anterior vuelve a su sitio.

`instalar.sh` admite `PKG_URL` también a mano (`PKG_URL=… ./instalar.sh`) e
`INSTALAR_SIN_PAUSA=1` (no espera a Enter al terminar; el cliente lo usa
para no parar entre juegos y para una sola vez al final).

Velocidad: por cable unos 37–40 MB/s (lo que da la red; DOA3, 7,5 GB
comprimido, ~3,5 min). Por Wi-Fi, bastante menos. `curl` no reintenta
(`--retry` mezclaría datos en la tubería): si se corta, se vuelve a elegir
el juego.

### En un PC con Linux

El mismo paquete se instala también en el PC, para probar los juegos fuera
de la Deck: `./instalar.sh` (o el `.desktop`). Si no es SteamOS:

- Instala en `PC_GAMES` (de `local.conf`, va en el `game.conf` del paquete)
  si esa carpeta existe en el PC; si no, en `~/Games`. Un argumento manda
  (`./instalar.sh /otra/carpeta`).
- Lo añade a Steam escribiendo `shortcuts.vdf` (`steam-art.py add`; guarda
  `shortcuts.vdf.bak`). **Steam tiene que estar cerrado**, porque al salir
  reescribe el archivo: si está abierto, el instalador espera a que lo cierres
  (o «n» para saltarlo). Sirve el Steam normal y el de Flatpak.
- Juegos de Windows: deja elegido en Steam el GE-Proton más reciente de
  `compatibilitytools.d` (o `proton_experimental`), en `config/config.vdf`
  (`CompatToolMapping`; guarda `config.vdf.bak`).
- Juegos Linux: también al menú de aplicaciones
  (`~/.local/share/applications/steamdeck-ports-<id>.desktop`).
- Steam de Flatpak: solo ve las carpetas que tiene permitidas
  (`/run/media` sí, `~/Games` no). Si no ve el destino, el instalador da el
  comando (`flatpak override --user --filesystem=<carpeta>
  com.valvesoftware.Steam`). El Flatpak trae las librerías que usan los
  juegos Linux (SDL2/3, shaderc, Vulkan).

### Imágenes (SteamGridDB)

```
tools/fetch-art.sh             # 10 candidatas de cada tipo, todos los juegos
tools/fetch-art.sh -n 20 doa3  # 20 candidatas, solo doa3
tools/pick-art.sh doa3 cover 04  # elegir la candidata 04 como portada
```

`fetch-art.sh` descarga las imágenes más votadas de cada tipo (`cover`
600x900, `header` 920x430, `hero`, `logo`, `icon`; sin NSFW; solo png/jpg) en
`games/<id>/art/candidatas/<tipo>/NN-<id>.<ext>` y crea
`games/<id>/art/candidatas/index.html` para verlas en el navegador (borde azul =
elegida). Si un tipo no tiene elegida, usa la 01. Lo ya descargado no se vuelve
a bajar. Al paquete solo van las elegidas, `games/<id>/art/<tipo>.<ext>`
(también se pueden poner a mano). Tras cambiarlas, volver a empaquetar.

Las imágenes no van a git, pero **la elección sí**: `pick-art.sh` guarda el id
de SteamGridDB de cada elegida en `game.conf` (`ART_COVER=389967`,
`ART_HEADER=…`). `fetch-art.sh` baja siempre esa imagen, aunque no esté entre
las N primeras, así que en otro PC basta con `tools/fetch-art.sh` para tener
las mismas. Si un tipo no tiene elegida, se anota la más votada.

Usa el enlace `STEAMGRIDDB` de `games/<id>/game.conf` (sale de `ports.md`) y
una API key gratuita (<https://www.steamgriddb.com/profile/preferences/api>) en
`STEAMGRIDDB_API_KEY` o en `local.conf`. Las imágenes no van a git.

### Pantalla completa

En el modo Juego, gamescope ya muestra cualquier ventana a pantalla completa.
Además, los DOA de NoRain con SDL_GPU abren a pantalla completa en Big Picture
y en la Deck (F11 o Alt+Enter alternan), y DOA1U tiene el ajuste
`display_mode` (F10; por defecto `borderless`).

## Cómo se construye cada tipo de port

### Ports de NoRain211 (doaxtreme, doa3, doa2u)

El zip de Linux **no trae el juego compilado**: trae código fuente,
herramientas y scripts. `build_game.sh <iso>` extrae la ISO con
`extract-xiso`, levanta (*lift*) el `.xbe` a C con un recompilador estático
(Python + Capstone en `private/venv`) y compila el runner nativo con CMake,
Ninja y clang. Todo queda dentro de la propia carpeta (`private/`), que es la
que luego se juega con `run_game.sh` / `launcher.sh`.

- SteamOS no tiene compilador, así que se compila en **Ubuntu 24.04**. Los
  repos proponen `distrobox` en la propia Deck (`build_steamdeck.sh`); aquí se
  hace en el PC con podman/docker (`tools/docker/ubuntu-build.Dockerfile`).
- El runner y el launcher llevan su propio SDL3, así que el resultado funciona
  en SteamOS sin instalar nada. En tiempo de ejecución necesita
  `libshaderc_shared.so.1`, que SteamOS ya incluye.
- Paquetes de compilación en Ubuntu 24.04 (según `docs/building.md`):
  `build-essential cmake ninja-build clang git python3-venv libshaderc1
  libvulkan1 libvulkan-dev mesa-vulkan-drivers libx11-dev libxext-dev
  libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxtst-dev
  libxkbcommon-dev libwayland-dev libdecor-0-dev libegl-dev libasound2-dev
  libpulse-dev libpipewire-0.3-dev libudev-dev libdbus-1-dev`.
  Sin las cabeceras de ALSA/PulseAudio/PipeWire, SDL3 se queda sin audio y el
  build se detiene a propósito.
- En la Deck: se instala con `tools/package.sh` (el acceso de Steam apunta a `steamdeck.sh`).
  Si un mando controla dos puertos, desactivar Steam Input para ese acceso.

Diferencias entre los tres `build_game.sh`:

| | doaxtreme | doa3 | doa2u |
|---|---|---|---|
| Llamada | `build_game.sh <iso>` (= `--iso <iso>`) | `build_game.sh <iso>` | `build_game.sh <iso>` |
| Capstone / venv | lo crea `tools/setup_env.sh` | lo crea el script en `private/venv` | lo crea `build_game.py` |
| Python | 3 | 3.12+ | 3.12+ (lo comprueba) |
| `extract-xiso` | `--extractor` o el del PATH | `--extractor` o el del PATH | `--extractor`, PATH o descarga la release fijada |
| Extra | `--generate-only` | `--movies/--no-movies` | `--build-only`, `--lift-only`; `install_deps.sh` |

### DOA1U (Windows + Proton)

El zip trae `DOA1U.exe` ya compilado, más un `compiler/` propio: **la primera
vez que se arranca compila el código del juego para ese PC** (solo una vez).
Los datos van en `assets/`: puede ser la ISO o los archivos extraídos con
`Doa1.xbe` en la raíz. Requiere Direct3D 12 (en la Deck, vkd3d-proton de
Proton). Ajustes con F10.

### Castlevania SON (Linux nativo)

El tar.gz trae el binario `nocturnerecomp` ya compilado con sus `.so` y
`shaders/`. Los datos son los paquetes XBLA `LIVE`/STFS (sin extensión), que
se instalan en la biblioteca del juego:

| Paquete en `isos/Castlevania SON/` | Destino | Aporta |
|---|---|---|
| `world version/9F2DAA06…` | `assets/xbla-world` | el juego base |
| `japan version/EB9399B3…` | `assets/xbla-jp`    | vídeos, voces japonesas, arte de Dracula X |
| `addon/TU_1C42227…` (title update) | — | **no hace falta**: el port reproduce sus cambios sobre el ejecutable original (`src/hooks/tu_hooks.cpp`) |

La extracción se puede hacer desde la pantalla de inicio del juego
(**Select File** → **Extract**) o sin interfaz con
`scripts/extract_game.py <paquete> --assets <dir>` del repo (solo librería
estándar de Python). Identifica el paquete por el SHA-256 de su `default.xex`
y, para World, deja una copia en `assets/default.xex`.

Un `portable.txt` vacío junto al ejecutable guarda partidas, opciones y caché
al lado del juego en vez de en la carpeta del usuario. Las rutas se pueden
cambiar en `nocturnerecomp.toml` (`game_data_root`, `user_data_root`,
`cache_root`, `mods_data_root`…). Ajustes con F4.

### Drakengard 3, VF3 Team Battle y Urban Reign (Linux nativo)

Los tres traen el binario Linux listo, compilado en el Steam Runtime de
Valve, y no usan contenedor. Detalles en `games/<id>/README.md`.

- **drakengard3:** el ejecutable `dod3` trae su instalador, que también va
  sin interfaz (`dod3 --install <disco> <update.pkg> [DLC.pkg…]`) y deja el
  juego en `game/` junto al ejecutable. Exige el disco USA (BLUS31197) en ISO
  **descifrada** (lo comprueba con el SHA-256 del `EBOOT.BIN`) y la
  actualización 1.01 en `.pkg`. Los enlaces que crea en Linux son relativos.
  Usa el SDL2 del sistema (SteamOS lo trae) y Vulkan 1.3.
- **vf3tb:** se usa el paquete **específico para Steam Deck** de la release.
  No hay disco: lee el set de MAME de `roms/` y recompila el programa de la
  placa en cada arranque.
- **urban-reign:** el juego quiere una `.iso` en `game/`; el CHD se convierte
  con `chdman extractdvd`. `steamdeck.sh` lanza `urban-reign --game` (sin el
  launcher de Python + GTK + WebKit, que SteamOS no trae).

## Estado

- [x] `update.sh` + `ports.tsv` + `ports.db` (probado: descarga y descomprime los 5).
- [x] Investigación de cada port (este README y `games/<id>/README.md`).
- [x] `tools/install.sh`.
- [x] `games/<id>/build.sh`. Los 5 construidos en el PC.
- [x] Una sola imagen de compilación (`tools/docker/ubuntu-build.Dockerfile`).
- [x] `steamdeck.sh` como punto de entrada común de los juegos Linux.
- [x] Script para distribuir los builds a la Deck: `tools/serve.sh` (instalación por red).
- [ ] Probar los builds en la Deck: juego a juego, en la lista de pendientes de `CLAUDE.md`.

Espacio: cada build de un DOA extrae su ISO (~4 GB). Con btrfs, `cp
--reflink` evita duplicar datos al copiar ISOs dentro de `build/`.
