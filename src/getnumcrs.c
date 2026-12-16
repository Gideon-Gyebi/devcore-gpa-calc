#include <stdio.h>
#include "gpa.h"

// Function to read the number of courses from the user
int getnumcrs(void)
{
    int numCourses = 0;
    char clear; // Variable to check for extra characters in input

    do
    {
        printf("Enter the number of courses (1-%d): ", MAX_COURSES);

        // Check if the input is a valid integer
        if (scanf("%d", &numCourses) != 1)
        {
            // Return 0 on EOF so main can stop instead of retrying forever.
            if (feof(stdin))
            {
                return 0;
            }

            fprintf(stderr, "GETNUMCRS_Error: Invalid input for number of courses.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
                ; // Clear invalid input
            if (character == EOF)
            {
                return 0;
            }
        }

        // Check if the number of courses is within the valid range
        else if (numCourses < 1 || numCourses > MAX_COURSES)
        {
            fprintf(stderr, "GETNUMCRS_Error: Number of courses should range from 1 to %d.\n", MAX_COURSES);

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
                ; // Clear remaining input
            if (character == EOF)
            {
                return 0;
            }
        }

        // Check for extra characters after the number
        else if (scanf("%c", &clear) == 1 && clear != '\n')
        {
            fprintf(stderr, "GETNUMCRS_Warning: Extra characters are not allowed.\n");

            int character;
            while ((character = getchar()) != '\n' && character != EOF)
                ; // Clear extra characters
            if (character == EOF)
            {
                return 0;
            }
        }

    } while (numCourses < 1 || numCourses > MAX_COURSES);

    return numCourses;
}
