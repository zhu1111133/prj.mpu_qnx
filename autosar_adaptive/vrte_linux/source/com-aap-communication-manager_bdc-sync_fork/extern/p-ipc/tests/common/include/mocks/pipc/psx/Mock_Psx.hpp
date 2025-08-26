/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PSX_MOCK_MOCK_PSX_HPP
#define PIPC_PSX_MOCK_MOCK_PSX_HPP

#include <fcntl.h>
#include <gmock/gmock.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <sys/types.h>

namespace pipc
{
namespace psx
{
namespace mock
{
class Mock_Psx
{
public:
    Mock_Psx()
    {
        setDefaultExpectations();
    }

    void setDefaultExpectations()
    {
        // By default all functions return ok
        EXPECT_CALL(*this, sem_init).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_destroy).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_wait).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_timedwait).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_post).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
    }

    MOCK_METHOD(int, close, (int));
    MOCK_METHOD(int, unlink, (const char*));
    MOCK_METHOD(int, open, (const char*, int, mode_t));
    MOCK_METHOD(int, ftruncate, (int, off_t));

    MOCK_METHOD(int, sem_init, (sem_t*, int, unsigned int));
    MOCK_METHOD(int, sem_destroy, (sem_t*));
    MOCK_METHOD(int, sem_wait, (sem_t*));
    MOCK_METHOD(int, sem_timedwait, (sem_t*, const struct timespec*));
    MOCK_METHOD(int, sem_post, (sem_t*));
    MOCK_METHOD(void, abort, ());
    MOCK_METHOD(void, perror, (const char* s));
    MOCK_METHOD(int, shm_open, (const char* name, int oflag, mode_t mode));
    MOCK_METHOD(void*, mmap, (void* addr, size_t len, int prot, int flags, int fd, off_t offset));
    MOCK_METHOD(int, munmap, (void* addr, size_t len));
    MOCK_METHOD(int, mlock, (const void* addr, size_t len));
    MOCK_METHOD(int, shm_unlink, (const char* name));
};

} // namespace mock
} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_MOCK_MOCK_PSX_HPP
