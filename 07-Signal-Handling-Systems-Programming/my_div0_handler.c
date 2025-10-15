////////////////////////////////////////////////////////////////////////////////
// Main File:        my_c_signal_handler.c, send_signal.c, my_div0_handler.c
// This File:        my_div0_handler.c
// Other Files:      send_signal.c, my_c_signal_handler.c
// Semester:         CS 354 Lecture 001      SPRING 2024
// Grade Group:      gg9
// Instructor:       deppeler
// 
// Author:           Ria Sharma
// Email:            rsharma78@wisc.edu
// CS Login:         ria
//
/////////////////////////// SEARCH LOG //////////////////////////////// 
// Online sources: do not rely web searches to solve your problems, 
// but if you do search for help on a topic, include Query and URLs here.
// IF YOU FIND CODED SOLUTIONS, IT IS ACADEMIC MISCONDUCT TO USE THEM
//                               (even for "just for reference")
// Date:   Query:                      URL:
// --------------------------------------------------------------------- 
// 
// 
// 
// 
// 
// AI chats: save a transcript.  No need to submit, just have available 
// if asked.
/////////////////////////// COMMIT LOG  ////////////////////////////// 
//  Date and label your work sessions, include date and brief description
//  Date:   Commit Message: 
//  -------------------------------------------------------------------
//  4/22    Set up & Signal Handlers
//  4/23    Division Operation Handling
//  4/24    Debugging
//  4/29    Final Testing
///////////////////////// OTHER SOURCES OF HELP ////////////////////////////// 
// Persons:          Identify persons by name, relationship to you, and email.
//                   Describe in detail the the ideas and help they provided.
// Date:   Name (email):   Helped with: (brief description)
// ---------------------------------------------------------------------------
// 
//////////////////////////// 80 columns wide ///////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>

int successful_operations = 0; //count of successful division operations

/* Handles the SIGFPE signal, prints error message and successful operation count, and exits.
 *
 * Pre-conditions: Division by zero attempted.
 * Post-conditions: Prints error message and the count of successful operations, then exits.
 * signum: the signal number received (expected SIGFPE).
 * retval: None (void function).
 */
void sigfpe_handler(int signum) {
    printf("Error: a division by 0 operation was attempted.\n");
    printf("Total number of operations completed successfully: %d\n", successful_operations);
    printf("The program will be terminated.\n");
    exit(0);
}

/* Handles the SIGINT signal, prints successful operation count, and exits.
 *
 * Pre-conditions: Interrupt signal (Ctrl-C) received.
 * Post-conditions: Prints the count of successful operations and terminates the program.
 * signum: the signal number received (expected SIGINT).
 * retval: None (void function).
 */
void sigint_handler(int signum) {
    printf("\nTotal number of operations completed successfully: %d\n", successful_operations);
    printf("The program will be terminated.\n");
    exit(0);
}

int main() {
    struct sigaction act_sigfpe, act_sigint;
    memset(&act_sigfpe, 0, sizeof(act_sigfpe));
    memset(&act_sigint, 0, sizeof(act_sigint));
    act_sigfpe.sa_handler = sigfpe_handler;
    act_sigint.sa_handler = sigint_handler;
    if (sigaction(SIGFPE, &act_sigfpe, NULL) < 0 ||
        sigaction(SIGINT, &act_sigint, NULL) < 0) {
        perror("sigaction");
        return 1;
    }
    printf("Enter first integer: ");
    char input[100];
    int num1, num2;
    while (fgets(input, sizeof(input), stdin) != NULL) {
        num1 = atoi(input);
        printf("Enter second integer: ");
        fgets(input, sizeof(input), stdin);
        num2 = atoi(input);
        if (num2 == 0) {
            raise(SIGFPE);
        }
        printf("%d / %d is %d with a remainder of %d\n", num1, num2, num1 / num2, num1 % num2);
        successful_operations++;
        printf("Enter first integer: ");
    }
    return 0;
}
