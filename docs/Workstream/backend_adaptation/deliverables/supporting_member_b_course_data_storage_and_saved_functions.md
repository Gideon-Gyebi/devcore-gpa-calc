# Supporting Member B — `saveResults()` Course Data Storage and Test Instructions

**Workstream:** Backend Adaptation (Workstream 2)  
**Role:** Supporting Member B
**Status:** Implemented locally; integration with the calculation functions remains to be verified.

## Purpose and scope

This handoff documents the changes involving the renamed `saveResults()` function, its source file `src/saveResults.c`, the corresponding test file `test/test_saveResults.c`, and the shared declarations in `include/gpa.h`.

The previous `savechgp()` function was renamed to `saveResults()` because its responsibility was expanded from saving only credit hours and grade points to saving all the information associated with an individual course.

The implementation focuses on course data storage within the `CourseResult` array. It does not cover semester summary storage, GTK implementation, or GPA calculations.

## `saveResults()` changes

Previously, the saving function was responsible for storing only the credit hours and grade points of a course.

The updated function now stores six course-related fields:

```c
void saveResults(CourseResult gpaStorage[], int index,
                 char courseName[100],
                 float creditHour,
                 float score,
                 char letterGrade[3],
                 float gradeValue,
                 float gradePoint)
{
    gpaStorage[index].creditHour = creditHour;

    gpaStorage[index].gradePoint = gradePoint;

    strcpy(gpaStorage[index].courseName, courseName);

    gpaStorage[index].score = score;

    strcpy(gpaStorage[index].letterGrade, letterGrade);

    gpaStorage[index].gradeValue = gradeValue;
}
```

### Explanation of the changes

| Field | Operation | Purpose |
| :--- | :--- | :--- |
| `creditHour` | Assignment | Stores the course credit hours. |
| `gradePoint` | Assignment | Stores the calculated grade points. |
| `courseName` | `strcpy()` | Copies the course name into the record. |
| `score` | Assignment | Stores the student's score. |
| `letterGrade` | `strcpy()` | Copies the letter grade into the record. |
| `gradeValue` | Assignment | Stores the numerical grade value. |

The function uses the supplied `index` to determine where each course record should be stored in the array.

For string fields, `strcpy()` is used because course names and letter grades are stored as character arrays.

The function has a `void` return type because its responsibility is to update the record array rather than return a calculated value.

## `gpa.h` changes

The shared header file contains the structures, macros and function prototypes required by the backend functions.

The `CourseResult` structure contains the six fields stored by `saveResults()`:

```c
typedef struct
{
    char courseName[100];
    float creditHour;
    float score;
    char letterGrade[3];
    float gradeValue;
    float gradePoint;
} CourseResult;
```

The header also declares the `SemesterSummary` structure:

```c
typedef struct
{
    int totalCourses;
    float totalCreditHours;
    float totalGradePoints;
    float gpa;
} SemesterSummary;
```

The `SemesterSummary` structure represents the overall semester results, while `CourseResult` stores information about individual courses.

The updated function prototype is:

```c
void saveResults(CourseResult gpaStorage[], int index,
                 char courseName[100],
                 float creditHour,
                 float score,
                 char letterGrade[3],
                 float gradeValue,
                 float gradePoint);
```

The header also defines:

```c
#define MAX_COURSES 15
#define COURSE_NAME_LENGTH 100
```

These macros establish the maximum number of courses and the maximum course-name array length.

## Responsibilities of the backend files

The expanded saving function does not replace the calculation functions. Each file retains its separate responsibility.

| File | Responsibility |
| :--- | :--- |
| `saveResults.c` | Stores all individual course information in the `CourseResult` array. |
| `tchcalc.c` | Calculates the total credit hours of all courses. |
| `tgpcalc.c` | Calculates the total grade points of all courses. |
| `gpacalc.c` | Calculates the GPA using total grade points and total credit hours. |

The expected workflow is that course information is collected and stored using `saveResults()`. The calculation functions then access the stored records to calculate the semester results.

## What `test_saveResults.c` tests

The test file is the corresponding test for the renamed saving function.

Its purpose is to verify that `saveResults()` correctly stores the supplied course information at the specified array index.

The test coverage should include:

| Test case | What it checks |
| :--- | :--- |
| 1 | Saving one course record at index 0. |
| 2 | Saving multiple course records at different array positions. |
| 3 | Correct storage of course names using string comparison (`strcmp()`). |
| 4 | Correct storage of credit hours, scores and grade values. |
| 5 | Correct storage of letter grades using string comparison (`strcmp()`). |
| 6 | Correct storage of calculated grade points. |

**Testing status:** These are the intended test cases. Their individual execution results have not been established in this handoff.

## Build and run the test in Git Bash

From the repository root, use the following commands to compile and run the test:

