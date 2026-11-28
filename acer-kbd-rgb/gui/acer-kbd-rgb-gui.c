// SPDX-License-Identifier: GPL-2.0
#include <gtk/gtk.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define DEV "/dev/acer_kbd_rgb"

typedef struct {
    GtkWidget *window;
    GtkWidget *color_button;
    GtkWidget *hex_entry;
    GtkWidget *brightness;
    GtkWidget *brightness_value;
    GtkWidget *timer;
    GtkWidget *status;
    GtkWidget *preview;
} App;

static int valid_hex(const char *s) {
    if (!s) return 0;
    if (*s == '#') s++;
    if (strlen(s) != 6) return 0;
    for (int i = 0; i < 6; i++) if (!isxdigit((unsigned char)s[i])) return 0;
    return 1;
}

static void normalize_hex(const char *in, char out[8]) {
    const char *s = in && in[0] == '#' ? in + 1 : in;
    snprintf(out, 8, "#%c%c%c%c%c%c", s[0],s[1],s[2],s[3],s[4],s[5]);
    for (int i = 1; i < 7; i++) out[i] = (char)toupper((unsigned char)out[i]);
}

static int send_hex(const char *hex, int brightness) {
    int fd = open(DEV, O_WRONLY);
    if (fd < 0) return -1;
    char cmd[64];
    int n = snprintf(cmd, sizeof(cmd), "rgb %s %d\n", hex, brightness);
    ssize_t w = write(fd, cmd, (size_t)n);
    int e = errno;
    close(fd);
    if (w != n) { errno = e; return -1; }
    return 0;
}

static void set_status(App *a, const char *s) {
    gtk_label_set_text(GTK_LABEL(a->status), s);
}

static void update_preview(App *a, const char *hex) {
    char markup[128];
    snprintf(markup, sizeof(markup), "<span font_size='large'><b>%s</b></span>", hex);
    gtk_label_set_markup(GTK_LABEL(a->preview), markup);
}

static void set_hex_entry(App *a, const char *hex) {
    gtk_editable_set_text(GTK_EDITABLE(a->hex_entry), hex);
    update_preview(a, hex);
}

static void color_button_changed(GObject *object, GParamSpec *pspec, gpointer data) {
    (void)pspec;
    GtkWidget *button = GTK_WIDGET(object);
    App *a = data;
    const GdkRGBA *c = gtk_color_dialog_button_get_rgba(GTK_COLOR_DIALOG_BUTTON(button));
    char hex[8];
    snprintf(hex, sizeof(hex), "#%02X%02X%02X",
             (int)(c->red * 255.0 + .5),
             (int)(c->green * 255.0 + .5),
             (int)(c->blue * 255.0 + .5));
    set_hex_entry(a, hex);
}

static void hex_changed(GtkEditable *editable, gpointer data) {
    App *a = data;
    const char *text = gtk_editable_get_text(editable);
    if (valid_hex(text)) {
        char hex[8]; normalize_hex(text, hex); update_preview(a, hex);
    }
}

static void preset_clicked(GtkButton *button, gpointer data) {
    App *a = data;
    const char *hex = g_object_get_data(G_OBJECT(button), "hex");
    if (!hex) return;
    GdkRGBA c;
    if (gdk_rgba_parse(&c, hex)) {
        gtk_color_dialog_button_set_rgba(GTK_COLOR_DIALOG_BUTTON(a->color_button), &c);
        set_hex_entry(a, hex);
    }
}

static void apply_color(GtkButton *button, gpointer data) {
    (void)button;
    App *a = data;
    const char *text = gtk_editable_get_text(GTK_EDITABLE(a->hex_entry));
    if (!valid_hex(text)) { set_status(a, "Invalid HEX — use #RRGGBB"); return; }
    char hex[8]; normalize_hex(text, hex);
    int b = (int)gtk_range_get_value(GTK_RANGE(a->brightness));
    if (send_hex(hex, b) == 0) {
        char s[96]; snprintf(s, sizeof(s), "Applied %s  •  brightness %d/4", hex, b); set_status(a, s);
    } else {
        char s[128]; snprintf(s, sizeof(s), "Could not access %s: %s", DEV, strerror(errno)); set_status(a, s);
    }
}

static void turn_off(GtkButton *button, gpointer data) {
    (void)button;
    App *a = data;
    if (send_hex("#000000", 0) == 0) set_status(a, "Keyboard lighting is OFF");
    else set_status(a, "Could not access keyboard device");
}

static void cancel_timer(void) {
    system("systemctl --user stop acer-kbd-rgb-off.service >/dev/null 2>&1 || true");
}

static void timer_changed(GtkComboBoxText *combo, gpointer data) {
    App *a = data;
    const char *v = gtk_combo_box_text_get_active_text(combo);
    cancel_timer();
    if (!v || !strcmp(v, "Off")) {
        set_status(a, "Sleep timer OFF");
        g_free((gpointer)v);
        return;
    }
    int mins = atoi(v);
    if (mins <= 0) { g_free((gpointer)v); return; }

    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "systemd-run --user --unit=acer-kbd-rgb-off --on-active=%dm --collect /bin/sh -c 'printf \"rgb #000000 0\\n\" > %s' >/dev/null 2>&1",
             mins, DEV);
    int rc = system(cmd);
    if (rc == 0) {
        char s[96]; snprintf(s, sizeof(s), "Sleep timer: %d minutes", mins); set_status(a, s);
    } else set_status(a, "Could not start sleep timer");
    g_free((gpointer)v);
}

