////////////////////////////////////////////////////////////////////////////////
// Main File:        my_c_signal_handler.c, send_signal.c, my_div0_handler.c
// This File:        send_signal.c
// Other Files:      my_c_signal_handler.c, my_div0_handler.c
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
//  4/22    Arguement Parsing & Signal Sending Logic
//  4/24    Error Handling
//  4/28    Debugging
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

/* Main function that parses command line arguments and sends appropriate signals.
 *
 * Pre-conditions: Requires three arguments: the executable name, signal type, and PID.
 * Post-conditions: Sends SIGINT or SIGUSR1 to the specified PID based on the input argument.
 * argc: Number of command-line arguments.
 * argv: Array of command-line argument strings.
 * retval: Returns 0 on success, 1 on failure.
 */
int main(int argc, char *argv[]) {
    //check number of command line arguments
    if (argc != 3) {
        printf("Usage: %s <signal type> <pid>\n", argv[0]);
        return 1;
    }
    int pid = atoi(argv[2]); //process ID for signal sending
    //based on command line argument
    if (strcmp(argv[1], "-i") == 0) {
        //SIGINT
        if (kill(pid, SIGINT) == -1) {
            perror("kill");
            return 1;
        }
    } else if (strcmp(argv[1], "-u") == 0) {
        //SIGUSR1
        if (kill(pid, SIGUSR1) == -1) {
            perror("kill");
            return 1;
        }
    } else {
        printf("Invalid signal type\n");
        return 1;
    }
    return 0;
}
