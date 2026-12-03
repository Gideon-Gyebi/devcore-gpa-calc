#include <stdio.h>
#include "gpa.h" // Include the header file for GPA calculation
#include <math.h>

// Function to read the number of credit hours from the user
float getscr(void)
{
    float score ;
    char clear; // Variable to clear the input buffer

    do
    {
        printf("Enter the score (e.g., 85.5 or 90): ");

        if (scanf("%f", &score) != 1) // Check if the input is valid
        {
            fprintf(stderr, "GETSCR_Error: Invalid input for score.\n"); // Print an error message to standard error

            while (getchar() != '\n')
                ; // Clear the input buffer to remove any leftover characters
        }

        else if (score < 0 || score > 100) // Check if the score is within the valid range (0 to 100)
        {
            fprintf(stderr, "GETSCR_Error: Score must be between 0 and 100.\n"); // Print an error message to standard error

            while (getchar() != '\n') 
                ; // Clear the input buffer to remove any leftover characters
        }

        else if (scanf("%c", &clear) == 1 && clear != '\n') 
        {
            fprintf(stderr, "GETSCR_Warning: Extra characters.\n"); // Print an error message to standard error

            while (getchar() != '\n');

        }
            else if (fabsf(score * 10.0f - roundf(score * 10.0f)) > 0.001f)
            {
                fprintf(stderr, "GETSCR_Error: score can have at most one decimal place./");
                score = -1.0f;

        
                ; // Clear the input buffer to remove any leftover characters
        }
    } while (score < 0 || score > 100); // Repeat the prompt until a valid score is entered

    return score;
}