#include <stdio.h> // Include the standard input/output library
#include "gpa.h"   // Include the header file for GPA conversion

// Main function to run the GPA conversion program
int main()
{

    // Create storage for GPA records
    CourseResult gpaStorage[MAX_COURSES];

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
        saveResults(gpaStorage, index, selectedCourse, creditHours, score, letterGrade, gradeValue, gradePoint);

        // Print the results to the console
        printf("\nSelected Course: %s\n", gpaStorage[index].courseName);
        printf("Grade Letter: %s\n", letterGrade);
        printf("Credit Hours: %.1f\n", creditHours);
        printf("Grade Value: %.1f\n", gradeValue);
        printf("Grade Point: %.1f\n", gradePoint);
    }

    // Call the tchcalc function to calculate the total credit hours
    totalCreditHours = tchcalc(gpaStorage, numCourses);
    printf("\nTotal Credit Hours: %.1f\n", totalCreditHours);

    // Call the tgpcalc function to calculate the total grade points
    totalGradePoints = tgpcalc(gpaStorage, numCourses);
    printf("Total Grade Points: %.1f\n", totalGradePoints);

    // Call the gpacalc function to calculate the GPA
    gpa = gpacalc(totalGradePoints, totalCreditHours);
    printf("GPA: %.2f\n", gpa);

    printf("\nPress any key to exit...\n");
    getchar(); // Wait for user input before closing the program

    return 0;
}