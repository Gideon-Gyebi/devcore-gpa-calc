# Teammate 1 — Course Entry Design and Implementation Notes

This document records the course-entry design choices, the current GTK scaffold review, and implementation notes for Teammate 1. It is intended to grow alongside the work. The archived [Agreed Specifications](../../../archive/GKGDev_Core5_Requirements_Decisions_and_Agreed_Specifications_Styled.md), section 4, is the deciding UI reference. The course-entry wireframes illustrate that direction; this handoff documents the part assigned to Teammate 1.

## 1. Responsibility and boundaries

| Area | Owner / boundary |
|---|---|
| Course-entry widgets and their behavior | Teammate 1: `ui/course_entry.c` and `ui/course_entry.h` |
| Main window, page navigation, and application startup | GTK4 Frontend workstream lead: `ui/main_window.c`, `ui/main_window.h`, and `ui/main_ui.c` |
| Grade calculations and semester totals | C backend and application/integration layer; course-entry widgets should collect values and pass them onward |
| Results and GPA summary pages | Other frontend workstream responsibilities |

Course entry owns the form and its local row interactions. It should not duplicate GPA formulas or take ownership of the application-wide page navigation. Frontend work can begin before the real integration API exists: the main window can connect the Calculate action to a small pilot callback, and later replace that callback with an adapter to `calculate_semester()`.

## 2. Course-entry design decisions

| Decision | Course-entry behavior | Basis |
|---|---|---|
| Initial rows | Let the user choose an initial course count, then create that many rows. The wireframe calls this action **Generate Rows**. | Agreed specification, section 4.2; course-entry wireframe |
| Add row | **Add Course** adds one course row while below the course maximum. The wireframe labels this button **Add Row**. | Agreed specification, section 4.2; course-entry wireframe |
| Remove row | Each row has its own Remove action. Removing a row updates the displayed row numbering. | Agreed specification, section 4.2; wireframe |
| Course fields | Each row collects course name, credit hours, and score. The proposed visual order is name, credit hours, score. | Agreed specification, section 4.2; wireframe |
| Maximum | Enforce `MAX_COURSES` (15); prevent Add Row or Generate Rows from creating more than 15 rows and give the user clear feedback at the limit. | Agreed project limit; section 4.2 and section 4.5 |
| Calculate / Recalculate | Calculation is an explicit action. After success, disable the button and label it **Recalculate**. Any subsequent input or row change enables it again. Preserve all entered values if validation fails. The main window navigates to Results only after success. | Agreed specification, sections 4.1, 4.3, and 4.5 |
| Reset | Ask the user to confirm before clearing the course rows and displayed results. Whether the first-launch welcome message returns after Reset is still open. | Agreed specification, section 4.3; open decision |
| Empty state | When no courses are entered, show the agreed “No Course” message at the bottom of the entry area. | Agreed specification, section 4.6 |

Use the current shared limits and input contracts when implementing the controls: course names must fit safely in the 100-character storage field, scores accept 0–100 with at most one decimal place, and credit hours are 1.0, 1.5, 2.0, 2.5, or 3.0. The allowed credit-hour values are described in the [Role 3 API handoff](../../data_model_and_api_esign/deliverable/role_3_api_signatures_and_data_flow_gideon.md). Keep validation feedback near the relevant field where practical, and do not clear the form when input is invalid.

## 3. Wireframe and specification alignment

The course-entry wireframe shows a course-count control with **Generate Rows**, a table-like set of rows, a name field, credit-hour and score controls, a per-row trash button, **Add Row**, **Reset**, and **Calculate GPA**. The implementation uses the agreed **Add Course** wording while keeping the same one-row action.

The wireframe displays `0.0` in the numeric controls as an initial visual value. That should not be treated as an allowed credit-hour value: the accepted credit-hour choices begin at `1.0`. Configure the control to offer only the allowed values (or validate them before calculation). Scores may have one decimal place.

The wireframe also shows a left navigation sidebar. Section 4 accepts separate pages or tabs, so the current `GtkNotebook` can satisfy the page-navigation behavior even though its default appearance is tabs. If the team requires the sidebar appearance from the wireframe, that is a main-window navigation redesign for the lead to decide; it is not part of the course-entry widget implementation.

### Course-entry colors and typography

The initial GTK CSS lives in [`ui/course_entry.css`](../../../../../ui/course_entry.css). `course_entry.c` adds named CSS classes to the course-entry page, title, Remove button, and Calculate button; the existing GTK classes such as `title-1` and `suggested-action` remain in place. The stylesheet starts with a 15px base font, a bold 26px title, a red Remove button, and a blue Calculate button. Adjust these values in the CSS while reviewing the page at a comfortable window size.

`main_ui.c` loads the stylesheet once before creating the first window. The current path is relative to the repository root, so launch the executable with the repository root as the working directory, as in the Git Bash compile/run commands in `docs/worksheet/commands_Jormo.txt`. This styling is presentation-only; it does not change input validation or calculation behavior.

## 4. Review of the baseline main-window scaffold

