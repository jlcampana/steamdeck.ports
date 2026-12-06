# TvC Stars para Linux (steamdeck.ports): el runtime del port con la capa de
# Win32 de esta carpeta (POSIX, SDL2, cairo/pango) y solo Vulkan.
#   cmake -S linux -B <build> -DTVC_SRC=<código del port con gen/> -G Ninja
cmake_minimum_required(VERSION 3.20)
project(tvc_linux C CXX)
if(NOT TVC_SRC)
  message(FATAL_ERROR "Falta -DTVC_SRC=<carpeta del código del port>")
endif()
set(R ${TVC_SRC}/runtime)
file(GLOB GEN ${TVC_SRC}/gen/rc_*.c)
add_executable(tvc
  ${R}/runtime.c ${R}/hw.c ${R}/os.c ${R}/ios.c ${R}/si.c ${R}/gx.c ${R}/render.c ${R}/gx_shaders.c
  ${R}/rb_vk.c ${R}/rb_dx.c ${R}/tex.c ${R}/hires.c ${R}/menu.cpp ${R}/ax.c ${R}/config.c
  ${TVC_SRC}/gen/table.c ${GEN}
  compat.c sdl.c gdip.c stubs.c)
# include/ primero: windows.h, gdiplus.h… son los nuestros
target_include_directories(tvc PRIVATE include ${R} ${TVC_SRC}/gen
  ${TVC_SRC}/third_party/Vulkan-Headers/include ${TVC_SRC}/third_party/glslang)

set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(ENABLE_HLSL OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
set(ENABLE_SPVREMAPPER OFF CACHE BOOL "" FORCE)
set(ENABLE_PCH OFF CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(GLSLANG_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(${TVC_SRC}/third_party/glslang glslang EXCLUDE_FROM_ALL)

find_package(PkgConfig REQUIRED)
pkg_check_modules(DEPS REQUIRED IMPORTED_TARGET sdl2 pangocairo)
target_compile_definitions(tvc PRIVATE TVC_VK=1 _GNU_SOURCE)
target_compile_options(tvc PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=c++17> $<$<COMPILE_LANGUAGE:C>:-std=gnu11>
  -Wno-unused-label -Wno-unused-variable -fno-strict-aliasing -ffp-contract=off)
target_link_libraries(tvc PRIVATE glslang glslang-default-resource-limits PkgConfig::DEPS dl pthread m)
target_link_options(tvc PRIVATE -static-libstdc++ -static-libgcc)
