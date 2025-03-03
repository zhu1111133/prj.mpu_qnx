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

// mockins
#define POSIX_ACL_UT
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/psx/Psx_Acl.hpp"

// Unit Under Test
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "pipc/Config.hpp"

#define private public
#define protected public
#include "pipc/psx/AccessControlList.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using Permission = utils::Permission;

namespace test
{
namespace psx_acl_ut
{
// clang-format off
/// @defgroup AccessControlList_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AccessControlList_UT
///     :id: TS_UT_AccessControlList
///     :status: accepted
///     :tests: SWS_PIPC_SA_00006, SWS_PIPC_SA_00041, SWS_PIPC_SA_00042, SWS_PIPC_SA_00060, SWS_PIPC_SA_00061, SWS_PIPC_SA_00065
///     :tags: test_interface, test_req_based, test_equi_class, test_boundary
///
///     - AccessControlList(const int32_t fileDescriptor) : fileDescriptor_(fileDescriptor)
///         - equivalence classes testing: not applicable, only one *valid* value used
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, this is the constructor of the AccessControlList class and it is tested
///
///     - AccessControlList(utils::StringView filePath) : filePath_(filePath)
///         - equivalence classes testing: not applicable, only one *valid* value used
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, this is the constructor of the AccessControlList class and it is tested
///
///     - AccessControlList(AccessControlList&& other) noexcept
///         - equivalence classes testing: not applicable, moving objects of the same type
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, this is the move constructor of the AccessControlList class and it is tested
///
///     - AccessControlList& operator=(AccessControlList&& other) noexcept
///         - equivalence classes testing: applicable, moved another object and moved self object
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, this is the move equal operator of the AccessControlList class and it is tested
///
///     - void pipc::psx::AccessControlList::setFd(int32_t fileDescriptor) noexcept
///         - equivalence classes testing: not applicable, only one *valid* value used
///         - boundary testing: boundary testing is not in scope of this function
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, *setFd* is a public function of the AccessControlList class and it is tested
///
///     - ReturnCode pipc::psx::AccessControlList::addPermissionEntry(const acl_tag_t tag, const utils::Permission permission, const uid_t id = StandardId, const bool validateId = false) noexcept
///         - equivalence classes testing: applicable, added permissions entries for ACL_USER, ACL_GROUP and ACL_UNDEFINED_TAG
///         - boundary testing: applicable, added PIPC_MAX_PERMISSION_ENTRIES (68) then tried to add one more entry to overflow entriesCounter
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, *addPermissionEntry* is a public function of the AccessControlList class and it is tested
///
///     - ReturnCode pipc::psx::AccessControlList::writePermissionsToFile() noexcept
///         - equivalence classes testing: applicable, tried writing permissions to file for ACL_GROUP and ACL_USER
///         - boundary testing: applicable, following cases were tested
///             - invalid acl_create_entry
///             - invalid acl_set_tag_type
///             - invalid acl_get_permset
///             - invalid acl_add_perm
///             - invalid acl_set_qualifier
///             - invalid acl_valid
///             - invalid acl_set_fd
///             - invalid acl_set_file
///
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, *writePermissionsToFile* is a public function of the AccessControlList class and it is tested
///
///     - Deleted copy constructor and assigned operator
///         - equivalence classes testing: not applicable
///         - boundary testing: not applicable
///         - requirement based testing: applicable, requirements are present
///         - interface testing: applicable, deleted *copy* *constructor* and *assignment* *operator* are public functions of the AccessControlList class and it is tested
///
///     .. doxygengroup:: AccessControlList_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class AccessControlList_UT : public ::testing::Test
{
public:
    AccessControlList_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
        pipc::psx::mock::MockAcl = &aclMock;
    }
    pipc::psx::mock::Mock_Psx psxMock;
    pipc::psx::mock::Mock_Acl aclMock;

