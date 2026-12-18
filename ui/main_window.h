/*
Checks whether this header has already been included
*/
#ifndef MAIN_WINDOW_H
/*
Defines the header guard
*/
#define MAIN_WINDOW_H

#include <gtk/gtk.h> //gives access to GTK4 functions and types.

GtkWidget *create_main_window(GtkApplication *app); // declares the functions that will create the main window.

#endif