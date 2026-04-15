#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TASK_SIZE 1000000000

long performWork() {
	long sum = 0;
	for (long i = 0; i < TASK_SIZE; i++) sum+= 1;
	return sum;
}

int main() {
	struct timespec start,finish;
	double elapsed;
	clock_gettime(CLOCK_MONOTONIC, &start);
       	for (int i = 0; i < 4; i++) {
		long sum = performWork();
		printf("Iteration %d, Sum=%ld\n", i, sum);
	}	
	clock_gettime(CLOCK_MONOTONIC, &finish);

	elapsed = (finish.tv_sec - start.tv_sec);
	elapsed += (finish.tv_sec - start.tv_sec) / 1000000000;
	printf("Time taken by sequential execution: %.5f seconds\n", elapsed);
	return 0;
}
