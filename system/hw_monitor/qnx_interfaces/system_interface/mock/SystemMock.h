/******************************************************************
 *FILE: SystemMock.h
 *SW-COMPONENT: Unit Test
 *DESCRIPTION: Mock class for System APIs
 *COPYRIGHT: © 2019 Robert Bosch GmbH
 *
 *The reproduction, distribution and utilization of this file as
 *well as the communication of its contents to others without express
 *authorization is prohibited. Offenders will be held liable for the
 *payment of damages. All rights reserved in the event of the grant
 *of a patent, utility model or design.
 ******************************************************************/
#ifndef SYSTEM_MOCK_H
#define SYSTEM_MOCK_H

#include <iostream>
#include <stdlib.h>
#include <sys/types.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "ISystem.h"
//using namespace bosch::hwmonitor;
namespace bosch {
namespace hwmonitor {
class ISystemDerived : public ISystem
{
public:
	DIR* w_opendir(const char *name)
	{ return nullptr;}
	int32_t w_closedir(DIR *dirp){return 1;}
	struct dirent* w_readdir(DIR *dirp) { return nullptr;}
	int64_t w_strtol(const char *nptr, char **endptr, int32_t base) {return 1;}
	std::istream& w_getline(std::istream& is, std::string& str) {std::istream a{}; return a;}
	pid_t w_fork(void){return 1;}
	int32_t w_execv(const char *path, char * const argv[]) {return 1;}
	int32_t w_dup2(int32_t oldfd, int32_t newfd) {return 1;}
	pid_t w_wait(int32_t *wstatus) {return 1;}
	int32_t w_kill(pid_t pid, int32_t sig) {return 1;}
	uint32_t w_sleep(uint32_t seconds) {return 1;}
	int32_t w_usleep(useconds_t useconds) {return 1;}
	int32_t w_clock_gettime(clockid_t clock_id, struct timespec* tp) {return 1;}
	FILE* w_fopen(const char* filename, const char* mode) { return nullptr;}
	int32_t w_fclose(FILE* fp) {return 1;}
	int32_t w_pipe(int32_t pipefd[2]) {return 1;}
	int32_t w_close(int32_t fd) {return 1;}
	ssize_t w_read(int32_t fd, void* buf, size_t count) {return 1;}
	void w_exit(int32_t status) {return ;}
	int32_t w_open(const char* pathname, int32_t flags) {return 1;}
	int32_t w_open(const char* pathname, int32_t flags, mode_t mode) {return 1;}
	ssize_t w_write(int32_t fd, const void* buf, size_t count) {return 1;}
	FILE *w_popen(const char *command, const char *type) { return nullptr;}
	int32_t w_pclose(FILE *stream) {return 1;}
	char *w_fgets (char * str, int32_t num, FILE * stream) { return nullptr;}
	size_t w_fread(void *buffer, size_t size, size_t count, FILE *stream) {return 1;}
	size_t w_fwrite(const void *ptr, size_t size, size_t count, FILE *stream) {return 1;}
	int32_t w_fseek(FILE *stream, int64_t offset, int32_t fromwhere) {return 1;}
	int64_t w_ftell(FILE *stream) {return 1;}
	int32_t w_feof(FILE *stream) {return 1;}
	int32_t w_fputs ( const char * str, FILE * stream ) {return 1;}
	void w_rewind(FILE *stream) {return ;}
	int32_t w_devctl(int32_t filedes, int32_t dcmd, void* dev_data_ptr, size_t n_bytes, int32_t* dev_info_ptr) {return 1;}
	int32_t w_select(int32_t width, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, struct timeval* timeout) {return 1;}
	int32_t w_stat(const char*, struct stat*) {return 1;}
	int32_t w_fstat(int32_t fd, struct stat*) {return 1;}
	pid_t w_forkpty(int32_t* amaster, char* name, struct termios* termp, struct winsize* winp) {return 1;}
	int32_t w_SchedGet( pid_t pid,int32_t tid,struct sched_param *param ) {return 1;}
	int32_t w_ioctl(int32_t fd, int64_t code , void* pData) {return 1;}
	int32_t w_mount(const char* spec, const char* dir, int32_t flags, const char* type, const void* data, int32_t datalen) {return 1;}
	int32_t w_umount(const char* dir, int32_t flags) {return 1;}
	int32_t w_access(const char *pathname, int32_t mode) {return 1;}
	int32_t w_fsync(int32_t filedes) {return 1;}
	int32_t w_system(const char *command) {return 1;}
	void w_sync(void) {return ;}
	ssize_t w_pread(int32_t filedes, void *buff, size_t nbytes, off_t offset) {return 1;}
	ssize_t w_pwrite( int32_t filedes, const void* buff, size_t nbytes, off_t offset) {return 1;}
	int32_t w_inotify_init(void) {return 1;}
	int32_t w_inotify_add_watch( int32_t fd, const char *pathname, int32_t mask) {return 1;}
	int32_t w_inotify_rm_watch( int32_t fd, int32_t wd) {return 1;}
	int32_t w_fflush( FILE *stream) {return 1;}
	int32_t w_unlink(const char *pathname) {return 1;}
	int32_t w_fcntl( int32_t fd, int32_t cmd) {return 1;}
	int32_t w_fcntl( int32_t fd, int32_t cmd, mode_t rc) {return 1;}
	int32_t w_mkdir(const char *name,mode_t mode) {return 1;}
	void* w_memcpy(void* dest, const void* src, size_t n) {void* a = nullptr;return a;}
	pid_t w_waitpid(pid_t pid, int32_t* stat_loc, int32_t options) {return 1;}
	time_t w_time(time_t* tloc) {time_t a; return a;}
	int32_t w_waitfor( const char *path, int32_t delay_ms, int32_t poll_ms) {return 1;}
	uint32_t w_FDISSET( const uint32_t fd, fd_set *fdSet) {return 1;}
	int32_t w_rename( const char * oldName, const char * newName) {return 1;}
	int32_t w_remove( const char * name) {return 1;}
	int32_t w_posix_spawn_file_actions_init(posix_spawn_file_actions_t* fact_p) {return 1;}
	int32_t w_posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* fact_p, int32_t fd, int32_t new_fd) {return 1;}
	int32_t w_posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* fact_p, int32_t fd) {return 1;}
	int32_t w_posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* fact_p) {return 1;}
	int32_t w_posix_spawnp(pid_t* pid,
	   const char* file,
	   const posix_spawn_file_actions_t* file_actions,
	   const posix_spawnattr_t* attrp,
	   char* const argv[],
	   char* const envp[]) {return 1;}
	void w_FD_ZERO(fd_set* set) {return ;}
	void w_FD_SET(uint32_t fd, fd_set* set) {return ;}
	void w_free(void *ptr) {return ;}
	void *w_malloc(size_t size) {void* a = nullptr;return a;}
	void *w_memset(void *str, int32_t c, size_t n) {void* a = nullptr;return a;}
	uint64_t w_ClockCycles(void) {return 1;}
};
//class SystemMock: public ISystem
class SystemMock: public ISystemDerived
{
public:
	//virtual ~SystemMock() = default;

