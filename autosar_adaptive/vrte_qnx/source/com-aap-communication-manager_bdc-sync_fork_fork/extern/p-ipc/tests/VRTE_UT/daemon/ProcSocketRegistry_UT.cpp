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

// First
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
//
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
// clang-format off
/// @defgroup ProcSocketRegistry_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcSocketRegistry_UT
///     :id: TS_UT_ProcSocketRegistry
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the ProcSocket Registry class. It tests various public methods of the class, namely:
///
///         - getting the entry
///         - finding an entry in the registry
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
///     - template<class TKey, class TValue, size_t Capacity> inline TValue \*pipc::utils::Registry<TKey, TValue, Capacity>::get(const TKey \&key)
///         - equi class testing: applicable. Identified equi classes:
///             - the entry exists: it won't be created
///             - the entry doesn't exist
///                 - it will be created (if the capacity is not exceeded)
///                 - it will not be created (if the capacity is exceeded)
///
///
///           In this UT, the second equi class (with its first sub case) is being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     - pipc::daemon::ProcSocketEntry \*pipc::daemon::ProcSocketRegistry::get(const pipc::daemon::ProcEntryPair \&key)
///         - equi class testing: applicable. Identified equi classes:
///             - the key exists in the registry
///                 - the permissions are set (previously) successfully: returns the pair itself.
///                 - previous attempt to set the permissions fails: returns nullptr.
///                 - the permissions were already set: the setAccessPermissions method is not called.
///
///             - the key does not exist in the registry: returns nullptr.
///
///           In this UT, the first equi class is being tested (with its all sub cases).
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     - template<class TKey, class TValue, size_t Capacity> inline TValue \*pipc::utils::Registry<TKey, TValue, Capacity>::find(const TKey \&key)
///         - equi class testing: applicable. Identified equi classes:
///             - the proc socket entry is part of the registry
///             - the proc socket entry is not part of the registry
///
///           In this UT, both equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. the return value of the method is being asserted.
///
///     .. doxygengroup:: ProcSocketRegistry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProcSocketRegistry_UT : public ::testing::Test
{
public:
    ProcSocketRegistry_UT()
    {
        utils::mock::CallExitInCriticalError = false;
    }

    virtual void SetUp() override
    {
        AccessControlList::MockAccessControlList = &acl;
        pipc::psx::mock::MockPsx                 = &psxMock;
        utils::mock::ErrorHandler                = &errorHandler;
        EXPECT_CALL(psxMock, getrlimit).WillOnce([](auto, auto rlim) {
            rlim->rlim_cur = PIPC_MAX_DAEMON_FILE_RLIMIT;
            return 0;
        });

        procRegistryOptional.emplace();
        procSocketRegistryOptional.emplace();
    }

    virtual void TearDown() override
    {
        procRegistryOptional.reset();
        procSocketRegistryOptional.reset();
        AccessControlList::MockAccessControlList = nullptr;
        pipc::psx::mock::MockPsx                 = nullptr;
        utils::mock::ErrorHandler                = nullptr;
    }

    /** @brief Mocked AccessControlList. */
    testing::NiceMock<psx::mock::Mock_AccessControlList> acl;
    /** @brief Psx Mock. */
    pipc::psx::mock::Mock_Psx psxMock;
    /** @brief Error Handler. */
    utils::mock::Mock_ErrorHandler errorHandler;

    /**
     * @brief ProcRegistry.
     *
     * @remark The ProcRegistry cannot be made local in the test function because its to big.
     */
    pipc::utils::Optional<ProcRegistry> procRegistryOptional;
    ProcRegistry& procRegistry = *procRegistryOptional;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<ProcSocketRegistry> procSocketRegistryOptional;
    ProcSocketRegistry& procSocketRegistry = *procSocketRegistryOptional;
};

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic operations of the ProcRegistry.**
///
/// **Test Steps**
///     #. Create 3 different proc entries:
///         #. Get the first one from the key \"abc\"
///         #. Get the second one from the key \"def\"
///         #. Get the third one from the key \"zxc\"
///
///     #. Set the UID for the 3 entries to 42, 43 and 44 respectively.
///     #. Create 2 process entries pairs:
///         #. First pair containing the first and the second entry
///         #. Second pair containing the first and the third entry
///
///     #. Declare the tags and the permissions for the 5 calls that will be invoked. For the fourth and the fifth ones, declare also the UID.
///     #. First call to get. State that, for each call, it will save the tag, the permissions and, only for the fourth and the fifth ones, also the UID.
///     #. Case 1: Now get the proc socket registry. Verify its values:
///         #. Check the tags.
///         #. Check the permissions (for all user, group and other).
///         #. For the fourth and the fifth objects, check also their UID.
///
///     #. Case 2: Second call to get, with the same pair. This time:
///         #. setPermissions will not be called.
///         #. writePermissionsToFile will not be called.
///         #. Fetch the proc socket entry. Expect that it has a value and its procs are correctly set. 
///
///     #. Case 3: Another call to get, but with different pair: setting the permissions will fail
///         #. Repeat the steps from the first case, but checking that the method actually failed.
///
///     #. Case 4: Test the find method
///         #. Call the find method, on the proc registry with in 2 different cases:
///             #. With a pair that exists in the registry
///             #. With a non-existent pair
///
///
/// **Expected Result:**
///     #. For a correct proc socket entry:
///         #. its permissions are set accordingly if it was not created until now.
///         #. its permissions won't be set if the entry is already created.
///
///     #. If the pair is invalid, then setting the permissions will fail.
///     #. The find method called on the proc registry works as intended:
///         #. if the proc socket entry is found, it returns the entry.
///         #. otherwise, it returns nullptr (entry was not found).
///
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, BasicTests)
{
    auto procEntry  = procRegistry.get("abc");
    auto procEntry2 = procRegistry.get("def");
    auto procEntry3 = procRegistry.get("zxc");
    procEntry->uid  = 42;
    procEntry2->uid = 43;
    procEntry3->uid = 44;

    ProcEntryPair procEntryPair{procEntry, procEntry2};
    ProcEntryPair procEntryPair2{procEntry, procEntry3};

    acl_tag_t tagFirstCall;
    Permission permissionFirstCall;
    acl_tag_t tagSecondCall;
    Permission permissionSecondCall;
    acl_tag_t tagThirdCall;
    Permission permissionThirdCall;
    acl_tag_t tagFourthCall;
    Permission permissionFourthCall;
    uint32_t permissionFourthUid;
    acl_tag_t tagFifthCall;
    Permission permissionFifthCall;
    uint32_t permissionFifthUid;

    // First call to get
    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(DoAll(SaveArg<0>(&tagFirstCall), SaveArg<1>(&permissionFirstCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagSecondCall), SaveArg<1>(&permissionSecondCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagThirdCall), SaveArg<1>(&permissionThirdCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagFourthCall),
                            SaveArg<1>(&permissionFourthCall),
                            SaveArg<2>(&permissionFourthUid),
                            Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagFifthCall),
                            SaveArg<1>(&permissionFifthCall),
                            SaveArg<2>(&permissionFifthUid),
                            Return(ReturnCode::kOk)));
        EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kOk));

        auto procSocketEntry = procSocketRegistry.get(procEntryPair);
        ASSERT_NE(procSocketEntry, nullptr);
        ASSERT_EQ(procSocketEntry->procs, procEntryPair);

        EXPECT_EQ(tagFirstCall, ACL_USER_OBJ);
        EXPECT_EQ(permissionFirstCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(tagSecondCall, ACL_GROUP_OBJ);
        EXPECT_EQ(permissionSecondCall, Permission::kNone);
        EXPECT_EQ(tagThirdCall, ACL_OTHER);
        EXPECT_EQ(permissionThirdCall, Permission::kNone);
        EXPECT_EQ(tagFourthCall, ACL_USER);
        EXPECT_EQ(permissionFourthCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(permissionFourthUid, 42);
        EXPECT_EQ(tagFifthCall, ACL_USER);
        EXPECT_EQ(permissionFifthCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(permissionFifthUid, 43);
    }

    // Second call to the same pair should not call acl
    {
        EXPECT_CALL(acl, addPermissionEntry).Times(0);
        EXPECT_CALL(acl, writePermissionsToFile).Times(0);
        auto procSocketEntry = procSocketRegistry.get(procEntryPair);
        ASSERT_NE(procSocketEntry, nullptr);
        ASSERT_EQ(procSocketEntry->procs, procEntryPair);
    }

    // Another call to get with new pair but setAccessPermission fails
    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(DoAll(SaveArg<0>(&tagFirstCall), SaveArg<1>(&permissionFirstCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagSecondCall), SaveArg<1>(&permissionSecondCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagThirdCall), SaveArg<1>(&permissionThirdCall), Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagFourthCall),
                            SaveArg<1>(&permissionFourthCall),
                            SaveArg<2>(&permissionFourthUid),
                            Return(ReturnCode::kOk)))
            .WillOnce(DoAll(SaveArg<0>(&tagFifthCall),
                            SaveArg<1>(&permissionFifthCall),
                            SaveArg<2>(&permissionFifthUid),
                            Return(ReturnCode::kOk)));
        EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kGeneralError));

        auto procSocketEntry = procSocketRegistry.get(procEntryPair2);
        ASSERT_EQ(procSocketEntry, nullptr);

        EXPECT_EQ(tagFirstCall, ACL_USER_OBJ);
        EXPECT_EQ(permissionFirstCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(tagSecondCall, ACL_GROUP_OBJ);
        EXPECT_EQ(permissionSecondCall, Permission::kNone);
        EXPECT_EQ(tagThirdCall, ACL_OTHER);
        EXPECT_EQ(permissionThirdCall, Permission::kNone);
        EXPECT_EQ(tagFourthCall, ACL_USER);
        EXPECT_EQ(permissionFourthCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(permissionFourthUid, 42);
        EXPECT_EQ(tagFifthCall, ACL_USER);
        EXPECT_EQ(permissionFifthCall, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite));
        EXPECT_EQ(permissionFifthUid, 44);
    }

    // Test find()
    {
        auto procSocketEntry = procSocketRegistry.find(procEntryPair);
        ASSERT_NE(procSocketEntry, nullptr);
        procSocketEntry = procSocketRegistry.find({procEntry2, procEntry3});
        ASSERT_EQ(procSocketEntry, nullptr);
    }
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get an entry form the registry, setAccessPermission fails.**
///
/// **Test Steps**
///     #. Create 2 different proc entries:
///         #. Get the first one from the key \"abc\"
///         #. Get the second one from the key \"def\"
///
///     #. Set the UID for the 3 entries to 42 and 43 respectively.
///     #. Create a process pair containing both of the entries.
///     #. Expect that adding the permissions to the entry works and writing the permissions to the file will end with kGeneralError code.
///     #. Call get on the proc socket registry, with the proc socket entry pair, to get the pair created above from the registry.
///
/// **Expected Result:**
///     #. In this case, nullptr is returned by the get method, because the proc socket entry was not added (permissions were not written to the file due to general error).
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, GetEntryFail)
{
    auto procEntry  = procRegistry.get("abc");
    auto procEntry2 = procRegistry.get("def");
    procEntry->uid  = 42;
    procEntry2->uid = 43;

    ProcEntryPair procEntryPair{procEntry, procEntry2};

    EXPECT_CALL(acl, addPermissionEntry).WillRepeatedly(Return(ReturnCode::kOk));
    EXPECT_CALL(acl, writePermissionsToFile).WillOnce(Return(ReturnCode::kGeneralError));

    auto procSocketEntry = procSocketRegistry.get(procEntryPair);
    ASSERT_EQ(procSocketEntry, nullptr);
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get an entry form the registry, setAccessPermission fails because of permissions array overflow.**
///
/// **Test Steps**
///     #. Create 6 different proc entries:
///         #. Get the first one from the key \"abc\"
///         #. Get the second one from the key \"def\"
///         #. Get the second one from the key \"ghi\"
///         #. Get the second one from the key \"jkl\"
///         #. Get the second one from the key \"mno\"
///         #. Get the second one from the key \"pqr\"
///
///     #. Set the UID for the 6 entries to 42, 43, 44, 45, 46 and 47 respectively.
///     #. Create 5 process pairs by the following rule: the first element is the first proc socket entry, while the second element takes values from \{pair2, pair3, pair4, pair5, pair6\} (where these pairs are the last 5 pairs created at the previous steps).
///     #. First call of get:
///         #. Expect that adding an additional permission entry is not possible due to the permission array overflow (capacity reached).
///         #. Calling get returns nullptr because the proc socket entry was not added.
///
///     #. Second call of get:
///         #. Expect that adding an additional permission entry is possible but adding one more permission entry (other than the one before mentioned) is not possible due to the permission array overflow (capacity reached).
///         #. Calling get returns nullptr because the proc socket entry was not added.
///
///     #. Third call to get:
///         #. Repeat the steps from the second call, but with a difference: allow 2 more permissions entries to be added.
///         #. Expectation is the same.
///
///     #. Fourth call to get:
///         #. Repeat the steps from the second call, but with a difference: allow 3 more permissions entries to be added.
///         #. Expectation is the same.
///
///     #. Fifth call to get:
///         #. Repeat the steps from the second call, but with a difference: allow 4 more permissions entries to be added.
///         #. Expectation is the same.
///
/// **Expected Result:**
///     #. In the case when the upper limit of the array is reached, adding more permissions entries is not possible due to the array overflow, thus get will return nullptr since the proc socket entry was not added to the registry.
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, GetEntryFailArrayOverflow)
{
    auto procEntry  = procRegistry.get("abc");
    auto procEntry2 = procRegistry.get("def");
    auto procEntry3 = procRegistry.get("ghi");
    auto procEntry4 = procRegistry.get("jkl");
    auto procEntry5 = procRegistry.get("mno");
    auto procEntry6 = procRegistry.get("pqr");
    procEntry->uid  = 42;
    procEntry2->uid = 43;
    procEntry3->uid = 44;
    procEntry4->uid = 45;
    procEntry5->uid = 46;
    procEntry5->uid = 47;

    ProcEntryPair procEntryPair1{procEntry, procEntry2};
    ProcEntryPair procEntryPair2{procEntry, procEntry3};
    ProcEntryPair procEntryPair3{procEntry, procEntry4};
    ProcEntryPair procEntryPair4{procEntry, procEntry5};
    ProcEntryPair procEntryPair5{procEntry, procEntry6};

    {
        EXPECT_CALL(acl, addPermissionEntry).WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        auto procSocketEntry = procSocketRegistry.get(procEntryPair1);
        ASSERT_EQ(procSocketEntry, nullptr);
    }

    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        auto procSocketEntry = procSocketRegistry.get(procEntryPair2);
        ASSERT_EQ(procSocketEntry, nullptr);
    }

    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        auto procSocketEntry = procSocketRegistry.get(procEntryPair3);
        ASSERT_EQ(procSocketEntry, nullptr);
    }

    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        auto procSocketEntry = procSocketRegistry.get(procEntryPair4);
        ASSERT_EQ(procSocketEntry, nullptr);
    }

    {
        EXPECT_CALL(acl, addPermissionEntry)
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        auto procSocketEntry = procSocketRegistry.get(procEntryPair5);
        ASSERT_EQ(procSocketEntry, nullptr);
    }
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getrlimit fails with -1.**
///
/// **Test Steps**
///     #. Mock the psx's getrlimit method (for its first call) to set its fields as follows:
///         #. the rlim's current limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///         #. the rlim's maximum limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///
///     #. Expect that the CriticalError of the errorHandler is called.
///     #. Create a new ProcSocketRegistry based on the mocks expectations set above.
///
/// **Expected Result:**
///     #. The method fails so the object is not created.
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, GetrlimitFail)
{
    EXPECT_CALL(psxMock, getrlimit).WillOnce([](auto, auto rlim) {
        rlim->rlim_cur = PIPC_MAX_DAEMON_FILE_RLIMIT;
        return -1;
    });
    EXPECT_CALL(errorHandler, CriticalError).Times(1);

    // create a new ProcSocketRegistry based on the mocks expectations set above
    procSocketRegistryOptional.reset();
    procSocketRegistryOptional.emplace();
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setrlimit fails with -1.**
///
/// **Test Steps**
///     #. Mock the psx's getrlimit method (for its first call) to set its fields as follows:
///         #. the rlim's current limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///         #. the rlim's maximum limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///
///     #. Mock the psx's setrlimit method to do nothing (returning -1).
///     #. Expect that the CriticalError of the errorHandler is called.
///     #. Create a new ProcSocketRegistry based on the mocks expectations set above.
///
/// **Expected Result:**
///     #. The method fails so the object is not created.
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, SetrlimitFail)
{
    EXPECT_CALL(psxMock, getrlimit).WillOnce([](auto, auto rlim) {
        rlim->rlim_cur = PIPC_MAX_DAEMON_FILE_RLIMIT - 1;
        rlim->rlim_max = PIPC_MAX_DAEMON_FILE_RLIMIT - 1;
        return 0;
    });

    EXPECT_CALL(psxMock, setrlimit).WillOnce([](auto, auto) { return -1; });

    EXPECT_CALL(errorHandler, CriticalError).Times(1);

    // create a new ProcSocketRegistry based on the mocks expectations set above
    procSocketRegistryOptional.reset();
    procSocketRegistryOptional.emplace();
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test setrlimit with current value smaller.**
///
/// **Test Steps**
///     #. Mock the psx's getrlimit method (for its first call) to set its fields as follows:
///         #. the rlim's current limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///         #. the rlim's maximum limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT*
///
///     #. Mock the psx's setrlimit method to check the fields' values' above.
///     #. Create a new ProcSocketRegistry based on the mocks expectations set above.
///
/// **Expected Result:**
///     #. The object is created successfully.
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, SetrlimitCurrentIsSmaller)
{
    EXPECT_CALL(psxMock, getrlimit).WillOnce([](auto, auto rlim) {
        rlim->rlim_cur = PIPC_MAX_DAEMON_FILE_RLIMIT - 1;
        rlim->rlim_max = PIPC_MAX_DAEMON_FILE_RLIMIT;
        return 0;
    });

    EXPECT_CALL(psxMock, setrlimit).WillOnce([](auto, auto rlim) {
        EXPECT_EQ(rlim->rlim_cur, PIPC_MAX_DAEMON_FILE_RLIMIT);
        EXPECT_EQ(rlim->rlim_max, PIPC_MAX_DAEMON_FILE_RLIMIT);
        return 0;
    });

    // create a new ProcSocketRegistry based on the mocks expectations set above
    procSocketRegistryOptional.reset();
    procSocketRegistryOptional.emplace();
}

