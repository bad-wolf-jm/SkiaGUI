{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell.override { stdenv = pkgs.clangStdenv; } {
  nativeBuildInputs = with pkgs; [
    # Do NOT add clang here; clangStdenv already provides it
    ninja
    cmake
    pkg-config
    python3
  ];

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
    libGLU
    freeglut
    xorg.xorgproto
    xorg.libX11
    xorg.libXext
    xorg.libXrandr
    xorg.libXinerama
    xorg.libXcursor
    xorg.libXi
    xorg.libxcb
  ];
}