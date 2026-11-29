# Tonix

<p align="center">
  <strong>My Personal NixOS Configuration</strong><br>
  Niri • Wayland • Nix Flakes • Home Manager
</p>

Tonix is my personal NixOS configuration repository, built around a clean, minimal, and aesthetic Linux desktop experience.

This repository contains my system configuration, desktop environment setup, application configurations, and custom hardware-related modules. The goal is to maintain a reproducible and modular setup while continuously learning and improving my NixOS environment.

## ✨ Features

- **NixOS** — Declarative Linux system configuration
- **Nix Flakes** — Reproducible configuration with locked dependencies
- **Home Manager** — Declarative user environment management
- **Niri** — Scrollable Wayland compositor
- **Waybar** — Minimal and customizable status bar
- **Fuzzel** — Application launcher
- **LibreWolf** — Privacy-focused web browser
- **Acer Keyboard RGB** — Custom keyboard lighting support
- **Git** — Version-controlled system configuration

## 💻 Hardware

| Component | Specification |
|---|---|
| Laptop | Acer Aspire Lite AL15G-52 |
| Processor | Intel Core i5-12450H |
| Graphics | NVIDIA GeForce RTX 3050 6GB |
| Memory | 16GB RAM |
| Display | 1920 × 1080, 144Hz |
| Storage | 512GB NVMe SSD |
| Operating System | NixOS |
| Desktop Environment | Niri (Wayland) |

> This configuration is primarily designed for my laptop. Hardware-specific settings may need modification before using it on another system.

## 📂 Repository Structure

```text
tonix/
├── flake.nix
├── flake.lock
├── configuration.nix
├── home.nix
├── home-modules/
│   ├── config.kdl
│   └── fuzzel.ini
└── acer-kbd-rgb/
    ├── flake.nix
    ├── kernel/
    └── nix/
```

### Configuration Overview

- `flake.nix` — Defines the Nix Flake inputs and system configuration.
- `flake.lock` — Locks dependency versions for reproducible builds.
- `configuration.nix` — Main NixOS system configuration.
- `home.nix` — Home Manager configuration.
- `home-modules/` — Desktop and application configuration files.
- `acer-kbd-rgb/` — Custom Acer keyboard RGB module and Nix integration.

## 🚀 Installation

**Warning:** Do not blindly apply this configuration to another machine. Review hardware, bootloader, filesystem, username, hostname, and graphics settings first.

### 1. Clone the Repository

```bash
git clone https://github.com/Muthhvln/tonix.git
cd tonix
```

### 2. Review the Configuration

Check the configuration files and modify any machine-specific values.

### 3. Rebuild NixOS

If the Flake defines a system configuration named `tonix`, run:

```bash
sudo nixos-rebuild switch --flake .#tonix
```

Use the correct hostname or configuration name defined in `flake.nix`.

## 🔄 Updating

Update the Flake dependencies:

```bash
cd ~/tonix
nix flake update
```

Rebuild the system:

```bash
sudo nixos-rebuild switch --flake .#tonix
```

## 🛠️ Development

I manage my NixOS setup as code and track changes using Git.

```bash
cd ~/tonix
git status
git add .
git commit -m "Update NixOS configuration"
git push
```

When adding new files to a Flake-based Git repository, make sure they are tracked by Git before rebuilding.

```bash
git add path/to/file
```

## 📌 Notes

- This is a personal configuration and is continuously evolving.
- Some modules are specific to Acer laptop hardware.
- Review changes before applying system rebuilds.
- The project is part of my journey into Nix, NixOS, Linux customization, and system configuration.

## 📜 License

No license has currently been specified. Unless a license is added, the repository's contents are not granted open-source reuse permissions by default.
