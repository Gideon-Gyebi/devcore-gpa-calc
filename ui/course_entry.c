#include "course_entry.h"

#include <string.h>

typedef struct CourseEntryState CourseEntryState;

/* One row keeps its widgets together so the Remove button can find the row it owns. */
typedef struct
{
    CourseEntryState *state;
    GtkWidget *container;
    GtkWidget *numberLabel;
    GtkWidget *nameEntry;
    GtkWidget *creditSpin;
    GtkWidget *scoreSpin;
} CourseEntryRow;

/* Shared page state: widgets, active rows, and callbacks supplied by the main window. */
struct CourseEntryState
{
    GtkWidget *page;
    GtkWidget *rowsBox;
    GtkWidget *emptyLabel;
    GtkWidget *feedbackLabel;
    GtkWidget *courseCountSpin;
    GtkWidget *calculateButton;
    CourseEntryRow *rows[MAX_COURSES];
    int rowCount;
    gboolean calculationHasSucceeded;
    CourseEntryCalculateFunc calculate;
    CourseEntryResetFunc reset;
    gpointer userData;
};

/* The same dialog helper handles Reset confirmation and confirmation before discarding rows. */
typedef enum
{
    CONFIRM_RESET,
    CONFIRM_ROW_COUNT
} ConfirmationAction;

typedef struct
{
    CourseEntryState *state;
    ConfirmationAction action;
    int requestedRows;
} ConfirmationRequest;

/* Keep feedback updates consistent across input validation and button callbacks. */
static void set_feedback(CourseEntryState *state, const char *message)
{
    gtk_label_set_text(GTK_LABEL(state->feedbackLabel), message);
}

/* A successful calculation disables Recalculate until the form changes again. */
static void mark_input_changed(CourseEntryState *state)
{
    if (state->calculationHasSucceeded)
    {
        state->calculationHasSucceeded = FALSE;
        gtk_widget_set_sensitive(state->calculateButton, TRUE);
    }
}

/* GTK passes the changed widget first; this page only needs to know its state changed. */
static void course_input_changed(GtkWidget *widget, gpointer userData)
{
    (void)widget;
    mark_input_changed(userData);
}

/* Renumber rows after a removal and show the empty-state label when none remain. */
static void update_row_numbers(CourseEntryState *state)
{
    int index;

    for (index = 0; index < state->rowCount; index++)
    {
        char number[16];
        g_snprintf(number, sizeof number, "%d", index + 1);
        gtk_label_set_text(GTK_LABEL(state->rows[index]->numberLabel), number);
    }

    gtk_widget_set_visible(state->emptyLabel, state->rowCount == 0);
}

/* Remove the widget, close the gap in the row array, then refresh the count and button state. */
static void remove_row_at(CourseEntryState *state, int index)
{
    int moveIndex;
    CourseEntryRow *row = state->rows[index];

    gtk_box_remove(GTK_BOX(state->rowsBox), row->container);
    g_free(row);

    for (moveIndex = index; moveIndex < state->rowCount - 1; moveIndex++)
    {
        state->rows[moveIndex] = state->rows[moveIndex + 1];
    }

    state->rowCount--;
    state->rows[state->rowCount] = NULL;
    update_row_numbers(state);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(state->courseCountSpin), state->rowCount);
    mark_input_changed(state);
}

/* Find which row's Remove button was clicked, then remove it by its current array position. */
static void remove_row_clicked(GtkButton *button, gpointer userData)
{
    CourseEntryRow *row = userData;
    CourseEntryState *state = row->state;
    int index;

    (void)button;

    for (index = 0; index < state->rowCount; index++)
    {
        if (state->rows[index] == row)
        {
            remove_row_at(state, index);
            set_feedback(state, state->rowCount == 0 ? "No Course. Choose a course count and generate rows." : "Course row removed.");
            return;
        }
    }
}

