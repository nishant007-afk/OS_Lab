#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;
pthread_mutex_t mutex;

int readCount = 0;
int sharedData = 100;

void *reader(void *arg)
{
    int id = *(int *)arg;

    pthread_mutex_lock(&mutex);
    readCount++;

    if (readCount == 1)
        sem_wait(&wrt);

    pthread_mutex_unlock(&mutex);

    printf("Reader %d is reading data = %d\n", id, sharedData);
    sleep(1);

    pthread_mutex_lock(&mutex);
    readCount--;

    if (readCount == 0)
        sem_post(&wrt);

    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

void *writer(void *arg)
{
    int id = *(int *)arg;

    sem_wait(&wrt);

    sharedData += 10;
    printf("Writer %d updated data to %d\n", id, sharedData);

    sleep(1);

    sem_post(&wrt);

    pthread_exit(NULL);
}

int main()
{
    pthread_t r[3], w[2];

    int readerID[3] = {1, 2, 3};
    int writerID[2] = {1, 2};

    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    pthread_create(&r[0], NULL, reader, &readerID[0]);
    pthread_create(&w[0], NULL, writer, &writerID[0]);
    pthread_create(&r[1], NULL, reader, &readerID[1]);
    pthread_create(&w[1], NULL, writer, &writerID[1]);
    pthread_create(&r[2], NULL, reader, &readerID[2]);

    for (int i = 0; i < 3; i++)
        pthread_join(r[i], NULL);

    for (int i = 0; i < 2; i++)
        pthread_join(w[i], NULL);

    sem_destroy(&wrt);
    pthread_mutex_destroy(&mutex);

    return 0;
}