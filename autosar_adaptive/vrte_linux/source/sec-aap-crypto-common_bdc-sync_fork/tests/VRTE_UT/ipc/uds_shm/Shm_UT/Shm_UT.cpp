#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstring>
#include <sys/mman.h>

#include "MockSyscallerLinux.hpp"
#include "Shm.hpp"
#include "ipcConfig.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{

using namespace ::testing;

class IpcUdsShmShm : public ::testing::Test
{
protected:
    NiceMock<MockSyscallerLinux> mSys;
};

TEST_F(IpcUdsShmShm, ShmInitFailsOpen)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Open(mSys, shmName, sharedMemorySize);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitFailsFchown)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, Fchown).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 123);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitFailsFtruncate)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Open(mSys, shmName, sharedMemorySize);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitFailsMapping)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return(MAP_FAILED));
    std::tie(sharedMemory, status) = shm::Open(mSys, shmName, sharedMemorySize);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitOpen)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Open(mSys, shmName, sharedMemorySize);

    ASSERT_TRUE(status);
}

TEST_F(IpcUdsShmShm, ShmInitCreate)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 1);

    ASSERT_TRUE(status);
}

TEST_F(IpcUdsShmShm, ShmDeInitFailed)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(-1));
    auto res = shm::Close(mSys, sharedMemory);

    ASSERT_FALSE(res);
}

TEST_F(IpcUdsShmShm, ShmClose)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    auto res = shm::Close(mSys, sharedMemory);

    ASSERT_TRUE(res);
}

TEST_F(IpcUdsShmShm, ShmDestroyFailed)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    EXPECT_CALL(mSys, ShmUnlink).WillOnce(Return(-1));
    auto res = shm::Destroy(mSys, sharedMemory);

    ASSERT_FALSE(res);
}

TEST_F(IpcUdsShmShm, ShmDestroy)
{
    shm::Shm sharedMemory;
    std::size_t sharedMemorySize = 1024;
    const auto shmName = "/crypto_service_shm_0";
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, shmName, sharedMemorySize, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    EXPECT_CALL(mSys, ShmUnlink).WillOnce(Return(1));
    auto res = shm::Destroy(mSys, sharedMemory);

    ASSERT_TRUE(res);
}

TEST_F(IpcUdsShmShm, CreateShmFilename)
{
    const auto name = shm::CreateShmFilename(1);
    ASSERT_EQ(name, std::string{kCryptoServiceShmPrefix} + "1");
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
