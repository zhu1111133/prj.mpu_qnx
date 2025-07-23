//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2023-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <unistd.h>

#include "MockNotification.hpp"
#include "MockPhmLogger.hpp"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "gmock/gmock.h"
#include "gtest/gtest-spi.h"
#include "gtest/gtest.h"
#include "pipc/psx/AccessControlList.hpp"

#ifdef __QNX__
#    include <sys/procmgr.h>
#else
#    include <sys/resource.h>
#endif

using namespace bosch::vrte::saf;

namespace tests
{
namespace componenttests
{

// prototype under test
bool setAccessPermissions(const ara::core::StringView& f_path_r, uid_t f_uid)
{
    ara::core::String f_path{f_path_r};
    auto fd = shm_open(f_path.c_str(), O_RDWR, 0600);
    if (fd < 0)
    {
        return false;
    }

    pipc::psx::AccessControlList acl{fd};
    // Standard Permission
    if (acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::Permission::kReadWrite) != pipc::ReturnCode::kOk)
    {
        return false;
    }
    if (acl.addPermissionEntry(ACL_GROUP_OBJ, pipc::utils::Permission::kNone) != pipc::ReturnCode::kOk)
    {
        return false;
    }
    if (acl.addPermissionEntry(ACL_OTHER, pipc::utils::Permission::kNone) != pipc::ReturnCode::kOk)
    {
        return false;
    }
    // Specific Permission
    if (acl.addPermissionEntry(ACL_USER, pipc::utils::Permission::kReadWrite, f_uid) != pipc::ReturnCode::kOk)
    {
        return false;
    }
    // Write Permissions
    if (acl.writePermissionsToFile() != pipc::ReturnCode::kOk)
    {
        return false;
    }
    return true;
}

class InterfaceApplication_ACL_SCT : public ::testing::Test
{
public:
    InterfaceApplication_ACL_SCT()
    {
    }
    void SetUp() override
    {
        ipcServerDaemon_p = std::make_unique<ifappl::CheckpointIpcServer>();
    }

    /// @brief Try to establish connection from client
    /// @param f_path_r Shared memory path
    /// @return True if connection could be established otherwise False
    bool tryClientAccess(ara::core::String& f_path_r);

    /// @brief Switch user
    /// @details Requires root permissions
    /// @param f_uid User id to switch to
    /// @param f_gid Group id to switch to
    /// @param f_givePermissions Give required permissions to the user
    /// @return True if user could be switched otherwise False
    static bool switchUser(uid_t f_uid, gid_t f_gid, bool f_givePermissions);