The reviewed `ui/main_window.c` creates a `GtkApplicationWindow`, sets its title and default size, creates a `GtkNotebook`, adds two placeholder labels (“Calculator page” and “Results page”), and makes the notebook the window child. `ui/main_window.h` declares `create_main_window()`. `ui/main_ui.c` creates and presents that window. At review time, `ui/course_entry.c` and `ui/course_entry.h` are empty.

| Current scaffold detail | Why it matters | Recommended follow-up / owner |
|---|---|---|
| The calculator page is a placeholder label. | The course-entry form needs to be inserted as a real page. | Replace the placeholder with a page widget built by `course_entry.c`; lead owns the composition change in `main_window.c`, coordinated with Teammate 1. |
| Only two notebook pages are added. | Section 4 specifies three pages: Course Entry, Results, and a dedicated GPA Summary. | Add the third page when the summary page component is ready. This belongs to the lead and the teammate responsible for summary. |
| The notebook tabs are the navigation. | This is functionally allowed by the specification, but it does not match the sidebar appearance in the wireframe. | Keep tabs for the simplest agreed page flow, or have the lead choose a sidebar layout if matching the wireframe is required. Do not build duplicate navigation inside the course-entry page. |
| Only a default window size is set. | Section 4.6 requires a resizable window with a minimum size. A default size alone does not establish the minimum. | Lead should choose and set a suitable minimum size after the course-entry and results layouts are composed. |
| No page-change callback or integration handoff is visible. | Calculate must pass collected values to an application callback. Initially, that callback can be a pilot adapter; it should report success/failure so the main window can navigate only after success. | Lead adds the callback connection in `main_window.c`; Teammate 1 defines the course-entry widget boundary. Keep notebook/page ownership in the main window; avoid a global notebook variable in `course_entry.c`. |
| No welcome/help or empty/max feedback is visible in this scaffold. | The agreed specification includes first-launch instructions, a Help action, an empty-state message, and feedback at the course limit. | Track these as application-level requirements; the lead should assign their placement and ownership. Reset/welcome behavior remains open. |

The table records the scaffold before course-entry implementation. On the feature branch, the notebook now hosts the course-entry widget, a Results pilot page, and a Summary placeholder. The window also has a resizable setting and an 800×600 size request. The production calculation API and finished results/summary displays remain pending. The notebook tab navigation is retained because tabs satisfy the agreed page-navigation requirement.

### Lead readiness checklist

| Priority | Lead should provide | Why / can course-entry work proceed without it? |
|---|---|---|
| Needed for the component connection | A stable page slot in the main window and agreement that `create_course_entry_page(...)` returns the page widget. | This lets the lead insert the component without moving its internal controls into `main_window.c`. Teammate 1 can build the page before the slot is wired. |
| Needed for Calculate behavior | A callback boundary that receives the filled `CourseResult` rows and count, plus the agreed summary/error outputs, and reports success or failure. Start with a pilot callback; later adapt it to the Role 3 `calculate_semester()` contract. | The form can be implemented against the callback contract while the API is absent. The callback lets the main window own navigation and lets the entry page keep entered values on failure. |
| Needed for a useful frontend demo | A Results placeholder and main-window logic that selects it after the pilot callback succeeds. | This can use sample/pilot data. It does not require the production calculation API or the final results screen. |
| Needed before the frontend layout is considered complete | Three reachable pages, resizable window behavior, and a minimum size chosen after the composed content is visible. | The entry component can be developed in isolation first; the lead can complete the overall shell as other page components arrive. |
| Visual choice to confirm | Whether to keep notebook tabs or change to the wireframe sidebar. | The agreed spec permits pages or tabs; this choice does not block course-entry widgets. |
| Needed for a runnable team demo | A verified GTK4 compile/run command that includes `main_ui.c`, `main_window.c`, `course_entry.c`, and the pilot adapter. | The repository does not yet have a verified GTK build command. This is a setup/build task, not a design dependency for the form. |

In short, the lead does not need to finish the production API, results UI, summary page, or final navigation styling before course-entry development starts. The essential early agreement is the component constructor and the callback boundary. The remaining shell work can proceed alongside the form.

## 5. Suggested component relationship

The main window should compose the pages; the course-entry component should create the form. Pass a callback and user-data pointer into the page constructor (or connect an equivalent signal) so the form can submit its collected course records without knowing about notebook pages or the backend. A pilot callback can be used now. Shape its arguments around the API handoff: a mutable `CourseResult` array, course count, `SemesterSummary` output, and error-course index. The pilot callback may return a simple success/failure result; the later application adapter can translate the real API status and error details into that result and user feedback.

One provisional callback shape is:

```c
typedef gboolean (*CourseEntryCalculateFunc)(
    CourseResult courses[MAX_COURSES],
    int course_count,
    SemesterSummary *summary,
    int *error_course_index,
    const char **error_message,
    gpointer user_data);

GtkWidget *create_course_entry_page(
    CourseEntryCalculateFunc calculate,
    CourseEntryResetFunc reset,
    gpointer user_data);
```

