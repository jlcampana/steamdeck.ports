# Tatsunoko vs. Capcom: Ultimate All-Stars (Wii) — `tatsunoko-vs-capcom`

- Repo: https://github.com/kensaiken/TvC-Stars (recompilación estática del
  `main.dol` a C; runtime propio con Vulkan, Direct3D 11 y OpenGL)
- Release usada: `TvC_Stars_Instalador_v<versión>.exe` (el instalador de
  Windows: un ejecutable con un zip pegado; `update.sh` lo descomprime)
- Versión al añadirlo: v0.3.0
- Datos: la ISO **europea** (`STKP08`), en `isos/`
- En la Deck: **Linux nativo, versión nuestra** (el port solo es de
  Windows)

No hay versión para Steam Deck ni para Linux: el runtime es Win32 puro
(ventana, XInput, waveOut, fibras, GDI+, Media Foundation, winsock).

## Contenido de la release

El zip del instalador: `fuente/` (el código: `runtime/`, `tools/` en Python,
`dist/` con `tvc.ini`, iconos de mandos y `shaders.lst`, y `third_party/`
con glslang, SPIRV-Cross y Vulkan-Headers), `herramientas/` (821 MB de
herramientas de Windows: Python, LLVM, CMake, DolphinTool; aquí no se
usan), `LEEME.txt` y `Mejorar_videos.bat`.

El instalador de Windows extrae el disco con `DolphinTool`, comprueba el
`main.dol` (`tools/checkdol.py`), lo pasa a C (`tools/emit.py` +
`postpatch.py`) y compila con clang (`build.bat`).

## Versión Linux (nuestra)

`work/src` es un repo git (commit `base` = `fuente/` de la release) y
`patches/0001-linux.patch` sale de su `git diff`. El parche es pequeño a
propósito; casi todo va en [`linux/`](linux/), código nuestro:

- `linux/include/windows.h` (+ `mmsystem.h`, `synchapi.h`): los tipos,
  constantes y funciones de Win32 que usa el runtime, nada más.
- `linux/compat.c`: archivos (rutas con `\` → `/`; `GetModuleFileNameA`
  devuelve la ruta con `\` porque el runtime la corta así), tiempo,
  hilos, eventos, secciones críticas, `WaitOnAddress` (futex), fibras
  (`ucontext`), el grupo de hilos de las texturas, la memoria de la Wii
  (`VirtualAlloc2`/`MapViewOfFile3` → `mmap` + `memfd` con espejos) y
  `LoadLibrary` (`vulkan-1.dll` → `libvulkan.so.1`; XInput y kernelbase,
  internos). Reiniciar desde el menú del juego hace `execv`.
- `linux/sdl.c` (SDL2): la ventana y sus mensajes (llama al `WndProc` del
  runtime con las teclas como VK), teclado, mandos como XInput (hasta 4,
  `SDL_GameController`), el fabricante del primer mando (iconos de
  botones), audio como `waveOut` y la superficie de Vulkan.
- `linux/include/gdiplus.h` (cairo + pango): las clases de GDI+ que dibujan
  el menú de opciones del juego (F1). `linux/gdip.c`: la API plana de
  GDI+ de las texturas HD (PNG).
- `linux/stubs.c`: sin vídeos HD en MP4 (Media Foundation: se ven los THP
  del disco), sin juego en línea y sin OpenGL (siempre Vulkan).
- `linux/CMakeLists.txt`: compila el runtime del port (sin `rb_gl.c`,
  `vid.c`, `net.c` ni el `.rc`) con todo eso; `libstdc++` estática.

El parche: `rb_vk.c` (extensiones y superficie de SDL en vez de las de
Win32) y `render.c` (pantalla completa con SDL; siempre Vulkan).

## Datos del juego

Solo el disco europeo **STKP08** (`tools/checkdol.py`: SHA-1 del `main.dol`
`7c357dc0…`). `build.sh` usa la primera `.iso` de `isos/` con ese id (los
6 primeros bytes) o la que se le pase. **El juego lee el disco al jugar**
(`juego/DATA/sys` y `files`).

En `isos/` (2026-12-06): `Tatsunoko vs. Capcom Ultimate All Stars.rar` (y
su `.iso` extraída) y un `.7z`, los dos de la **americana STKE08**
(`main.dol` `8a24ef8a…`): el port no la admite. El `.gct` son trucos de
Gecko.

## Build

```
games/tatsunoko-vs-capcom/build.sh [-f] [iso]
```

1. Extrae la partición de datos con `dolphin-tool` del flatpak de Dolphin
   del PC (`org.DolphinEmu.dolphin-emu`) a `work/disc/DATA` (~10 s;
   `/tmp` del flatpak es privado: la carpeta tiene que estar en el
   proyecto). Con `-s sys` no saca los archivos de sistema: va entera
   (`-g`).
2. En el contenedor (`Dockerfile`: la imagen común + cairo y pango):
   `emit.py` y `postpatch.py` a `work/src/gen` y CMake/Ninja con clang
   (`work/compile.sh`).
3. `build/` = `dist/` del port (sin los `.bat`) + `tvc` +
   `juego/DATA/{sys,files}` (enlaces duros a `work/disc`) + el menú de
   opciones. `tvc.ini` con pantalla completa y en español.

## Jugar

- **Usar `steamdeck.sh`** → `deck-launch.sh` → `tvc juego/DATA/sys`. **Sin
  Proton.**
- **Menú de opciones** antes de jugar (`tools/deck/opciones.py` +
  `opciones.json`) sobre `tvc.ini` (el mismo archivo que el menú del juego):
  pantalla completa, resolución interna, proporción, idioma, VSync, MSAA,
  anisótropo, filtro de pantalla, contorno e iconos de botones. `MENU=0` en
  `opciones.conf` lo quita.
- Menú del juego: **F1** o **Back** en el mando. F12: captura (en
  `capturas/`).
- Partida (`juego/nand/`), ajustes y capturas en la carpeta del juego:
  `KEEP` de `game.conf`.
- Variables del runtime para pruebas: `TVC_FPS=1`, `TVC_PROF=1`
  (`Jugar_diagnostico.bat` del port).

## Imagen Ubuntu 24.04 (contenedor de build)

`games/tatsunoko-vs-capcom/Dockerfile`: `FROM` la imagen común
(`tools/docker/ubuntu-build.Dockerfile`: clang, CMake, Ninja, Python, SDL2)
más `libcairo2-dev` y `libpango1.0-dev`. En la Deck, SDL2, cairo, pango y
Vulkan son los de SteamOS.
