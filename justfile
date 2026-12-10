default:
    @just --list

_make config *targets:
    premake5 gmake
    make -C build config={{ config }} -j {{ targets }}

build: (_make "debug")

run: (_make "debug" "game")
    ./bin/Debug/game

test: (_make "debug" "tests")
    ./bin/Debug/tests

release: (_make "release")

fmt:
    treefmt

gen-vs:
    rm -rf vs vendor
    mkdir -p vendor/raylib
    cp -R "$RAYLIB_SRC/src" "$RAYLIB_SRC/LICENSE" vendor/raylib/
    mkdir -p vendor/raylib-cpp
    cp -R "$RAYLIB_CPP_SRC/include" "$RAYLIB_CPP_SRC/LICENSE" vendor/raylib-cpp/
    chmod -R u+w vendor
    premake5 vs2026 --os=windows

windows-check:
    gh workflow run check.yml --ref "$(git branch --show-current)"
    @echo "Started on the last pushed commit. Follow it with: gh run watch"

clean:
    rm -rf bin obj build vs vendor
