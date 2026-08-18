#include <stdio.h>
#include <pthread.h>

void *display(void *arg) {
    int threadNo = *(int *)arg;

    printf("Thread %d is executing.\n", threadNo);

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[3];
    int id[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], NULL, display, &id[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    printf("All threads have finished execution.\n");

    return 0;
}