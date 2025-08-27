#include "execution_utils.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>

int get_fd(const char* file_name, int* dst){
    int fd = open(file_name, O_RDONLY);
    *dst = fd;
    if(fd == -1){
        return 1; //TODO add error codes
    }
    return 0;
}

void close_file_from_fd(int fd){
    if(fd != -1){
        close(fd);
    }
}

int read_file(const char* f_name, struct mapped_file* dst){
    int fd;
    int r_code = get_fd(f_name, &fd);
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