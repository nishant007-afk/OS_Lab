#include <stdio.h>
#include <unistd.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        printf("This is the Child Process.\n");
        printf("Child PID: %d\n", getpid());
    }
    else if (pid > 0) {
        printf("This is the Parent Process.\n");
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", pid);
    }
    else {
        printf("Fork failed.\n");
    }

    return 0;
}