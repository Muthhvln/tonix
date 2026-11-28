{ inputs, pkgs, ... }:

{
  imports = [
    ./hardware-configuration.nix
    ./modules/ly.nix
    ./modules/fonts.nix
    ./modules/vm.nix
    ./pkgs/bluetooth.nix
    ./modules/docker.nix
    ./pkgs/xdg.nix
    ./modules/wm/niri.nix
  ];

  boot.loader.systemd-boot.enable = true;
  boot.loader.efi.canTouchEfiVariables = true;
  boot.blacklistedKernelModules = [ "hp_bioscfg" ];

  networking.hostName = "tonix";
  networking.networkmanager.enable = true;
  networking.networkmanager.wifi.powersave = false;
  
  services.power-profiles-daemon.enable=true;
  
  time.timeZone = "Asia/Kolkata";
  
  nixpkgs.config.allowUnfree = true;

  systemd.services.NetworkManager-wait-online.enable = false;
  zramSwap.enable = true;

  users.users.muthhvln = {
    isNormalUser = true;
    extraGroups = [ "wheel" "networkmanager" "libvirtd" "kvm" ];
  };

  environment.systemPackages = with pkgs; [
    neovim
    wget
    curl
    ripgrep
    bluetuith
    pavucontrol
    transmission_4-qt
    qbittorrent-nox
    heroic
    inputs.zen-browser.packages."${pkgs.stdenv.hostPlatform.system}".beta # default, beta,     twilight, or twilight-official
  ];

  nix.settings.experimental-features = [ "nix-command" "flakes" ];
  system.stateVersion = "26.05";

  #Git Installation
  programs.git.enable=true;

  services.xserver.videoDrivers = [ "nvidia" ];
  
  hardware.acer-kbd-rgb.enable=true;
  

  programs.appimage = {
    enable = true;
    binfmt = true;
  };

  hardware.graphics.enable = true;

  hardware.nvidia = {
    modesetting.enable = true;
    open = true;
    powerManagement.enable = true;
    powerManagement.finegrained = true;

  prime = {
    offload.enable = true;
    offload.enableOffloadCmd = true;
    intelBusId = "PCI:0:2:0";
    nvidiaBusId = "PCI:1:0:0";
    };
  };
}
