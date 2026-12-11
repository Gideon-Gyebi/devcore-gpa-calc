#include <stdio.h>
#include <string.h>
#include "gpa.h"

/*
 * test_saveresults.c
 * Test file for the saveResults.c function
 *
 * index, credithour, gradepoint
 *   0  ,     2     ,   10     →  Test Case 1 (Single course)
 *  [0,1,2] , [2.5,2,3] , [8.5,15 ,10] → Test Case 2 (Three courses)
 */

int main()
{
    CourseResult gpaStorage[3];
    int index;
    char courseName[100];
    float creditHour;
    float score;
    char letterGrade[3];
    float gradeValue;
    float gradePoint;

    printf("\n===================SAVE RESULTS Function Tests===================\n\n");

    printf("Test Case 1: Valid Input (Single course) Normal Case.\n");
    index = 0;
    creditHour = 2.0f;
    gradePoint = 10.f;
    saveResults(gpaStorage, index, courseName, creditHour, score, letterGrade, gradeValue, gradePoint);

    if (gpaStorage[index].creditHour == 2.0f && gpaStorage[index].gradePoint == 10.0f)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    printf("Test Case 2: Valid Input (Three courses) Normal Case.\n");

    printf("--------------------------------------------------\n\n");

    printf("Test Case 3: Valid Input For courseName.\n");

    index = 0;
    strcpy(courseName, "Computer Programming");

    saveResults(gpaStorage, index, courseName, creditHour, score, letterGrade, gradeValue, gradePoint);

    if (strcmp(gpaStorage[index].courseName, "Computer Programming") == 0)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    printf("Test Case 4: Valid Input For score.\n");

    index = 0;
    score = 85;

    saveResults(gpaStorage, index, courseName, creditHour, score, letterGrade, gradeValue, gradePoint);

    if (gpaStorage[index].score == 85)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    printf("Test Case 5: Valid Input For lettergrade.\n");

    index = 0;
    strcpy(letterGrade, "A");

    saveResults(gpaStorage, index, courseName, creditHour, score, letterGrade, gradeValue, gradePoint);

    if (strcmp(gpaStorage[index].letterGrade, "A") == 0)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }

    printf("--------------------------------------------------\n\n");

    printf("Test Case 6: Valid Input For gradeValue.\n");

    index = 0;
    gradeValue = 4.0f;

    saveResults(gpaStorage, index, courseName, creditHour, score, letterGrade, gradeValue, gradePoint);

    if (gpaStorage[index].gradeValue == 4.0f)
    {
        printf("[PASS]\n");
    }
    else
    {
        printf("[FAIL]\n");
    }
}