   MOCK_METHOD1(w_opendir, DIR* (const char*));
   MOCK_METHOD1(w_closedir, int32_t (DIR*));
   MOCK_METHOD1(w_readdir, struct dirent* (DIR*));
   MOCK_METHOD3(w_strtol, int64_t (const char*, char**, int32_t));
   MOCK_METHOD2(w_getline, std::istream& (std::istream&, std::string&));
   MOCK_METHOD0(w_fork, pid_t (void));
   MOCK_METHOD2(w_execv, int32_t (const char*, char* const[]));
   MOCK_METHOD2(w_dup2, int32_t (int32_t, int32_t));
   MOCK_METHOD1(w_wait, pid_t (int32_t*));
   MOCK_METHOD2(w_kill, int32_t (pid_t, int32_t));
   MOCK_METHOD1(w_sleep, uint32_t (uint32_t));
   MOCK_METHOD1(w_usleep, int32_t (useconds_t));
   MOCK_METHOD2(w_clock_gettime, int32_t (clockid_t, struct timespec*));
   MOCK_METHOD2(w_fopen, FILE* (const char*, const char*));
   MOCK_METHOD1(w_fclose, int32_t (FILE*));
   MOCK_METHOD1(w_pipe, int32_t (int32_t*));
   MOCK_METHOD1(w_close, int32_t (int32_t));
   MOCK_METHOD3(w_read, ssize_t (int32_t, void*, size_t));
   MOCK_METHOD1(w_exit, void (int32_t));
   MOCK_METHOD2(w_open, int32_t (const char*, int32_t));
   MOCK_METHOD3(w_open, int32_t (const char*, int32_t, mode_t));
   MOCK_METHOD3(w_write, ssize_t (int32_t, const void*, size_t));
   MOCK_METHOD2(w_popen, FILE*(const char*, const char*));
   MOCK_METHOD1(w_pclose, int32_t (FILE*));
   MOCK_METHOD3(w_fgets, char* (char*, int32_t, FILE*));
   MOCK_METHOD4(w_fread, size_t (void *, size_t, size_t, FILE*));
   MOCK_METHOD4(w_fwrite, size_t (const void *, size_t, size_t, FILE*));
   MOCK_METHOD3(w_fseek, int32_t (FILE *, int64_t, int32_t));
   MOCK_METHOD1(w_ftell, int64_t (FILE*));
   MOCK_METHOD1(w_feof, int32_t (FILE*));
   MOCK_METHOD2(w_fputs,int32_t(const char * str, FILE * stream));
   MOCK_METHOD1(w_rewind, void (FILE*));
   MOCK_METHOD5(w_devctl, int32_t (int32_t, int32_t, void*, size_t, int32_t*));
   MOCK_METHOD5(w_select, int32_t (int32_t, fd_set*, fd_set*, fd_set*, struct timeval*));
   MOCK_METHOD2(w_stat,int32_t (const char *, struct stat *));
   MOCK_METHOD2(w_fstat,int32_t (int32_t, struct stat *));
   MOCK_METHOD4(w_forkpty, pid_t (int32_t*, char*, struct termios*, struct winsize*));
   MOCK_METHOD3(w_SchedGet, int32_t ( pid_t, int32_t, struct sched_param *));
   MOCK_METHOD3(w_ioctl, int32_t (int32_t, int64_t, void* ));
   MOCK_METHOD6(w_mount, int32_t (const char*, const char*, int32_t, const char*, const void*, int32_t));
   MOCK_METHOD2(w_umount,int32_t  (const char*, int32_t));
   MOCK_METHOD2(w_access, int32_t (const char*, int32_t));
   MOCK_METHOD1(w_fsync, int32_t (int32_t));
   MOCK_METHOD1(w_system, int32_t (const char *command));
   MOCK_METHOD0(w_sync, void (void));
   MOCK_METHOD4(w_pread, ssize_t(int32_t, void *, size_t , off_t));
   MOCK_METHOD4(w_pwrite, ssize_t(int32_t, const void*, size_t, off_t));
   MOCK_METHOD0(w_inotify_init, int32_t(void));
   MOCK_METHOD3(w_inotify_add_watch, int32_t(int32_t, const char*, int32_t));
   MOCK_METHOD2(w_inotify_rm_watch, int32_t(int32_t, int32_t));
   MOCK_METHOD1(w_fflush, int32_t(FILE*));
   MOCK_METHOD1(w_unlink, int32_t(const char*));
   MOCK_METHOD2(w_fcntl, int32_t (int32_t, int32_t));
   MOCK_METHOD3(w_fcntl, int32_t (int32_t, int32_t, mode_t));
   MOCK_METHOD2(w_mkdir, int32_t(const char*,mode_t));
   MOCK_METHOD3(w_memcpy, void*(void*, const void*, size_t));
   MOCK_METHOD3(w_waitpid, pid_t(pid_t, int32_t*, int32_t));
   MOCK_METHOD1(w_time, time_t(time_t*));
   MOCK_METHOD3(w_waitfor, int32_t(const char*, int32_t, int32_t ));
   MOCK_METHOD2(w_FDISSET, int32_t(const int32_t, fd_set *));
   MOCK_METHOD2(w_rename, int32_t(const char *, const char *));
   MOCK_METHOD1(w_remove, int32_t(const char *));
   MOCK_METHOD1(w_posix_spawn_file_actions_init, int32_t(posix_spawn_file_actions_t*));
   MOCK_METHOD3(w_posix_spawn_file_actions_adddup2, int32_t(posix_spawn_file_actions_t*, int32_t, int32_t));
   MOCK_METHOD2(w_posix_spawn_file_actions_addclose, int32_t(posix_spawn_file_actions_t*, int32_t));
   MOCK_METHOD1(w_posix_spawn_file_actions_destroy, int32_t(posix_spawn_file_actions_t*));
   MOCK_METHOD6(w_posix_spawnp, int32_t(pid_t*, const char*, const posix_spawn_file_actions_t*,
                  const posix_spawnattr_t*, char* const argv[], char * const envp[]));
   MOCK_METHOD1(w_FD_ZERO, void(fd_set*));
   MOCK_METHOD2(w_FD_SET, void(int32_t, fd_set*));
   MOCK_METHOD1(w_free, void(void *));
   MOCK_METHOD1(w_malloc, void*(size_t ));
   MOCK_METHOD3(w_memset, void*(void *, int32_t, size_t));

   MOCK_METHOD0(w_ClockCycles, uint64_t ());

};
}
}
#endif
