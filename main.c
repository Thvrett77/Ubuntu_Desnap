#include <gtk/gtk.h>
#include <adwaita.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    AdwApplication *app;
    GtkWidget *window;
    GtkWidget *header_bar;
    GtkWidget *back_button;
    GtkWidget *title_label;
    GtkWidget *content_label;
    GtkWidget *yes_button;
    GtkWidget *no_button;
    GtkWidget *stack;
    int current_page;
    int is_ubuntu;
    int has_snap;
    int has_flatpak;
} AppData;

static int execute_command(const char *cmd, AppData *app_data) {
    while (g_main_context_iteration(NULL, FALSE));
    return system(cmd);
}

static void update_ui_for_page(AppData *app_data, int page) {
    app_data->current_page = page;
    gtk_widget_set_visible(app_data->back_button, page > 0 && app_data->has_snap);
    switch(page) {
        case 0:
            gtk_label_set_text(GTK_LABEL(app_data->title_label), "Do you want to desnap Ubuntu?");
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "This will remove snap packages and install Flatpak support.");
            gtk_widget_set_visible(app_data->yes_button, TRUE);
            gtk_widget_set_visible(app_data->no_button, TRUE);
            break;
        case 1:
            gtk_label_set_text(GTK_LABEL(app_data->title_label), "Install and Optimize Software?");
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Install Discord, Amberol, Parabolic, Bottles, Lutris, Wine, Steam, and LibreWolf.");
            gtk_widget_set_visible(app_data->yes_button, TRUE);
            gtk_widget_set_visible(app_data->no_button, TRUE);
            break;
        case 2:
            gtk_label_set_text(GTK_LABEL(app_data->title_label), "Install Optional Apps & Games?");
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Install Luanti, VSCodium, and Upscaler.");
            gtk_widget_set_visible(app_data->yes_button, TRUE);
            gtk_widget_set_visible(app_data->no_button, TRUE);
            break;
        case 3:
            gtk_label_set_text(GTK_LABEL(app_data->title_label), "Setup Complete!");
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "You can close this window.");
            gtk_widget_set_visible(app_data->yes_button, FALSE);
            gtk_widget_set_visible(app_data->no_button, FALSE);
            break;
    }
}

static void back_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app_data = (AppData *)data;
    if (app_data->current_page > 0)
        update_ui_for_page(app_data, app_data->current_page - 1);
}

