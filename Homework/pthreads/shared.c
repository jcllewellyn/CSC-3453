#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int sum = 0; // shared by all threads
void *partialSum(void *param);

int main(int argc, char *argv[]) {
	pthread_t tid1, tid2;
	pthread_attr_t attr; // set attributes (stack size, scheduling policy, priority)
	pthread_attr_init(&attr);
	pthread_create(&tid1, &attr, partialSum, argv[1]);
	pthread_create(&tid2, &attr, partialSum, argv[1]);
	pthread_join(tid1, NULL); // wait for threads to finish
	pthread_join(tid1, NULL);
	printf("Sum=%d\n",sum);
	return 0;
}

void *partialSum(void *param) {
	int upper = atoi(param);
	for (int i = 1; i <= upper; i++) sum += i;
	printf("Thread id = %ld done\n", pthread_self());
	pthread_exit(0);
}
