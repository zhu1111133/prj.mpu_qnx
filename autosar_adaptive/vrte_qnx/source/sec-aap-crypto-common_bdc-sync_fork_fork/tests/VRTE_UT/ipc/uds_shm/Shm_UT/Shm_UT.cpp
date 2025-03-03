/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <array>
#include <cstring>
#include <sys/mman.h>

#include "Acl.hpp"
#include "MockAcl.hpp"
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
    NiceMock<MockSyscaller> mSys;
    NiceMock<MockAcl> mAcl;
};

TEST_F(IpcUdsShmShm, ShmInitFailsOpen)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Open(mSys, mAcl, 0, sharedMemorySize);

    ASSERT_FALSE(status);
}

// New GID based shared memory permission handling implementation is disabled. Currently this UT is
// not valid.
TEST_F(IpcUdsShmShm, DISABLED_ShmInitFailsFchown)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, Fchown).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 123, 123);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitFailsFtruncate)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Open(mSys, mAcl, connId, sharedMemorySize);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitFailsMapping)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return(MAP_FAILED));
    std::tie(sharedMemory, status) = shm::Open(mSys, mAcl, connId, sharedMemorySize);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, ShmInitOpen)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Open(mSys, mAcl, connId, sharedMemorySize);

    ASSERT_TRUE(status);
}

TEST_F(IpcUdsShmShm, ShmInitCreate)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);
}

TEST_F(IpcUdsShmShm, ShmDeInitFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(-1));
    auto res = shm::Close(mSys, sharedMemory);

    ASSERT_FALSE(res);
}

TEST_F(IpcUdsShmShm, ShmDeInitWithoutInit)
{
    shm::Shm v{};
    shm::Destroy(mSys, v);
}

TEST_F(IpcUdsShmShm, ShmClose)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    auto res = shm::Close(mSys, sharedMemory);

    ASSERT_TRUE(res);
}

TEST_F(IpcUdsShmShm, ShmDestroyFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    EXPECT_CALL(mSys, ShmUnlink).WillOnce(Return(-1));
    auto res = shm::Destroy(mSys, sharedMemory);

    ASSERT_FALSE(res);
}

TEST_F(IpcUdsShmShm, ShmDestroy)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);

    EXPECT_CALL(mSys, Munmap).WillOnce(Return(1));
    EXPECT_CALL(mSys, ShmUnlink).WillOnce(Return(1));
    auto res = shm::Destroy(mSys, sharedMemory);

    ASSERT_TRUE(res);
}

TEST_F(IpcUdsShmShm, SetACLSuccess)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mSys, ShmOpen).WillOnce(Return(1));
    EXPECT_CALL(mSys, Ftruncate).WillOnce(Return(1));
    EXPECT_CALL(mSys, Mmap).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).WillRepeatedly(Return(0));
    EXPECT_CALL(mAcl, AclCalcMask).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclValid).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetFd).WillOnce(Return(0));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_TRUE(status);
}

TEST_F(IpcUdsShmShm, AclGetFdFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return(nullptr));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclCreateEntryFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclSetTagTypeFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclSetQualifierFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclGetPermsetFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclClearPermsFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclAddPermReadFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).WillRepeatedly(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclAddPermWriteFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));

    auto& expectReadResult = EXPECT_CALL(mAcl, AclAddPerm).Times(1).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).Times(1).After(expectReadResult).WillOnce(Return(-1));

    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclCalcMaskFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).WillRepeatedly(Return(0));
    EXPECT_CALL(mAcl, AclCalcMask).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclValidateFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).WillRepeatedly(Return(0));
    EXPECT_CALL(mAcl, AclCalcMask).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclValid).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

TEST_F(IpcUdsShmShm, AclSetFdFailed)
{
    shm::Shm sharedMemory{};
    std::size_t sharedMemorySize = 1024;
    const uint64_t connId = 0;
    bool status = true;

    EXPECT_CALL(mAcl, AclGetFd).WillOnce(Return((void*)1));
    EXPECT_CALL(mAcl, AclCreateEntry).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetTagType).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetQualifier).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclGetPermset).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclClearPerms).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclAddPerm).WillRepeatedly(Return(0));
    EXPECT_CALL(mAcl, AclCalcMask).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclValid).WillOnce(Return(0));
    EXPECT_CALL(mAcl, AclSetFd).WillOnce(Return(-1));
    std::tie(sharedMemory, status) = shm::Create(mSys, mAcl, connId, sharedMemorySize, 1, 1);

    ASSERT_FALSE(status);
}

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
