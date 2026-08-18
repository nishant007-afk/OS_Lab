#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5

pthread_mutex_t fork_mutex[N];

void *philosopher(void *arg)
{
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % N;

    printf("Philosopher %d is thinking.\n", id + 1);
    sleep(1);

    // To avoid deadlock, the last philosopher picks up the right fork first.
    if (id == N - 1)
    {
        pthread_mutex_lock(&fork_mutex[right]);
        printf("Philosopher %d picked up Fork %d.\n", id + 1, right + 1);

        pthread_mutex_lock(&fork_mutex[left]);
        printf("Philosopher %d picked up Fork %d.\n", id + 1, left + 1);
    }
    else
    {
        pthread_mutex_lock(&fork_mutex[left]);
        printf("Philosopher %d picked up Fork %d.\n", id + 1, left + 1);

        pthread_mutex_lock(&fork_mutex[right]);
        printf("Philosopher %d picked up Fork %d.\n", id + 1, right + 1);
    }

    printf("Philosopher %d is eating.\n", id + 1);
    sleep(1);

    pthread_mutex_unlock(&fork_mutex[left]);
    pthread_mutex_unlock(&fork_mutex[right]);

    printf("Philosopher %d has finished eating and released both forks.\n", id + 1);

    pthread_exit(NULL);
}

int main()
{
    pthread_t philosophers[N];
    int id[N];

    for (int i = 0; i < N; i++)
        pthread_mutex_init(&fork_mutex[i], NULL);

    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&philosophers[i], NULL, philosopher, &id[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(philosophers[i], NULL);

    for (int i = 0; i < N; i++)
        pthread_mutex_destroy(&fork_mutex[i]);

    return 0;
}