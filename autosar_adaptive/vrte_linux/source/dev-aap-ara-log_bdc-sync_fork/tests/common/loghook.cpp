//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <dlfcn.h>
#include <stdio.h>
#include <unistd.h>

// Test program open several files. Arrasy 10 is enough.
const int list_size = 10;
// map structure for fineno and updated size.
typedef struct {
    int fd;
    size_t size;
} update_info_t;

update_info_t update_info[list_size] = {{-1, 0}, {-1, 0}, {-1, 0}, {-1, 0}, {-1, 0},
                                        {-1, 0}, {-1, 0}, {-1, 0}, {-1, 0}, {-1, 0}};

typedef int (*orig_fsync_t)(int);

extern "C" int fsync(int fd) {
    static orig_fsync_t orig_fsync = (orig_fsync_t)dlsym(RTLD_NEXT, "fsync");

    // Could also track fd-name mappings by wrapping open/close
    // Maybe also print current filesize to know exactly when the sync occured
    fprintf(stderr, "func=%s fileno=%d\n", __func__, fd);

    return orig_fsync(fd);
}

typedef FILE *(*orig_fopen_t)(const char *, const char *);

extern "C" FILE *fopen(const char *filename, const char *mode) {
    static orig_fopen_t orig_fopen = (orig_fopen_t)dlsym(RTLD_NEXT, "fopen");
    // Get fileno to associate fileno and written size.
    fprintf(stderr, "func=%s filename=%s mode=%s", __func__, filename, mode);
    FILE *fp = orig_fopen(filename, mode);
    if (fp != nullptr) {
#ifdef __QNX__
        int file_no = fp->_Handle;
#else
        int file_no = fp->_fileno;
#endif
        fprintf(stderr, " fileno=%d\n", file_no);
        for (int i = 0; i < list_size; i++) {
            if (update_info[i].fd == file_no) {
                break;
            }
            if (update_info[i].fd == -1) {
                update_info[i].fd = file_no;
                break;
            }
        }
    } else {
        fprintf(stderr, "\n");
    }

    return fp;
}

typedef size_t (*orig_fwrite_t)(const void *buf, size_t size, size_t n, FILE *fp);

extern "C" size_t fwrite(const void *buf, size_t size, size_t n, FILE *fp) {
    static orig_fwrite_t orig_fwrite = (orig_fwrite_t)dlsym(RTLD_NEXT, "fwrite");
    // fprintf can not be used in this function.
    // Therefore trace log are recorded to global variable.
#ifdef __QNX__
    int file_no = fp->_Handle;
#else
    int file_no = fp->_fileno;
#endif
    for (int i = 0; i < list_size; i++) {
        if (update_info[i].fd == file_no) {
            update_info[i].size += size * n;
            break;
        }
    }

    return orig_fwrite(buf, size, n, fp);
}

typedef int (*orig_fflush_t)(FILE *stream);

extern "C" int fflush(FILE *stream) {
    static orig_fflush_t orig_fflush = (orig_fflush_t)dlsym(RTLD_NEXT, "fflush");
    // Recourd added updated size at fwrite when fflush is called.
    if (stream != nullptr) {
#ifdef __QNX__
        int file_no = stream->_Handle;
#else
        int file_no = stream->_fileno;
#endif
        for (int i = 0; i < list_size; i++) {
            if (update_info[i].fd == file_no) {
                fprintf(stderr, "func=%s fileno=%d updated_size=%ld\n", __func__, file_no, update_info[i].size);
                break;
            }
        }
    }

    return orig_fflush(stream);
}