    std::unique_ptr<ifappl::CheckpointIpcServer> ipcServerDaemon_p{};
    std::unique_ptr<ara::phm::SupervisedEntityImpl::CheckpointIpcClient> ipcClientLib_p{};
    const uint64_t defaultTimestamp{1U};
    const uint32_t defaultCheckpointId{2U};
};

bool InterfaceApplication_ACL_SCT::tryClientAccess(ara::core::String& f_path_r)
{
    bool result{false};
    ipcClientLib_p = std::make_unique<ara::phm::SupervisedEntityImpl::CheckpointIpcClient>();
    result = ipcClientLib_p->init(f_path_r);
    if (result)
    {
        ipcClientLib_p->sendEmplace(defaultTimestamp, defaultCheckpointId);
    }
    ipcClientLib_p.reset();
    return result;
}

bool InterfaceApplication_ACL_SCT::switchUser(uid_t f_uid, gid_t f_gid, bool f_givePermissions)
{
    if (0 != getuid())
    {
        std::cerr << "Non-root processes do'nt have the required permissions!" << std::endl;
        return false;
    }

    if ((f_uid != 0) && (f_givePermissions == true))
    {
#ifdef __QNX__
        // Allow calls to mlock for non-root processes
        if (procmgr_ability(0, PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_MEM_LOCK, PROCMGR_AID_EOL) != 0)
        {
            std::cerr << "Couldn't grant ability to use mlock: " << strerror(errno) << std::endl;
            return false;
        }
#else
        // Raise rlimit for locking memory pages.
        // HINT: This can also be done in the shell with 'ulimit -l unlimited'
        struct rlimit limit
        {
            RLIM_INFINITY, RLIM_INFINITY
        };
        if (setrlimit(RLIMIT_MEMLOCK, &limit) != 0)
        {
            std::cerr << "Couldn't grant ability to use mlock: " << strerror(errno) << std::endl;
            return false;
        }
#endif
    }

    if (setegid(f_gid) != 0)
    {
        std::cerr << "Couldn't change effective gid to " << f_gid << ": " << strerror(errno) << std::endl;
        return false;
    }

    // Set effective user id
    if (seteuid(f_uid) != 0)
    {
        std::cerr << "Couldn't change effective uid to " << f_uid << ": " << strerror(errno) << std::endl;
        return false;
    }
    return true;
}

enum class EStatusAccess
{
    success = 0,
    failure,
    failurePermission
};

class InterfaceApplication_ACL_SCT_paramUser
    : public ::testing::WithParamInterface<std::tuple<uid_t, uid_t, EStatusAccess>>,
      public InterfaceApplication_ACL_SCT
{
};

TEST_P(InterfaceApplication_ACL_SCT_paramUser, TryAccess)
{
    uid_t permittedUid{std::get<0>(GetParam())};
    uid_t accessCheckUid{std::get<1>(GetParam())};
    gid_t otherGroupId{2};
    ASSERT_NE(getgid(), otherGroupId);

    ara::core::String sharedMemoryPath{"phm_processUid0_InstanceSpecifierHash"};
    ASSERT_TRUE(ipcServerDaemon_p->init(sharedMemoryPath));
    ASSERT_TRUE(setAccessPermissions(ipcServerDaemon_p->getPath(), permittedUid));

    EStatusAccess expectedStatus{std::get<2>(GetParam())};
    ASSERT_TRUE(switchUser(accessCheckUid, otherGroupId, expectedStatus != EStatusAccess::failurePermission));
    {
        if (expectedStatus == EStatusAccess::success)
        {
            EXPECT_TRUE(tryClientAccess(sharedMemoryPath));
        }
        else if (expectedStatus == EStatusAccess::failure)
        {
            EXPECT_FALSE(tryClientAccess(sharedMemoryPath));
        }
        else if (expectedStatus == EStatusAccess::failurePermission)
        {
            EXPECT_NONFATAL_FAILURE(
                {
                    EXPECT_TRUE(tryClientAccess(sharedMemoryPath))
                        << "Missing PROCMGR_AID_MEM_LOCK(QNX), CAP_IPC_LOCK(YOCTO) capabilities for the non-priviliged "
                           "process";
                },
                "Missing PROCMGR_AID_MEM_LOCK(QNX), CAP_IPC_LOCK(YOCTO) capabilities for the non-priviliged process");
#ifndef __QNXNTO__
            EXPECT_EQ(errno, ENOMEM);
#else
            EXPECT_EQ(errno, EPERM);
#endif
        }
    }
    // Switch back to original uid, gid
    ASSERT_TRUE(switchUser(getuid(), getgid(), false));

    if (expectedStatus == EStatusAccess::success)
    {
        // Expect to receive the defaultCheckpointId
        ifappl::CheckpointBufferElement* elem_p{nullptr};
        EXPECT_EQ(ipcServerDaemon_p->peek(elem_p), ifappl::CheckpointIpcServer::EIpcPeekResult::kOk);
        EXPECT_EQ(elem_p->checkpointId, defaultCheckpointId);
        (void)ipcServerDaemon_p->pop();
    }
}

// Keep as first test. Once permission are given they are kept
INSTANTIATE_TEST_SUITE_P(VerifyNeedForPermissions, InterfaceApplication_ACL_SCT_paramUser,
                         testing::Values(std::make_tuple(4200, 4200, EStatusAccess::failurePermission)));

INSTANTIATE_TEST_SUITE_P(WithRoot, InterfaceApplication_ACL_SCT_paramUser,
                         testing::Values(std::make_tuple(0, 0, EStatusAccess::success)));

INSTANTIATE_TEST_SUITE_P(WithValidUser, InterfaceApplication_ACL_SCT_paramUser,
                         testing::Values(std::make_tuple(1, 1, EStatusAccess::success),
                                         std::make_tuple(4200, 4200, EStatusAccess::success),
                                         std::make_tuple(65533, 65533, EStatusAccess::success)),
                         [](const testing::TestParamInfo<InterfaceApplication_ACL_SCT_paramUser::ParamType>& info) {
                             std::string name{"permittedUid_"};
                             name += std::to_string(std::get<0>(info.param));
                             name += "_accessingUid_";
                             name += std::to_string(std::get<1>(info.param));
                             return name;
                         });

INSTANTIATE_TEST_SUITE_P(WithInvalidUser, InterfaceApplication_ACL_SCT_paramUser,
                         testing::Values(std::make_tuple(2, 1, EStatusAccess::failure),
                                         std::make_tuple(4200, 4201, EStatusAccess::failure),
                                         std::make_tuple(65532, 65533, EStatusAccess::failure)),
                         [](const testing::TestParamInfo<InterfaceApplication_ACL_SCT_paramUser::ParamType>& info) {
                             std::string name{"permittedUid_"};
                             name += std::to_string(std::get<0>(info.param));
                             name += "_accessingUid_";
                             name += std::to_string(std::get<1>(info.param));
                             return name;
                         });

}  // namespace componenttests
}  // namespace tests
