/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef EXM_PIPC_PSX_HPP
#define EXM_PIPC_PSX_HPP

#include <errno.h>
#include <semaphore.h>
#include <sys/socket.h>
#include <unistd.h>

namespace exmpipc
{
namespace psx
{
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

/** @brief Redirection to socket accept. */
template <typename TAdr>
static inline int accept(int fd, TAdr addr, socklen_t* restrict)
{
    return ::accept(fd, addr, restrict);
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

/** @brief Redirection to socket recv. */
static inline ssize_t recv(int fd, void* buf, size_t n, int flags)
{
    return ::recv(fd, buf, n, flags);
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

} // namespace psx
} // namespace exmpipc

#endif // PIPC_PSX_HPP
