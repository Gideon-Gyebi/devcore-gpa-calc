#include "gpa.h"
#include <string.h>

// Stores one course's coursename,credit hour, score, letter grade, grade value, and grade point into the record array
void saveResults(CourseResult gpaStorage[], int index, char courseName[100], float creditHour, float score, char letterGrade[3], float gradeValue, float gradePoint)
{
    // Save credit hour at the specified array position
    gpaStorage[index].creditHour = creditHour;

    // Save grade point at the specified array position
    gpaStorage[index].gradePoint = gradePoint;

    // Save course name at the specified array position
    strcpy(gpaStorage[index].courseName, courseName);

    // Save score at the specified array position
    gpaStorage[index].score = score;

    // Save letter grade at the specified array position
    strcpy(gpaStorage[index].letterGrade, letterGrade);

    // Save grade value at the specified array position
    gpaStorage[index].gradeValue = gradeValue;

    // Function returns automatically because it is void
}