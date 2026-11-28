{ pkgs, ... }:
{
  gtk = {
    enable = true;

    colorScheme = "dark";

    theme = {
      package = pkgs.arc-theme;
      name = "Arc-Dark";
    };

    iconTheme = {
      package = pkgs.papirus-icon-theme;
      name = "Papirus-Dark";
    };

    gtk3.extraConfig = {
      gtk-application-prefer-dark-theme = true;
    };

    gtk4.extraConfig = {
      gtk-application-prefer-dark-theme = true;
    };
  };

  home.pointerCursor = {
    enable = true;

    package = pkgs.kdePackages.oxygen;
    name = "Oxygen_White";
    size = 24;

    gtk.enable = true;

    x11.enable = true;
    x11.defaultCursor = "Oxygen_White";
  };
}

