# Getting Back Up to Speed

## Current work

- **Branch:** `feature`
- **Focus:** GTK4 course-entry frontend (Teammate 1)
- Implemented the course-entry page with course rows, Add/Remove, input validation, Reset confirmation, and a pilot Calculate callback.
- Added starter CSS for readable typography and the wireframe-inspired title, red Remove button, and blue Calculate button.
- Reviewed the main-window scaffold and documented the design, API handoff, and remaining work.
- GTK syntax-only compilation passed. A full build and visual review are still pending.

## Files to revisit

- `ui/course_entry.c` and `ui/course_entry.h` — course-entry widgets and behavior.
- `ui/course_entry.css` — course-entry colors and font sizes.
- `ui/main_window.c` and `ui/main_window.h` — window pages, navigation, and pilot callback.
- `ui/main_ui.c` — application startup and CSS loading.
- `docs/Workstream/GTK4_frontend/deliverable/teammate_1_course_entry/teammate_1_course_entry_design.md` — detailed design and implementation handoff.
- `docs/worksheet/commands_Jormo.txt` — compile and run commands; see commands 23 and 24 for the course-entry pilot.

## Next steps

1. Rebuild and run the pilot from the repository root, then compare the layout and colors with the wireframe.
2. Adjust spacing, sizing, and typography based on the visual review.
3. Coordinate with the integration/API workstream to replace the pilot Calculate callback with the agreed calculation API when it is available.
4. Update this note and the handoff document as the implementation progresses.

— Gideon