    utils::FixedString<16> filePath{"some_path"};
    psx::AccessControlList acl{9};
};

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Constructors**
///
/// **Test Steps**
///     #. Declare and initialise AccessControlList *fdConstructor* object with file descriptor set to 9
///     #. Check that the file descriptor value is 9
///     #. Declare and initialise AccessControlList *stringConstructor* object with filePath set to \"some_path\"
///     #. Check that the file descriptor value is \-1
///     #. Check that the file path is the expected one \"some_path\"
///     #. Declare and initialize AccessControlList *fdConstructorMove* with *std::move(stringConstructor)* as parameter
///     #. Check that the file descriptor for *fdConstructorMove* and *stringConstructor* value is \-1
///     #. Check that the file path is the expected one \"some_path\"
///     #. Do fdConstructor = std::move(fdConstructorMove) directly
///     #. Check that the file descriptor for *fdConstructor* value is \-1
///     #. Check that the file path is the expected one \"some_path\"
///     #. Do fdConstructor = std::move(fdConstructor) directly
///     #. Check that the *fdConstructor* file descriptor is set to \-1
///     #. Check that the file path is the expected one \"some_path\"
///
/// **Expected Result**
///     #. The constructor and move constructor behave as expected
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, Constructors)
{
    psx::AccessControlList fdConstructor(9);
    EXPECT_EQ(fdConstructor.fileDescriptor_, 9);
    psx::AccessControlList stringConstructor(pipc::utils::StringView{filePath.data()});
    EXPECT_EQ(stringConstructor.fileDescriptor_, -1);
    EXPECT_EQ(stringConstructor.filePath_, filePath);

    // Move constructors
    psx::AccessControlList fdConstructorMove(std::move(stringConstructor));
    EXPECT_EQ(stringConstructor.fileDescriptor_, -1);
    EXPECT_EQ(fdConstructorMove.fileDescriptor_, -1);
    EXPECT_EQ(fdConstructorMove.filePath_, filePath);

    // Move equal operator
    fdConstructor = std::move(fdConstructorMove);
    EXPECT_EQ(fdConstructor.fileDescriptor_, -1);
    EXPECT_EQ(fdConstructor.filePath_, filePath);

    // Move equal operator(move self)
    fdConstructor = std::move(fdConstructor);
    EXPECT_EQ(fdConstructor.fileDescriptor_, -1);
    EXPECT_EQ(fdConstructor.filePath_, filePath);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test setFd**
///
/// **Test Steps**
///     #. Expect that the acl file descriptor that was initialised in the constructor of the UT is still set to 9
///     #. Set file descriptor for acl to 32
///     #. Expect that the acl file descriptor is 32
///
/// **Expected Result**
///     #. setFd works as intended
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, setFd)
{
    EXPECT_EQ(acl.fileDescriptor_, 9);
    acl.setFd(32);
    EXPECT_EQ(acl.fileDescriptor_, 32);
}

