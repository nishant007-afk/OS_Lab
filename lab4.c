#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        printf("Child Process is running.\n");
        printf("Child Process completed.\n");
    }
    else if (pid > 0) {
        wait(NULL);
        printf("Parent Process resumes after child finishes.\n");
    }
    else {
        printf("Fork failed.\n");
    }

    return 0;
}