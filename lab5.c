#include <stdio.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd[2];
    char message[] = "Hello from Parent!";
    char buffer[100];

    if (pipe(fd) == -1) {
        printf("Pipe creation failed.\n");
        return 1;
    }

    pid_t pid = fork();

    if (pid > 0) {
        close(fd[0]);

        write(fd[1], message, strlen(message) + 1);

        close(fd[1]);
    }
    else if (pid == 0) {
        close(fd[1]);

        read(fd[0], buffer, sizeof(buffer));

        printf("Child received: %s\n", buffer);

        close(fd[0]);
    }
    else {
        printf("Fork failed.\n");
    }

    return 0;
}