/* Build one row with a name, allowed credit-hour choices, a score, and its Remove action. */
static void add_row(CourseEntryState *state)
{
    CourseEntryRow *row;
    GtkWidget *removeButton;

    if (state->rowCount >= MAX_COURSES)
    {
        set_feedback(state, "Maximum of 15 courses reached.");
        return;
    }

    row = g_new0(CourseEntryRow, 1);
    row->state = state;
    row->container = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(row->container), 12);
    gtk_widget_set_margin_top(row->container, 4);
    gtk_widget_set_margin_bottom(row->container, 4);

    row->numberLabel = gtk_label_new("");
    gtk_widget_set_halign(row->numberLabel, GTK_ALIGN_CENTER);
    gtk_widget_set_size_request(row->numberLabel, 32, -1);

    row->nameEntry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(row->nameEntry), "e.g. Programming in C");
    gtk_entry_set_max_length(GTK_ENTRY(row->nameEntry), COURSE_NAME_LENGTH - 1);
    gtk_widget_set_tooltip_text(row->nameEntry, "Enter a course name (up to 99 UTF-8 bytes).");
    gtk_widget_set_hexpand(row->nameEntry, TRUE);
    /* Half-hour and tenth-point increments keep input controls within the agreed numeric rules. */
    row->creditSpin = gtk_spin_button_new_with_range(1.0, 3.0, 0.5);
    gtk_spin_button_set_digits(GTK_SPIN_BUTTON(row->creditSpin), 1);
    gtk_spin_button_set_snap_to_ticks(GTK_SPIN_BUTTON(row->creditSpin), TRUE);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(row->creditSpin), 1.0);
    gtk_widget_set_size_request(row->creditSpin, 128, -1);
    gtk_widget_set_tooltip_text(row->creditSpin, "Choose 1.0, 1.5, 2.0, 2.5, or 3.0 credit hours.");
    g_signal_connect(row->creditSpin, "value-changed", G_CALLBACK(course_input_changed), state);

    row->scoreSpin = gtk_spin_button_new_with_range(0.0, 100.0, 0.1);
    gtk_spin_button_set_digits(GTK_SPIN_BUTTON(row->scoreSpin), 1);
    gtk_spin_button_set_snap_to_ticks(GTK_SPIN_BUTTON(row->scoreSpin), TRUE);
    gtk_widget_set_size_request(row->scoreSpin, 128, -1);
    gtk_widget_set_tooltip_text(row->scoreSpin, "Enter a score from 0.0 to 100.0.");
    g_signal_connect(row->scoreSpin, "value-changed", G_CALLBACK(course_input_changed), state);
    g_signal_connect(row->nameEntry, "changed", G_CALLBACK(course_input_changed), state);

    removeButton = gtk_button_new_with_label("Remove");
    gtk_widget_add_css_class(removeButton, "course-remove-button");
    gtk_widget_set_size_request(removeButton, 80, -1);
    gtk_widget_set_tooltip_text(removeButton, "Remove this course row.");
    g_signal_connect(removeButton, "clicked", G_CALLBACK(remove_row_clicked), row);

    gtk_grid_attach(GTK_GRID(row->container), row->numberLabel, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(row->container), row->nameEntry, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(row->container), row->creditSpin, 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(row->container), row->scoreSpin, 3, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(row->container), removeButton, 4, 0, 1, 1);

    /* Keep each course's controls in one container so Remove can remove the whole row. */
    state->rows[state->rowCount++] = row;
    gtk_box_append(GTK_BOX(state->rowsBox), row->container);
    update_row_numbers(state);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(state->courseCountSpin), state->rowCount);
    mark_input_changed(state);
}

/* Adapt GTK's button signal to the reusable add_row helper. */
static void add_row_clicked(GtkButton *button, gpointer userData)
{
    CourseEntryState *state = userData;

    (void)button;
    add_row(state);
}

/* Match the requested count by adding at the end or removing from the end. */
static void set_row_count(CourseEntryState *state, int requestedRows)
{
    while (state->rowCount < requestedRows)
    {
        add_row(state);
    }

    while (state->rowCount > requestedRows)
    {
        remove_row_at(state, state->rowCount - 1);
    }

    set_feedback(state, state->rowCount == 0 ? "No Course. Choose a course count and generate rows." : "Course rows are ready for entry.");
}

/* Check rows that would be removed so Generate Rows can protect entered values. */
static gboolean row_has_content(CourseEntryRow *row)
{
    const char *name = gtk_editable_get_text(GTK_EDITABLE(row->nameEntry));
    double creditHours = gtk_spin_button_get_value(GTK_SPIN_BUTTON(row->creditSpin));
    double score = gtk_spin_button_get_value(GTK_SPIN_BUTTON(row->scoreSpin));

    return name[0] != '\0' || creditHours != 1.0 || score != 0.0;
}

