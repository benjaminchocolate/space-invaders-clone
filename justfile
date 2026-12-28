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
    gen-vs

windows-check:
    gh workflow run check.yml --ref "$(git branch --show-current)"
    @echo "Started on the last pushed commit. Follow it with: gh run watch"

clean:
    rm -rf bin obj build vs vendor
