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
/**
 * @brief Basic function test.
 */
class ProcRegistry_UT : public ::testing::Test
{
public:
    ProcRegistry_UT()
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

/**
 * @test Basic operations of the ProcRegistry.
 *
 */
TEST_F(ProcRegistry_UT, BasicTests)
{
    // Create a ProcRegistry with two entries in it
    bool created = false;
    ProcRegistry procRegistry;
    auto procEntry = procRegistry.get("abc", created);
    ASSERT_TRUE(created);
    ASSERT_NE(procEntry, nullptr);
    ASSERT_EQ(procEntry->name, "abc");
    auto procEntry2 = procRegistry.get("def", created);
    ASSERT_TRUE(created);
    ASSERT_NE(procEntry2, nullptr);
    ASSERT_EQ(procEntry2->name, "def");
}

/**
 * @test Check that access permission in the ProcRegistry works.
 */
TEST_F(ProcRegistry_UT, ProcRegistry_AccessPermission)
{
    bool created = false;

    // Create a ProcRegistry with one entry
    ProcRegistry procRegistry;
    auto procEntry = procRegistry.get("abc", created);

    acl_tag_t tagFirstCall;
    Permission permissionFirstCall;
    acl_tag_t tagSecondCall;
    Permission permissionSecondCall;
    acl_tag_t tagThirdCall;
    Permission permissionThirdCall;
    acl_tag_t tagFourthCall;
    Permission permissionFourthCall;
    uint32_t permisionUid;

    EXPECT_CALL(acl, addPermissionEntry)
        .WillOnce(DoAll(SaveArg<0>(&tagFirstCall), SaveArg<1>(&permissionFirstCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagSecondCall), SaveArg<1>(&permissionSecondCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagThirdCall), SaveArg<1>(&permissionThirdCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagFourthCall),
                        SaveArg<1>(&permissionFourthCall),
                        SaveArg<2>(&permisionUid),
                        Return(true)));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(true));
    ASSERT_TRUE(procEntry->setAccessPermission(42, true));

    EXPECT_EQ(tagFirstCall, ACL_USER_OBJ);
    EXPECT_EQ(permissionFirstCall, Permission::kRead | Permission::kWrite);
    EXPECT_EQ(tagSecondCall, ACL_GROUP_OBJ);
    EXPECT_EQ(permissionSecondCall, Permission::kNone);
    EXPECT_EQ(tagThirdCall, ACL_OTHER);
    EXPECT_EQ(permissionThirdCall, Permission::kNone);
    EXPECT_EQ(tagFourthCall, ACL_USER);
    EXPECT_EQ(permissionFourthCall, Permission::kRead | Permission::kWrite);
    EXPECT_EQ(permisionUid, 42);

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
