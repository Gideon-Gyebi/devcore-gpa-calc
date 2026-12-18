#include "gpa.h"

// Stores the overall semester results
void savesummary(SemesterSummary summary[], int index, int totalCourses, float totalCreditHours, float totalGradePoints, float gpa)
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