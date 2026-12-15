# shell.nix
{pkgs ? import <nixpkgs> {}}:
pkgs.mkShell {
  buildInputs = with pkgs; [
    cmake
    pkg-config
    libGL
    libx11
    libxrandr
    libxinerama
    libxcursor
    libxi
  ];
  LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [
    pkgs.libGL pkgs.libx11 pkgs.freeglut
  ];
}

