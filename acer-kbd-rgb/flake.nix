{
  description = "Acer AL15G-52 RGB keyboard control for NixOS/Linux";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
  outputs = { self, nixpkgs, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f (import nixpkgs { inherit system; }));
    in {
      packages = forAllSystems (pkgs: {
        acer-kbd-rgb-kmod = pkgs.callPackage ./nix/kernel-module.nix { kernel = pkgs.linuxPackages.kernel; };
        acer-kbd-rgb = pkgs.stdenv.mkDerivation {
          pname = "acer-kbd-rgb"; version = "0.2.1"; src = ./cli;
          installPhase = ''install -Dm755 acer-kbd-rgb $out/bin/acer-kbd-rgb'';
          meta = { description = "CLI for Acer RGB keyboard"; license = pkgs.lib.licenses.gpl2Only; platforms = pkgs.lib.platforms.linux; };
        };
        acer-kbd-rgb-gui = pkgs.stdenv.mkDerivation {
          pname = "acer-kbd-rgb-gui";
          version = "0.2.1";
          src = ./gui;
  
          nativeBuildInputs = [
            pkgs.pkg-config
            pkgs.wrapGAppsHook4
          ];

          buildInputs = [ pkgs.gtk4 ];

          NIX_CFLAGS_COMPILE = "-g -O0";
          dontStrip = true;

          buildPhase = ''make CFLAGS="-g -O0 -Wall -Wextra"'';

          installPhase = ''
            install -Dm755 acer-kbd-rgb-gui $out/bin/acer-kbd-rgb-gui
            install -Dm644 ${./data/io.acer.KbdRgb.desktop} $out/share/applications/io.acer.KbdRgb.desktop
            '';

          meta = {
          description = "GTK4 GUI for Acer RGB keyboard";
          license = pkgs.lib.licenses.gpl2Only;
          platforms = pkgs.lib.platforms.linux;
          };
        };
        default = self.packages.${pkgs.system}.acer-kbd-rgb-gui;
      });
      nixosModules.default = { config, lib, pkgs, ... }:
        let
          cfg = config.hardware.acer-kbd-rgb;
          kmod = pkgs.callPackage ./nix/kernel-module.nix { kernel = config.boot.kernelPackages.kernel; };
        in {
          options.hardware.acer-kbd-rgb.enable = lib.mkEnableOption "Acer CLV0001 RGB keyboard control";
          config = lib.mkIf cfg.enable {
            boot.extraModulePackages = [ kmod ];
            boot.kernelModules = [ "acer_kbd_rgb" ];
            environment.systemPackages = [ self.packages.${pkgs.system}.acer-kbd-rgb self.packages.${pkgs.system}.acer-kbd-rgb-gui ];
            services.udev.extraRules = ''KERNEL=="acer_kbd_rgb", MODE="0660", GROUP="users"'';
          };
        };
    };
}
