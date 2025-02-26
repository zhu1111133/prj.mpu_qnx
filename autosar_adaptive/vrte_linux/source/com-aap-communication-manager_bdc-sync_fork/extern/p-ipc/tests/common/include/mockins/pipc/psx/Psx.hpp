/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PSX_PSX_HPP
#define PIPC_PSX_PSX_HPP

#include "mocks/pipc/psx/Mock_Psx.hpp"

namespace pipc
{
namespace psx
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
extern Mock_Psx* MockPsx;

} // namespace mock

inline namespace mockin
{
/** @brief Return value of errno. */
static int errno_val = 0;

/** @brief Wrapper functions to call the static object's functions. */

static inline int close(int fd)
{
    return mock::MockPsx->close(fd);
}

static inline int unlink(const char* path)
{
    return mock::MockPsx->unlink(path);
}

static inline int open(const char* path, int flags, mode_t mode)
{
    return mock::MockPsx->open(path, flags, mode);
}

static inline int ftruncate(int fd, off_t length)
{
    return mock::MockPsx->ftruncate(fd, length);
}

static inline int sem_init(sem_t* sem, int pshared, unsigned int value)
{
    return mock::MockPsx->sem_init(sem, pshared, value);
}

static inline int sem_destroy(sem_t* sem)
{
    return mock::MockPsx->sem_destroy(sem);
}

static inline int sem_wait(sem_t* sem)
{
    return mock::MockPsx->sem_wait(sem);
}

static inline int sem_timedwait(sem_t* sem, const struct timespec* abstime)
{
    return mock::MockPsx->sem_timedwait(sem, abstime);
}

static inline int sem_post(sem_t* sem)
{
    return mock::MockPsx->sem_post(sem);
}

static inline int get_errno()
{
    return errno_val;
}

static inline void abort()
{
    mock::MockPsx->abort();
}

static inline void perror(const char* s)
{
    mock::MockPsx->perror(s);
}

static inline int shm_open(const char* name, int oflag, mode_t mode)
{
    return mock::MockPsx->shm_open(name, oflag, mode);
}

static inline void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset)
{
    return mock::MockPsx->mmap(addr, len, prot, flags, fd, offset);
}

static inline int munmap(void* addr, size_t len)
{
    return mock::MockPsx->munmap(addr, len);
}

static inline int mlock(const void* addr, size_t len)
{
    return mock::MockPsx->mlock(addr, len);
}

static inline int shm_unlink(const char* name)
{
    return mock::MockPsx->shm_unlink(name);
}

template<typename T>
static constexpr int GetOflag()
{
    return (std::is_const<T>::value ? O_RDONLY : O_RDWR);
}

} // namespace mockin
} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_PSX_HPP
