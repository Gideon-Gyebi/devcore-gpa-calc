#include <stdio.h> // Include the standard input/output library
#include "gpa.h"   // Include the header file for GPA conversion

// Main function to run the GPA conversion program
int main()
{

    // Create storage for GPA records
    CourseResult gpaStorage[MAX_COURSES];
    SemesterSummary semesterSummary[1];

    // Declare variables for course information
    float score;
    char *letterGrade;
    float gradeValue;
    float creditHours;
    float gradePoint;
    char *selectedCourse;
    int numCourses;
    int index = 0; // Initialize index for storing GPA records
    float totalCreditHours;
    float totalGradePoints;
    float gpa;

    // Call the getnumcrs function to get the number of courses
    numCourses = getnumcrs();
    if (numCourses == 0)
    {
        printf("\nInput ended before a course count was entered.\n");
        return 0;
    }

    for (index = 0; index < numCourses; index++)
    {
        // Call the getcrs function to select a course
        selectedCourse = getcrs();
        snprintf(
            gpaStorage[index].courseName,
            sizeof gpaStorage[index].courseName,
            "%s",
            selectedCourse);

        // Call the getch function to read the credit hours
        creditHours = getch();

        // Prompt the user to enter a score and read the input
        score = getscr();

        // Call the scrconv function to convert the score to a letter grade
        letterGrade = scrconv(score);

        // Call the lgconv function to convert the letter grade to a grade value
        gradeValue = lgconv(letterGrade);

        // Call the gpcalc function to calculate the grade point
        gradePoint = gpcalc(gradeValue, creditHours);

        // Save course record
        saveresults(gpaStorage, index, selectedCourse, creditHours, score, letterGrade, gradeValue, gradePoint);
    }

    // Call the tchcalc function to calculate the total credit hours
    totalCreditHours = tchcalc(gpaStorage, numCourses);

    // Call the tgpcalc function to calculate the total grade points
    totalGradePoints = tgpcalc(gpaStorage, numCourses);

    // Call the gpacalc function to calculate the GPA
    gpa = gpacalc(totalGradePoints, totalCreditHours);
    // Store the completed semester totals for the CLI summary and later reuse.
    savesummary(semesterSummary, 0, numCourses, totalCreditHours, totalGradePoints, gpa);

    // Display all saved course results in one table.
    printf("\n%-45s %8s %8s %12s %12s %12s\n",
           "Course Name", "Credit Hr", "Score", "Letter Grade", "Grade Value", "Grade Point");
    printf("%45s %8s %8s %12s %12s %12s\n",
           "---------------------------------------------", "---------", "-----", "------------", "-----------", "-----------");
    for (index = 0; index < numCourses; index++)
    {
        printf("%-45s %8.1f %8.1f %12s %12.1f %12.1f\n",
               gpaStorage[index].courseName,
               gpaStorage[index].creditHour,
               gpaStorage[index].score,
               gpaStorage[index].letterGrade,
               gpaStorage[index].gradeValue,
               gpaStorage[index].gradePoint);
    }

    printf("\nTotal Credit Hours: %.1f\n", semesterSummary[0].totalCreditHour);
    printf("Total Grade Points: %.1f\n", semesterSummary[0].totalGradePoint);
    printf("GPA: %.2f\n", semesterSummary[0].gpa);

    printf("\nPress \"Enter\" key to exit...\n");
    getchar(); // Wait for user input before closing the program

    return 0;
}
