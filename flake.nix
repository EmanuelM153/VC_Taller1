{
  description = "Flake for Working in OpenCV for Vision Computer class";

  inputs.nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";

  outputs =
    { self, nixpkgs, ... }:
    let
      opencv-gtk = pkgs.opencv.override {
        enableGtk3 = true;
      };

      system = "x86_64-linux";
      pkgs = import nixpkgs { inherit system; };

      compile-flags = pkgs.writeText "compile_flags.txt" ''
        -I${pkgs.opencv}/include/opencv4
      '';
    in
    {
      devShells.${system}.default = pkgs.mkShell {
        packages = with pkgs; [
          gtk3
          cmake
          gcc
          opencv-gtk
          pkg-config
        ];

        shellHook = ''
          cp ${compile-flags} compile_flags.txt
        '';
      };
    };
}
