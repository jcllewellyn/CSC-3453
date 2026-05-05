/*
*
* Name: Jesse Llewellyn
* Date: 4-15-26
* Description: This scheduling program takes in a command line argument of a .csv file. It parses the file into processes and then performs 4 process scheduling alrogirthms on them and outputs * TAT and Waiting Time of every process as well as the proper execution order and average TAT/Waiting Time for each different algorithm.
*
*/

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


// struct for processes
typedef struct {
    char pid[15];
    int arrival;
    int burst;
    int remainingTime;
    int finished; // bool rules
    int waitingTime;
    int turnAroundTime;
} Process;

// function prototypes

// helper functions (what I suggest)
int getPidNumber(const char* pid); // extracts the number from the PID (e.g., "P12" -> 12) for numerical comparison
int isPrioritized(Process *a, Process *b); //Tie-breaker: returns 1 if 'a' should be prioritized over 'b' based on PID number
void resetProcesses(Process *p, int n); // resets process variables so they can be reused for another algorithm

// used to format and print a table and average times/execution order
void printResults(Process *p, int n, const char *algorithmName, char *order);

int compareProcesses(const void *a, const void *b); // comparison function for qsort, > 0 when a comes first and < 0 when b comes first
int updateQueue(const void *a, const void *b); // comparison function for qsort in SJF.


//algorithms
void FCFS(Process *p, int n);
void SJF(Process *p, int n);
void SRT(Process *p, int n);
void RR(Process *p, int n, int quantum);

int main(int argc, char *argv[]) {
	
	int pcount = 0;
	char buffer[128];

	// include a usage for the command:
    
	if (argc < 2 || argc > 3) {
    		printf("Usage: filename <filename.csv> [quantum]\n");
		exit(0);
	}

	FILE *file = fopen(argv[1], "r");

	if (file != NULL) {
		fgets(buffer, sizeof(buffer), file);
	}

	// initialize array of processes
	Process *processes = malloc(1 * sizeof(Process));
		
	// Parsing CSV Rows
 
	while (fgets(buffer, sizeof(buffer), file)) { // returns 0 @ EOF
		Process temp;

		sscanf(buffer,"%[^,],%d,%d",temp.pid, &temp.arrival, &temp.burst);
		
		temp.remainingTime = temp.burst;
		temp.finished = 0;
		temp.waitingTime = 0;
		temp.turnAroundTime = 0;
				
		// expand array for next processes
		Process *new_processes = realloc(processes, (pcount+2) * sizeof(Process));

		processes = new_processes;
		processes[pcount] = temp;
		pcount++;
	}
	
	fclose(file);

	// sort processes in array
	qsort(processes, pcount, sizeof(Process), compareProcesses);

	// Run different algorithms
	
	FCFS(processes, pcount);

	resetProcesses(processes, pcount);

	SJF(processes, pcount);

	resetProcesses(processes, pcount);

	SRT(processes, pcount);

	resetProcesses(processes, pcount);

	if (argc == 2) {
		RR(processes, pcount, 2);
	} else {
		RR(processes, pcount,atoi(argv[2]));
	}
	

	free(processes);
	return 0;
}


int getPidNumber(const char* pid) { // extracts the number from the PID (e.g., "P12" -> 12) for numerical comparison
	return atoi(pid + 1);
}

int isPrioritized(Process *a, Process *b) { //Tie-breaker: returns -1 if 'a' should be prioritized over 'b' based on PID number
	if (getPidNumber(a->pid) < getPidNumber(b->pid)) return -1;
	
	return 1;
}

void resetProcesses(Process *p, int n) { // resets process variables so they can be reused for another algorithm
	for(int i = 0; i < n; i++) {
   		p[i].remainingTime = p[i].burst;
   		p[i].finished = 0;
   		p[i].waitingTime = 0;
   		p[i].turnAroundTime = 0;
	}
}

int compareProcesses(const void *a, const void *b) { // comparison function for qsort, > 0 when a comes first and < 0 when b comes first
	Process *p1 = (Process *) a;
	Process *p2 = (Process *) b;

	if(p1->arrival != p2->arrival) {
		return p1->arrival - p2->arrival;
	}

	return isPrioritized(p1, p2);
}

void printResults(Process *p, int n, const char *algorithmName, char *order) {
	// Print header
	printf("--- %s Scheduling ---\n", algorithmName);
	printf("PID\tArrival\tBurst\tTurnaround\tWaiting\n");
	
	int sumTAT = 0;
	int sumWaiting = 0;

	// Print process variables in order of arrival
	for(int i = 0; i < n; i++) {
		printf("%s\t%d\t%d\t%d\t\t%d\n", p[i].pid, p[i].arrival, p[i].burst, p[i].turnAroundTime, p[i].waitingTime);
		sumTAT += p[i].turnAroundTime;
		sumWaiting += p[i].waitingTime;
	}


	// Print averages
	printf("\nAverage Turnaround Time: %.2f\n", (float) sumTAT / n);
	printf("Average Waiting Time: %.2f\n", (float) sumWaiting / n);


	// Print order
	printf("Proper Execution Order:");
	for(int i = 0; order[i] != '\0'; i++) { // loop until null terminator
		printf(" P%c ->", order[i]);
	}

	// Backspace twice to remove -> from last process
	printf("\b\b  \n");

}


