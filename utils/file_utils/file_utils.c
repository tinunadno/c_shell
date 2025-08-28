#include "file_utils.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int get_fd(const char* file_name, int* dst, int options, int permissions){
    int fd = open(file_name, options, permissions);
    *dst = fd;
    if(fd == -1){
        return 1; //TODO add error codes
    }
    return 0;
}

int read_file(const char* f_name, struct mapped_file* dst){
    int fd;
    int r_code = get_fd(f_name, &fd, O_RDONLY, 0);
    if(r_code) {return r_code;}
    struct stat sb;
    if(fstat(fd, &sb) == -1){
        close_file_from_fd(fd);
        return 1; // TODO add error codes
    }
    size_t file_size = sb.st_size;
    char* mapped_data = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if(mapped_data == MAP_FAILED){
        close_file_from_fd(fd);
        return 1; // TODO add error codes
    }
    dst->data = mapped_data;
    dst->size = file_size;
    dst->fd = fd;
    return 0;
}

int close_file_from_ptr(struct mapped_file* file_data){
    if(munmap(file_data->data, file_data->size) == -1){
        return 2; // TODO add error codes
    }
    close(file_data->fd);
    return 0;
}

#ifdef _GNU_SOURCE
int copy_file_via_copy_file_range(int fd_src, int fd_dst){
    off_t off_in = 0;
    off_t off_out = 0;
    ssize_t n;

    while ((n = copy_file_range(fd_src, &off_in, fd_dst,
                                &off_out, 1024*1024, 0)) > 0) {}

    if (n == -1) { // copy file range failed
        return 1; // TODO add error codes
    }

    return 0;
}
#else
#include <sys/sendfile.h>
int copy_file_via_sendfile(int fd_src, int fd_dst) {
    struct stat st;
    fstat(fd_src, &st);

    off_t offset = 0;
    ssize_t total_copied = 0;

    while (total_copied < st.st_size) {
        ssize_t sent = sendfile(fd_dst, fd_src, &offset, st.st_size - total_copied);
        if (sent == -1) {
            if (errno == EINTR) continue;
            return 1; // TODO add error codes
        }
        if (sent == 0) break;
        total_copied += sent;
    }

    return 0;
}
#endif

int copy_file_to_file(int fd_src, int fd_dst){
#ifdef _GNU_SOURCE
    return copy_file_via_copy_file_range(fd_src, fd_dst);
#else
    return copy_file_via_sendfile(fd_src, fd_dst);
#endif
}

int append_file_to_file(int fd_src, const char* fn_dst){
    int fd_dst;
    int r_code = get_fd(fn_dst, &fd_dst, O_WRONLY | O_CREAT | O_APPEND, 0664);
    if(r_code){return r_code;}
    return copy_file_to_file(fd_src, fd_dst);
}

int write_to_file(const char* fn_dst, const char* data, size_t data_size, int append){
    int fd_dst;
    int r_code = get_fd(fn_dst, &fd_dst, O_WRONLY | O_CREAT | (append ? O_APPEND : 0), 0664);
    if(r_code) {return r_code;}
    if(data_size == 0)
        for(const char* data_ptr = data; *data_ptr != '\0'; data_ptr++){data_size++;}
    ssize_t result = write(fd_dst, data, data_size);
    close(fd_dst);

    return (result == (ssize_t)len) ? 0 : -1;
}

