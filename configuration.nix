{ inputs, pkgs, config, ... }:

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

  hardware.acer-kbd-rgb.enable = true;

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
    firefox
    vulkan-tools
    mesa-demos
  ];

  nix.settings.experimental-features = [ "nix-command" "flakes" ];
  system.stateVersion = "26.05";

  #Git Installation
  programs.git.enable=true;

  #for nvidia Config
  # 1. Enable Graphics & 32-bit Vulkan/OpenGL (required for Steam/Lutris/Wine)
  hardware.graphics = {
    enable = true;
    enable32Bit = true;
  };

  # 2. Load Intel modesetting first so Wayland stays on the iGPU
  services.xserver.videoDrivers = [ "modesetting" "nvidia" ];

  # 3. Enable automatic GPU switching daemon for desktop/GUI apps
  services.switcherooControl.enable = true;

  # 4. Force Vulkan/DXVK/Proton/RPCS3 apps to prioritize the RTX 3050 automatically
  # (Does NOT wake the RTX 3050 for normal desktop/Wayland apps)
  environment.sessionVariables = {
    DXVK_FILTER_DEVICE_NAME = "NVIDIA GeForce RTX 3050";
    VKD3D_FILTER_DEVICE_NAME = "NVIDIA GeForce RTX 3050";
    __VK_LAYER_NV_optimus = "NVIDIA_only";
  };

  hardware.nvidia = {
    modesetting.enable = true;
    open = true;

    # Keep RTX 3050 powered off (D3cold) until a Vulkan, CUDA, or offloaded process starts
    powerManagement.enable = true;
    powerManagement.finegrained = true;

    package = config.boot.kernelPackages.nvidiaPackages.stable;

    prime = {
      offload = {
        enable = true;
        enableOffloadCmd = true; # Still gives you `nvidia-offload` if ever needed
      };
      intelBusId = "PCI:0@0:2:0";
      nvidiaBusId = "PCI:1@0:0:0";
    };
  };
}
