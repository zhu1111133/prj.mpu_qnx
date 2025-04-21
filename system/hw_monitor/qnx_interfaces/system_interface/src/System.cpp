/******************************************************************
 *FILE: System.cpp
 *SW-COMPONENT: qnxinterface_Component
 *DESCRIPTION: Wrapper class for System APIs
 *COPYRIGHT: 2019 Robert Bosch GmbH
 *
 *The reproduction, distribution and utilization of this file as
 *well as the communication of its contents to others without express
 *authorization is prohibited. Offenders will be held liable for the
 *payment of damages. All rights reserved in the event of the grant
 *of a patent, utility model or design.
 ******************************************************************/

/*PRQA S ALL EOF #RB_DEVIATION this file is to mock orinal api, and the same usage, so ignore QAC here */
#ifdef QNX_VERSION
#include <devctl.h>
#include <sys/neutrino.h>
#include <sys/inotify.h>
#endif
#include <sys/mount.h>
#include <sys/select.h>
#include <string.h>
#include "System.h"

/*
 * Function  : System
 * ------------------------------
 * constructor of class System
 *
 * returns   : none
 */
//using namespace bosch::hwmonitor::sysapi;
namespace bosch {
namespace hwmonitor {
namespace sysapi {


/*
 * Function  : w_opendir
 * ------------------------------
 * Wrapper function of opendir
 *
 * returns   : DIR* returned by opendir system call
 */

DIR* System::w_opendir(const char *name)
{
    return opendir(name);
}

/*
* Function  : w_mkdir
* ------------------------------
* Wrapper function of w_mkdir
*
* returns   : int32_t value returned by w_mkdir system call
*/

int32_t System::w_mkdir(const char *name,mode_t mode)
{
    return mkdir(name,mode);
}

/*
 * Function  : w_closedir
 * ------------------------------
 * Wrapper function of closedir
 *
 * returns   : int32_t value returned by closedir system call
 */

int32_t System::w_closedir(DIR *dirp)
{
    return closedir(dirp); /*PRQA S 4741 ++*/
}

/*
 * Function  : w_readdir
 * ------------------------------
 * Wrapper function of readdir
 *
 * returns   : pointer to dirent structure returned by readdir system call
 */

struct dirent* System::w_readdir(DIR *dirp)
{
    return readdir(dirp); /*PRQA S 4741 ++*/
}

/*
 * Function  : w_strtol
 * ------------------------------
 * Wrapper function of strtol
 *
 * returns   : long value returned by strtol system call
 */

int64_t System::w_strtol(const char *nptr, char **endptr, int32_t base)
{
    return strtol(nptr, endptr, base);
}

/*
 * Function  : w_getline
 * ------------------------------
 * Wrapper function of getline
 *
 * returns   : reference to std::istream returned by getline system call
 */

std::istream& System::w_getline(std::istream& is, std::string& str)
{
    return getline(is, str);
}

/*
 * Function  : w_fork
 * ------------------------------
 * Wrapper function of fork
 *
 * returns   : pid_t value returned by fork system call
 */

pid_t System::w_fork(void)
{
    return fork();
}

/*
 * Function  : w_execv
 * ------------------------------
 * Wrapper function of execv
 *
 * returns   : int32_t value returned by execv system call
 */

int32_t System::w_execv(const char *path, char * const argv[])
{
    return execv(path, argv);
}

/*
 * Function  : w_dup2
 * ------------------------------
 * Wrapper function of dup2
 *
 * returns   : int32_t value returned by dup2 system call
 */

int32_t System::w_dup2(int32_t oldfd, int32_t newfd)
{
    return dup2(oldfd, newfd);
}

/*
 * Function  : w_wait
 * ------------------------------
 * Wrapper function of wait
 *
 * returns   : pid_t value returned by wait system call
 */

pid_t System::w_wait(int32_t *wstatus)
{
    return wait(wstatus);
}

/*
 * Function  : w_kill
 * ------------------------------
 * Wrapper function of kill
 *
 * returns   : int32_t value returned by kill system call
 */

int32_t System::w_kill(pid_t pid, int32_t sig)
{
    return kill(pid, sig);
}

/*
 * Function  : w_sleep
 * ------------------------------
 * Wrapper function of sleep
 *
 * returns   : uint32_t value returned by sleep system call
 */

uint32_t System::w_sleep(uint32_t seconds)
{
    return sleep(seconds);
}

/*
 * Function  : w_usleep
 * ------------------------------
 * Wrapper function of usleep
 *
 * returns   : int32_t value returned by usleep system call
 */

int32_t System::w_usleep(useconds_t useconds)
{
    return usleep(useconds);
}

/*
 * Function  : w_clock_gettime
 * ------------------------------
 * Wrapper function of clock_gettime
 *
 * returns   : int32_t value returned by clock_gettime system call
 */

int32_t System::w_clock_gettime(clockid_t clock_id, struct timespec* tp)
{
    return clock_gettime(clock_id, tp);
}

/*
 * Function  : w_fopen
 * ------------------------------
 * Wrapper function of fopen
 *
 * returns   : FILE* returned by fopen system call
 */

FILE* System::w_fopen(const char* filename, const char* mode)
{
    return fopen(filename, mode); /*PRQA S 4924 ++*/
}

/*
 * Function  : w_fclose
 * ------------------------------
 * Wrapper function of fclose
 *
 * returns   : int32_t value returned by fclose system call
 */

int32_t System::w_fclose(FILE* fp)
{
    return fclose(fp);
}

/*
 * Function  : w_pipe
 * ------------------------------
 * Wrapper function of pipe
 *
 * returns   : int32_t value returned by pipe system call
 */

int32_t System::w_pipe(int32_t pipefd[2])
{
    return pipe(pipefd);
}

/*
 * Function  : w_close
 * ------------------------------
 * Wrapper function of close
 *
 * returns   : int32_t value returned by close system call
 */

int32_t System::w_close(int32_t fd)
{
    return close(fd);
}


/*
 * Function  : w_read
 * ------------------------------
 * Wrapper function of read
 *
 * returns   : ssize_t value returned by read system call
 */

ssize_t System::w_read(int32_t fd, void* buf, size_t count)
{
    return read(fd, buf, count);
}

/*
 * Function  : w_exit
 * ------------------------------
 * Wrapper function of read
 *
 * returns   : void
 */

void System::w_exit(int32_t status)
{
    return exit(status); /*PRQA S 5024 ++*/
}

/*
 * Function  : w_open
 * ------------------------------
 * Wrapper function of open
 *
 * returns   : int32_t value returned by open system call
 */

int32_t System::w_open(const char* pathname, int32_t flags)
{
    return open(pathname, flags);
}

/*
 * Function  : w_open
 * ------------------------------
 * Wrapper function of open
 *
 * returns   : int32_t value returned by open system call
 */

int32_t System::w_open(const char* pathname, int32_t flags, mode_t mode)
{
    return open(pathname, flags, mode);
}

/*
 * Function  : w_write
 * ------------------------------
 * Wrapper function of write
 *
 * returns   : size_t value returned by write system call
 */

ssize_t System::w_write(int32_t fd, const void* buf, size_t count)
{
    return write(fd, buf, count);
}

/* wrapper for popen */
FILE* System::w_popen(const char *command, const char *type)
{
    return popen(command, type);
}

/* wrapper for pclose */
int32_t System::w_pclose(FILE *stream)
{
    return pclose(stream);
}

/* wrapper for fgets */
char* System::w_fgets (char * str, int32_t num, FILE * stream)
{
    return fgets(str, num, stream);
}

/*
 * Function  : w_fread
 * ------------------------------
 * Wrapper function of fread
 *
 * returns   : size_t value returned by fread system call
 */

size_t System::w_fread(void *buffer, size_t size, size_t count, FILE *stream)
{
    return fread(buffer, size, count, stream);
}

/*
 * Function  : w_fwrite
 * ------------------------------
 * Wrapper function of fwrite
 *
 * returns   : size_t value returned by fwrite system call
 */

size_t System::w_fwrite(const void *ptr, size_t size, size_t count, FILE *stream)
{
    return fwrite(ptr, size, count, stream);
}

/*
 * Function  : w_fseek
 * ------------------------------
 * Wrapper function of fseek
 *
 * returns   : int32_t value returned by fseek system call
 */

int32_t System::w_fseek(FILE *stream, int64_t offset, int32_t fromwhere)
{
    return fseek(stream, offset, fromwhere);
}

/*
 * Function  : w_ftell
 * ------------------------------
 * Wrapper function of ftell
 *
 * returns   : long value returned by ftell system call
 */

int64_t System::w_ftell(FILE *stream)
{
    return ftell(stream);
}

/*
 * Function  : w_feof
 * ------------------------------
 * Wrapper function of feof
 *
 * returns   : int32_t value returned by feof system call
 */

int32_t System::w_feof(FILE *stream)
{
    return feof(stream);
}

/*
 * Function  : w_fupts
 * ------------------------------
 * Wrapper function of fputs
 *
 * returns   : int32_t value returned by fputs system call
 */
int32_t System::w_fputs ( const char * str, FILE * stream )
{
    return fputs ( str, stream );
}
/*
 * Function  : w_rewind
 * ------------------------------
 * Wrapper function of feof
 *
 * returns   : int32_t value returned by feof system call
 */

void System::w_rewind(FILE *stream)
{
    return rewind(stream);
}
/*
 * Function  : w_devctl
 * ------------------------------
 * Wrapper function of devctl
 *
 * returns   : int32_t value returned by devctl
 */
#ifdef QNX_VERSION
int32_t System::w_devctl(int32_t filedes, int32_t dcmd, void* dev_data_ptr, size_t n_bytes, int32_t* dev_info_ptr)
{
    return devctl(filedes, dcmd, dev_data_ptr, n_bytes, dev_info_ptr);
}
#else
int32_t System::w_devctl(int32_t filedes, int32_t dcmd, void* dev_data_ptr, size_t n_bytes, int32_t* dev_info_ptr)
{
    return 1;
}

#endif
/*
 * Function  : w_select
 * ------------------------------
 * Wrapper function of select
 *
 * returns   : int32_t value returned by select
 */

int32_t System::w_select(int32_t width, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, struct timeval* timeout)
{
    return select(width, readfds, writefds, exceptfds, timeout);
}

/*
 * Function  : w_stat
 * ------------------------------
 * Wrapper function of stat
 *
 * returns   : int32_t value returned by stat
 */
int32_t System::w_stat(const char * filename, struct stat *buffer)
{
    return stat(filename,buffer);
}

/*
 * Function  : w_fstat
 * ------------------------------
 * Wrapper function of fstat
 *
 * returns   : int32_t value returned by fstat
 */
int32_t System::w_fstat(int32_t fd, struct stat *buffer)
{
    return fstat(fd,buffer);
}

/*
 * Function  : w_forkpty
 * ------------------------------
 * Wrapper function of forkpty
 *
 * returns   : pid_t value returned by forkpty system call
 */
#ifdef QNX_VERSION
pid_t System::w_forkpty(int32_t* amaster, char* name, struct termios* termp, struct winsize* winp)
{
    return forkpty(amaster, name, termp, winp); /*PRQA S 4741 ++*/
}

/*
 * Function  : w_getifaddrs
 * ------------------------------
 * Wrapper function of getifaddrs
 *
 * returns   : int32_t value returned by getifaddrs
 */
int32_t System::w_SchedGet( pid_t pid,int32_t tid,struct sched_param *param )
{
    return SchedGet(pid,tid,param);
}
#endif

/*
 * Function  : w_ioctl
 * ------------------------------
 * Wrapper function of ioctl
 *
 * returns   : int32_t value returned by ioctl
 */
int32_t System::w_ioctl(int32_t fd, int64_t code, void* pData)
{
    return ioctl(fd,static_cast<int32_t>(code),pData);
}


/*
 * Function  : w_mount
 * ------------------------------
 * Wrapper function of mount
 *
 * returns   : int32_t value returned by mount
 */
int32_t System::w_mount(const char* spec, const char* dir, int32_t flags, const char* type, const void* data, int32_t datalen) {
#ifdef QNXVERSION
    return mount(spec, dir, flags, type, data, datalen);
#else
    return 1;
#endif
}
/*
 * Function  : w_umount
 * ------------------------------
 * Wrapper function of mount
 *
 * returns   : int32_t value returned by umount
 */
int32_t System::w_umount(const char* dir, int32_t flags) {
#ifdef QNXVERSION
    return umount(dir, flags);
#else
    return 1;
#endif
}

/*
 * Function  : w_access
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : int32_t value returned by access
 */
int32_t System::w_access(const char *pathname, int32_t mode) {
    return access(pathname, mode);
}

/*
 * Function  : w_fsync
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : int32_t value returned by fsync
 */
int32_t System::w_fsync(int32_t filedes) {
    return fsync(filedes);
}

/*
 * Function  : w_system
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : int32_t value returned by system
 */
int32_t System::w_system(const char *command) {
    return system(command); /*PRQA S 5031 EOF*/
}

/*
 * Function  : w_sync
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : void (Always return success)
 */
void System::w_sync(void) {
    sync();
}

/*
 * Function  : w_pread
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : size_t value returned by pread system call
 */
ssize_t System:: w_pread(int32_t filedes, void *buff, size_t nbytes, off_t offset) {
    return pread(filedes, buff, nbytes, offset);
}

/*
 * Function  : w_pwrite
 * ------------------------------
 * Wrapper function of access
 *
 * returns   : size_t value returned by pwrite system call
 */
ssize_t System:: w_pwrite( int32_t filedes, const void* buff, size_t nbytes, off_t offset) {
    return pwrite(filedes, buff, nbytes, offset);
}

/*
 * Function  : w_inotify_init
 * ------------------------------
 * Wrapper function of inotify_init
 *
 * returns   : int32_t value returned by inotify_init system call
 */
int32_t System:: w_inotify_init(void) {
#ifdef QNXVERSION
    return inotify_init();
#else
    return 1;
#endif
}

/*
 * Function  : w_inotify_add_watch
 * ------------------------------
 * Wrapper function of inotify_add_watch
 *
 * returns   : int32_t value returned by inotify_add_watch system call
 */
int32_t System:: w_inotify_add_watch( int32_t fd, const char *pathname, int32_t mask) {
#ifdef QNXVERSION
    return inotify_add_watch(fd, pathname, mask); /* PRQA S 3000 ++ #RB_DEVIATION_PJ-W3_qacpp_3000 */
#else
    return 1;
#endif
}

/*
 * Function  : w_inotify_rm_watch
 * ------------------------------
 * Wrapper function of inotify_rm_watch
 *
 * returns   : int32_t value returned by inotify_rm_watch system call
 */
int32_t System:: w_inotify_rm_watch( int32_t fd, int32_t wd) {
#ifdef QNXVERSION
    return inotify_rm_watch(fd, wd);
#else
    return 1;
#endif
}

/*
 * Function  : w_fflush
 * ------------------------------
 * Wrapper function of fflush
 *
 * returns   : int32_t value returned by fflush system call
 */
int32_t System:: w_fflush( FILE *stream) {
    return fflush(stream);
}

/*
 * Function  : w_unlink
 * ------------------------------
 * Wrapper function of unlink
 *
 * returns   : int32_t value returned by unlink system call
 */
int32_t System:: w_unlink( const char *pathname) {
    return unlink(pathname);
}

/*
 * Function  : w_fcntl
 * ------------------------------
 * Wrapper function of w_fcntl
 *
 * returns   : int32_t value returned by w_fcntl system call
 */
int32_t System:: w_fcntl( int32_t fd, int32_t cmd) {
    return fcntl(fd, cmd);
}

/*
 * Function  : w_fcntl
 * ------------------------------
 * Wrapper function of w_fcntl
 *
 * returns   : int32_t value returned by w_fcntl system call
 */
int32_t System:: w_fcntl( int32_t fd, int32_t cmd, mode_t rc) {
    return fcntl(fd, cmd, rc);
}

/*
 * Function  : w_memcpy
 * ------------------------------
 * Wrapper function of memcpy
 *
 * returns   : void* value returned by memcpy system call
 */
void* System::w_memcpy(void* dest, const void* src, size_t n)
{
    return memcpy(dest, src, n); /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_qacpp_5017 */
}

/*
 * Function  : w_waitpid
 * ------------------------------
 * Wrapper function of waitpid
 *
 * returns   : pid_t value returned by waitpid system call
 */
pid_t System::w_waitpid(pid_t pid, int32_t* stat_loc, int32_t options)
{
    return waitpid(pid, stat_loc, options);
}

/*
 * Function  : w_time
 * ------------------------------
 * Wrapper function of time
 *
 * returns   : The current calendar time, in seconds
 */
time_t System::w_time(time_t* tloc)
{
    return time(tloc);
}

/*
 * Function  : w_waitfor
 * ------------------------------
 * Wrapper function of waitfor
 *
 * returns   : int32_t value returned by w_waitfor system call
 */
int32_t System::w_waitfor( const char *path,int32_t delay_ms,int32_t poll_ms )
{
#ifdef QNX_VERSION
    return waitfor(path,delay_ms,poll_ms);
#else
    return 1;
#endif
}

/*
 * Function  : w_FDISSET
 * ------------------------------
 * Wrapper function of helper FDISSET, used to check if a Filedesc is set on a fd set
 *
 * returns   : int32_t value returned by FDISSET helper
 */
uint32_t System::w_FDISSET( const uint32_t fd, fd_set *fdSet )
{
    return FD_ISSET(fd,fdSet); /* PRQA S 3115, 2427, 3003, 3080 EOF #RB_DEVIATION_PJ-W3_qacpp_3115 */
}

/*
 * Function  : w_rename
 * ------------------------------
 * Wrapper function of file rename
 *
 * returns   : int32_t value returned by rename
 */
int32_t System::w_rename( const char * oldName, const char * newName)
{
    return rename(oldName,newName); /* PRQA S 5009 EOF #RB_DEVIATION_PJ-W3_qacpp_5009 */
}

/*
 * Function  : w_remove
 * ------------------------------
 * Wrapper function of file remove
 *
 * returns   : int32_t value returned by remove
 */
int32_t System::w_remove( const char * name)
{
    return remove(name);
}

/*
 * Function  : w_posix_spawn_file_actions_init
 * ------------------------------
 * Wrapper function of posix_spawn_file_actions_init
 *
 * returns   : int32_t value returned by posix_spawn_file_actions_init
 */
int32_t System::w_posix_spawn_file_actions_init(posix_spawn_file_actions_t* fact_p)
{
    return posix_spawn_file_actions_init(fact_p);
}

/*
 * Function  : w_posix_spawn_file_actions_adddup2
 * ------------------------------
 * Wrapper function of file posix_spawn_file_actions_adddup2
 *
 * returns   : int32_t value returned by posix_spawn_file_actions_adddup2
 */
int32_t System::w_posix_spawn_file_actions_adddup2(posix_spawn_file_actions_t* fact_p, int32_t fd, int32_t new_fd)
{
    return posix_spawn_file_actions_adddup2(fact_p, fd, new_fd);
}

/*
 * Function  : w_posix_spawn_file_actions_addclose
 * ------------------------------
 * Wrapper function of posix_spawn_file_actions_addclose
 *
 * returns   : int32_t value returned by posix_spawn_file_actions_addclose
 */
int32_t System::w_posix_spawn_file_actions_addclose(posix_spawn_file_actions_t* fact_p, int32_t fd)
{
    return posix_spawn_file_actions_addclose(fact_p, fd);
}

/*
 * Function  : w_posix_spawn_file_actions_destroy
 * ------------------------------
 * Wrapper function of posix_spawn_file_actions_destroy
 *
 * returns   : int32_t value returned by posix_spawn_file_actions_destroy
 */
int32_t System::w_posix_spawn_file_actions_destroy(posix_spawn_file_actions_t* fact_p)
{
    return posix_spawn_file_actions_destroy(fact_p);
}

/*
 * Function  : w_posix_spawnp
 * ------------------------------
 * Wrapper function of posix_spawnp
 *
 * returns   : int32_t value returned by posix_spawnp
 */
int32_t System::w_posix_spawnp(pid_t* pid,
                               const char* file,
                               const posix_spawn_file_actions_t* file_actions,
                               const posix_spawnattr_t* attrp,
                               char* const argv[],
                               char* const envp[])
{
    return posix_spawnp(pid, file, file_actions, attrp, argv, envp);
}

/*
 * Function  : w_FD_ZERO
 * ------------------------------
 * Wrapper function of FD_ZERO
 *
 * returns   : void
 */
void System::w_FD_ZERO(fd_set* set)
{
    FD_ZERO(set); /* PRQA S 3803 ++ #RB_DEVIATION_PJ-W3_qacpp_3803 */
}

/*
 * Function  : w_FD_SET
 * ------------------------------
 * Wrapper function of FD_SET
 *
 * returns   : void
 */
void System::w_FD_SET(uint32_t fd, fd_set* set)
{
    FD_SET(fd, set);
}

/* Function  : w_malloc
* ------------------------------
* Wrapper function for malloc
*
* returns   : void*
*/
void * System::w_malloc(size_t size)
{
    return malloc(size); /*PRQA S 4874 ++*/
}
/*
 * Function  : w_memset
 * ------------------------------
 * Wrapper function for w_memset
 *
 * returns   : void*
 */
void *System::w_memset(void *str, int32_t c, size_t n)
{
    return memset(str,c,n);
}
/*
 * Function  : w_free
 * ------------------------------
 * Wrapper function for pointer free
 *
 * returns   : void
 */
void System::w_free( void * name) /*PRQA S 2017 EOF*/
{
    return free(name);
}


uint64_t System::w_ClockCycles(void)
{
#ifdef QNX_VERSION
    return ClockCycles();
#else
    return 1; //need redefine
#endif
}
}
}
}
