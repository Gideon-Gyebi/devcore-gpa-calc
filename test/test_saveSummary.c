
#include <stdio.h>
#include "gpa.h"

/*
 * test_saveSummary.c
 * Test file for the saveSummary.c function
 *
 * index, totalCourses, totalCreditHours, totalGradePoints, gpa
 *   0  ,      5     ,       15.0      ,       65.0      , 4.33
 *   1  ,      3     ,        8.0      ,       35.0      , 4.37
 */

int main()
{
    SemesterSummary summary[3];
    int index;
    int totalCourses;
    float totalCreditHours;
    float totalGradePoints;
    float gpa;

    printf("\n===================SAVE SUMMARY Function Tests===================\n\n");

    printf("Test Case 1: Valid Input (Single semester summary).\n");

    index = 0;
    totalCourses = 5;
    totalCreditHours = 15.0f;
    totalGradePoints = 65.0f;
    gpa = 4.33f;

    saveSummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (summary[index].totalCourses == 5 &&
        summary[index].totalCreditHour == 15.0f &&
        summary[index].totalGradePoint == 65.0f &&
        summary[index].gpa == 4.33f)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    printf("Test Case 2: Valid Input (Another semester summary).\n");

    index = 1;
    totalCourses = 3;
    totalCreditHours = 8.0f;
    totalGradePoints = 35.0f;
    gpa = 4.37f;

    saveSummary(summary, index, totalCourses, totalCreditHours, totalGradePoints, gpa);

    if (summary[index].totalCourses == 3 &&
        summary[index].totalCreditHour == 8.0f &&
        summary[index].totalGradePoint == 35.0f &&
        summary[index].gpa == 4.37f)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    return 0;
}