/* Detect names containing only Unicode whitespace, not just ordinary spaces. */
static gboolean name_is_blank(const char *name)
{
    const char *character = name;

    while (*character != '\0')
    {
        gunichar codePoint = g_utf8_get_char(character);
        if (!g_unichar_isspace(codePoint))
        {
            return FALSE;
        }
        character = g_utf8_next_char(character);
    }

    return TRUE;
}

/* Apply an accepted choice; Cancel leaves the course form unchanged. */
static void confirmation_response(GtkDialog *dialog, int response, gpointer userData)
{
    ConfirmationRequest *request = g_object_get_data(G_OBJECT(dialog), "confirmation-request");
    CourseEntryState *state;

    (void)userData;

    if (request == NULL)
    {
        return;
    }
    state = request->state;

    if (response == GTK_RESPONSE_ACCEPT)
    {
        if (request->action == CONFIRM_RESET)
        {
            while (state->rowCount > 0)
            {
                remove_row_at(state, state->rowCount - 1);
            }

            gtk_spin_button_set_value(GTK_SPIN_BUTTON(state->courseCountSpin), 5);
            state->calculationHasSucceeded = FALSE;
            gtk_button_set_label(GTK_BUTTON(state->calculateButton), "Calculate GPA");
            gtk_widget_set_sensitive(state->calculateButton, TRUE);
            set_feedback(state, "No Course. Choose a course count and generate rows.");
            if (state->reset != NULL)
            {
                state->reset(state->userData);
            }
        }
        else
        {
            set_row_count(state, request->requestedRows);
        }
    }

    gtk_window_destroy(GTK_WINDOW(dialog));
}

/* Present a non-blocking dialog and retain its request data until the user responds. */
static void show_confirmation(CourseEntryState *state, ConfirmationAction action, int requestedRows)
{
    GtkRoot *root = gtk_widget_get_root(state->page);
    GtkWindow *parent = root != NULL && GTK_IS_WINDOW(root) ? GTK_WINDOW(root) : NULL;
    GtkWidget *dialog;
    ConfirmationRequest *request;
    const char *message;

    if (action == CONFIRM_RESET)
    {
        message = "Reset the course entries and clear the displayed results?";
    }
    else
    {
        message = "Reducing the course count will remove the extra rows and their entries. Continue?";
    }

    dialog = gtk_message_dialog_new(
        parent,
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_QUESTION,
        GTK_BUTTONS_NONE,
        "%s",
        message);
    gtk_dialog_add_button(GTK_DIALOG(dialog), "Cancel", GTK_RESPONSE_CANCEL);
    gtk_dialog_add_button(GTK_DIALOG(dialog), action == CONFIRM_RESET ? "Reset" : "Generate Rows", GTK_RESPONSE_ACCEPT);

    request = g_new0(ConfirmationRequest, 1);
    request->state = state;
    request->action = action;
    request->requestedRows = requestedRows;
    g_object_set_data_full(G_OBJECT(dialog), "confirmation-request", request, g_free);
    g_signal_connect(dialog, "response", G_CALLBACK(confirmation_response), NULL);
    gtk_window_present(GTK_WINDOW(dialog));
}

/* Generate the chosen count, asking first if reducing it would discard entered data. */
static void generate_rows_clicked(GtkButton *button, gpointer userData)
{
    CourseEntryState *state = userData;
    int requestedRows = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(state->courseCountSpin));

    (void)button;

    if (requestedRows < state->rowCount)
    {
        int index;
        gboolean hasEntries = FALSE;
        for (index = requestedRows; index < state->rowCount; index++)
        {
            hasEntries = hasEntries || row_has_content(state->rows[index]);
        }

        if (hasEntries)
        {
            show_confirmation(state, CONFIRM_ROW_COUNT, requestedRows);
            return;
        }
    }

    set_row_count(state, requestedRows);
}

