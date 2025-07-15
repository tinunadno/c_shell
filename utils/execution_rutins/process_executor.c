#include "process_executor.h"
#include <unistd.h>
#include <sys/wait.h>

// TODO add path struct with validation and etc
int execute_process(const char* path, char* const argv[], struct process_return* pr_ret){
    pid_t pid = fork();
    if(pid == -1){
        return 1; // TODO add error codes
    }
    if(pid == 0){ // child process
        execv(path, argv);
        return 1; // TODO add error codes
    } else{ // parent process
        waitpid(pid,0,0);
    }
    pr_ret->process_exit_code = 0;
    return 0;
}