// clang-format off
/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test add permission entry**
///
/// **Test Steps**
///     #. Add Read permission for user with uId 1000, expect the return code is kOk (permission was added successfully)
///     #. Add ReadWrite permission for user with uId 1000, expect the return code is kOk
///     #. Add Write permission for user with uId 1000, expect the return code is kPermissionAlreadyAdded
///     #. Add Read permission for user with standardId (invalid id) and validateId set to true, expect the return code is kInvalidInput
///     #. Add Read permission for group with standardId (invalid id) and validateId set to true, expect the return code is kInvalidInput
///     #. Mock getpwuid() to return nullptr and errno EPERM (permission denied)
///     #. Add Read permission for user with uId 1001, expect the return code is kPermissionDenied
///     #. Mock getpwuid() to return nullptr
///     #. Add Read permission for user with uId 1001, expect the return code is kInvalidInput
///     #. Mock getgrgid() to return nullptr and errno EPERM
///     #. Add Read permission for group with gId 1002, expect the return code is kPermissionDenied
///     #. Mock getgrgid() to return nullptr
///     #. Add Read permission for group with gId 1002, expect the return code is kInvalidInput
///     #. Declare psx::mock::passwd uidpasswd
///     #. Mock getpwuid() to return uidpasswd
///     #. Add Write permission for user with uId 1003, expect the return code is kOk
///     #. Declare psx::mock::gidgroup
///     #. Mock getpwuid() to return gidgroup
///     #. Add ReadWrite permission for group with gId 1004, expect the return code is kOk
///     #. Add Read permission for acl undefined tag, with id 1000, expect the return code is kOk
///     #. Assert that only 4 valid entries were added to acl
///     #. Check that the 4 entries have the correct values, with return codes as described above
///     #. Reset all permission and assert that acl entriesCounter is 0
///     #. Add PIPC_MAX_PERMISSION_ENTRIES (68) entries with Read permission to fill the entries to maximum capacity, check that entries were added successfully
///     #. Try to add one more entry, expect the return code is kPermissionArrayOverflow
///
/// **Expected Result**
///     #. addPermissionEntry() works as intended, described above in test steps
///
/// @endverbatim
// clang-format on
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, addPermissionEntry)
{
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, 1000), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kWrite, 1000), ReturnCode::kPermissionAlreadyAdded);
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, psx::AccessControlList::StandardId, true),
              ReturnCode::kInvalidInput);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP, utils::Permission::kRead, psx::AccessControlList::StandardId, true),
              ReturnCode::kInvalidInput);

    EXPECT_CALL(psxMock, getpwuid).WillOnce([](auto) {
        pipc::psx::errno_val = EPERM;
        return nullptr;
    });
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, 1001, true), ReturnCode::kPermissionDenied);

    pipc::psx::errno_val = 0;
    EXPECT_CALL(psxMock, getpwuid).WillOnce([](auto) { return nullptr; });
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, 1001, true), ReturnCode::kInvalidInput);

    EXPECT_CALL(psxMock, getgrgid).WillOnce([](auto) {
        pipc::psx::errno_val = EPERM;
        return nullptr;
    });
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP, utils::Permission::kRead, 1002, true), ReturnCode::kPermissionDenied);

    pipc::psx::errno_val = 0;
    EXPECT_CALL(psxMock, getgrgid).WillOnce([](auto) { return nullptr; });
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP, utils::Permission::kRead, 1002, true), ReturnCode::kInvalidInput);

    psx::mock::passwd uidpasswd;
    EXPECT_CALL(psxMock, getpwuid).WillOnce([&](auto) { return &uidpasswd; });
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kWrite, 1003, true), ReturnCode::kOk);

    psx::mock::group gidgroup;
    EXPECT_CALL(psxMock, getgrgid).WillOnce([&](auto) { return &gidgroup; });
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1004, true), ReturnCode::kOk);

    EXPECT_EQ(acl.addPermissionEntry(ACL_UNDEFINED_TAG, utils::Permission::kRead, 1000, true), ReturnCode::kOk);

    ASSERT_EQ(acl.entriesCounter_, 4);
    ASSERT_EQ(acl.permissions_.at(0).id, 1000);
    ASSERT_EQ(acl.permissions_.at(0).permission, utils::Permission::kReadWrite);
    ASSERT_EQ(acl.permissions_.at(0).tag, ACL_USER);
    ASSERT_EQ(acl.permissions_.at(1).id, 1003);
    ASSERT_EQ(acl.permissions_.at(1).permission, utils::Permission::kWrite);
    ASSERT_EQ(acl.permissions_.at(1).tag, ACL_USER);
    ASSERT_EQ(acl.permissions_.at(2).id, 1004);
    ASSERT_EQ(acl.permissions_.at(2).permission, utils::Permission::kReadWrite);
    ASSERT_EQ(acl.permissions_.at(2).tag, ACL_GROUP);
    ASSERT_EQ(acl.permissions_.at(3).id, 1000);
    ASSERT_EQ(acl.permissions_.at(3).permission, utils::Permission::kRead);
    ASSERT_EQ(acl.permissions_.at(3).tag, ACL_UNDEFINED_TAG);

    acl.resetPermissions();
    ASSERT_EQ(acl.entriesCounter_, 0U);

    // check if error code is returned when array enters overflow (PIPC_MAX_PERMISSION_ENTRIES == 68)
    for (auto entry = 0U; entry < PIPC_MAX_PERMISSION_ENTRIES; ++entry)
    {
        auto ret = acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, entry);
        EXPECT_EQ(ret, ReturnCode::kOk);
    }
    ASSERT_EQ(acl.addPermissionEntry(ACL_USER, utils::Permission::kRead, 1000), ReturnCode::kPermissionArrayOverflow);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file and addAclEntry fail**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. acl_create_entry fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to return \-1 and errno EPERM
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. acl_set_tag_type fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to return 0
///         #. Mock acl_set_tag_type to return \-1 and errno EPERM
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. acl_get_permset fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to return 0
///         #. Mock acl_set_tag_type to return 0
///         #. Mock acl_get_permset to return \-1 and errno EPERM
///         #. Call acl.WritePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. acl_add_perm fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to return 0
///         #. Mock acl_set_tag_type to return 0
///         #. Mock acl_get_permset to return 0
///         #. Mock acl_add_perm to return \-1 and errno EPERM
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. acl_add_perm fail return 0 first time, return \-1 and errno EPERM second time
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to return 0
///         #. Mock acl_set_tag_type to return 0
///         #. Mock acl_get_permset to return 0
///         #. Mock acl_add_perm to return 0 first time and return \-1 and errno EPERM second time
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. ACL_USER fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to repeatedly return 0
///         #. Mock acl_set_tag_type to repeatedly return 0
///         #. Mock acl_get_permset to repeatedly return 0
///         #. Mock acl_add_perm to repeatedly return 0
///         #. Mock acl_set_qualifier to return \-1 and errno EPERM
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
///     #. ACL_GROUP fail
///         #. Mock acl_init(3) to return *acl_t*
///         #. Mock acl_create_entry to repeatedly return 0
///         #. Mock acl_set_tag_type to repeatedly return 0
///         #. Mock acl_get_permset to repeatedly return 0
///         #. Mock acl_add_perm to repeatedly return 0
///         #. Mock acl_set_qualifier to return 0 first time and return \-1 and errno EPERM second time
///         #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
/// **Expected Result**
///     #. Test passes and writePermissionsToFile() works as intended, described in test steps above
///
/// @endverbatim
TEST_F(AccessControlList_UT, writePermissionsToFile_addAclEntryFail)
{
    acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);
    acl_t acl_t;
    // acl_create_entry fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        EXPECT_CALL(aclMock, acl_create_entry).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // acl_set_tag_type fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        EXPECT_CALL(aclMock, acl_create_entry).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // acl_get_permset fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        EXPECT_CALL(aclMock, acl_create_entry).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_get_permset).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // acl_add_perm fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        EXPECT_CALL(aclMock, acl_create_entry).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_get_permset).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_add_perm).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // acl_add_perm fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        EXPECT_CALL(aclMock, acl_create_entry).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_get_permset).WillOnce(Return(0));
        EXPECT_CALL(aclMock, acl_add_perm).WillOnce([](auto, auto) { return 0; }).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // ACL_USER fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        // ACL_MASK + ACL_USER
        EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_set_qualifier).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
    // ACL_GROUP fail
    {
        EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
        // ACL_MASK + ACL_USER + ACL_GROUP
        EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
        EXPECT_CALL(aclMock, acl_set_qualifier).WillOnce(Return(0)).WillOnce([](auto, auto) {
            pipc::psx::errno_val = EPERM;
            return -1;
        });
        EXPECT_CALL(aclMock, acl_free).Times(1);
        EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
    }
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file, acl valid fail**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. Mock acl_init(3) to return *acl_t*
///     #. Mock acl_create_entry to repeatedly return 0
///     #. Mock acl_set_tag_type to repeatedly return 0
///     #. Mock acl_get_permset to repeatedly return 0
///     #. Mock acl_add_perm to repeatedly return 0
///     #. Mock acl_set_qualifier to repeatedly return 0
///     #. Mock acl_valid to return \-1 and errno EPERM
///     #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
/// **Expected Result:**
///     #. Test passes and writePermissionsToFile() works as intended, described above in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, writePermissionsToFile_acl_validFail)
{
    acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);

    acl_t acl_t;
    EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
    EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_qualifier).WillRepeatedly(Return(0));

    EXPECT_CALL(aclMock, acl_valid).WillOnce([](auto) {
        pipc::psx::errno_val = EPERM;
        return -1;
    });
    EXPECT_CALL(aclMock, acl_free).Times(1);
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file, acl set fd fail**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. Mock acl_init(3) to return *acl_t*
///     #. Mock acl_create_entry to repeatedly return 0
///     #. Mock acl_set_tag_type to repeatedly return 0
///     #. Mock acl_get_permset to repeatedly return 0
///     #. Mock acl_add_perm to repeatedly return 0
///     #. Mock acl_set_qualifier to repeatedly return 0
///     #. Mock acl_valid to return 0
///     #. Mock acl_set_fd to return \-1 and errno EPERM
///     #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
/// **Expected Result:**
///     #. Test passes and writePermissionsToFile() works as intended, described above in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, writePermissionsToFile_acl_set_fdFail)
{
    acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);

    acl_t acl_t;
    EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
    EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_qualifier).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_valid).WillOnce(Return(0));

    EXPECT_CALL(aclMock, acl_set_fd).WillOnce([](auto, auto) {
        pipc::psx::errno_val = EPERM;
        return -1;
    });
    EXPECT_CALL(aclMock, acl_free).Times(1);
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file, acl set file fail**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. Mock acl_init(3) to return *acl_t*
///     #. Mock acl_create_entry to repeatedly return 0
///     #. Mock acl_set_tag_type to repeatedly return 0
///     #. Mock acl_get_permset to repeatedly return 0
///     #. Mock acl_add_perm to repeatedly return 0
///     #. Mock acl_set_qualifier to repeatedly return 0
///     #. Mock acl_valid to return 0
///     #. Mock acl_set_file to return \-1 and errno EPERM
///     #. Call acl.writePermissionsToFile(), expect the return code is kPermissionDenied
///
/// **Expected Result:**
///     #. Test passes and writePermissionsToFile() works as intended, described above in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, writePermissionsToFile_acl_set_fileFail)
{
    acl.fileDescriptor_ = -1;
    acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);

    acl_t acl_t;
    EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
    EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_qualifier).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_valid).WillOnce(Return(0));

    EXPECT_CALL(aclMock, acl_set_file).WillOnce([](auto, auto, auto) {
        pipc::psx::errno_val = EPERM;
        return -1;
    });
    EXPECT_CALL(aclMock, acl_free).Times(1);
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kPermissionDenied);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file, acl set fd ok**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. Mock acl_init(3) to return *acl_t*
///     #. Mock acl_create_entry to repeatedly return 0
///     #. Mock acl_set_tag_type to repeatedly return 0
///     #. Mock acl_get_permset to repeatedly return 0
///     #. Mock acl_add_perm to repeatedly return 0
///     #. Mock acl_set_qualifier to repeatedly return 0
///     #. Mock acl_valid to return 0
///     #. Mock acl_set_fd to return 0
///     #. Call acl.writePermissionsToFile(), expect the return code is kOk
///
/// **Expected Result:**
///     #. Test passes and writePermissionsToFile() works as intended, described above in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, writePermissionsToFile_acl_set_fdOk)
{
    acl.addPermissionEntry(ACL_USER, utils::Permission::kNone, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);

    acl_t acl_t;
    EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
    EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_qualifier).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_valid).WillOnce(Return(0));

    EXPECT_CALL(aclMock, acl_set_fd).WillOnce(Return(0));
    EXPECT_CALL(aclMock, acl_free).Times(1);
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write permissions to file, acl set file ok**
///
/// **Test Steps**
///     #. Add ReadWrite permission for user with uId 1000
///     #. Add ReadWrite permission for group with gId 1001
///     #. Declare acl_t *acl_t*
///     #. Mock acl_init(3) to return *acl_t*
///     #. Mock acl_create_entry to repeatedly return 0
///     #. Mock acl_set_tag_type to repeatedly return 0
///     #. Mock acl_get_permset to repeatedly return 0
///     #. Mock acl_add_perm to repeatedly return 0
///     #. Mock acl_set_qualifier to repeatedly return 0
///     #. Mock acl_valid to return 0
///     #. Mock acl_set_file to return 0
///     #. Call acl.writePermissionsToFile(), expect the return code is kOk
///
/// **Expected Result:**
///     #. Test passes and writePermissionsToFile() works as intended, described above in test steps
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00006]}
TEST_F(AccessControlList_UT, writePermissionsToFile_acl_set_fileOk)
{
    acl.fileDescriptor_ = -1;
    acl.addPermissionEntry(ACL_USER, utils::Permission::kReadWrite, 1000);
    acl.addPermissionEntry(ACL_GROUP, utils::Permission::kReadWrite, 1001);

    acl_t acl_t;
    EXPECT_CALL(aclMock, acl_init(3)).WillOnce([&](auto) { return acl_t; });
    EXPECT_CALL(aclMock, acl_create_entry).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_tag_type).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_get_permset).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_add_perm).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_set_qualifier).WillRepeatedly(Return(0));
    EXPECT_CALL(aclMock, acl_valid).WillOnce(Return(0));

    EXPECT_CALL(aclMock, acl_set_file).WillOnce(Return(0));
    EXPECT_CALL(aclMock, acl_free).Times(1);
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);
}

/// @addtogroup AccessControlList_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deleted copy operations**
///
/// **Test Steps**
///     #. Assert that the object of type AccessControlList is not copy assignable.
///     #. Assert that the object of type AccessControlList is not copy constructible.
///
/// **Expected Result**
///     #. AccessControlList is not copy assignable/constructible.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00065]}
TEST_F(AccessControlList_UT, copyOperations)
{
    ASSERT_FALSE(std::is_copy_assignable<psx::AccessControlList>::value);
    ASSERT_FALSE(std::is_copy_constructible<psx::AccessControlList>::value);
}
} // namespace psx_acl_ut
} // namespace test
