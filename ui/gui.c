#include <gtk/gtk.h>

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *window;
    GtkWidget *label;

    window = gtk_application_window_new(app);

    gtk_window_set_title(GTK_WINDOW(window), "GKGDev Core 5 - GTK4 Test");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 300);

    label = gtk_label_new("Hello, GTK4!\n\nUCRT64 + VS Code environment is working.");

    gtk_window_set_child(GTK_WINDOW(window), label);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv)
{
    GtkApplication *app;
    int status;

    app = gtk_application_new(
        "com.gkgdev.gpacalculator",
        G_APPLICATION_DEFAULT_FLAGS
    );

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}
