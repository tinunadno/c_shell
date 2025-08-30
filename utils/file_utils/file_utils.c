#include "file_utils.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <memory.h>
#include "utils/error_handling/errors.h"

int get_fd(const char* file_name, int* dst, int options, int permissions){
    int fd = open(file_name, options, permissions);
    *dst = fd;
    if(fd == -1){
        fprintf(stderr, "no such file or directory %s\n", file_name);
        return FILE_STUFF;
    }
    return 0;
}

int read_file(const char* f_name, struct mapped_file* dst){
    int fd;
    int r_code = get_fd(f_name, &fd, O_RDONLY, 0);
    ASSERT_R_CODE(r_code)
    struct stat sb;
    if(fstat(fd, &sb) == -1){
        close(fd);
        fprintf(stderr, "no such file or directory %s\n", f_name);
        return FILE_STUFF;
    }
    size_t file_size = sb.st_size;
    char* mapped_data = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if(mapped_data == MAP_FAILED){
        close(fd);
        return FILE_STUFF;
    }
    dst->data = mapped_data;
    dst->size = file_size;
    dst->fd = fd;
    return 0;
}

int close_file_from_ptr(struct mapped_file* file_data){
    if(munmap(file_data->data, file_data->size) == -1){
        fprintf(stderr, "failed to unmap file\n");
        return FILE_STUFF;
    }
    close(file_data->fd);
    return 0;
}

#ifdef _GNU_SOURCE
int copy_file_via_copy_file_range(int fd_src, int fd_dst, int append_mode) {
    off_t off_in = 0;
    off_t off_out = 0;
    ssize_t n;
    struct stat st_src;

    if (fstat(fd_src, &st_src) == -1) {
        fprintf(stderr, "fstat failed with errno %d: %s\n",
                errno, strerror(errno));
        return FILE_STUFF;
    }
    if (append_mode) {
        off_out = lseek(fd_dst, 0, SEEK_END);
        if (off_out == -1) {
            fprintf(stderr, "lseek failed with errno %d: %s\n",
                    errno, strerror(errno));
            return FILE_STUFF;
        }
    }

    off_t remaining = st_src.st_size;

    while (remaining > 0) {
        size_t to_copy = (remaining > 1024*1024) ? 1024*1024 : remaining;

        n = copy_file_range(fd_src, &off_in, fd_dst, &off_out, to_copy, 0);

        if (n == -1) {
            fprintf(stderr, "copy_file_range failed with errno %d: %s\n",
                    errno, strerror(errno));
            return FILE_STUFF;
        }

        if (n == 0) break;
        remaining -= n;
    }

    return 0;
}
#else
#include <sys/sendfile.h>
int copy_file_via_sendfile(int fd_src, int fd_dst, int append) {
    struct stat st_src;
    off_t original_src_pos, original_dst_pos;
    ssize_t total_copied = 0;

    original_src_pos = lseek(fd_src, 0, SEEK_CUR);
    original_dst_pos = lseek(fd_dst, 0, SEEK_CUR);

    if (original_src_pos == -1 || original_dst_pos == -1) {
        perror("lseek failed to get current position");
        return FILE_STUFF;
    }

    if (fstat(fd_src, &st_src) == -1) {
        perror("fstat failed");
        return 1FILE_STUFF;
    }

    if (lseek(fd_src, 0, SEEK_SET) == -1) {
        perror("lseek failed for source file");
        return FILE_STUFF;
    }

    if (append) {
        if (lseek(fd_dst, 0, SEEK_END) == -1) {
            perror("lseek failed for destination file (append mode)");
            lseek(fd_src, original_src_pos, SEEK_SET);
            return FILE_STUFF;
        }
    } else {
        if (lseek(fd_dst, 0, SEEK_SET) == -1) {
            perror("lseek failed for destination file");
            lseek(fd_src, original_src_pos, SEEK_SET);
            return FILE_STUFF;
        }
        if (ftruncate(fd_dst, 0) == -1) {
            perror("ftruncate failed");
            lseek(fd_src, original_src_pos, SEEK_SET);
            lseek(fd_dst, original_dst_pos, SEEK_SET);
            return FILE_STUFF;
        }
    }

    off_t offset = 0;

    while (total_copied < st_src.st_size) {
        ssize_t sent = sendfile(fd_dst, fd_src, &offset, st_src.st_size - total_copied);

        if (sent == -1) {
            if (errno == EINTR) {
                continue;
            }

            if (errno == EINVAL) {
                fprintf(stderr, "sendfile not supported, falling back to read/write\n");
                lseek(fd_src, 0, SEEK_SET);
                if (append) {
                    lseek(fd_dst, 0, SEEK_END);
                } else {
                    lseek(fd_dst, 0, SEEK_SET);
                    ftruncate(fd_dst, 0);
                }
                return FILE_STUFF;
            }

            fprintf(stderr, "sendfile failed: %s\n", strerror(errno));
            break;
        }

        if (sent == 0) {
            break;
        }

        total_copied += sent;
    }

    lseek(fd_src, original_src_pos, SEEK_SET);
    lseek(fd_dst, original_dst_pos, SEEK_SET);

    if (total_copied != st_src.st_size) {
        fprintf(stderr, "Incomplete copy: %zd of %ld bytes copied\n",
                total_copied, st_src.st_size);
        return FILE_STUFF;
    }

    return 0;
}
#endif

int copy_file_to_file(int fd_src, int fd_dst, int append){
#ifdef _GNU_SOURCE
    return copy_file_via_copy_file_range(fd_src, fd_dst, append);
#else
    return copy_file_via_sendfile(fd_src, fd_dst, append);
#endif
}


int write_to_file(const char* fn_dst, const char* data, size_t data_size, int append){
    int fd_dst;
    int r_code = get_fd(fn_dst, &fd_dst, O_WRONLY | O_CREAT | (append ? O_APPEND : 0), 0664);
    ASSERT_R_CODE(r_code)
    if(data_size == 0)
        for(const char* data_ptr = data; *data_ptr != '\0'; data_ptr++){data_size++;}
    ssize_t result = write(fd_dst, data, data_size);
    close(fd_dst);

    return (result == (ssize_t)data_size) ? 0 : FILE_STUFF;
}

