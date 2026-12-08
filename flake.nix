{
  description = "WSU CptS 122 | Programming Assignment 9: A Graphical Game or Application";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";
    git-hooks = {
      url = "github:cachix/git-hooks.nix";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs =
    { nixpkgs, git-hooks, ... }:
    let
      system = "aarch64-darwin";
      pkgs = nixpkgs.legacyPackages.${system};
      hooks = git-hooks.lib.${system}.run {
        src = ./.;
        hooks.clang-format = {
          enable = true;
          types_or = [
            "c"
            "c++"
          ];
        };
      };
    in
    {
      checks.${system}.pre-commit = hooks;

      devShells.${system}.default = pkgs.mkShell {
        # Also tell clangd where raylib and the other Nix headers are.
        shellHook = hooks.shellHook + ''
          printf '%s\n' -std=c++17 -Iinclude $NIX_CFLAGS_COMPILE > compile_flags.txt
        '';
        packages = [
          pkgs.clang-tools
          pkgs.gnumake
          pkgs.just
          pkgs.premake5
        ]
        ++ hooks.enabledPackages;
        buildInputs = [ pkgs.raylib ];
        RAYLIB_SRC = pkgs.raylib.src;
      };
    };
}
