#include <stdio.h>
#include "gpa.h"

/*
 * test_savesummary.c
 * Test file for the savesummary function
 *
 * Test Case 1: Valid semester summary
 * Test Case 2: Negative total courses
 * Test Case 3: Negative credit hours
 * Test Case 4: Negative total grade points
 * Test Case 5: GPA above 5.0
 * Test Case 6: Negative array index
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
    printf("Test Case 1: Valid Input (Semester Summary).\n");

    index = 0;
    totalCourses = 5;
    totalCreditHours = 15.0f;
    totalGradePoints = 65.0f;
    gpa = 4.33f;

    savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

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

    /*
    // Test Case 2
    printf("Test Case 2: Invalid Input (Negative Total Courses).\n");

    index = 1;
    totalCourses = -2;
    totalCreditHours = 6.0f;
    totalGradePoints = 25.0f;
    gpa = 4.17f;

    result = savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (result == 0)
        printf("[PASS] Negative total courses were rejected.\n");
    else
        printf("[FAIL] Negative total courses were accepted.\n");

    printf("----------------------------------------------------------------\n\n");

    // Test Case 3
    printf("Test Case 3: Invalid Input (Negative Credit Hours).\n");

    index = 1;
    totalCourses = 3;
    totalCreditHours = -5.0f;
    totalGradePoints = 25.0f;
    gpa = 4.17f;

    result = savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (result == 0)
        printf("[PASS] Negative credit hours were rejected.\n");
    else
        printf("[FAIL] Negative credit hours were accepted.\n");

    printf("----------------------------------------------------------------\n\n");

    // Test Case 4
    printf("Test Case 4: Invalid Input (Negative Total Grade Points).\n");

    index = 1;
    totalCourses = 3;
    totalCreditHours = 6.0f;
    totalGradePoints = -10.0f;
    gpa = 4.17f;

    result = savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (result == 0)
        printf("[PASS] Negative total grade points were rejected.\n");
    else
        printf("[FAIL] Negative total grade points were accepted.\n");

    printf("----------------------------------------------------------------\n\n");

    // Test Case 5
    printf("Test Case 5: Invalid Input (GPA Above 5.0).\n");

    index = 1;
    totalCourses = 3;
    totalCreditHours = 6.0f;
    totalGradePoints = 25.0f;
    gpa = 5.5f;

    result = savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (result == 0)
        printf("[PASS] GPA above 5.0 was rejected.\n");
    else
        printf("[FAIL] GPA above 5.0 was accepted.\n");

    printf("----------------------------------------------------------------\n\n");

    // Test Case 6
    printf("Test Case 6: Invalid Input (Negative Array Index).\n");

    index = -1;
    totalCourses = 3;
    totalCreditHours = 6.0f;
    totalGradePoints = 25.0f;
    gpa = 4.17f;

    result = savesummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (result == 0)
        printf("[PASS] Negative array index was rejected.\n");
    else
        printf("[FAIL] Negative array index was accepted.\n");

    printf("----------------------------------------------------------------\n");
    */

    printf("\n=========================== Test End ===========================\n");

    return 0;
}