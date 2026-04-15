#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "signalTools.h"
#include <signal.h> // Only for the SIGINT, SIGTERM, etc.. identifiers
#include <time.h>
#include <fcntl.h>
#include <string.h>

void Handler(int sig);
void printStatus();

short blocked = 0;
short file_fd = -1;
int main() {
    // open log file
    file_fd = open("status.txt", O_WRONLY | O_CREAT | O_APPEND, 0666);
	
    // Assign handler to signals
    printf("Program started. PID: %d\n", getpid());

    setUpSignal(SIGINT, Handler);
    setUpSignal(SIGTERM, Handler);
    setUpSignal(SIGUSR1, Handler);
    setUpSignal(SIGUSR2, Handler);

    while(1) { // Loop to allow multiple signals with one function call
	pause(); // sleep until a signal handler is called upon
    }

    close(file_fd);

    return 0;
}

void Handler(int sig) {
    
    printSignalInfo(sig);

    switch(sig) {
   	case SIGINT:	
    	    if (blocked == 0) {
    	    	blockSignal(SIGUSR1, 0);
	    	printf("SIGINT received: Blocking SIGUSR1\n");
		blocked = 1;
    	    } else {
	    	unblockSignal(SIGUSR1, 0);
	    	printf("SIGINT received: Unblocking SIGUSR1\n");
    	    	blocked = 0;
    	    }
	    break;
	case SIGTERM:
    	    // exit gracefully
    	    printf("SIGTERM received: Exiting the program.\n");
            exit(0);
     	    break;
	case SIGUSR1:
	    // Status Report
	    
	    if (blocked == 1) {
		break;
	    }

    	    printStatus(); 
	    break;
	case SIGUSR2:
	    runTestCases();
	    break;
    }
}

void printStatus() {
    // get epoch time and set up buffer for date
    time_t eptime; time(&eptime);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%a %b %d %H:%M:%S %Y", localtime(&eptime)); 
    char message[200];
    // print message
    sprintf(message,"### Status Report ###\nCurrent Time: %s\n\nUptime: %u\n### End of Report ###\n", buffer, eptime);    
    printf("%s", message);

    write(file_fd, message, strlen(message));
}
