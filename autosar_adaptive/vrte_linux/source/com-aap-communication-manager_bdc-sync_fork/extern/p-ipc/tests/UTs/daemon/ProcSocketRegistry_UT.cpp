#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/psx/AccessControlList_Static.hpp"

// Unit under test
#include "pipc/daemon/ProcSocketRegistry.hpp"

// includes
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
class ProcSocketRegistry_UT : public ::testing::Test
{
public:
    ProcSocketRegistry_UT()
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
TEST_F(ProcSocketRegistry_UT, BasicTests)
{
    ProcRegistry procRegistry;
    auto procEntry  = procRegistry.get("abc");
    auto procEntry2 = procRegistry.get("def");
    auto procEntry3 = procRegistry.get("zxc");
    procEntry->uid  = 42;
    procEntry2->uid = 43;

    ProcEntryPair procEntryPair{procEntry, procEntry2};
    ProcSocketRegistry procSocketRegistry;

    acl_tag_t tagFirstCall;
    Permission permissionFirstCall;
    acl_tag_t tagSecondCall;
    Permission permissionSecondCall;
    acl_tag_t tagThirdCall;
    Permission permissionThirdCall;
    acl_tag_t tagFourthCall;
    Permission permissionFourthCall;
    uint32_t permisionFourthUid;
    acl_tag_t tagFifthCall;
    Permission permissionFifthCall;
    uint32_t permisionFifthhUid;

    EXPECT_CALL(acl, addPermissionEntry)
        .WillOnce(DoAll(SaveArg<0>(&tagFirstCall), SaveArg<1>(&permissionFirstCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagSecondCall), SaveArg<1>(&permissionSecondCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagThirdCall), SaveArg<1>(&permissionThirdCall), Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagFourthCall),
                        SaveArg<1>(&permissionFourthCall),
                        SaveArg<2>(&permisionFourthUid),
                        Return(true)))
        .WillOnce(DoAll(SaveArg<0>(&tagFifthCall),
                        SaveArg<1>(&permissionFifthCall),
                        SaveArg<2>(&permisionFifthhUid),
                        Return(true)));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(true));

    auto procSocketEntry = procSocketRegistry.get(procEntryPair);
    ASSERT_NE(procSocketEntry, nullptr);
    ASSERT_EQ(procSocketEntry->procs, procEntryPair);

    EXPECT_EQ(tagFirstCall, ACL_USER_OBJ);
    EXPECT_EQ(permissionFirstCall, Permission::kRead | Permission::kWrite);
    EXPECT_EQ(tagSecondCall, ACL_GROUP_OBJ);
    EXPECT_EQ(permissionSecondCall, Permission::kNone);
    EXPECT_EQ(tagThirdCall, ACL_OTHER);
    EXPECT_EQ(permissionThirdCall, Permission::kNone);
    EXPECT_EQ(tagFourthCall, ACL_USER);
    EXPECT_EQ(permissionFourthCall, Permission::kRead | Permission::kWrite);
    EXPECT_EQ(permisionFourthUid, 42);
    EXPECT_EQ(tagFifthCall, ACL_USER);
    EXPECT_EQ(permissionFifthCall, Permission::kRead | Permission::kWrite);
    EXPECT_EQ(permisionFifthhUid, 43);

    // Second call to the same pair should not call acl
    EXPECT_CALL(acl, addPermissionEntry).Times(0);
    EXPECT_CALL(acl, writePermissionsToFile).Times(0);
    procSocketEntry = procSocketRegistry.get(procEntryPair);
    ASSERT_NE(procSocketEntry, nullptr);
    ASSERT_EQ(procSocketEntry->procs, procEntryPair);

    // Test find()
    procSocketEntry = procSocketRegistry.find(procEntryPair);
    ASSERT_NE(procSocketEntry, nullptr);
    procSocketEntry = procSocketRegistry.find({procEntry2, procEntry3});
    ASSERT_EQ(procSocketEntry, nullptr);
}

} // namespace daemon_ut
} // namespace test
