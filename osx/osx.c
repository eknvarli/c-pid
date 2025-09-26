#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


pid_t startTextEdit() {
    pid_t pid = fork();
    if (pid<0) {
        perror("fork failed!");
        return -1;
    } else if (pid == 0) {
        execl("/usr/bin/open", "open", "-a", "TextEdit", NULL);
        perror("execl failed");

        exit(1);
    }

    return pid;
}


pid_t runCommandInTerminal(const char* cmd) {
    pid_t pid = fork();
    if (pid<0) {
        perror("fork failed!");
        return -1;
    } else if (pid == 0) {
        execl("/usr/bin/open", "open", "-a", "Terminal", "--args", "bash", "-c", cmd, NULL);
        perror("execl failed");
        exit(1);
    }

    return pid;
}


int main() {
    pid_t textEditPID = startTextEdit();
    printf("TextEdit PID: %d\n", textEditPID);

    pid_t terminalPID = runCommandInTerminal("echo 'Welcome'; sleep 5");
    printf("Terminal PID: %d\n", terminalPID);

    waitpid(textEditPID, NULL, 0);
    waitpid(terminalPID, NULL, 0);

    printf("Success!\n");

    return 0;
}