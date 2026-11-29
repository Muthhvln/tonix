{ inputs, config, pkgs, ... }:

{
  imports = [
	./modules/librewolf.nix
	./modules/kitty.nix
	./modules/git.nix
	./modules/bash.nix
	./modules/fastfetch.nix
	./pkgs/utils.nix
	./home-modules/niri.nix
	./home-modules/waypaper.nix
	./home-modules/gtk.nix
	./home-modules/qt.nix
	./home-modules/waybar.nix
  ];
  home.username = "muthhvln";
  home.homeDirectory = "/home/muthhvln";
  home.stateVersion = "26.05";
  
  home.enableNixpkgsReleaseCheck = false;

  programs.direnv = {
    enable = true;
    enableBashIntegration = true;
    nix-direnv.enable = true;
  };

  home.packages = with pkgs; [
    btop
    kitty
    unzip
    rustdesk-flutter
    nautilus
    plezy
    vscodium
    fuzzel
    telegram-desktop
    pkgs.celluloid
    wdisplays
    wl-mirror
    jp
  ];

  # Fuzzel configuration
  home.file.".config/fuzzel/fuzzel.ini".source =
    ./home-modules/fuzzel.ini;

}
