#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include "process_executor.h"

static int read_pipe(int fd, char **dest) {
    size_t size = 0, cap = 4096;
    char *buf = malloc(cap);
    if (!buf) return 1;
    ssize_t n;
    while ((n = read(fd, buf + size, cap - size)) > 0) {
        size += n;
        if (size == cap) {
            cap *= 2;
            char *tmp = realloc(buf, cap);
            if (!tmp) { free(buf); return 1; }
            buf = tmp;
        }
    }
    if (n < 0) { // ошибка read
        free(buf);
        return 2;
    }
    buf[size] = '\0';
    *dest = buf;
    return 0;
}

int execute_process(const char* path, char* const argv[],
                    char* const envp[], struct process_input* p_inp){
    int fd_stdout[2], fd_stderr[2];

    if (p_inp->stdout.dd_type == PIPE_ || p_inp->stdout.dd_type == STRING) {
        if (pipe(fd_stdout) == -1){
            return 1;
        }
        p_inp->stdout.fd = fd_stdout[0];
    }

    // if stdout & stderr aren't merged, creating separated 4 stderr
    if (!p_inp->merge_output &&
        (p_inp->stderr.dd_type == PIPE_ || p_inp->stderr.dd_type == STRING)) {
        if (pipe(fd_stderr) == -1) {
            return 1;
        }
        p_inp->stderr.fd = fd_stderr[0];
    }

    pid_t pid = fork();
    if (pid == -1) {
        if (p_inp->stdout.dd_type == PIPE_ || p_inp->stdout.dd_type == STRING) {
            close(fd_stdout[0]); close(fd_stdout[1]);
        }
        if (!p_inp->merge_output &&
            (p_inp->stderr.dd_type == PIPE_ || p_inp->stderr.dd_type == STRING)) {
            close(fd_stderr[0]); close(fd_stderr[1]);
        }
        return 2;
    }

    if (pid == 0) { // child
        if (p_inp->stdin_fd != -1) {
            dup2(p_inp->stdin_fd, STDIN_FILENO);
            close(p_inp->stdin_fd);
        }

        if (p_inp->stdout.dd_type == PIPE_ || p_inp->stdout.dd_type == STRING) {
            dup2(fd_stdout[1], STDOUT_FILENO);
        }

        if (p_inp->merge_output) {
            // stderr -> stdout
            dup2(fd_stdout[1], STDERR_FILENO);
        } else if (p_inp->stderr.dd_type == PIPE_ || p_inp->stderr.dd_type == STRING) {
            dup2(fd_stderr[1], STDERR_FILENO);
            close(fd_stderr[0]);
//            close(fd_stderr[1]);
        }

        if (p_inp->stdout.dd_type == PIPE_ || p_inp->stdout.dd_type == STRING || p_inp->merge_output){
            close(fd_stdout[0]);
//            close(fd_stdout[1]);
        }

        execve(path, argv, envp);
        perror("Failed to execute child process");
        _exit(127);
    }

    if (p_inp->stdout.dd_type == PIPE_ || p_inp->stdout.dd_type == STRING) {
        close(fd_stdout[1]);
    }
    if (!p_inp->merge_output && (p_inp->stderr.dd_type == PIPE_ || p_inp->stderr.dd_type == STRING)) {
        close(fd_stderr[1]);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        return 3;
    }

    if (WIFEXITED(status)) {
        p_inp->exit_code = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        p_inp->exit_code = 128 + WTERMSIG(status);
    } else {
        p_inp->exit_code = -1;
    }

    if (p_inp->stdout.dd_type == STRING) {
        read_pipe(fd_stdout[0], &p_inp->stdout.data);
        close(fd_stdout[0]);
    }

    if (!p_inp->merge_output && p_inp->stderr.dd_type == STRING) {
        read_pipe(fd_stderr[0], &p_inp->stderr.data);
        close(fd_stderr[0]);
    }

    return 0;
}
