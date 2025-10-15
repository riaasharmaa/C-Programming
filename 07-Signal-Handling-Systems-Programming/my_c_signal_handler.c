////////////////////////////////////////////////////////////////////////////////
// Main File:        my_c_signal_handler.c, send_signal.c, my_div0_handler.c
// This File:        my_c_signal_handler.c
// Other Files:      send_signal.c, my_div0_handler.c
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
//  4/22    SIGALRM, SIGUSR1, SIGINT
//  4/23    Debugging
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
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

int sigusr1_count = 0; //counts the number of times SIGUSR1 is handled

/* Handles the SIGALRM signal by printing the current time and PID, then resets the alarm.
 *
 * Pre-conditions: Signal SIGALRM must be received.
 * Post-conditions: Prints the current time and PID, resets the alarm for 5 seconds later.
 * signum: the signal number received (expected SIGALRM).
 * retval: None (void function).
 */
void alarm_handler(int signum) {
    time_t current_time;
    //check time()
    if (time(&current_time) == (time_t)-1) {
        perror("Failed to get current time");
        return; 
    }
    char* time_str = ctime(&current_time);
    if (time_str == NULL) {
        perror("Failed to convert time to string");
        return; 
    }
    printf("PID: %d CURRENT TIME: %s", getpid(), time_str);
    alarm(5); 
}

/* Handles the SIGUSR1 signal, increments the count of SIGUSR1 signals received.
 *
 * Pre-conditions: Signal SIGUSR1 must be received.
 * Post-conditions: Increments the global counter sigusr1_count.
 * signum: the signal number received (expected SIGUSR1).
 * retval: None (void function).
 */
void sigusr1_handler(int signum) {
    printf("SIGUSR1 handled and counted!\n");
    sigusr1_count++;
}

/* Handles the SIGINT signal, prints the count of SIGUSR1 signals received and exits.
 *
 * Pre-conditions: Signal SIGINT must be received.
 * Post-conditions: Prints the count of SIGUSR1 signals received and terminates the program.
 * signum: the signal number received (expected SIGINT).
 * retval: None (void function).
 */
void sigint_handler(int signum) {
    printf("\nSIGINT handled.\nSIGUSR1 was handled %d times. Exiting now.\n", sigusr1_count);
    exit(0);
}

int main() {
    //signal handlers
    struct sigaction act_alarm, act_sigusr1, act_sigint;
    memset(&act_alarm, 0, sizeof(act_alarm));
    memset(&act_sigusr1, 0, sizeof(act_sigusr1));
    memset(&act_sigint, 0, sizeof(act_sigint));
    act_alarm.sa_handler = alarm_handler;
    act_sigusr1.sa_handler = sigusr1_handler;
    act_sigint.sa_handler = sigint_handler;
    if (sigaction(SIGALRM, &act_alarm, NULL) < 0 ||
        sigaction(SIGUSR1, &act_sigusr1, NULL) < 0 ||
        sigaction(SIGINT, &act_sigint, NULL) < 0) {
        perror("sigaction");
        return 1;
    }
    //initial alarm
    alarm(5);
    printf("PID and time print every 5 seconds.\nType Ctrl-C to end the program.\n");
    //loop
    while (1) {
    }
    return 0;
}