static void yes_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app_data = (AppData *)data;
    int status;

    gtk_widget_set_sensitive(app_data->yes_button, FALSE);
    gtk_widget_set_sensitive(app_data->no_button, FALSE);
    gtk_widget_set_sensitive(app_data->back_button, FALSE);

    switch(app_data->current_page) {
        case 0:
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Installing Flathub...");
            status = execute_command("sudo apt update && sudo apt install flatpak gnome-software-plugin-flatpak -y && flatpak remote-add --if-not-exists --system flathub https://dl.flathub.org/repo/flathub.flatpakrepo && sudo apt install --install-suggests gnome-software -y", app_data);
            if (status != 0) {
                gtk_label_set_text(GTK_LABEL(app_data->title_label), "Installation Failed!");
                gtk_label_set_text(GTK_LABEL(app_data->content_label), "An error occurred during installation. Please check the terminal for details.");
                gtk_widget_set_sensitive(app_data->back_button, TRUE);
                gtk_widget_set_sensitive(app_data->yes_button, TRUE);
                gtk_widget_set_sensitive(app_data->no_button, TRUE);
                return;
            }
            gtk_widget_set_sensitive(app_data->yes_button, TRUE);
            gtk_widget_set_sensitive(app_data->no_button, TRUE);
            gtk_widget_set_sensitive(app_data->back_button, TRUE);
            update_ui_for_page(app_data, 1);
            break;

        case 1:
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Removing Firefox snap...");
            execute_command("snap disable firefox 2>/dev/null; snap remove --purge firefox 2>/dev/null", app_data);
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Installing software...");
            status = execute_command("flatpak install flathub com.discordapp.Discord -y && flatpak install flathub io.bassi.Amberol -y && flatpak install flathub org.nickvision.tubeconverter -y && flatpak install flathub com.usebottles.bottles -y && flatpak install flathub net.lutris.Lutris -y && sudo apt install wine -y && flatpak install flathub com.valvesoftware.Steam -y && flatpak install flathub io.gitlab.librewolf-community -y", app_data);
            if (status != 0) {
                gtk_label_set_text(GTK_LABEL(app_data->title_label), "Installation Failed!");
                gtk_label_set_text(GTK_LABEL(app_data->content_label), "An error occurred during installation. Please check the terminal for details.");
                gtk_widget_set_sensitive(app_data->back_button, TRUE);
                gtk_widget_set_sensitive(app_data->yes_button, TRUE);
                gtk_widget_set_sensitive(app_data->no_button, TRUE);
                return;
            }
            gtk_widget_set_sensitive(app_data->yes_button, TRUE);
            gtk_widget_set_sensitive(app_data->no_button, TRUE);
            gtk_widget_set_sensitive(app_data->back_button, TRUE);
            update_ui_for_page(app_data, 2);
            break;

        case 2:
            gtk_label_set_text(GTK_LABEL(app_data->content_label), "Installing optional apps...");
            status = execute_command("flatpak install flathub com.vscodium.codium -y && flatpak install flathub io.gitlab.theevilskeleton.Upscaler -y && flatpak install flathub org.luanti.luanti -y", app_data);
            if (status != 0) {
                gtk_label_set_text(GTK_LABEL(app_data->title_label), "Installation Failed!");
                gtk_label_set_text(GTK_LABEL(app_data->content_label), "An error occurred during installation. Please check the terminal for details.");
                gtk_widget_set_sensitive(app_data->back_button, TRUE);
                gtk_widget_set_sensitive(app_data->yes_button, TRUE);
                gtk_widget_set_sensitive(app_data->no_button, TRUE);
                return;
            }
            gtk_widget_set_sensitive(app_data->yes_button, TRUE);
            gtk_widget_set_sensitive(app_data->no_button, TRUE);
            gtk_widget_set_sensitive(app_data->back_button, TRUE);
            update_ui_for_page(app_data, 3);
            break;
    }
}

static void no_button_clicked(GtkWidget *widget, gpointer data) {
    AppData *app_data = (AppData *)data;
    if (app_data->current_page < 2)
        update_ui_for_page(app_data, app_data->current_page + 1);
    else
        update_ui_for_page(app_data, 3);
}

static void on_window_destroy(GtkWidget *widget, gpointer data) {
    g_free(data);
}

static int check_is_ubuntu(void) {
    FILE *f = fopen("/etc/os-release", "r");
    if (!f) return 0;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "ID=ubuntu\n") || strcmp(line, "ID=ubuntu") == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

static int check_has_flatpak(void) {
    return system("which flatpak > /dev/null 2>&1") == 0;
}

static int check_has_snap(void) {
    return system("which snap > /dev/null 2>&1") == 0;
}

static void run_checks(AppData *app_data) {
    if (!app_data->is_ubuntu) {
        gtk_label_set_text(GTK_LABEL(app_data->title_label), "Unsupported system!");
        gtk_label_set_text(GTK_LABEL(app_data->content_label), "This tool is only for Ubuntu.");
        gtk_widget_set_sensitive(app_data->yes_button, FALSE);
        gtk_widget_set_sensitive(app_data->no_button, FALSE);
        return;
    }
    if (!app_data->has_snap) {
        update_ui_for_page(app_data, 1);
        return;
    }
    if (!app_data->has_flatpak)
        gtk_label_set_text(GTK_LABEL(app_data->content_label), "Flatpak is not installed. It will be installed.");
}

