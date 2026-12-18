#include <gtk/gtk.h>
#include "main_window.h"

GtkWidget *create_main_window(GtkApplication *app)
{
    GtkWidget *window;
    GtkWidget *notebook;

    GtkWidget *calculator_page;
    GtkWidget *results_page;

    // Create the main application window
    window = gtk_application_window_new(app);

    // Set window properties
    gtk_window_set_title(GTK_WINDOW(window), "GPA Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    // Create the tab navigation
    notebook = gtk_notebook_new();

    // Create the two pages
    calculator_page = gtk_label_new("Calculator page");
    results_page = gtk_label_new("Results page");

    // Add the pages to the notebook
    gtk_notebook_append_page(
        GTK_NOTEBOOK(notebook),
        calculator_page,
        gtk_label_new("Calculator"));

    gtk_notebook_append_page(
        GTK_NOTEBOOK(notebook),
        results_page,
        gtk_label_new("Results"));

    // Add the notebook to the window
    gtk_window_set_child(GTK_WINDOW(window), notebook);

    return window;
}