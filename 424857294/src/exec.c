#include "exec.h"

#include <stdlib.h> // for malloc, realloc, and free
#include <unistd.h> // for fork

// store the environment string used by child processes
void exec_init(char *environment) {
    env = environment;
}

// clear the existing environment so that the shell is reset
void exec_cleanup() {
    env = NULL;
}

// spawn a child process and replace it with the desired command
pid_t execute_process(const char *command, char **argv) {
    pid_t pid = fork();

    if (pid < 0) {
        return -1;
    }

    if (pid == 0) {
        // within the child process, load the target program and its environment
        char *envp[] = {env, NULL};
        execve(argv[0], argv, envp);

        // this is only reached if execve failed
        return -1;
    }

    return pid;
}
