#include <stdio.h>
#include "gpa.h"

/*
 * test_savesummary.c
 * Test file for the savesummary function.
 *
 * Test Case 1: Store valid semester summary.
 * Test Case 2: Reject negative total courses.
 * Test Case 3: Reject negative total credit hours.
 * Test Case 4: Reject negative total grade points.
 * Test Case 5: Reject GPA above 5.0.
 */

int main()
{
    SemesterSummary summary[1];

    int index;
    int totalCourses;
    float totalCreditHours;
    float totalGradePoints;
    float gpa;

    printf("\n===================== SAVESUMMARY Function Tests =====================\n\n");

    // Test Case 1
    printf("Test Case 1: Valid Input (Store Semester Summary).\n");

    index = 0;
    totalCourses = 5;
    totalCreditHours = 15.0f;
    totalGradePoints = 65.0f;
    gpa = 4.33f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    printf("\nComparing Expected Values with Stored Values:\n");

    if (summary[index].totalCourses == totalCourses)
        printf("[PASS] Total Courses: Expected %d, Got %d\n", totalCourses, summary[index].totalCourses);
    else
        printf("[FAIL] Total Courses: Expected %d, Got %d\n", totalCourses, summary[index].totalCourses);

    if (summary[index].totalCreditHour == totalCreditHours)
        printf("[PASS] Total Credit Hours: Expected %.1f, Got %.1f\n", totalCreditHours, summary[index].totalCreditHour);
    else
        printf("[FAIL] Total Credit Hours: Expected %.1f, Got %.1f\n", totalCreditHours, summary[index].totalCreditHour);

    if (summary[index].totalGradePoint == totalGradePoints)
        printf("[PASS] Total Grade Points: Expected %.1f, Got %.1f\n", totalGradePoints, summary[index].totalGradePoint);
    else
        printf("[FAIL] Total Grade Points: Expected %.1f, Got %.1f\n", totalGradePoints, summary[index].totalGradePoint);

    if (summary[index].gpa == gpa)
        printf("[PASS] GPA: Expected %.2f, Got %.2f\n", gpa, summary[index].gpa);
    else
        printf("[FAIL] GPA: Expected %.2f, Got %.2f\n", gpa, summary[index].gpa);

    printf("----------------------------------------------------------------\n\n");

    // Test Case 2
    printf("Test Case 2: Invalid Input (Negative Total Courses).\n");

    // Keep the original valid summary for comparison
    index = 0;
    totalCourses = -2;
    totalCreditHours = 15.0f;
    totalGradePoints = 65.0f;
    gpa = 4.33f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    printf("\nChecking that the invalid input was not saved:\n");

    if (summary[index].totalCourses == 5)
        printf("[PASS] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);
    else
        printf("[FAIL] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);

    if (summary[index].totalCreditHour == 15.0f)
        printf("[PASS] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);
    else
        printf("[FAIL] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);

    if (summary[index].totalGradePoint == 65.0f)
        printf("[PASS] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);
    else
        printf("[FAIL] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);

    if (summary[index].gpa == 4.33f)
        printf("[PASS] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);
    else
        printf("[FAIL] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);

    printf("----------------------------------------------------------------\n\n");

    // Test Case 3
    printf("Test Case 3: Invalid Input (Negative Credit Hours).\n");

    totalCourses = 5;
    totalCreditHours = -5.0f;
    totalGradePoints = 65.0f;
    gpa = 4.33f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    printf("\nChecking that the invalid input was not saved:\n");

    if (summary[index].totalCourses == 5)
        printf("[PASS] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);
    else
        printf("[FAIL] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);

    if (summary[index].totalCreditHour == 15.0f)
        printf("[PASS] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);
    else
        printf("[FAIL] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);

    if (summary[index].totalGradePoint == 65.0f)
        printf("[PASS] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);
    else
        printf("[FAIL] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);

    if (summary[index].gpa == 4.33f)
        printf("[PASS] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);
    else
        printf("[FAIL] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);

    printf("----------------------------------------------------------------\n\n");

    // Test Case 4
    printf("Test Case 4: Invalid Input (Negative Total Grade Points).\n");

    totalCourses = 5;
    totalCreditHours = 15.0f;
    totalGradePoints = -10.0f;
    gpa = 4.33f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    printf("\nChecking that the invalid input was not saved:\n");

    if (summary[index].totalCourses == 5)
        printf("[PASS] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);
    else
        printf("[FAIL] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);

    if (summary[index].totalCreditHour == 15.0f)
        printf("[PASS] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);
    else
        printf("[FAIL] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);

    if (summary[index].totalGradePoint == 65.0f)
        printf("[PASS] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);
    else
        printf("[FAIL] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);

    if (summary[index].gpa == 4.33f)
        printf("[PASS] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);
    else
        printf("[FAIL] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);

    printf("----------------------------------------------------------------\n\n");

    // Test Case 5
    printf("Test Case 5: Invalid Input (GPA Above 5.0).\n");

    totalCourses = 5;
    totalCreditHours = 15.0f;
    totalGradePoints = 65.0f;
    gpa = 5.5f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    printf("\nChecking that the invalid input was not saved:\n");

    if (summary[index].totalCourses == 5)
        printf("[PASS] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);
    else
        printf("[FAIL] Total Courses: Expected original value 5, Got %d\n", summary[index].totalCourses);

    if (summary[index].totalCreditHour == 15.0f)
        printf("[PASS] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);
    else
        printf("[FAIL] Total Credit Hours: Expected original value 15.0, Got %.1f\n", summary[index].totalCreditHour);

    if (summary[index].totalGradePoint == 65.0f)
        printf("[PASS] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);
    else
        printf("[FAIL] Total Grade Points: Expected original value 65.0, Got %.1f\n", summary[index].totalGradePoint);

    if (summary[index].gpa == 4.33f)
        printf("[PASS] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);
    else
        printf("[FAIL] GPA: Expected original value 4.33, Got %.2f\n", summary[index].gpa);

    printf("----------------------------------------------------------------\n\n");

    printf("\n=========================== Test End ===========================\n");

    return 0;
}
