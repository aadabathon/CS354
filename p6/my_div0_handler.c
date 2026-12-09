 // Main File:        my_div0_handler.c
 // This File:        my_div0_handler.c
 // Other Files:      send_signal.c, my_c_signal_handler.c
 // Semester:         CS 354 Lecture 002 Fall 2026
 // Grade Group:      GG9
 // Instructor:       Hina Mahmood
 //
 // Author:           Adam Shebani
 // Email:            [omitted]
 // CS Login:         ashebani
 //
 /////////////////////////// REQUIRED -- WORK LOG  //////////////////////////////
 // I studied for a while before starting, I probably studied for about 
 // 2-3 hours before starting at 16:00 on 12/07/26. In reality, I haven't been
 // to class in a couple of weeks so signals weren't the most familiar topic.
 // After studying though I'm fairly certain I can hammer this out in a few 
 // hours, using the time and signal libraries is certainly going eat the most
 // time. Ok I really only programmed for about 2 hours and debugged for 30 minutes.
 // I demoed it on both the linux machine and my local machine, and am relatively
 // confident that I have hit every point on the rubric. So that is that!
 //  
 //  - and then I submitted before the due date. - Adam Shebani
 //////////////////// REQUIRED -- OTHER SOURCES OF HELP /////////////////////////
 // You MUST document all other sources of help for every project.
 // Persons:          N/A
 // Online sources:   N/A
 //
 //
 // AI chats:         I CHOOSE NOT TO USE LLMs FOR THIS CLASS
 //
 //////////////////////////// 80 columns wide ///////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#define BUF_SIZE 100

/* ---------- Globals ---------- */

volatile sig_atomic_t success_count = 0; // completed divisions

/* ---------- Signal handlers ---------- */

/*
 * SIGFPE handler.
 * Prints the divide-by-zero error and the number of successful
 * divisions, then exits. Must not return, or the faulting divide would
 * re-execute.
 *
 * sig: signal number delivered by the kernel (unused)
 */

void fpe_handler(int sig) {
    printf("Error: a division by 0 operation was attempted.\n");

    printf("Total number of operations completed successfully: %d\n",
           (int)success_count);

    printf("The program will be terminated.\n");

    exit(0);
}

/*
 * SIGINT (Ctrl-C) handler.
 * Prints the number of successful divisions, then exits.
 *
 * sig: signal number delivered by the kernel (unused)
 */
void sigint_handler(int sig) {
    printf("\n");

    printf("Total number of operations completed successfully: %d\n",
           (int)success_count);

    printf("The program will be terminated.\n");

    exit(0);
}


/* ---------- main ---------- */
/*
 * Registers the SIGFPE and SIGINT handlers with sigaction(), then
 * repeatedly reads two integers with fgets() and prints their quotient
 * and remainder. Non-numeric input becomes 0 via atoi().
 *
 * Returns 0 (never reached); exits with 1 if sigaction() fails.
 */
int main(void) {
    char buffer[BUF_SIZE];
    int a, b;
    int quotient, remainder;

    /* Zero the sigaction struct and clear its signal mask */
    struct sigaction act;
    memset(&act, 0, sizeof(act));
    sigemptyset(&act.sa_mask);

    /* Register SIGFPE handler */
    act.sa_handler = fpe_handler;

    if (sigaction(SIGFPE, &act, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    /* Register SIGINT handler */
    act.sa_handler = sigint_handler;

    if (sigaction(SIGINT, &act, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    /* Read two integers, divide, and print the quotient and remainder */
    while (1) {
        printf("Enter first integer: ");

        if (fgets(buffer, BUF_SIZE, stdin) == NULL) {
            exit(0);
        }

        a = atoi(buffer);

        printf("Enter second integer: ");

        if (fgets(buffer, BUF_SIZE, stdin) == NULL) {
            exit(0);
        }

        b = atoi(buffer);

        quotient = a / b;
        remainder = a % b;

        printf("%d / %d is %d with a remainder of %d\n",
               a, b, quotient, remainder);

        success_count++;	
    }

    return 0;
}
