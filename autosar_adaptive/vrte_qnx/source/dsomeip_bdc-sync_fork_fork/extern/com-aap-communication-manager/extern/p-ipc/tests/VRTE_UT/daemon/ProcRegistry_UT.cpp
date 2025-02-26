//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "pipc/daemon/ProcRegistry.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace daemon;
using namespace psx;
using namespace utils;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup ProcRegistry_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcRegistry_UT
///     :id: TS_UT_ProcRegistry
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the Proc Registry class. It tests various public methods of the class, namely:
///
///         - getting the entry
///         - setting the entry's permissions
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class. See extended rationale for more details.
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::daemon::ProcEntry \*pipc::utils::Registry<pipc::utils::FixedString<128UL>, pipc::daemon::ProcEntry, 255UL>::get(const pipc::utils::FixedString<128UL> \&key, bool \&created)
///         - equi class testing: applicable. Identified equi classes:
///             - the entry exists: it won't be created
///             - the entry doesn't exist
///                 - it will be created (if the capacity is not exceeded)
///                 - it will not be created (if the capacity is exceeded)
///
///
///           In this UT, the first and the second equi class (with its first sub case) are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     - bool pipc::daemon::ProcEntry::setAccessPermission(uid_t uid, bool firstSetting)
///         - equi class testing: applicable. Identified equi classes:
///             - uid\{valid, invalid\} and the flag (firstSetting) set to true
///                 - attempt to add the permissions to the permissions array (by using the addPermissionEntry method - for details, see the next extended rationale)
///                 - after the permissions are added, attempt to write them to the file
///                     - successfully
///                     - the operation ends with an error
///
///             - uid\{valid\} and the flag (firstSetting) set to either true or false
///                 - repeat the steps from the first equi class
///
///             - uid\{invalid\} and the flag (firstSetting) set to false
///                 - do nothing
///
///
///           In this UT, the first and the second equi class (with its first sub case) are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     .. doxygengroup:: ProcRegistry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProcRegistry_UT : public ::testing::Test
{
public:
    ProcRegistry_UT()
    {
        procRegistryOptional.emplace();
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

    /** @brief Unit Under Test. */
    pipc::utils::Optional<ProcRegistry> procRegistryOptional;
    ProcRegistry& procRegistry = *procRegistryOptional;
};

// clang-format off
/// @addtogroup ProcRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic operations of the ProcRegistry.**
///
/// **Test Steps**
///     #. Initialise the flag that indicates the creation status of the object, set it to false (object is not currently created).
///     #. Create a proc entry: get it from the key \"abc\".
///     #. Check that the entry was created (flag being changed to true and the pointer to the object itself not being nullptr).
///     #. Check also the entry's name.
///     #. Repeat the above steps for an entry that is fetched from the key \"def\".
///
/// **Expected Result:**
///     #. For a correct proc entry, the basic proc registry operations work as intended.
///
/// @endverbatim
// clang-format on
TEST_F(ProcRegistry_UT, BasicTests)
{
    // Create a ProcRegistry with two entries in it
    bool created = false;
    auto procEntry = procRegistry.get("abc", created);
    ASSERT_TRUE(created);
    ASSERT_NE(procEntry, nullptr);
    ASSERT_EQ(procEntry->name, "abc");
    auto procEntry2 = procRegistry.get("def", created);
    ASSERT_TRUE(created);
    ASSERT_NE(procEntry2, nullptr);
    ASSERT_EQ(procEntry2->name, "def");
}

// clang-format off
/// @addtogroup ProcRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that access permission in the ProcRegistry works as intended.**
///
/// **Test Steps**
///     #. Create a proc entry: get it from the key \"abc\"
///     #. Declare the tags and the permissions for the first, second, third and fourth call and the permission UID.
///     #. First call to get. State that, for each call, it will save the tag, permissions and, only for the fourth one, also its UID.
///     #. Now set the permissions. Verify the values:
///         #. Check the tags (for all user, group and other).
///         #. Check the permissions (for all user, group and other).
///         #. For the fourth objects, check also the UID.
///
///     #. Check that by re-setting the permission to the same UID, acl should not be called.
///     #. Check that re-setting the permission to another UID should not work.
///
/// **Expected Result:**
///     #. For a correct proc entry:
///         #. its permissions are set accordingly if it was not created until now.
///         #. re-setting the permission to the same UID should not involve the call of acl method.
///         #. re-setting the permission to another UID should not work.
///
///
/// @endverbatim
// clang-format on
TEST_F(ProcRegistry_UT, ProcRegistry_AccessPermission)
{
    bool created = false;

    // Create a ProcRegistry with one entry
    auto procEntry = procRegistry.get("abc", created);

    acl_tag_t tagFirstCall;
    Permission permissionFirstCall;
    acl_tag_t tagSecondCall;
    Permission permissionSecondCall;
    acl_tag_t tagThirdCall;
    Permission permissionThirdCall;
    acl_tag_t tagFourthCall;
    Permission permissionFourthCall;
    uint32_t permissionUid;

    EXPECT_CALL(acl, addPermissionEntry)
        .WillOnce(DoAll(SaveArg<0>(&tagFirstCall), SaveArg<1>(&permissionFirstCall), Return(ReturnCode::kOk)))
        .WillOnce(DoAll(SaveArg<0>(&tagSecondCall), SaveArg<1>(&permissionSecondCall), Return(ReturnCode::kOk)))
        .WillOnce(DoAll(SaveArg<0>(&tagThirdCall), SaveArg<1>(&permissionThirdCall), Return(ReturnCode::kOk)))
        .WillOnce(DoAll(SaveArg<0>(&tagFourthCall),
                        SaveArg<1>(&permissionFourthCall),
                        SaveArg<2>(&permissionUid),
                        Return(ReturnCode::kOk)));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kOk));
    ASSERT_TRUE(procEntry->setAccessPermission(42, true));

    EXPECT_EQ(tagFirstCall, ACL_USER_OBJ);
    EXPECT_EQ(permissionFirstCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
    EXPECT_EQ(tagSecondCall, ACL_GROUP_OBJ);
    EXPECT_EQ(permissionSecondCall, Permission::kNone);
    EXPECT_EQ(tagThirdCall, ACL_OTHER);
    EXPECT_EQ(permissionThirdCall, Permission::kNone);
    EXPECT_EQ(tagFourthCall, ACL_USER);
    EXPECT_EQ(permissionFourthCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
    EXPECT_EQ(permissionUid, 42);

    // Re-setting the permission to the same UID shall not call acl
    EXPECT_CALL(acl, addPermissionEntry).Times(0);
    EXPECT_CALL(acl, writePermissionsToFile).Times(0);
    ASSERT_TRUE(procEntry->setAccessPermission(42, false));

    // Re-setting the permission to another UID shall not work
    EXPECT_CALL(acl, addPermissionEntry).Times(0);
    EXPECT_CALL(acl, writePermissionsToFile).Times(0);
    ASSERT_FALSE(procEntry->setAccessPermission(43, false));
}

} // namespace daemon_ut
} // namespace test
