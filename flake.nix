{
  description = "WSU CptS 122 | Programming Assignment 9: A Graphical Game or Application";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    flake-parts = {
      url = "github:hercules-ci/flake-parts";
      inputs.nixpkgs-lib.follows = "nixpkgs";
    };
    cpts-vs-base = {
      url = "github:benjaminchocolate/cpts-vs-base";
      inputs = {
        nixpkgs.follows = "nixpkgs";
        flake-parts.follows = "flake-parts";
      };
    };
    # Header-only C++ wrapper for raylib. Not in nixpkgs, so pin the source.
    # Keep its major.minor in step with pkgs.raylib.
    raylib-cpp = {
      url = "github:RobLoach/raylib-cpp/v6.0.3";
      flake = false;
    };
  };

  outputs = inputs:
    inputs.flake-parts.lib.mkFlake {inherit inputs;} {
      imports = [inputs.cpts-vs-base.flakeModules.default];
      systems = ["aarch64-darwin"];

      perSystem = {pkgs, ...}: let
        # Install the headers so the compiler wrapper adds them to the include path.
        raylib-cpp-headers = pkgs.runCommand "raylib-cpp-headers" {} ''
          mkdir -p $out/include
          cp ${inputs.raylib-cpp}/include/*.hpp $out/include/
        '';
      in {
        nix-base = {
          languages.c = {
            compileFlags = ["-std=c++23" "-Iinclude"];
            debugger.enable = false;
          };
          shell = {
            nixCompiler = true; # finds raylib from Nix
            buildInputs = [pkgs.raylib raylib-cpp-headers];
          };
          hooks.aicommit2.enable = false; # GitHub Actions would have to build it
        };

        # gen-vs copies these into vendor/ for Visual Studio
        cpts-vs-base.vendor = {
          raylib = {
            src = "${pkgs.raylib.src}";
            paths = ["src" "LICENSE"];
          };
          raylib-cpp = {
            src = "${inputs.raylib-cpp}";
            paths = ["include" "LICENSE"];
          };
        };
      };
    };
}
