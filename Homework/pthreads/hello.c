#include <stdio.h>
#include <pthread.h>

// prototyping
void *sayHello(void *args);

int main() {
	pthread_t tid; // thread id
	pthread_create(&tid, NULL, sayHello, NULL); // creation of thread
	pthread_join(tid, NULL); // set thread to ready state
	return 0;

}

void *sayHello(void *args) {
	printf("Hello World!\n");
	pthread_exit(0); // just to deallocate resources, sometimes stop zombies
}
