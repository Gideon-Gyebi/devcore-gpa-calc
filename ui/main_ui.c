#include <gtk/gtk.h>
#include "main_window.h"

static gboolean cssLoaded = FALSE;

/* Load the course-entry theme once, before GTK creates the application window. */
static void load_application_css(void)
{
    GtkCssProvider *provider = gtk_css_provider_new();

    /* This relative path expects the app to be launched from the repository root. */
    gtk_css_provider_load_from_path(provider, "ui/course_entry.css");
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);
}

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window;

    if (!cssLoaded)
    {
        load_application_css();
        cssLoaded = TRUE;
    }

    window = create_main_window(app);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app;
    int status;

    app = gtk_application_new(
        "com.devcore.gpacalculator",
        G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(
        app,
        "activate",
        G_CALLBACK(activate),
        NULL);

    status = g_application_run(
        G_APPLICATION(app),
        argc,
        argv);

    g_object_unref(app);

    return status;
}
