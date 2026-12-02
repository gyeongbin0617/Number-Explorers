#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/.."
tmpdir=$(mktemp -d)
trap 'rm -rf -- "$tmpdir"' EXIT
cc=${CC:-gcc}
flags=(-std=c11 -O2 -Wall -Wextra -Werror -Iinclude)
ext=
if [[ "${MSYSTEM:-}" == UCRT64 || "${MSYSTEM:-}" == MINGW64 ]]; then
    ext=.exe
    flags+=(-Ivendor/include/SDL2)
    libs=(-Lvendor/lib -lSDL2_image -lSDL2_ttf -lSDL2 -lm -static-libgcc)
    cp -R Assets "$tmpdir/"
    cp SDL2.dll SDL2_image.dll SDL2_ttf.dll "$tmpdir/"
else
    read -ra sdlflags <<< "$(pkg-config --cflags sdl2 SDL2_image SDL2_ttf)"
    read -ra libs <<< "$(pkg-config --libs sdl2 SDL2_image SDL2_ttf)"
    flags+=("${sdlflags[@]}")
    libs+=(-lm)
    ln -s "$PWD/Assets" "$tmpdir/Assets"
fi
"$cc" "${flags[@]}" tests/test_rules.c src/{game,i18n,learn,train,train_rule,mistakes,hanoi,rewards}.c -o "$tmpdir/rules$ext"
"$tmpdir/rules$ext"
sources=(); for f in src/*.c; do [[ "$f" == src/main.c ]] || sources+=("$f"); done
"$cc" "${flags[@]}" "${sources[@]}" tests/test_flow.c "${libs[@]}" -o "$tmpdir/flow$ext"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy "$tmpdir/flow$ext" "$tmpdir/test-save.txt"
