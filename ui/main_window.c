#include <gtk/gtk.h>
#include "course_entry.h"
#include "main_window.h"

#include <string.h>

/* The main window owns navigation and keeps submitted data for the future results page. */
typedef struct
{
    GtkNotebook *notebook;
    GtkWidget *resultsMessage;
    CourseResult courses[MAX_COURSES];
    SemesterSummary summary;
    int courseCount;
} MainWindowState;

/*
 * Pilot only: this proves the form can submit its rows and move to Results.
 * Replace this callback body with an adapter to calculate_semester() when the API exists.
 */
static gboolean pilot_calculate(
    CourseResult courses[MAX_COURSES],
    int courseCount,
    SemesterSummary *summary,
    int *errorCourseIndex,
    const char **errorMessage,
    gpointer userData)
{
    MainWindowState *state = userData;
    GString *message;
    int index;

    /* Reject invalid callback arguments before reading or writing through their pointers. */
    if (courses == NULL || summary == NULL || errorCourseIndex == NULL ||
        courseCount < 1 || courseCount > MAX_COURSES)
    {
        if (errorCourseIndex != NULL)
        {
            *errorCourseIndex = -1;
        }
        if (errorMessage != NULL)
        {
            *errorMessage = "Pilot callback received invalid arguments.";
        }
        return FALSE;
    }

    /* Keep a copy for the window, but leave all GPA fields empty in pilot mode. */
    *errorCourseIndex = -1;
    if (errorMessage != NULL)
    {
        *errorMessage = NULL;
    }
    memcpy(state->courses, courses, sizeof(CourseResult) * courseCount);
    state->courseCount = courseCount;
    summary->totalCourses = courseCount;
    summary->totalCreditHour = 0.0f;
    summary->totalGradePoint = 0.0f;
    summary->gpa = 0.0f;
    state->summary = *summary;

    /* Show the submitted inputs so the entry-to-window handoff can be inspected without a GPA. */
    message = g_string_new(NULL);
    g_string_append_printf(
        message,
        "PILOT MODE: received %d course(s). No GPA was calculated because the production API is not connected.\n\nSubmitted entries:\n",
        courseCount);
    for (index = 0; index < courseCount; index++)
    {
        g_string_append_printf(
            message,
            "%d. %s - %.1f credit hours, score %.1f\n",
            index + 1,
            courses[index].courseName,
            courses[index].creditHour,
            courses[index].score);
    }
    gtk_label_set_text(GTK_LABEL(state->resultsMessage), message->str);
    g_string_free(message, TRUE);
    /* The pilot page is page 1; the main window, not the entry widget, owns navigation. */
    gtk_notebook_set_current_page(state->notebook, 1);
    return TRUE;
}

/* Reset clears the pilot's saved inputs and restores the Results placeholder. */
static void reset_pilot_results(gpointer userData)
{
    MainWindowState *state = userData;

    memset(state->courses, 0, sizeof state->courses);
    memset(&state->summary, 0, sizeof state->summary);
    state->courseCount = 0;
    gtk_label_set_text(
        GTK_LABEL(state->resultsMessage),
        "Course results will appear here after the production calculation API is connected.");
}

/* The window owns this state object and releases it when the window is destroyed. */
static void free_main_window_state(gpointer userData)
{
    g_free(userData);
}

/* Build the application shell and place each page inside the shared notebook. */
GtkWidget *create_main_window(GtkApplication *app)
{
    GtkWidget *window;
    GtkWidget *notebook;
    GtkWidget *entryPage;
    GtkWidget *resultsPage;
    GtkWidget *summaryPage;
    GtkWidget *summaryMessage;
    MainWindowState *state;

    /* Create the top-level window and set its starting and minimum sizes. */
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "ATU GPA Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 1100, 720);
    gtk_window_set_resizable(GTK_WINDOW(window), TRUE);
    gtk_widget_set_size_request(window, 800, 600);

    /* The notebook gives users manual access to Entry, Results, and Summary pages. */
    notebook = gtk_notebook_new();
    state = g_new0(MainWindowState, 1);
    state->notebook = GTK_NOTEBOOK(notebook);
    g_object_set_data_full(G_OBJECT(window), "main-window-state", state, free_main_window_state);

    /* The entry page builds its own form; the main window supplies pilot and reset callbacks. */
    entryPage = create_course_entry_page(pilot_calculate, reset_pilot_results, state);
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), entryPage, gtk_label_new("Course Entry"));

    /* Temporary destination for pilot submissions; the results workstream replaces this content. */
    resultsPage = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(resultsPage, 24);
    gtk_widget_set_margin_start(resultsPage, 24);
    state->resultsMessage = gtk_label_new(
        "Course results will appear here after the production calculation API is connected.");
    gtk_label_set_wrap(GTK_LABEL(state->resultsMessage), TRUE);
    gtk_label_set_selectable(GTK_LABEL(state->resultsMessage), TRUE);
    gtk_box_append(GTK_BOX(resultsPage), state->resultsMessage);
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), resultsPage, gtk_label_new("Results"));

    /* Keep the agreed third page in the navigation while its final design is pending. */
    summaryPage = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_widget_set_margin_top(summaryPage, 24);
    gtk_widget_set_margin_start(summaryPage, 24);
    summaryMessage = gtk_label_new(
        "The dedicated GPA summary will be added with the summary-page work.");
    gtk_label_set_wrap(GTK_LABEL(summaryMessage), TRUE);
    gtk_box_append(GTK_BOX(summaryPage), summaryMessage);
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), summaryPage, gtk_label_new("Summary"));

    gtk_window_set_child(GTK_WINDOW(window), notebook);
    return window;
}
