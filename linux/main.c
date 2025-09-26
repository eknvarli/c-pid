#include <stdio.h>
#include <unistd.h>

int forkPIDView() {
    int pid = fork();

    if (pid == 0) {
        printf("Child process. PID: %d", getpid());
    } else {
        printf("Parent process. PID: %d", getpid());
    }

    return 0;
}

int multiFork() {
    fork();
    fork();
    printf("Process ID: %d\n", getpid());

    return 0;
}

int main() {
    printf("App started successfully!\n");
    forkPIDView();
    multiFork();

    return 0;
}