// clang-format off
/// @addtogroup ProcSocketRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test setrlimit with max value smaller.**
///
/// **Test Steps**
///     #. Mock the psx's getrlimit method (for its first call) to set its fields as follows:
///         #. the rlim's current limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///         #. the rlim's maximum limit set to *PIPC\_MAX\_DAEMON\_FILE\_RLIMIT \- 1*
///
///     #. Mock the psx's setrlimit method to check the fields' values' above.
///     #. Create a new ProcSocketRegistry based on the mocks expectations set above.
///
/// **Expected Result:**
///     #. The object is created successfully.
///
/// @endverbatim
// clang-format on
TEST_F(ProcSocketRegistry_UT, SetrlimitMaxIsSmaller)
{
    EXPECT_CALL(psxMock, getrlimit).WillOnce([](auto, auto rlim) {
        rlim->rlim_cur = PIPC_MAX_DAEMON_FILE_RLIMIT - 1;
        rlim->rlim_max = PIPC_MAX_DAEMON_FILE_RLIMIT - 1;
        return 0;
    });

    EXPECT_CALL(psxMock, setrlimit).WillOnce([](auto, auto rlim) {
        EXPECT_EQ(rlim->rlim_cur, PIPC_MAX_DAEMON_FILE_RLIMIT);
        EXPECT_EQ(rlim->rlim_max, PIPC_MAX_DAEMON_FILE_RLIMIT);
        return 0;
    });

    // create a new ProcSocketRegistry based on the mocks expectations set above
    procSocketRegistryOptional.reset();
    procSocketRegistryOptional.emplace();
}

} // namespace daemon_ut
} // namespace test