static void activate(AdwApplication *app, gpointer user_data) {
    AppData *app_data = g_new0(AppData, 1);
    app_data->app = app;
    app_data->current_page = 0;

    app_data->window = adw_application_window_new(GTK_APPLICATION(app));
    gtk_window_set_title(GTK_WINDOW(app_data->window), "Ubuntu Desnap Tool");
    gtk_window_set_default_size(GTK_WINDOW(app_data->window), 600, 400);
    g_signal_connect(app_data->window, "destroy", G_CALLBACK(on_window_destroy), app_data);

    GtkCssProvider *css_provider = gtk_css_provider_new();
    gtk_css_provider_load_from_string(css_provider, "headerbar { box-shadow: none; background: @window_bg_color; }");
    gtk_style_context_add_provider_for_display(gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css_provider), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);

    app_data->header_bar = adw_header_bar_new();
    app_data->back_button = gtk_button_new_from_icon_name("go-previous-symbolic");
    gtk_widget_set_visible(app_data->back_button, FALSE);
    g_signal_connect(app_data->back_button, "clicked", G_CALLBACK(back_button_clicked), app_data);
    adw_header_bar_pack_start(ADW_HEADER_BAR(app_data->header_bar), app_data->back_button);

    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_box_append(GTK_BOX(main_box), app_data->header_bar);

    GtkWidget *content_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 24);
    gtk_widget_set_margin_top(content_box, 48);
    gtk_widget_set_margin_bottom(content_box, 24);
    gtk_widget_set_margin_start(content_box, 24);
    gtk_widget_set_margin_end(content_box, 24);
    gtk_widget_set_valign(content_box, GTK_ALIGN_CENTER);
    gtk_widget_set_vexpand(content_box, TRUE);

    app_data->title_label = gtk_label_new("");
    gtk_widget_add_css_class(app_data->title_label, "title-1");
    gtk_label_set_wrap(GTK_LABEL(app_data->title_label), TRUE);
    gtk_label_set_justify(GTK_LABEL(app_data->title_label), GTK_JUSTIFY_CENTER);
    gtk_box_append(GTK_BOX(content_box), app_data->title_label);

    app_data->content_label = gtk_label_new("");
    gtk_label_set_wrap(GTK_LABEL(app_data->content_label), TRUE);
    gtk_label_set_justify(GTK_LABEL(app_data->content_label), GTK_JUSTIFY_CENTER);
    gtk_box_append(GTK_BOX(content_box), app_data->content_label);

    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_set_halign(button_box, GTK_ALIGN_CENTER);
    gtk_widget_set_margin_top(button_box, 24);

    app_data->yes_button = gtk_button_new_with_label("Yes");
    gtk_widget_add_css_class(app_data->yes_button, "suggested-action");
    gtk_widget_add_css_class(app_data->yes_button, "pill");
    gtk_widget_set_size_request(app_data->yes_button, 100, -1);
    g_signal_connect(app_data->yes_button, "clicked", G_CALLBACK(yes_button_clicked), app_data);
    gtk_box_append(GTK_BOX(button_box), app_data->yes_button);

    app_data->no_button = gtk_button_new_with_label("No");
    gtk_widget_add_css_class(app_data->no_button, "pill");
    gtk_widget_set_size_request(app_data->no_button, 100, -1);
    g_signal_connect(app_data->no_button, "clicked", G_CALLBACK(no_button_clicked), app_data);
    gtk_box_append(GTK_BOX(button_box), app_data->no_button);

    gtk_box_append(GTK_BOX(content_box), button_box);
    gtk_box_append(GTK_BOX(main_box), content_box);

    app_data->is_ubuntu = check_is_ubuntu();
    app_data->has_snap = check_has_snap();
    app_data->has_flatpak = check_has_flatpak();

    update_ui_for_page(app_data, 0);
    run_checks(app_data);

    adw_application_window_set_content(ADW_APPLICATION_WINDOW(app_data->window), main_box);
    gtk_window_present(GTK_WINDOW(app_data->window));
}

int main(int argc, char *argv[]) {
    AdwApplication *app = adw_application_new("com.github.Thvrett77.Ubuntu_Desnap", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
