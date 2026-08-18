#include <stdio.h>
#include <unistd.h>

int main() {
    int i;

    for (i = 1; i <= 3; i++) {
        pid_t pid = fork();

        if (pid == 0) {
            printf("Child %d: PID = %d, Parent PID = %d\n", i, getpid(), getppid());
            return 0;
        }
    }

    return 0;
}