void FCFS(Process *p, int n) { 
	/*
	 * Takes in sorted array of processes and updates their TAT and WaitingTime for printing
	 */

	int start = 0;
	char number[4];
	char order[10] = "";
	for(int i = 0; i < n; i++) {
		// Check if first one didn't arrive at 0
		if(start < p[i].arrival) {
			start += p[i].arrival;
		}	

		start += p[i].burst;
		
		p[i].turnAroundTime = start - p[i].arrival;
		p[i].waitingTime = p[i].turnAroundTime - p[i].burst;
		
		// get PID number as a string and append it to order string
		
		sprintf(number, "%d", getPidNumber(p[i].pid));
		strcat(order, number);
	}

	printResults(p, n, "FCFS", order);
}
void SJF(Process *p, int n) {
	/*
	 * Takes in sorted array of processes and updates their TAT and WaitingTime for printing
	 */

	int t = 0;
	int handled = 0;
	char number[4];
	char order[10] = "";	

	while(handled < n) {
		int shortest = -1;

		// Find shortest from current processes that have arrived
		for(int i = 0; i < n; i++) {
			if(p[i].arrival <= t && p[i].finished == 0) {
				if(shortest == -1 || p[i].burst < p[shortest].burst) { // if left of || is true then right condition wont be checked
					shortest = i;
				}
			}
		}

		// Advance time if theres no processes
		if (shortest == -1) {
			t++;
			continue;
		}

		// Run the shortest process
		t += p[shortest].burst;
		p[shortest].finished = 1;

		// Update values
		p[shortest].turnAroundTime = t - p[shortest].arrival;
		p[shortest].waitingTime = p[shortest].turnAroundTime - p[shortest].burst;
	        handled++;
		
		sprintf(number, "%d", getPidNumber(p[shortest].pid));
		strcat(order, number);
	}
	
	printResults(p, n, "SJF", order);
}
void SRT(Process *p, int n) {
	/*
	 * Takes in sorted array of processes and updates their TAT and WaitingTime for printing
	 */

	int prev = -1;	
	int t = 0;
	int handled = 0;
	char number[4];
	char order[20] = "";	

	while(handled < n) {
		int shortest = -1;
		
		// Find shortest from current processes that have arrived
		for(int i = 0; i < n; i++) {
			if(p[i].arrival <= t && p[i].finished == 0) {
				if(shortest == -1 || p[i].remainingTime < p[shortest].remainingTime) { // if left of || is true then right condition wont be checked
					shortest = i;
				} else if (p[i].remainingTime == p[shortest].remainingTime) {
					shortest = (getPidNumber(p[shortest].pid) < getPidNumber(p[i].pid)) ? shortest : i; // I hated every second of this
				}
			}
		}

		// Advance time if theres no processes
		if (shortest == -1) {
			t++;
			continue;
		}

		// Go forward 1 "second" and check everything again
		p[shortest].remainingTime--;
		t++;

		if(prev == -1 || strcmp(p[shortest].pid,p[prev].pid) != 0) {
			sprintf(number, "%d", getPidNumber(p[shortest].pid));
			strcat(order, number);
			prev = shortest;
		}

		// Check if the process was handled
		if(p[shortest].remainingTime == 0) {
			p[shortest].finished = 1;
			p[shortest].turnAroundTime = t - p[shortest].arrival;
			p[shortest].waitingTime = p[shortest].turnAroundTime - p[shortest].burst;
			handled++;
		}

	}	
	
	printResults(p, n, "SRT", order);
}

void RR(Process *p, int n, int quantum) {
	/*
	 * Takes in sorted array of processes and updates their TAT and WaitingTime for printing
	 */

	int prev = -1;
	int t = 0;
	int handled = 0;
	int head = 0;
	int tail = 0;
	
	int queue[100]; // change to scale max processes
	for(int l = 0; l < 100; l++) queue[l] = 0;

	int inQueue[n];
	for(int k = 0; k < n; k++) inQueue[k] = 0;
	
	char number[4];
	char order[20] = "";	


	while(handled < n) {

		for(int i = 0; i < n; i++) {
			if(p[i].arrival <= t && !inQueue[i] && !p[i].finished) {
				inQueue[i] = 1;
				queue[tail] = i; // Add process to the back of the queue
				tail = (tail + 1) % 100;
			}
		}

		if (head == tail) { // nothing in the queue
			t++;
			continue;
		}

		int i = queue[head];
		head = (head+1) % 100;

		if(p[i].remainingTime <= quantum) {
			t += p[i].remainingTime;
			p[i].remainingTime = 0;
		} else {
			t += quantum;
			p[i].remainingTime -= quantum;
		}

		if(prev == -1 || strcmp(p[i].pid,p[prev].pid) != 0) {
			sprintf(number, "%d", getPidNumber(p[i].pid));
			strcat(order, number);
			prev = i;
		}

		// Now that t is moved forward, check for arrivals before readding the current process
		for(int j = 0; j < n; j++) {
			if(p[j].arrival <= t && !inQueue[j] && !p[j].finished) {
				inQueue[j] = 1;
				queue[tail] = j; // Add process to the back of the queue
				tail = (tail + 1) % 100;
			}
		}

		// Check if the process was handled
		if(p[i].remainingTime == 0) {
			inQueue[i] = 0;
			p[i].finished = 1;
			p[i].turnAroundTime = t - p[i].arrival;
			p[i].waitingTime = p[i].turnAroundTime - p[i].burst;
			handled++;
		} else {
			queue[tail] = i;
			inQueue[i] = 1;
			tail = (tail + 1) % 100;
		}

	}
	
	char processStr[20];
	
	sprintf(processStr, "RR (q=%d)", quantum);
	
	printResults(p, n, processStr, order);
}