/* Validate visible fields, then copy them into the CourseResult array expected by the callback. */
static gboolean validate_and_collect(CourseEntryState *state, CourseResult courses[MAX_COURSES])
{
    int index;

    if (state->rowCount == 0)
    {
        set_feedback(state, "No Course. Generate at least one course row before calculating.");
        return FALSE;
    }

    /* Clear calculated fields so each submission starts with input values only. */
    memset(courses, 0, sizeof(CourseResult) * MAX_COURSES);

    for (index = 0; index < state->rowCount; index++)
    {
        CourseEntryRow *row = state->rows[index];
        const char *name = gtk_editable_get_text(GTK_EDITABLE(row->nameEntry));
        if (!g_utf8_validate(name, -1, NULL))
        {
            char message[120];
            g_snprintf(message, sizeof message, "Course %d: enter a valid UTF-8 course name.", index + 1);
            set_feedback(state, message);
            gtk_widget_grab_focus(row->nameEntry);
            return FALSE;
        }

        if (name_is_blank(name))
        {
            char message[120];
            g_snprintf(message, sizeof message, "Course %d: enter a non-empty course name.", index + 1);
            set_feedback(state, message);
            gtk_widget_grab_focus(row->nameEntry);
            return FALSE;
        }

        if (strlen(name) >= sizeof courses[index].courseName)
        {
            char message[120];
            g_snprintf(message, sizeof message, "Course %d: use a valid name that fits in 99 UTF-8 bytes.", index + 1);
            set_feedback(state, message);
            gtk_widget_grab_focus(row->nameEntry);
            return FALSE;
        }

        g_strlcpy(courses[index].courseName, name, sizeof courses[index].courseName);
        courses[index].creditHour = (float)gtk_spin_button_get_value(GTK_SPIN_BUTTON(row->creditSpin));
        courses[index].score = (float)gtk_spin_button_get_value(GTK_SPIN_BUTTON(row->scoreSpin));
    }

    return TRUE;
}

/* Validate first, submit once through the supplied callback, and keep entries on failure. */
static void calculate_clicked(GtkButton *button, gpointer userData)
{
    CourseEntryState *state = userData;
    CourseResult courses[MAX_COURSES];
    SemesterSummary summary = {0};
    int errorCourseIndex = -1;
    const char *errorMessage = NULL;

    (void)button;

    if (!validate_and_collect(state, courses))
    {
        return;
    }

    if (state->calculate == NULL)
    {
        set_feedback(state, "The calculation callback is not connected yet. Your entries are preserved.");
        return;
    }

    if (!state->calculate(courses, state->rowCount, &summary, &errorCourseIndex, &errorMessage, state->userData))
    {
        if (errorCourseIndex >= 0 && errorCourseIndex < state->rowCount)
        {
            char message[120];
            g_snprintf(message, sizeof message, "Course %d: %s", errorCourseIndex + 1,
                       errorMessage != NULL ? errorMessage : "check the entered details; your entries are preserved.");
            set_feedback(state, message);
            gtk_widget_grab_focus(state->rows[errorCourseIndex]->nameEntry);
        }
        else
        {
            set_feedback(state, errorMessage != NULL ? errorMessage : "Calculation could not be completed. Your entries are preserved.");
        }
        return;
    }

    state->calculationHasSucceeded = TRUE;
    gtk_button_set_label(GTK_BUTTON(state->calculateButton), "Recalculate");
    gtk_widget_set_sensitive(state->calculateButton, FALSE);
    set_feedback(state, "Calculation request completed.");
}

/* Reset waits for confirmation before clearing the form and the main window's pilot results. */
static void reset_clicked(GtkButton *button, gpointer userData)
{
    CourseEntryState *state = userData;

    (void)button;
    show_confirmation(state, CONFIRM_RESET, 0);
}

/* GTK owns the widgets; this cleanup frees only the separate C state records. */
static void free_course_entry_state(gpointer userData)
{
    CourseEntryState *state = userData;
    int index;

    for (index = 0; index < state->rowCount; index++)
    {
        g_free(state->rows[index]);
    }
    g_free(state);
}

