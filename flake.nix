{
  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    { nixpkgs, flake-utils, ... }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs { inherit system; };
        run = pkgs.writeShellScriptBin "run" ''
          set -e
          clang $(cat compile_flags.txt) solutions/main.c
          ./a.out
        '';
      in
      {
        devShells.default = pkgs.mkShell {
          packages = with pkgs; [
            clang-tools
            gnumake
            gdb
            run
          ];
        };
      }
    );
}
