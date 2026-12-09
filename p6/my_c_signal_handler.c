 // Main File:        my_c_signal_handler.c
 // This File:        my_c_signal_handler.c
 // Other Files:      send_signal.c, my_div0_handler.c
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
#include <unistd.h>
#include <time.h>

/* ---------- Globals (shared between main and the handlers) ---------- */
int interval = 3; // alarm period in seconds
volatile sig_atomic_t usr1_count = 0; // SIGUSR1 tally

/* ---------- Signal handlers ---------- */

/*
 * SIGALRM handler.
 * Prints this process's PID and the current time (ctime format), then
 * re-arms the alarm so it fires again after `interval` seconds.
 *
 * sig: signal number delivered by the kernel (unused)
 * Exits with status 1 if time() or ctime() fails.
 */

void alarm_handler(int sig) {
	pid_t pid = getpid();
	
	time_t current_time = time(NULL);
	
	if (current_time == (time_t)-1) {
		perror("time");
		exit(1);
	}

	char* time_string = ctime(&current_time);
	
	if (time_string == NULL) {
		fprintf(stderr, "ctime failure\n");
		exit(1);
	}

	printf("PID: %d CURRENT TIME: %s", (int)pid, time_string);

	alarm(interval);	
}

/*
 * SIGUSR1 handler.
 * Prints a message and increments the global usr1_count.
 *
 * sig: signal number delivered by the kernel (unused)
 */

void usr1_handler(int sig) {
    printf("Received SIGUSR1, user signal 1 counted.\n");
    usr1_count++;
}

/*
 * SIGINT (Ctrl-C) handler.
 * Prints how many times SIGUSR1 was received, then exits.
 *
 * sig: signal number delivered by the kernel (unused)
 */
 
void sigint_handler(int sig) {
    printf("\nSIGINT handled.\n");

    printf("SIGUSR1 was handled %d times. Exiting now.\n",
           (int)usr1_count);

    exit(0);
}


/* ---------- main ---------- */
/*
 * Registers the SIGALRM, SIGUSR1, and SIGINT handlers with sigaction(),
 * arms the first alarm, prints instructions, then loops forever. All
 * work happens in the handlers.
 *
 * Returns 0 (never reached); exits with 1 if sigaction() fails.
 */
 
int main(void) {

	/* Zero the sigaction struct and clear its signal mask */
	struct sigaction act;
	memset(&act, 0, sizeof(act));
	sigemptyset(&act.sa_mask);

	/* Register SIGALRM handler */
	act.sa_handler = alarm_handler;
	
	if (sigaction(SIGALRM, &act, NULL) == -1) {
	    perror("sigaction");
		exit(1);
	}

	/* Register SIGUSR1 handler */
	act.sa_handler = usr1_handler;

	if (sigaction(SIGUSR1, &act, NULL) == -1) {
		perror("sigaction");
		exit(1);
	}

	/* Register SIGINT handler */
	act.sa_handler = sigint_handler;

	if (sigaction(SIGINT, &act, NULL) == -1) {
		perror("sigaction");
		exit(1);
	}
	/* Arm the first alarm */
	alarm(interval);

	/* Print instructions for the user */
	printf("PID and current time: prints every 3 seconds.\n");
	printf("Type Ctrl-C to end the program.\n");

	while (1) {
		/* Idle loop; all work is done in the signal handlers */
	}

	return 0;

}
