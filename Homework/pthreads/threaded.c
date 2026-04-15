#include <stdio.h> 
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4
#define TASK_SIZE 1000000000

void *performWork(void *args) {
	// this line casts void *args back into an int*
	// then dereferences
	int index = *((int *) args);
	long sum = 0;
	for (long i = 0; i < TASK_SIZE; i++) sum += i;
	printf("Thread %d, Sum = %ld\n", index, sum);
	free(args);
	return NULL;
}

int main() {
	pthread_t threads[NUM_THREADS];
	int rc;
	struct timespec start, finish;
	double elapsed;

	clock_gettime(CLOCK_MONOTONIC, &start);
	for (int i = 0; i < NUM_THREADS; i++) {
		int *arg = malloc(sizeof(*arg));
		*arg = i;
		rc = pthread_create(&threads[i], NULL, performWork, (void *) arg);
		if (rc) {
			printf("Error; return code from pthread_create is %d\n", rc);
			exit(1);
		}
	}

	for (int i = 0; i < NUM_THREADS; i++) pthread_join(threads[i], NULL);
	clock_gettime(CLOCK_MONOTONIC, &finish);
	elapsed = (finish.tv_sec - start.tv_sec);
	elapsed += (finish.tv_sec - start.tv_sec) / 1000000000;
	printf("Time taken by threaded execution: %.5f seconds\n", elapsed);
	return 0;
}
