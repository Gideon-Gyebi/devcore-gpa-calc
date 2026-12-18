#include <gtk/gtk.h>
#include "main_window.h"

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window;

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