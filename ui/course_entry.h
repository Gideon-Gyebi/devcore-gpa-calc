#ifndef COURSE_ENTRY_H
#define COURSE_ENTRY_H

#include <gtk/gtk.h>
#include "gpa.h"

/* The window/application supplies this callback; the pilot can later be replaced by the API adapter. */
typedef gboolean (*CourseEntryCalculateFunc)(
    CourseResult courses[MAX_COURSES],
    int courseCount,
    SemesterSummary *summary,
    int *errorCourseIndex,
    const char **errorMessage,
    gpointer userData);

typedef void (*CourseEntryResetFunc)(gpointer userData);

GtkWidget *create_course_entry_page(
    CourseEntryCalculateFunc calculate,
    CourseEntryResetFunc reset,
    gpointer userData);

#endif
