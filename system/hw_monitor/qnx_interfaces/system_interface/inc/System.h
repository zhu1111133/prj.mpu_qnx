/******************************************************************
 *FILE: System.h
 *SW-COMPONENT: qnxinterface_Component
 *DESCRIPTION: Header file of System class
 *COPYRIGHT: 2019 Robert Bosch GmbH
 *
 *The reproduction, distribution and utilization of this file as
 *well as the communication of its contents to others without express
 *authorization is prohibited. Offenders will be held liable for the
 *payment of damages. All rights reserved in the event of the grant
 *of a patent, utility model or design.
 ******************************************************************/

#ifndef SRC_SYSTEM_H_
#define SRC_SYSTEM_H_

#include <iostream>
#include "ISystem.h"
namespace bosch {
namespace hwmonitor {
namespace sysapi {

class System: public ISystem
{
private:

public:
   System() = default;
   ~System() override = default; /*PRQA S 0204 EOF*/
   DIR* w_opendir(const char *name) override;
   int32_t w_closedir(DIR *dirp) override;
   struct dirent* w_readdir(DIR *dirp) override;
   int64_t w_strtol(const char *nptr, char **endptr, int32_t base) override;
   std::istream& w_getline(std::istream& is, std::string& str) override;
   pid_t w_fork(void) override;
   int32_t w_execv(const char *path, char * const argv[]) override;
   int32_t w_dup2(int32_t oldfd, int32_t newfd) override;
   pid_t w_wait(int32_t *wstatus) override;
   int32_t w_kill(pid_t pid, int32_t sig) override;
   uint32_t w_sleep(uint32_t seconds) override;
   int32_t w_usleep(useconds_t useconds) override;
   int32_t w_clock_gettime(clockid_t clock_id, struct timespec* tp) override;
   FILE* w_fopen(const char* filename, const char* mode) override;
   int32_t w_fclose(FILE* fp) override;
   int32_t w_pipe(int32_t pipefd[2]) override;
   int32_t w_close(int32_t fd) override;
   ssize_t w_read(int32_t fd, void* buf, size_t count) override;
   void w_exit(int32_t status) override;
   int32_t w_open(const char* pathname, int32_t flags) override;
   int32_t w_open(const char* pathname, int32_t flags, mode_t mode) override;
   ssize_t w_write(int32_t fd, const void* buf, size_t count) override;
   FILE *w_popen(const char *command, const char *type) override;
   int32_t w_pclose(FILE *stream) override;
   char *w_fgets (char * str, int32_t num, FILE * stream) override;
   size_t w_fread(void *buffer, size_t size, size_t count, FILE *stream) override;
   size_t w_fwrite(const void *ptr, size_t size, size_t count, FILE *stream) override;
   int32_t w_fseek(FILE *stream, int64_t offset, int32_t fromwhere) override;
   int64_t w_ftell(FILE *stream) override;
   int32_t w_feof(FILE *stream) override;
   int32_t w_fputs ( const char * str, FILE * stream ) override;
   void w_rewind(FILE *stream) override;
   int32_t w_devctl(int32_t filedes, int32_t dcmd, void* dev_data_ptr, size_t n_bytes, int32_t* dev_info_ptr) override;
   int32_t w_select(int32_t width, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, struct timeval* timeout) override;
   int32_t w_stat(const char*, struct stat*) override;
   int32_t w_fstat(int32_t fd, struct stat*) override;
#ifdef QNX_VERSION
   pid_t w_forkpty(int32_t* amaster, char* name, struct termios* termp, struct winsize* winp) override;
   int32_t w_SchedGet( pid_t pid,int32_t tid,struct sched_param *param ) override;
#endif
   int32_t w_ioctl(int32_t fd, int64_t code , void* pData) override;
   int32_t w_mount(const char* spec, const char* dir, int32_t flags, const char* type, const void* data, int32_t datalen) override;
   int32_t w_umount(const char* dir, int32_t flags) override;
   int32_t w_access(const char *pathname, int32_t mode) override;
   int32_t w_fsync(int32_t filedes) override;
   int32_t w_system(const char *command) override;
   void w_sync(void) override;
   ssize_t w_pread(int32_t filedes, void *buff, size_t nbytes, off_t offset) override;
   ssize_t w_pwrite( int32_t filedes, const void* buff, size_t nbytes, off_t offset) override;
   int32_t w_inotify_init(void) override;
   int32_t w_inotify_add_watch( int32_t fd, const char *pathname, int32_t mask) override;
   int32_t w_inotify_rm_watch( int32_t fd, int32_t wd) override;
   int32_t w_fflush( FILE *stream) override;
   int32_t w_unlink(const char *pathname) override;
   int32_t w_fcntl( int32_t fd, int32_t cmd) override;
   int32_t w_fcntl( int32_t fd, int32_t cmd, mode_t rc) override;
   int32_t w_mkdir(const char *name,mode_t mode) override;
   void* w_memcpy(void* dest, const void* src, size_t n) override;
   pid_t w_waitpid(pid_t pid, int32_t* stat_loc, int32_t options) override;
   time_t w_time(time_t* tloc) override;
   int32_t w_waitfor( const char *path, int32_t delay_ms, int32_t poll_ms) override;
   uint32_t w_FDISSET( const uint32_t fd, fd_set *fdSet) override;
   int32_t w_rename( const char * oldName, const char * newName) override;
   int32_t w_remove( const char * name) override;
   int32_t w_posix_spawn_file_actions_init(posix_spawn_file_actions_t* fact_p) override;
   int32_t w_posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* fact_p, int32_t fd, int32_t new_fd) override;
   int32_t w_posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* fact_p, int32_t fd) override;
   int32_t w_posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* fact_p) override;
   int32_t w_posix_spawnp(pid_t* pid,
      const char* file,
      const posix_spawn_file_actions_t* file_actions,
      const posix_spawnattr_t* attrp,
      char* const argv[],
      char* const envp[]) override;
   void w_FD_ZERO(fd_set* set) override;
   void w_FD_SET(uint32_t fd, fd_set* set) override;
   void w_free(void *ptr) override;
   void *w_malloc(size_t size) override;
   void *w_memset(void *str, int32_t c, size_t n) override;
   uint64_t w_ClockCycles(void) override;
};
}
}
}
#endif