static void brightness_changed(GtkRange *range, gpointer data) {
    App *a = data;
    int b = (int)gtk_range_get_value(range);
    char s[32]; snprintf(s, sizeof(s), "%d / 4", b); gtk_label_set_text(GTK_LABEL(a->brightness_value), s);
}

static GtkWidget *make_section_title(const char *text) {
    GtkWidget *l = gtk_label_new(NULL);
    char markup[160]; snprintf(markup, sizeof(markup), "<b>%s</b>", text);
    gtk_label_set_markup(GTK_LABEL(l), markup);
    gtk_widget_set_halign(l, GTK_ALIGN_START);
    return l;
}

static void activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;
    App *a = g_new0(App, 1);

    a->window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(a->window), "Acer Keyboard RGB");
    gtk_window_set_default_size(GTK_WINDOW(a->window), 680, 760);
    gtk_window_set_resizable(GTK_WINDOW(a->window), TRUE);

    GtkWidget *outer = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_margin_top(outer, 24);
    gtk_widget_set_margin_bottom(outer, 24);
    gtk_widget_set_margin_start(outer, 28);
    gtk_widget_set_margin_end(outer, 28);
    gtk_window_set_child(GTK_WINDOW(a->window), outer);

    GtkWidget *title = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(title), "<span font_size='xx-large'><b>Acer Keyboard RGB</b></span>");
    gtk_box_append(GTK_BOX(outer), title);
    GtkWidget *sub = gtk_label_new("AL15G-52  •  CLV0001 / DCHU");
    gtk_widget_add_css_class(sub, "dim-label");
    gtk_box_append(GTK_BOX(outer), sub);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_widget_set_margin_top(sep, 18); gtk_widget_set_margin_bottom(sep, 18);
    gtk_box_append(GTK_BOX(outer), sep);

    gtk_box_append(GTK_BOX(outer), make_section_title("Color"));
    GtkWidget *color_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_margin_top(color_row, 10); gtk_box_append(GTK_BOX(outer), color_row);

    GtkColorDialog *dialog = gtk_color_dialog_new();
    gtk_color_dialog_set_title(dialog, "Choose keyboard color");
    gtk_color_dialog_set_with_alpha(dialog, FALSE);
    a->color_button = gtk_color_dialog_button_new(dialog);
    GdkRGBA initial = {0.0, 0.0, 1.0, 1.0};
    gtk_color_dialog_button_set_rgba(GTK_COLOR_DIALOG_BUTTON(a->color_button), &initial);
    gtk_widget_set_size_request(a->color_button, 64, 42);
    g_signal_connect(a->color_button, "notify::rgba", G_CALLBACK(color_button_changed), a);
    gtk_box_append(GTK_BOX(color_row), a->color_button);

    a->hex_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(a->hex_entry), "#RRGGBB");
    gtk_entry_set_max_length(GTK_ENTRY(a->hex_entry), 7);
    gtk_editable_set_text(GTK_EDITABLE(a->hex_entry), "#0000FF");
    gtk_widget_set_hexpand(a->hex_entry, TRUE);
    gtk_box_append(GTK_BOX(color_row), a->hex_entry);
    g_signal_connect(a->hex_entry, "changed", G_CALLBACK(hex_changed), a);

    a->preview = gtk_label_new(NULL);
    gtk_widget_set_halign(a->preview, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(color_row), a->preview);
    update_preview(a, "#0000FF");

    GtkWidget *presets = gtk_flow_box_new();
    gtk_flow_box_set_max_children_per_line(GTK_FLOW_BOX(presets), 8);
    gtk_flow_box_set_min_children_per_line(GTK_FLOW_BOX(presets), 4);
    gtk_flow_box_set_selection_mode(GTK_FLOW_BOX(presets), GTK_SELECTION_NONE);
    gtk_flow_box_set_row_spacing(GTK_FLOW_BOX(presets), 6);
    gtk_flow_box_set_column_spacing(GTK_FLOW_BOX(presets), 6);
    gtk_widget_set_margin_top(presets, 12);
    gtk_box_append(GTK_BOX(outer), presets);

    struct Preset { const char *name; const char *hex; };
    static const struct Preset preset_colors[] = {
        {"Red", "#FF0000"}, {"Scarlet", "#FF2400"},
        {"Orange", "#FF7F00"}, {"Amber", "#FFBF00"},
        {"Gold", "#FFD700"}, {"Yellow", "#FFFF00"},
        {"Lime", "#7FFF00"}, {"Green", "#00FF00"},
        {"Mint", "#98FF98"}, {"Teal", "#008080"},
        {"Turquoise", "#40E0D0"}, {"Cyan", "#00FFFF"},
        {"Sky blue", "#00AAFF"}, {"Light blue", "#007FC8"},
        {"Blue", "#0000FF"}, {"Navy", "#000080"},
        {"Indigo", "#4B0082"}, {"Violet", "#7F00C8"},
        {"Purple", "#8000FF"}, {"Lavender", "#B57EDC"},
        {"Magenta", "#FF00FF"}, {"Fuchsia", "#FF00C8"},
        {"Pink", "#FF69B4"}, {"Hot pink", "#FF1493"},
        {"Rose", "#FF3366"}, {"Coral", "#FF7F50"},
        {"Salmon", "#FA8072"}, {"Peach", "#FFBE96"},
        {"Ice blue", "#80FFFF"}, {"Warm white", "#FFF4D6"},
        {"White", "#FFFFFF"}
    };
    for (size_t i = 0; i < G_N_ELEMENTS(preset_colors); i++) {
        GtkWidget *p = gtk_button_new();
        GtkWidget *swatch = gtk_label_new(NULL);
        char markup[128];
        g_snprintf(markup, sizeof(markup),
                   "<span foreground=\"%s\" size=\"xx-large\">●</span>",
                   preset_colors[i].hex);
        gtk_label_set_markup(GTK_LABEL(swatch), markup);
        gtk_button_set_child(GTK_BUTTON(p), swatch);
        gtk_widget_set_size_request(p, 66, 42);
        gtk_widget_set_tooltip_text(p, preset_colors[i].name);
        g_object_set_data_full(G_OBJECT(p), "hex", g_strdup(preset_colors[i].hex), g_free);
        g_signal_connect(p, "clicked", G_CALLBACK(preset_clicked), a);
        gtk_flow_box_insert(GTK_FLOW_BOX(presets), p, -1);
    }

    gtk_widget_set_margin_top(presets, 10);
    GtkWidget *blrow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_margin_top(blrow, 20); gtk_box_append(GTK_BOX(outer), blrow);
    gtk_box_append(GTK_BOX(blrow), make_section_title("Brightness"));
    a->brightness_value = gtk_label_new("4 / 4"); gtk_widget_set_halign(a->brightness_value, GTK_ALIGN_END); gtk_widget_set_hexpand(a->brightness_value, TRUE); gtk_box_append(GTK_BOX(blrow), a->brightness_value);
    a->brightness = gtk_scale_new_with_range(GTK_ORIENTATION_HORIZONTAL, 0, 4, 1);
    gtk_range_set_value(GTK_RANGE(a->brightness), 4); gtk_scale_set_draw_value(GTK_SCALE(a->brightness), FALSE);
    gtk_widget_set_margin_top(a->brightness, 6); gtk_box_append(GTK_BOX(outer), a->brightness);
    g_signal_connect(a->brightness, "value-changed", G_CALLBACK(brightness_changed), a);

    GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_margin_top(actions, 14); gtk_box_append(GTK_BOX(outer), actions);
    GtkWidget *apply = gtk_button_new_with_label("Apply"); gtk_widget_add_css_class(apply, "suggested-action");
    g_signal_connect(apply, "clicked", G_CALLBACK(apply_color), a); gtk_box_append(GTK_BOX(actions), apply);
    GtkWidget *off = gtk_button_new_with_label("Turn off"); g_signal_connect(off, "clicked", G_CALLBACK(turn_off), a); gtk_box_append(GTK_BOX(actions), off);

    gtk_box_append(GTK_BOX(outer), make_section_title("Keyboard sleep timer"));
    a->timer = gtk_combo_box_text_new();
    const char *timers[] = {"Off", "5 minutes", "10 minutes", "15 minutes", "30 minutes", "1 hour", "2 hours"};
    const char *values[] = {"Off", "5", "10", "15", "30", "60", "120"};
    for (size_t i=0; i<7; i++) { gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(a->timer), values[i], timers[i]); }
    gtk_combo_box_set_active_id(GTK_COMBO_BOX(a->timer), "Off");
    gtk_widget_set_margin_top(a->timer, 8); gtk_box_append(GTK_BOX(outer), a->timer);
    g_signal_connect(a->timer, "changed", G_CALLBACK(timer_changed), a);

    GtkWidget *status_frame = gtk_frame_new(NULL);
    gtk_widget_set_margin_top(status_frame, 20); gtk_box_append(GTK_BOX(outer), status_frame);
    GtkWidget *status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10); gtk_widget_set_margin_top(status_box, 10); gtk_widget_set_margin_bottom(status_box, 10); gtk_widget_set_margin_start(status_box, 12); gtk_widget_set_margin_end(status_box, 12); gtk_frame_set_child(GTK_FRAME(status_frame), status_box);
    GtkWidget *dot = gtk_label_new("●"); gtk_box_append(GTK_BOX(status_box), dot);
    a->status = gtk_label_new("Ready"); gtk_widget_set_halign(a->status, GTK_ALIGN_START); gtk_widget_set_hexpand(a->status, TRUE); gtk_box_append(GTK_BOX(status_box), a->status);

    gtk_window_present(GTK_WINDOW(a->window));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("io.acer.KbdRgb", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
