{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
    nativeBuildInputs = with pkgs; [
      pkg-config
      gcc
      gnumake
    ];

    buildInputs = with pkgs; [
      mesa
      libGL
      libX11
    ];

   LD_LIBRARY_PATH="${pkgs.libGL}/lib:${pkgs.libX11}/lib:$LD_LIBRARY_PATH";
}
