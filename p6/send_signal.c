 // Main File:        send_signal.c
 // This File:        send_signal.c
 // Other Files:      my_c_signal_handler.c, my_div0_handler.c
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
#include <sys/types.h>


/*
 * Sends SIGUSR1 (-u) or SIGINT (-i) to the process with the given pid.
 *
 * argc: argument count, must be 3
 * argv: argv[1] is "-u" or "-i", argv[2] is the target pid
 *
 * Returns 0 on success; exits with 1 on bad arguments or if kill() fails.
 */
int main(int argc, char *argv[])
{
	/* Check for exactly two arguments, otherwise print usage */
	if (argc != 3) {
		printf("Usage: send_signal -u <pid> to send SIGUSR1\n");
		printf("       send_signal -i <pid> to send SIGINT\n");
		exit(1);
	}

	/* Convert the pid argument and reject invalid values */
	pid_t pid = atoi(argv[2]);

	if (pid <= 0) {
		fprintf(stderr, "Invalid PID\n");
		exit(1);
	}	
	int sig;

	/* Pick the signal from the -u / -i flag */
	if (strcmp(argv[1], "-u") == 0) {
		sig = SIGUSR1;
	}
	else if (strcmp(argv[1], "-i") == 0) {
		sig = SIGINT;
	}
	else {
		printf("Usage: send_signal -u <pid> to send SIGUSR1\n");
		printf("       send_signal -i <pid> to send SIGINT\n");
		exit(1);
	}

	/* Send the signal and check the result */
	if (kill(pid, sig) == -1) {
		perror("kill");
		exit(1);
	}

    return 0;
}
