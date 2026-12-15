# shell.nix
{pkgs ? import <nixpkgs> {}}:
pkgs.mkShell.override {stdenv = pkgs.clangStdenv;} {
  nativeBuildInputs = with pkgs; [clang ninja gn pkg-config python3];
  buildInputs = with pkgs; [
    fontconfig
    freetype
    harfbuzz
    icu
    libjpeg
    libpng
    libwebp
    zlib
    expat
    libGL
    freeglut
    libGLU
    libx11
    libxrandr
    libxinerama
    libxcursor
    libxi
    skia
  ];
  LD_LIBRARY_PATH = pkgs.lib.makeLibraryPath [
    pkgs.libGL
    pkgs.libGLU
    pkgs.libx11
    pkgs.freeglut
  ];
}
