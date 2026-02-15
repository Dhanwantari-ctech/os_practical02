#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    pid_t pid;
    int status;

    pid = fork();   // Create child process

    if (pid < 0) {
        // Fork failed
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        int value = 25;
        printf("Child: Sending value %d to parent\n", value);
        exit(value);   // Send value to parent (only 0–255 allowed)
    }
    else {
        // Parent process
        wait(&status);   // Wait for child to finish

        if (WIFEXITED(status)) {
            int received = WEXITSTATUS(status);
            printf("Parent: Received value %d from child\n", received);
        }
    }

    return 0;
}
