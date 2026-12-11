/*
It prevents the contents of the 'GPA_H' from being processed
multiple times if it has been included in the header file
*/
#ifndef GPA_H
/*
Defines the 'GPA_H' macro. It prevents any future '#ifndef GPA_H'
from running to avoid duplicate definition errors.
*/
#define GPA_H

// Maximum number of courses the GPA calculator can store
#define MAX_COURSES 15

// Maximum length for each course name
#define COURSE_NAME_LENGTH 100

// Structure for storing credit hour and grade point of each course
typedef struct
{
    char courseName[100];
    float creditHour;
    float score;
    char letterGrade[3];
    float gradeValue;
    float gradePoint;
} CourseResult;

typedef struct
{
    int totalCourses;
    float totalCreditHour;
    float totalGradePoint;
    float gpa;
} SemesterSummary;

// Function prototype for saving credit hour,grade point, course name, score, letter grade, and grade value into the record array
void saveResults(CourseResult gpaStorage[], int index, char courseName[100], float creditHour, float score, char letterGrade[3], float gradeValue, float gradePoint);
int getnumcrs(void);                                           // Function prototype for 'getnumcrs'. Returns an integer value representing the number of courses.
char *getcrs(void);                                            // Function prototype for 'getcrs'. Returns a pointer to a character string representing the course name.
float getch(void);                                             // Function prototype for 'getch'. Returns a float value representing the number of credit hours.
float getscr(void);                                            // Function prototype for 'getscr'. Returns a float value representing the score.
char *scrconv(float score);                                    // Function prototype for 'scrconv'. Returns a pointer to a character string.
float gpcalc(float gradeValue, float creditHours);             // Function prototype for 'gpcalc'. Returns a float grade value.
float lgconv(char *letterGrade);                               // Function prototype for 'lgconv'. Returns a float value representing the letter grade.
float tgpcalc(CourseResult gpaStorage[], int numCourses);      // Function prototype for 'tgpcalc'. Returns a float value representing the total grade points of all stored courses.
float tchcalc(CourseResult gpaStorage[], int numCourses);      // Function prototype for 'tchcalc'. Returns a float value representing the total credit hours of all stored courses.
float gpacalc(float totalGradePoints, float totalCreditHours); // Function prototype for 'gpacalc'. Returns a float value representing the calculated GPA.

// Function prototype for saving the overall semester results
void saveSummary(SemesterSummary summary[], int index, int totalCourses, float totalCreditHours, float totalGradePoints, float gpa);
/*
Closes the '#ifndef' conditional block and ends the definition of the
'GPA_H' macro. It ensures that the contents of the header file are only
included once during compilation, preventing duplicate definition errors.
*/
#endif