//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/psx/AccessControlList_Static.hpp"

// Unit under test
#include "pipc/daemon/ProcEntry.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace daemon;
using namespace psx;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup ProcEntry_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcEntry_UT
///     :id: TS_UT_ProcEntry
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the ProcEntry class. It tests a series of operations, namely:
///
///         - creating a new proc entry
///         - setting its access permissions
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class. See extended rationale for more details.
///         - **boundary testing**: applicable. Different superior or inferior limits are tested, see extended rationale for more details.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     *Extended test techniques rationale*
///
///     - bool pipc::daemon::ProcEntry::setAccessPermission(uid_t uid, bool firstSetting)
///         - equi class testing: applicable. Identified equi classes:
///             - the provided UID is valid
///                 - setting the permission entry fails due to array overflow (at least for one of GROUP, OTHER, USER)
///                 - setting the permission entry succeeds for all GROUP, OTHER and USER
///                     - writing the permissions to the file fails
///                     - writing the permissions to the file succeeds
///
///
///             - the provided UID is invalid
///
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: applicable. The case when the overflow is happening for the permissions array is representing the superior limit that is being tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///
///     .. doxygengroup:: ProcEntry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProcEntry_UT : public ::testing::Test
{
public:
    ProcEntry_UT()
    {
    }

    virtual void SetUp() override
    {
        AccessControlList::MockAccessControlList = &acl;
    }

    virtual void TearDown() override
    {
        AccessControlList::MockAccessControlList = nullptr;
    }

    /** @brief Mocked AccessControlList. */
    testing::NiceMock<psx::mock::Mock_AccessControlList> acl;
};
// clang-format off
/// @addtogroup ProcEntry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic operations of the ProcEntry.**
///
/// **Test Steps**
///     #. Create a proc entry: set its key to \"abc\" and its UID to 123.
///     #. Check that the key was set correctly.
///     #. Call setAccessPermission:
///         #. First case (good case): adding the permission entry succeeds as well as writing the permissions to the file.
///         #. Second case (writing the permissions to the file fails): adding the permission entry succeeds and the final operation fails.
///         #. Third case (adding a new permission entry fails due to the permission array overflow):
///             #. Adding a single permission leads to array overflow
///             #. Adding a permission works and the second attempt leads to array overflow
///             #. Adding 2 permissions works and the third attempt leads to array overflow
///             #. Adding 3 permissions works and the fourth attempt leads to array overflow
///     #. Call setThreadPoolSize.
///
///
/// **Expected Result:**
///     #. In the first case, the operation succeeds while in the second and the third cases, it fails.
///     #. setThreadPoolSize works as expected.
///
/// @endverbatim
// clang-format on
TEST_F(ProcEntry_UT, BasicTests)
{
    utils::FixedString<128U> key = "abc";
    ProcEntry procEntry;
    procEntry.setKey(static_cast<pipc::utils::StringView>(key));
    procEntry.uid = 123;
    ASSERT_EQ(procEntry.getKey(), key);

    // setAccessPermission good case
    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kOk));
    ASSERT_TRUE(procEntry.setAccessPermission(123, true));

    // setAccessPermission when writePermissionToFile fails
    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_FALSE(procEntry.setAccessPermission(123, true));

    // setAccessPermission when addPermissionEntry fails with kPermissionArrayOverflow

    // 1st case
    {
        EXPECT_CALL(acl, addPermissionEntry).WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        ASSERT_FALSE(procEntry.setAccessPermission(123, true));
    }

    // 2nd case
    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        ASSERT_FALSE(procEntry.setAccessPermission(123, true));
    }

    // 3rd case
    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        ASSERT_FALSE(procEntry.setAccessPermission(123, true));
    }

    // 4rd case
    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        ASSERT_FALSE(procEntry.setAccessPermission(123, true));
    }

    // Check the default size of the thread pool
    EXPECT_EQ(procEntry.threadPoolSize, PIPC_MAX_PROC_CONNECTIONS);

    // Check setThreadPoolSize
    uint8_t customPoolSize = 32U;
    procEntry.setThreadPoolSize(customPoolSize);
    EXPECT_EQ(procEntry.threadPoolSize, customPoolSize);
}
} // namespace daemon_ut
} // namespace test