This is a frontend callback contract, not a replacement for the future API. The pilot function can accept sample input for a UI demonstration without calculating a GPA. Later, the main-window/application adapter calls `calculate_semester(...)`, maps `GpaStatus` to `TRUE` or `FALSE`, and returns the summary, error index, and user-facing error text through the output parameters. The exact names can be adjusted while keeping this separation.

**API handoff detail to reconcile:** the current `include/gpa.h` names summary fields `totalCreditHour` and `totalGradePoint`, while the Role 3 proposal uses `totalCreditHours` and `totalGradePoints`. The pilot follows the current header. The API and frontend owners should settle the field names together before the real adapter is added.

Illustrative composition only (not a committed API):

```c
/* main_window.c: compose the page and pass a pilot callback during UI work. */
GtkWidget *entry_page = create_course_entry_page(pilot_calculate, reset_pilot_results, app_state);
gtk_notebook_append_page(GTK_NOTEBOOK(notebook), entry_page, gtk_label_new("Course Entry"));
```

The C typedefs and constructor are now declared in `ui/course_entry.h`. Keep the pilot callback in a clearly named temporary function (`pilot_calculate`) and retain the comment at its definition stating that it is replaced by the application-layer adapter to `calculate_semester()` when `semester_api.h` and the implementation are available. Avoid duplicating the future `GpaStatus` enum in the course-entry module.

The intended event flow is:

```text
Course-entry widgets
    -> validate and collect entered values
    -> call the pilot callback during frontend development
    -> later, the application adapter calls calculate_semester(...)
    -> on success, main window selects Results
    -> on failure, show feedback and keep the entered values
```

Do not have the form call each backend calculation function separately. The agreed architecture puts orchestration and explicit error results in the application/integration layer. The pilot callback exists to exercise the form and page flow; it is not the production calculator and should be easy to replace.

## 6. Beginner-friendly GTK implementation notes

- A `GtkWidget *` is a pointer to a GTK interface element. Containers such as a vertical box or grid hold other widgets.
- Build one course row as a group of widgets, then add that group to the rows container. Keep the row number and its input widgets together so removing a row removes the whole group.
- Keep a count of active rows and check it before adding. The count must never exceed `MAX_COURSES`.
- Connect button actions with `g_signal_connect()`. The callback receives the widget that emitted the signal and the user-data pointer supplied at connection time.
- Keep callbacks and state in a small course-entry state structure where useful. Avoid globals so each widget can be connected to the right form state.
- Use comments to explain why a GTK object or callback is needed and what a non-obvious state value means. Comments should complement clear names rather than narrate every line.

### Pilot callback while the integration API is pending

The pilot callback can validate that the form submits the expected number of rows and field values, then return a simple result to exercise success/failure feedback and navigation. It may log or show the submitted values during development. Keep it separate from the row-building and widget callbacks. Mark the call site and the pilot function with a short comment explaining that the API team will replace the pilot body with an adapter to `calculate_semester()`; do not label pilot output as a real GPA.

The API handoff already specifies the future production call: `calculate_semester(courses, courseCount, &summary, &errorCourseIndex)`, returning a `GpaStatus` and filling the calculated fields in the course records. The UI adapter should translate that status and index into entry-page feedback, preserve the user's values on failure, and let the main window navigate to Results after success. The API handoff remains a design contract; its header and implementation are not present yet.

## 7. Implementation status and next decisions

| Item | Status |
|---|---|
| Course-entry wireframe reviewed | Done |
| Section 4 of the archived agreed specification reviewed | Done |
| Main-window scaffold reviewed | Done; on `feature`, adapted the merged scaffold to host the entry widget and pilot navigation. |
| `ui/course_entry.c` and `ui/course_entry.h` implementation | Initial page implemented: generated rows, Add/Remove, input validation, Reset confirmation, and a callback boundary. The success/recalculate button state is implemented. Build/render review remains pending. |
| Beginner-oriented code comments | Added section comments in the course-entry and main-window files to explain state, callbacks, row handling, pilot submission, and page composition. |
| Calculate pilot callback | Connected in `main_window.c`; reports that no GPA is calculated and opens the Results placeholder. |
| Course-entry appearance | `ui/course_entry.css` supplies initial typography and red/blue button colors; `main_ui.c` loads it once before window creation. |
| Production integration API | Pending; future adapter calls `calculate_semester()` and maps `GpaStatus` to UI feedback |
| Third summary page and minimum window size | Summary placeholder and an 800×600 size request are present; final summary content and visual sizing still need review. |
| GTK syntax-only compile | Passed with MSYS2 GCC 16.2 and GTK 4.22.4. It reported deprecation warnings for `GtkMessageDialog`/`gtk_dialog_add_button` and an existing unused `user_data` parameter in `main_ui.c`. |
| Full build and visual acceptance | Pending; no executable was generated or run, so interactive behavior and layout still need a GUI review. |
| Reset welcome-message behavior | Open team decision |

Update this document as the team agrees the callback contract and as course-entry behavior is implemented. Keep the archived specification as the authority if a wireframe detail and a recorded requirement differ.