```bash
gcc test/test_saveResults.c src/saveResults.c -Iinclude -o obj/test_saveResults
```

Run the executable:

```bash
./obj/test_saveResults.exe
```

The test should be checked for correct storage of all six fields, including string comparisons for the course name and letter grade.

If compilation reports `Permission denied`, close any running `test_saveResults.exe` before compiling again.

## Implementation considerations

A few things should be considered when using the updated function:

1. **Array index:** The supplied index must be within the valid range of the `gpaStorage` array.
2. **String length:** `courseName` and `letterGrade` must fit into their respective destination arrays, including the null terminator.
3. **Input validation:** The function currently stores the supplied values without checking whether they are valid. Validation should be handled before calling the saving function.
4. **Shared structure:** The `CourseResult` structure in `gpa.h` must remain consistent with the fields accessed by `saveResults.c` and the calculation functions.

## Handoff summary

- **Renamed:** `savechgp.c` to `saveResults.c`.
- **Renamed:** `savechgp()` to `saveResults()`.
- **Renamed:** `test_savechgp.c` to `test_saveResults.c`.
- **Expanded functionality:** The saving function now stores course name, credit hour, score, letter grade, grade value and grade point.
- **Header update:** The `saveResults()` prototype and shared course structure are maintained in `gpa.h`.
- **Calculation functions:** `tchcalc.c`, `tgpcalc.c` and `gpacalc.c` retain their separate responsibilities.
- **Excluded:** `summary.c` and `test_summary.c` are not part of this implementation.
- **Not covered:** Semester summary implementation, GTK integration and full backend integration testing.
- **Next step:** Verify the updated saving-function tests and confirm that the calculation functions correctly access the expanded `CourseResult` records.


## 8. Semester Summary Storage: `saveSummary()`

### Purpose

The `saveSummary()` function stores the overall semester results in a `SemesterSummary` array. It saves the total number of courses, total credit hours, total grade points, and calculated GPA.

Unlike `saveResults()`, which stores information for individual courses, `saveSummary()` stores the combined results for the semester.

### Files Added or Updated

**1. `src/saveSummary.c`**

Contains the implementation of the `saveSummary()` function.

```c
#include "gpa.h"

// Stores the overall semester results
void saveSummary(SemesterSummary summary[], int index, int totalCourses, float totalCreditHours, float totalGradePoints, float gpa)
{
    // Save total courses
    summary[index].totalCourses = totalCourses;

    // Save total credit hours
    summary[index].totalCreditHour = totalCreditHours;

    // Save total grade points
    summary[index].totalGradePoint = totalGradePoints;

    // Save GPA
    summary[index].gpa = gpa;
}
```

**2. `include/gpa.h`**

The `SemesterSummary` structure and function prototype are included in the header file.

```c
typedef struct
{
    int totalCourses;
    float totalCreditHour;
    float totalGradePoint;
    float gpa;
} SemesterSummary;

// Function prototype for saving overall semester results
void saveSummary(SemesterSummary summary[], int index, int totalCourses, float totalCreditHours, float totalGradePoints, float gpa);
```

### How `saveSummary()` Works

The function receives the summary array, an index, and the calculated semester results.

It then stores each value in the corresponding field of the `SemesterSummary` structure:

- `totalCourses`: Stores the number of courses taken.
- `totalCreditHour`: Stores the combined credit hours.
- `totalGradePoint`: Stores the combined grade points.
- `gpa`: Stores the calculated semester GPA.

The `index` determines the position where the semester summary is saved.

### 3. Test File: `test/test_saveSummary.c`

This file tests whether `saveSummary()` correctly stores semester results.

The test cases check:

- Saving a semester summary at index 0.
- Saving another semester summary at index 1.
- Confirming that all four values are stored correctly.

The tests use `if/else` statements to compare the saved values with the expected values and print `[PASS]` or `[FAIL]`.

### 4. Compiling and Running the Test

From the project root directory, use:

**Compile:**

```bash
gcc test/test_saveSummary.c src/saveSummary.c -Iinclude -o obj/test_saveSummary
```

**Run:**

```bash
./obj/test_saveSummary
```

The test compiled and executed successfully after the `saveSummary()` prototype was saved in `gpa.h`.

### 5. Difference Between `saveResults()` and `saveSummary()`

| Function | Responsibility |
|---|---|
| `saveResults()` | Stores the details of individual courses. |
| `saveSummary()` | Stores the combined results for a semester. |

Both functions handle storage, but they store different levels of information.

### 6. Current Status

- [x] Implemented `saveSummary()`.
- [x] Added the `SemesterSummary` structure and function prototype to `gpa.h`.
- [x] Created `test_saveSummary.c`.
- [x] Compiled and ran the test successfully.
- [ ] Integrate `saveSummary()` into `main.c`.

**Note:** Integration into `main.c` is the next step. The function has been implemented and tested independently.