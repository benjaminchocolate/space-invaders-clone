{
  description = "WSU CptS 122 | Programming Assignment 9: A Graphical Game or Application";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    # Header-only C++ wrapper for raylib. Not in nixpkgs, so pin the source.
    # Keep its major.minor in step with pkgs.raylib.
    raylib-cpp = {
      url = "github:RobLoach/raylib-cpp/v6.0.3";
      flake = false;
    };
    git-hooks = {
      url = "github:cachix/git-hooks.nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
    treefmt-nix = {
      url = "github:numtide/treefmt-nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = {
    nixpkgs,
    git-hooks,
    raylib-cpp,
    treefmt-nix,
    ...
  }: let
    system = "aarch64-darwin";
    pkgs = nixpkgs.legacyPackages.${system};
    # Install the headers so the compiler wrapper adds them to the include path.
    raylib-cpp-headers = pkgs.runCommand "raylib-cpp-headers" {} ''
      mkdir -p $out/include
      cp ${raylib-cpp}/include/*.hpp $out/include/
    '';
    # `nix fmt`, `just fmt` and the pre-commit hook all run this, so they can't disagree.
    treefmt = treefmt-nix.lib.evalModule pkgs {
      projectRootFile = "flake.nix";
      programs = {
        alejandra.enable = true;
        clang-format.enable = true; # reads .clang-format
        just.enable = true;
        stylua = {
          enable = true;
          # Match premake's DSL style: two spaces, `kind "ConsoleApp"` without parens
          settings = {
            indent_type = "Spaces";
            indent_width = 2;
            call_parentheses = "None";
          };
        };
        yamlfmt = {
          enable = true;
          settings.formatter.retain_line_breaks_single = true;
        };
      };
    };
    hooks = git-hooks.lib.${system}.run {
      src = ./.;
      hooks.treefmt = {
        enable = true;
        package = treefmt.config.build.wrapper;
      };
    };
  in {
    formatter.${system} = treefmt.config.build.wrapper;
    checks.${system} = {
      pre-commit = hooks;
      formatting = treefmt.config.build.check ./.;
    };

    devShells.${system}.default = pkgs.mkShell {
      # Also tell clangd where raylib and the other Nix headers are.
      shellHook =
        hooks.shellHook
        + ''
          printf '%s\n' -std=c++23 -Iinclude $NIX_CFLAGS_COMPILE > compile_flags.txt
        '';
      packages =
        [
          pkgs.clang-tools
          pkgs.gnumake
          pkgs.just
          pkgs.premake5
        ]
        ++ hooks.enabledPackages;
      buildInputs = [
        pkgs.raylib
        raylib-cpp-headers
      ];
      RAYLIB_SRC = pkgs.raylib.src;
      RAYLIB_CPP_SRC = raylib-cpp;
    };
  };
}