/* Assemble the page from small containers, then connect each action to its callback. */
GtkWidget *create_course_entry_page(
    CourseEntryCalculateFunc calculate,
    CourseEntryResetFunc reset,
    gpointer userData)
{
    CourseEntryState *state = g_new0(CourseEntryState, 1);
    GtkWidget *page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 14);
    GtkWidget *heading;
    GtkWidget *description;
    GtkWidget *countRow;
    GtkWidget *countLabel;
    GtkWidget *generateButton;
    GtkWidget *tableHeader;
    GtkWidget *scroll;
    GtkWidget *footer;
    GtkWidget *addButton;
    GtkWidget *resetButton;

    state->page = page;
    state->calculate = calculate;
    state->reset = reset;
    state->userData = userData;
    g_object_set_data_full(G_OBJECT(page), "course-entry-state", state, free_course_entry_state);

    /* Page padding keeps the form away from the main window edges. */
    gtk_widget_add_css_class(page, "course-entry-page");
    gtk_widget_set_margin_top(page, 20);
    gtk_widget_set_margin_bottom(page, 20);
    gtk_widget_set_margin_start(page, 24);
    gtk_widget_set_margin_end(page, 24);

    heading = gtk_label_new("Course Entry");
    gtk_widget_add_css_class(heading, "title-1");
    gtk_widget_add_css_class(heading, "course-entry-title");
    gtk_widget_set_halign(heading, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(page), heading);

    description = gtk_label_new("Enter course names, credit hours, and scores, then submit them for calculation.");
    gtk_widget_set_halign(description, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(page), description);

    /* Let the user choose a starting count, then create that many editable rows. */
    countRow = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    countLabel = gtk_label_new("Number of courses:");
    gtk_box_append(GTK_BOX(countRow), countLabel);
    state->courseCountSpin = gtk_spin_button_new_with_range(1, MAX_COURSES, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(state->courseCountSpin), 5);
    gtk_box_append(GTK_BOX(countRow), state->courseCountSpin);
    generateButton = gtk_button_new_with_label("Generate Rows");
    g_signal_connect(generateButton, "clicked", G_CALLBACK(generate_rows_clicked), state);
    gtk_box_append(GTK_BOX(countRow), generateButton);
    gtk_box_append(GTK_BOX(page), countRow);

    /* These headings use the same columns as the controls in each course row. */
    tableHeader = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(tableHeader), 12);
    gtk_widget_add_css_class(tableHeader, "heading");
    GtkWidget *numberHeading = gtk_label_new("#");
    GtkWidget *nameHeading = gtk_label_new("Course Name");
    GtkWidget *creditHeading = gtk_label_new("Credit Hour");
    GtkWidget *scoreHeading = gtk_label_new("Score");
    GtkWidget *actionHeading = gtk_label_new("Action");
    gtk_widget_set_size_request(numberHeading, 32, -1);
    gtk_widget_set_hexpand(nameHeading, TRUE);
    gtk_widget_set_size_request(creditHeading, 128, -1);
    gtk_widget_set_size_request(scoreHeading, 128, -1);
    gtk_widget_set_size_request(actionHeading, 80, -1);
    gtk_grid_attach(GTK_GRID(tableHeader), numberHeading, 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tableHeader), nameHeading, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tableHeader), creditHeading, 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tableHeader), scoreHeading, 3, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(tableHeader), actionHeading, 4, 0, 1, 1);
    gtk_box_append(GTK_BOX(page), tableHeader);

    /* The scroll area keeps a large list usable within the resizable window. */
    state->rowsBox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 2);
    scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll), GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), state->rowsBox);
    gtk_widget_set_vexpand(scroll, TRUE);
    gtk_box_append(GTK_BOX(page), scroll);

    /* Shown by update_row_numbers() only when the user has no course rows. */
    state->emptyLabel = gtk_label_new("No Course");
    gtk_widget_set_halign(state->emptyLabel, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(page), state->emptyLabel);

    /* Keep inline feedback and the main actions together below the course list. */
    footer = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    state->feedbackLabel = gtk_label_new("Score accepts one decimal place (for example, 74.5).");
    gtk_label_set_xalign(GTK_LABEL(state->feedbackLabel), 0.0f);
    gtk_label_set_wrap(GTK_LABEL(state->feedbackLabel), TRUE);
    gtk_widget_set_hexpand(state->feedbackLabel, TRUE);
    gtk_box_append(GTK_BOX(footer), state->feedbackLabel);

    addButton = gtk_button_new_with_label("Add Course");
    g_signal_connect(addButton, "clicked", G_CALLBACK(add_row_clicked), state);
    gtk_box_append(GTK_BOX(footer), addButton);

    resetButton = gtk_button_new_with_label("Reset");
    g_signal_connect(resetButton, "clicked", G_CALLBACK(reset_clicked), state);
    gtk_box_append(GTK_BOX(footer), resetButton);

    state->calculateButton = gtk_button_new_with_label("Calculate GPA");
    gtk_widget_add_css_class(state->calculateButton, "suggested-action");
    gtk_widget_add_css_class(state->calculateButton, "course-calculate-button");
    g_signal_connect(state->calculateButton, "clicked", G_CALLBACK(calculate_clicked), state);
    gtk_box_append(GTK_BOX(footer), state->calculateButton);
    gtk_box_append(GTK_BOX(page), footer);

    /* Start with the five example rows shown in the course-entry wireframe. */
    set_row_count(state, 5);
    return page;
}
