#include "process_executor.h"
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <memory.h>


[[nodiscard]]int read_pipe(int fd, char** dest) {
    size_t size = 0, cap = 4096;
    char *buf = malloc(cap);
    if (!buf) return 1; // TODO add error codes
    ssize_t n;
    while ((n = read(fd, buf + size, cap - size)) > 0) {
        size += n;
        if (size == cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if (!tmp) {
                free(buf);
                return 1; // TODO add error codes
            }
            buf = tmp;
        }
    }
    buf[size] = '\0';
    *dest = buf;
    return 0;
}


int execute_process(const char* path, char* const argv[], char* const envp[], struct process_input* p_inp){
    int fd_stdout[2];
    int fd_stderr[2];

    if(pipe(fd_stdout) == -1){
        return 1; // TODO add error codes
    }

    if(pipe(fd_stderr) == -1){
        return 1; // TODO add error codes
    }

    pid_t pid = fork();
    if(pid == -1){
        if(p_inp->stdout.dd_type == PIPE_){
            close(fd_stdout[0]);
            close(fd_stdout[1]);
        }
        if(p_inp->stderr.dd_type == PIPE_) {
            close(fd_stderr[0]);
            close(fd_stderr[1]);
        }
        return 1; // TODO add error codes
    }

    if(pid == 0){ // child process

        close(fd_stdout[0]);
        close(fd_stderr[0]);

        if(p_inp->stdin_fd != -1){
            dup2(p_inp->stdin_fd, STDIN_FILENO);
            close(p_inp->stdin_fd);
        }

        if(p_inp->stdout.dd_type != NONE) {
            dup2(fd_stdout[1], STDOUT_FILENO);
        }
        close(fd_stdout[1]);

        if(p_inp->stderr.dd_type != NONE){
            dup2(fd_stderr[1], STDERR_FILENO);
        }
        close(fd_stderr[1]);

        execve(path, argv, envp);
        perror("Failed to execute child process");
        exit(127);
    } else{ // parent process
        close(fd_stdout[1]);
        close(fd_stderr[1]);
        if(p_inp->stdout.dd_type == STRING){
             int r_code =  read_pipe(fd_stdout[0], &p_inp->stdout.data);
             if(r_code) return r_code;
        } else {
            p_inp->stdout.fd = fd_stdout[0];
        }
        if(p_inp->stderr.dd_type == STRING){
            int r_code =  read_pipe(fd_stderr[0], &p_inp->stderr.data);
            if(r_code) return r_code;
        } else {
            p_inp->stderr.fd = fd_stderr[0];
        }
    }
    return 0;
}