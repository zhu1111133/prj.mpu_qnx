/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PSX_PSX_HPP
#define PIPC_PSX_PSX_HPP

#include <cstdio>
#include <cstdlib>
#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <semaphore.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h> /* For mode constants */
#include <sys/types.h>
#include <unistd.h>

namespace pipc
{
namespace psx
{
/**
 * @brief Get the oflag depending on a template parameter.
 *
 * Checks if the template parameter T is a const type and chooses the appropriate oflag for the memory mapping.
 *
 * @return constexpr int O_RDONLY for const types, O_RDWR otherwise.
 */
template<typename T>
static constexpr int GetOflag()
{
    return (std::is_const<T>::value ? O_RDONLY : O_RDWR);
}

/** @brief Redirection to errno. */
static inline int get_errno()
{
    return errno;
}

/** @brief Redirection to close. */
static inline int close(int fd)
{
    return ::close(fd);
}

/** @brief Redirection to unlink. */
static inline int unlink(const char* path)
{
    return ::unlink(path);
}

/** @brief Redirection to open. */
static inline int open(const char* path, int flags, mode_t mode)
{
    return ::open(path, flags, mode);
}

/** @brief Redirection to ftruncate. */
static inline int ftruncate(int fd, off_t length)
{
    return ::ftruncate(fd, length);
}

/** @brief Redirection to socket accept. */
template<typename TAdr>
static inline int accept(int fd, TAdr addr, socklen_t* restrict)
{
    return ::accept(fd, addr, restrict);
}

/** @brief Redirection to socket recv. */
static inline ssize_t recv(int fd, void* buf, size_t n, int flags)
{
    return ::recv(fd, buf, n, flags);
}

/** @brief Redirection to socket send. */
static inline ssize_t send(int fd, const void* buf, size_t n, int flags)
{
    return ::send(fd, buf, n, flags);
}

/** @brief Redirection to socket shutdown. */
static inline int shutdown(int fd, int how)
{
    return ::shutdown(fd, how);
}

/** @brief Redirection to sem_init. */
static inline int sem_init(sem_t* sem, int pshared, unsigned int value)
{
    return ::sem_init(sem, pshared, value);
}

/** @brief Redirection to sem_destroy. */
static inline int sem_destroy(sem_t* sem)
{
    return ::sem_destroy(sem);
}

/** @brief Redirection to sem_wait. */
static inline int sem_wait(sem_t* sem)
{
    return ::sem_wait(sem);
}

/** @brief Redirection to sem_timedwait. */
static inline int sem_timedwait(sem_t* sem, const struct timespec* abstime)
{
    return ::sem_timedwait(sem, abstime);
}

/** @brief Redirection to sem_post. */
static inline int sem_post(sem_t* sem)
{
    return ::sem_post(sem);
}

/** @brief Redirection to std::abort. */
[[noreturn]] static inline void abort()
{
    std::abort();
}

/** @brief Redirection to std::perror. */
static inline void perror(const char* s)
{
    std::perror(s);
}

static inline int shm_open(const char* name, int oflag, mode_t mode)
{
    return ::shm_open(name, oflag, mode);
}

static inline void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset)
{
    return ::mmap(addr, len, prot, flags, fd, offset);
}

static inline int munmap(void* addr, size_t len)
{
    return ::munmap(addr, len);
}

static inline int mlock(const void* addr, size_t len)
{
    return ::mlock(addr, len);
}

static inline int shm_unlink(const char* name)
{
    return ::shm_unlink(name);
}

} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_PSX_HPP
