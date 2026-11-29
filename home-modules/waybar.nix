{ ... }: {
  programs.waybar = {
    enable = true;
    systemd.enable = true;

    settings.mainBar = {
      layer = "bottom";
      exclusive = false;
      position = "top";
      height = 38;

      modules-left = [ "niri/workspaces" ];
      modules-center = [ "clock" ];
      modules-right = [ "group/quickmenu" ];

      "niri/workspaces" = {
        format = "{icon}";
        format-icons = {
          active = "◆";
          default = "◇";
        };
      };

      clock = {
        format = "  {:%I:%M %p · %a %d %b}";
        format-alt = "  {:%A, %d %B %Y}";
        tooltip-format = "<tt><small>{calendar}</small></tt>";
        calendar = {
          mode = "month";
          mode-mon-col = 3;
          weeks-pos = "right";
          on-scroll = 1;
          format = {
            months = "<span color='#f4f4f5'><b>{}</b></span>";
            days = "<span color='#d4d4d8'>{}</span>";
            weeks = "<span color='#71717a'><b>W{}</b></span>";
            weekdays = "<span color='#38bdf8'><b>{}</b></span>";
            today = "<span color='#fb7185'><b><u>{}</u></b></span>";
          };
        };
        actions = {
          on-click-right = "mode";
          on-scroll-up = "shift_up";
          on-scroll-down = "shift_down";
        };
      };

      "group/quickmenu" = {
        orientation = "horizontal";
        drawer = {
          transition-duration = 350;
          reveal-delay = 50;
          children-class = "quickmenu-item";
          transition-left-to-right = false;
          click-to-reveal = false;
        };
        modules = [
          "custom/trigger"
          "tray"
          "custom/displays"
          "network"
          "bluetooth"
          "pulseaudio"
          "backlight"
          "cpu"
          "memory"
          "power-profiles-daemon"
          "battery"
          "custom/power"
        ];
      };

      "custom/trigger" = {
        format = "❮";
        tooltip = false;
      };

      tray = {
        icon-size = 14;
        spacing = 6;
      };

      "custom/displays" = {
        format = "󰍹";
        tooltip-format = "Left-click: Arrange displays\nRight-click: Mirror screen to projector";
        on-click = "wdisplays";
        on-click-right = "wl-mirror $(niri msg --json focused-output | jq -r .name)";
      };

      network = {
        format-wifi = "";
        format-ethernet = "󰈀";
        format-disconnected = "󰖪";
        tooltip-format = "{essid} ({ifname}: {ipaddr})";
        on-click = "kitty -e nmtui";
      };

      bluetooth = {
        format = "";
        format-connected = "󰂱";
        format-disabled = "󰂲";
        tooltip-format = "{status} — {device_alias}";
        on-click = "kitty -e bluetuith";
      };

      pulseaudio = {
        format = "{icon} {volume}%";
        format-muted = "󰝟";
        format-icons = {
          default = [ "" "" "" ];
        };
        on-click = "wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle";
      };

      backlight = {
        format = "󰃠 {percent}%";
      };

      cpu = {
        format = " {usage}%";
        on-click = "kitty -e btop";
      };

      memory = {
        format = " {percentage}%";
        on-click = "kitty -e btop";
      };

      "power-profiles-daemon" = {
        format = "{icon}";
        tooltip-format = "Power: {profile}";
        tooltip = true;
        format-icons = {
          default = "";
          performance = "";
          balanced = "";
          power-saver = "";
        };
      };

      battery = {
        states = {
          warning = 30;
          critical = 15;
        };
        format = "{capacity}%";
        format-charging = " {capacity}%";
        format-plugged = " {capacity}%";
        tooltip-format = "{timeTo} ({capacity}%)";
      };

      "custom/power" = {
        format = "⏻";
        tooltip-format = "Power Menu";
        on-click = "sh -c 'choice=$(printf \"Suspend\\nReboot\\nShutdown\" | fuzzel --dmenu --prompt \"Power: \"); case \"$choice\" in Suspend) systemctl suspend ;; Reboot) systemctl reboot ;; Shutdown) systemctl poweroff ;; esac'";
      };
    };

    style = ''
      * {
        font-family: "JetBrainsMono Nerd Font", sans-serif;
        font-size: 12px;
        font-weight: 600;

      }

      window#waybar {
        background-color: transparent;
      }

      #workspaces,
      #clock,
      #quickmenu {
        margin: 10px 10px 0 10px;
        padding: 4px 10px;
        border-radius: 12px;
        border: 1.5px solid #e4e4e7;
        background-color: rgba(10, 10, 12, 0.88);
        color: #f4f4f5;
        transition: all 0.3s ease;
      }

      tooltip {
        background-color: rgba(10, 10, 12, 0.94);
        border: 1.5px solid #38bdf8;
        border-radius: 12px;
      }

      tooltip label {
        color: #f4f4f5;
        padding: 8px;
      }

      #workspaces button {
        padding: 2px 6px;
        color: #71717a;
        border-radius: 6px;
      }

      #workspaces button.active {
        color: #ffffff;
      }

      #custom-trigger {
        min-width: 18px;
        padding: 4px 8px;
        border-radius: 8px;
        color: #d4d4d8;
        transition: all 0.2s ease;
      }

      #tray,
      #custom-displays,
      #network,
      #bluetooth,
      #pulseaudio,
      #backlight,
      #cpu,
      #memory,
      #power-profiles-daemon,
      #battery,
      #custom-power {
        padding: 4px 8px;
        margin: 0 2px;
        border-radius: 8px;
        color: #f4f4f5;
        transition: all 0.2s ease;
      }

      #custom-displays,
      #network,
      #bluetooth,
      #power-profiles-daemon,
      #custom-power {
        min-width: 20px;
      }

      #custom-trigger:hover,
      #quickmenu.expanded #custom-trigger,
      #custom-displays:hover,
      #network:hover,
      #bluetooth:hover,
      #pulseaudio:hover,
      #backlight:hover,
      #cpu:hover,
      #memory:hover,
      #power-profiles-daemon:hover,
      #battery:hover,
      #clock:hover {
        background-color: rgba(255, 255, 255, 0.14);
        color: #ffffff;
      }

      #battery.warning {
        color: #facc15;
      }

      #battery.critical,
      #custom-power:hover {
        color: #fb7185;
      }
    '';
  };
}
