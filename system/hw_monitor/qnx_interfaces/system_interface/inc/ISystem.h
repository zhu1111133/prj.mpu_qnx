/******************************************************************
 *FILE: ISystem.h
 *SW-COMPONENT: qnxinterface_Component
 *DESCRIPTION: Header file of Interface class for System
 *COPYRIGHT: 2019 Robert Bosch GmbH
 *
 *The reproduction, distribution and utilization of this file as
 *well as the communication of its contents to others without express
 *authorization is prohibited. Offenders will be held liable for the
 *payment of damages. All rights reserved in the event of the grant
 *of a patent, utility model or design.
 ******************************************************************/

#ifndef SRC_ISYSTEM_H_
#define SRC_ISYSTEM_H_
#include <stdint.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdlib.h> /* PRQA S 1014 EOF*/
#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h> /* PRQA S 5187 ++*/
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <sys/inotify.h>
#include <ifaddrs.h>
#include <libgen.h>
#include <spawn.h>

#ifndef UNITTEST
//comment for debug
#ifdef QNX_VERSION
#include <unix.h>
#endif
#endif

// Interface class for System
namespace bosch {
namespace hwmonitor {
class ISystem
{
private:

public:
    virtual ~ISystem() = default;
    virtual DIR* w_opendir(const char *name) = 0;
    virtual int32_t w_closedir(DIR *dirp) = 0;
    virtual struct dirent* w_readdir(DIR *dirp) = 0;
    virtual int64_t w_strtol(const char *nptr, char **endptr, int32_t base) = 0;
    virtual std::istream& w_getline(std::istream& is, std::string& str) = 0;
    virtual pid_t w_fork(void) = 0;
    virtual int32_t w_execv(const char *path, char * const argv[]) = 0;
    virtual int32_t w_dup2(int32_t oldfd, int32_t newfd) = 0;
    virtual pid_t w_wait(int32_t *wstatus) = 0;
    virtual int32_t w_kill(pid_t pid, int32_t sig) = 0;
    virtual uint32_t w_sleep(uint32_t seconds) = 0;
    virtual int32_t w_usleep(useconds_t useconds) = 0;
    virtual int32_t w_clock_gettime(clockid_t clock_id, struct timespec* tp) = 0;
    virtual FILE* w_fopen(const char* filename, const char* mode) = 0;
    virtual int32_t w_fclose(FILE* fp) = 0;
    virtual int32_t w_pipe(int32_t pipefd[2]) = 0;
    virtual int32_t w_close(int32_t fd) = 0;
    virtual ssize_t w_read(int32_t fd, void* buf, size_t count) = 0;
    virtual void w_exit(int32_t status) = 0;
    virtual int32_t w_open(const char* pathname, int32_t flags) = 0;
    virtual int32_t w_open(const char* pathname, int32_t flags, mode_t mode) = 0;
    virtual ssize_t w_write(int32_t fd, const void* buf, size_t count) = 0;
    virtual FILE *w_popen(const char *command, const char *type) = 0;
    virtual int32_t w_pclose(FILE *stream) = 0;
    virtual char *w_fgets(char * str, int32_t num, FILE * stream) = 0;
    virtual size_t w_fread(void *buffer, size_t size, size_t count, FILE *stream) = 0;
    virtual size_t w_fwrite(const void *ptr, size_t size, size_t count, FILE *stream) = 0;
    virtual int32_t w_fseek(FILE *stream, int64_t offset, int32_t fromwhere) = 0;
    virtual int64_t w_ftell(FILE *stream) = 0;
    virtual int32_t w_feof(FILE *stream) = 0;
    virtual int32_t w_fputs ( const char * str, FILE * stream )=0;
    virtual void w_rewind(FILE *stream)=0;
    virtual int32_t w_devctl(int32_t filedes, int32_t dcmd, void* dev_data_ptr, size_t n_bytes, int32_t* dev_info_ptr) = 0;
    virtual int32_t w_select(int32_t width, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, struct timeval* timeout) = 0;
    virtual int32_t w_stat(const char*, struct stat*) = 0;
    virtual int32_t w_fstat(int32_t fd, struct stat*) = 0;
#ifdef QNX_VERSION
    virtual pid_t w_forkpty(int32_t* amaster, char* name, struct termios* termp, struct winsize* winp) = 0;
    virtual int32_t w_SchedGet( pid_t pid,int32_t tid,struct sched_param *param ) = 0;
#endif
    virtual int32_t w_ioctl(int32_t fd, int64_t code, void* pData) = 0;
    virtual int32_t w_mount(const char* spec, const char* dir, int32_t flags, const char* type, const void* data, int32_t datalen) = 0;
    virtual int32_t w_umount(const char* dir, int32_t flags) = 0;
    virtual int32_t w_access(const char *pathname, int32_t mode) = 0;
    virtual int32_t w_fsync(int32_t filedes) = 0;
    virtual int32_t w_system(const char *command) = 0;
    virtual void w_sync(void) = 0;
    virtual ssize_t w_pread(int32_t filedes, void *buff, size_t nbytes, off_t offset) = 0;
    virtual ssize_t w_pwrite( int32_t filedes, const void* buff, size_t nbytes, off_t offset) = 0;
    virtual int32_t w_inotify_init(void) = 0;
    virtual int32_t w_inotify_add_watch( int32_t fd, const char *pathname, int32_t mask) = 0;
    virtual int32_t w_inotify_rm_watch( int32_t fd, int32_t wd) = 0;
    virtual int32_t w_fflush( FILE *stream) = 0;
    virtual int32_t w_unlink(const char *pathname) = 0;
    virtual int32_t w_fcntl( int32_t fd, int32_t cmd) = 0;
    virtual int32_t w_fcntl( int32_t fd, int32_t cmd, mode_t rc) = 0;
    virtual int32_t w_mkdir(const char *name,mode_t mode) = 0;
    virtual void* w_memcpy(void* dest, const void* src, size_t n) = 0;
    virtual pid_t w_waitpid(pid_t pid, int32_t* stat_loc, int32_t options) = 0;
    virtual time_t w_time(time_t* tloc) = 0;
    virtual int32_t w_waitfor( const char *path, int32_t delay_ms, int32_t poll_ms) = 0;
    virtual uint32_t w_FDISSET( const uint32_t fd, fd_set *fdSet) = 0;
    virtual int32_t w_rename( const char * oldName, const char * newName) = 0;
    virtual int32_t w_remove( const char * name) = 0;
    virtual int32_t w_posix_spawn_file_actions_init(posix_spawn_file_actions_t* fact_p) = 0;
    virtual int32_t w_posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* fact_p, int32_t fd, int32_t new_fd) = 0;
    virtual int32_t w_posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* fact_p, int32_t fd) = 0;
    virtual int32_t w_posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* fact_p) = 0;
    virtual int32_t w_posix_spawnp(pid_t* pid,
                                   const char* file,
                                   const posix_spawn_file_actions_t* file_actions,
                                   const posix_spawnattr_t* attrp,
                                   char * const argv[],
                                   char * const envp[]) = 0;
    virtual void w_FD_ZERO(fd_set* set) = 0;
    virtual void w_FD_SET(uint32_t fd, fd_set* set) = 0;
    virtual void w_free(void *ptr) = 0;
    virtual void *w_malloc(size_t size)=0;
    virtual void *w_memset(void *str, int32_t c, size_t n)=0;

    virtual uint64_t w_ClockCycles(void)=0;
};
}
}
#endif
