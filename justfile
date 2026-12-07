default:
    @just --list

_make config:
    premake5 gmake
    make -C build config={{ config }} -j

build: (_make "debug")

run: build
    ./bin/Debug/game

test: build
    ./bin/Debug/tests

release: (_make "release")

fmt:
    find src include tests \( -name '*.cpp' -o -name '*.h' \) -exec clang-format -i {} +

gen-vs:
    rm -rf vs vendor
    mkdir -p vendor/raylib
    cp -R "$RAYLIB_SRC/src" "$RAYLIB_SRC/LICENSE" vendor/raylib/
    chmod -R u+w vendor
    premake5 vs2026 --os=windows

windows-check:
    gh workflow run check.yml --ref "$(git branch --show-current)"
    @echo "Started on the last pushed commit. Follow it with: gh run watch"

clean:
    rm -rf bin obj build vs vendor
