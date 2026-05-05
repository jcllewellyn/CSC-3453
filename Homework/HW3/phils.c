/*
 * NAME: JESSE LLEWELLYN (SOLO)
 * DATE: 05/05/2026
 * PROGRAM: Dining Philosophers (Dynamically Sized)
 * DESCRIPTION: A program that takes a user defined amount of philosphers and number of times they must eat. From these values
 * the program utilizes threading and sempahores to 1. prevent deadlock and 2. allow sychronization.
 */



#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

int numOfPhils; // number of phils, passed in as argument[1]
int numOfTimesToEat; // number of times to eat each, passed in as argument[2]
sem_t *forks;
sem_t stateLock; // semaphore to make sure only one thread is accessing/changing state[]
int *state;
int *phils;

// functions that may be helpful to create
void test(); // used to check state of philsopher and state of each Fork
             // if philospher is hungry and both left and right are satisifed
             // then they should be able to eat now

void pickupFork(); // waits to grab forks for philospher (denotes when philospher is hungry)
void putDownFork(); // puts forks back down (denotes when philospher is thinking)
void *philosopher(); // must be a pointer when working with threading
                     // determines first action of a philospher when thread is created

int main(int argc, char *argv[]) {
    // Check usage
    if (argc != 3) {
	printf("Usage: ./phils <#phils> <#eats>\n");
	exit(1);
    } 

    numOfPhils = atoi(argv[1]);
    numOfTimesToEat = atoi(argv[2]);
    
    // thread usage
    pthread_t threads[numOfPhils];
    // for threads you will need to incorporate the concept of creating and
    // joining to solve this problem



    // memory allocation for forks, state, and philosphers
    forks = malloc(numOfPhils * sizeof(sem_t));
    state = malloc(numOfPhils * sizeof(int));
    phils = malloc(numOfPhils * sizeof(int));

    srand(time(NULL)); // seed random

    for(int i = 0; i < numOfPhils; i++) {
	// Initialize semaphores and assign philosopher identifiers
	phils[i] = i;
	sem_init(&forks[i], 0, 0); // Initialize to 0 and put in "thread" mode
	state[i] = rand() % 2; // 0 - THINKING; 1 - HUNGRY; 2 - EATING
    }

    sem_init(&stateLock, 0, 1); // Initialze to 1 (binary semaphore)

    for(int i = 0; i < numOfPhils; i++) {
	// Initialize threads
	pthread_create(&threads[i], NULL, philosopher, &phils[i]);
    }    

    for(int i = 0; i < numOfPhils; i++) {
    	// Join threads
	pthread_join(threads[i], NULL);
    }    

    // Destory semaphores
    for(int i = 0; i < numOfPhils; i++) {
	sem_destroy(&forks[i]);
    }

    sem_destroy(&stateLock);

    free(forks);
    free(state);
    free(phils);

    printf("Goodbyte :)\n");
    return 0;
}


void test(int spot) { 
    int left = (spot + numOfPhils - 1) % numOfPhils;
    int right = (spot + 1) % numOfPhils;

    if(state[spot] == 1 && state[left] != 2 && state[right] != 2) { // current philosopher can eat
	state[spot] = 2; // set to eating
	sem_post(&forks[spot]); // signal to pickup forks
    } 

}

void pickupFork(int id) { // waits to grab forks for philospher (denotes when philospher is hungry)
    printf("Philosopher %d is hungry...\n", id);
    test(id);

    sem_wait(&forks[id]); // If we couldn't eat wait until we can
}

void putDownFork(int id) { // puts forks back down (denotes when philospher is thinking)
    sem_wait(&stateLock); 
    state[id] = 0; // THINKING
    printf("Philosopher %d is thinking...\n", id);

    // Check if neighbours were waiting for this fork
    test((id + numOfPhils - 1) % numOfPhils);
    test((id + 1) % numOfPhils);

    sem_post(&stateLock);
}

void *philosopher(void *num) {
    int id = *(int *) num; // cast and de-reference arg for thread
    int timesEaten = 0;

    while(timesEaten < numOfTimesToEat) {
	// Check if thinking
	if (state[id] == 0) { // Thinking
	    printf("Philosopher %d is thinking...\n", id);
	    sleep(rand() % 2 + 1); // sleep for 1-2 seconds
	    
	    sem_wait(&stateLock); // Check if we can edit the state array
	    state[id] = 1; // HUNGRY
	    sem_post(&stateLock); // Free the lock on the array
	}

	// Once hungry attempt to eat
	if (state[id] == 1) {
	    pickupFork(id);

	    printf("Philosopher %d is eating...\n", id);
	    sleep(rand() % 2 + 1); // Sleep for 1-2 seconds
	    timesEaten++;

	    putDownFork(id);
	}
    }

    printf("Philosopher %d is finished and leaving the table\n", id);
    return NULL;
}
