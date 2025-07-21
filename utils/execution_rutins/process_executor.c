#include "process_executor.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <memory.h>

// TODO add dynamic string on stdout reading
// TODO add stderror reading
// TODO add async launch and interrupts
int execute_process(const char* path, char* const argv[], char* const envp[], struct process_return* pr_ret){
    int fd[2];
    if(pipe(fd) == -1){
        return 1; // TODO add error codes
    }

    pid_t pid = fork();
    if(pid == -1){
        close(fd[0]);
        close(fd[1]);
        return 1; // TODO add error codes
    }
    if(pid == 0){ // child process
        close(fd[0]); // close on reading
        dup2(fd[1], STDOUT_FILENO); // stdout -> pipe
        close(fd[1]); // close on writing

        execve(path, argv, envp);
        perror("Failed to execute child process");
        exit(127);
    } else{ // parent process
        close(fd[1]); // close on writing

        int rc = create_string(8128, &pr_ret->process_std_out, 0);

        if(rc){
            close(fd[0]);
            return 2; // TODO add error codes
        }

        int bytes_read = read(fd[0], pr_ret->process_std_out.data, pr_ret->process_std_out.size - 1);

        if(bytes_read == -1){
            close(fd[0]);
            return 3; // TODO add error codes
        }

        pr_ret->process_std_out.data[bytes_read] = '\0';

        int status;

        waitpid(pid,&status,0);

        if (WIFEXITED(status)) {
            pr_ret->process_exit_code = WEXITSTATUS(status);
        } else {
            pr_ret->process_exit_code = 0;
        }

        close(fd[0]);
    }
    return 0;
}

void destruct_process_return(struct process_return* pr_ret){
    free((char*)pr_ret->process_std_out.data);
    free(pr_ret);
}