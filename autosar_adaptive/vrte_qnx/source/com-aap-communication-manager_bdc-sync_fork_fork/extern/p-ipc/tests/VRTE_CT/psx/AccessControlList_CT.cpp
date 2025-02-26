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

#include <gmock/gmock-spec-builders.h>
#define POSIX_MOCK_ORGINAL_ABORT
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/psx/Psx_Acl.hpp"
#include "pipc/psx/AccessControlList.hpp"
#include "sys/mman.h"
#include "type_traits_utils.hpp"

#include <fcntl.h>
#include <gtest/gtest.h>
#include <string>
#include <unistd.h>

#ifdef __QNX__
#    define TESTFILE_PATH "/dev/shmem/TestFile.txt"
#else
#    define TESTFILE_PATH "/dev/shm/TestFile.txt"
#endif

using namespace ::testing;
using namespace pipc;
using Permission = utils::Permission;

namespace test
{
namespace psx_ut
{
/**
 * @brief Tests to check for functionality of posix ACLs & shared memory.
 *
 * @todo
 * Create TestFile.txt in a read-only folder.
 * We will need to create and delete the folder recursively properly.
 */
/// @defgroup CT_AccessControlList_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AccessControlList_CT
///     :id: TS_CT_ACCESS_CONTROL_LIST
///     :status: accepted
///     :tests: SWS_PIPC_SA_00001, SWS_PIPC_SA_00041, SWS_PIPC_SA_00060, SC_PIPC_PSX, PUB_ACCESS_CONTROL_LIST
///     :tags: test_req_based, test_interface, test_equi_class
///
///     **Test Design**
///
///         This component tests verify the public member functions of the AccessControlList class for adding write
///         and read permissions for different users, groups and other.
///
///      **Test techniques rationale:**
///         - **equivalence classes method** is applicable, partitions that are tested represent write and read permissions that are assigned to different users.
///         - **interface method** is applicable because we check the methods to add write and read permissions for psx components.
///         - **boundary testing method** is not applicable, no boundary testing in scope of this CT.
///         - **requirement based method** is applicable. The following requirements are traced SWS_PIPC_SA_00001, SWS_PIPC_SA_00041 and SWS_PIPC_SA_00060
///
///     **Extended Test Method Rational**
///         - inline void test::psx_ut::AccessControlList_CT::checkPermissions(const <error-type> &specificUserPermission)
///             - equivalence class testing method: is applicable, a partition represents each checked permission:
///                 - read-only
///                 - write-only
///                 - read-write
///                 - without permissions
///
///             - requirements testing: not applicable, no requirements checked for this function in this CT. They are checked in COM, in tests.
///             - interface testing: is applicable, tested functions to get permissions from a file
///
///         - ReturnCode addPermissionEntry(const acl_tag_t tag, const utils::Permission permission, const uid_t id = StandardId, const bool validateId = false) noexcept
///             - equivalence class testing method: is applicable, partitions that are tested represent different permissions that are assigned to different users:
///                 - write permission for user 1234
///                 - read permission for user 2345
///                 - no permissions for user 3456
///
///             - requirements testing: is applicable, the following requirements are traced SWS_PIPC_SA_00060 and SWS_PIPC_SA_00001
///             - interface testing: is applicable, tested the method which allows to add a new permission entry
///
///         - ReturnCode writePermissionsToFile()
///             - equivalence class testing method: not applicable, the only equi class for writePermissionToFile are the returnValues kOk and kNotOk. In this test just kOk is checked because this is required to the CT which has the goal that the permissions are correctly written to the file.
///             - requirements testing: is applicable, the following requirements are traced SWS_PIPC_SA_00041 and SWS_PIPC_SA_00001
///             - interface testing: is applicable, test the method for adding permissions to a file.
///
///         .. doxygengroup:: CT_AccessControlList_Test_Cases
///             :project: PIPC
/// @endverbatim

class AccessControlList_CT : public ::testing::Test
{
public:
    void SetUp() override
    {
        fd = open(TESTFILE_PATH, O_CREAT | O_RDWR, 0644);
        ASSERT_TRUE(fd > 0);
        pipc::psx::mock::MockPsx            = &psxMock;
        pipc::psx::mock::MockAcl            = &aclMock;
        pipc::psx::mock::posixMockActive    = false;
        pipc::psx::mock::posixAclMockActive = false;
    }

    void TearDown() override
    {
        close(fd);
        unlink(TESTFILE_PATH);
    }

    void checkPermissions(const std::string& specificUserPermission)
    {
        std::string stdUser  = "user::rw-";
        std::string stdGrp   = "group::r--";
        std::string stdOther = "other::r--";
        std::string mask     = "mask::rw-";

        passwd* userInfo = getpwuid(getuid());
        ASSERT_TRUE(userInfo != nullptr);
        std::string userPerm = std::string("user:") + userInfo->pw_name + ":" + specificUserPermission;

        std::string filePermissionAsString{FileAclToString(fd)};
        EXPECT_TRUE(filePermissionAsString.find(stdUser) != std::string::npos);
        EXPECT_TRUE(filePermissionAsString.find(stdGrp) != std::string::npos);
        EXPECT_TRUE(filePermissionAsString.find(stdOther) != std::string::npos);
        EXPECT_TRUE(filePermissionAsString.find(mask) != std::string::npos);
        EXPECT_TRUE(filePermissionAsString.find(userPerm) != std::string::npos);
    }

    /**
     * @brief Retrieve the ACL of a file descriptor and return it as string.
     *
     * @param fd The file descriptor of the file.
     * @return std::string The ACL as string.
     */
    static std::string FileAclToString(int fd)
    {
        acl_t acl = acl_get_fd(fd);
        char* tmp = acl_to_text(acl, nullptr);
        std::string ret{tmp};
        acl_free(tmp);
        acl_free(acl);
        return ret;
    }

    int fd{-1};
    /** @brief Posix mock objects */
    pipc::psx::mock::Mock_Psx psxMock;
    pipc::psx::mock::Mock_Acl aclMock;
};

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the public member functions for adding read/write files permissions**
///
/// **Test Steps**
///
///  #. Construct a new Access Control List object using a file descriptor
///  #. Add to entry list read/write permissions for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for other
///  #. Add to entry list read/write permissions for a specific user having a specific UID, running the process
///  #. Fetches the permission entry list and adds it to the file.
///  #. Check if  specific user having a specific UID has read/write permissions
///
/// **Expected Result: Read/write permissions are added to a specific user having a specific UID, running the process**
///
/// @endverbatim

TEST_F(AccessControlList_CT, RWPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    // /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite), getuid()),
              ReturnCode::kOk);

    // /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    checkPermissions("rw-");
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the public member functions for adding read-only files permissions**
///
/// **Test Steps**
///  #. Construct a new Access Control List object using a file descriptor
///  #. Add to entry list read/write permissions for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for other
///  #. Add to entry list read-only permissions for a specific user having a specific UID, running the process
///  #. Take the permission entry list and adds it to the file
///  #. Check if specific user with UID of the calling process has read-only permissions
///
/// **Expected Result: Read-only permissions are added to a specific user having a specific UID, running the process**
///
/// @endverbatim

TEST_F(AccessControlList_CT, ReadOnlyPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kRead, getuid()), ReturnCode::kOk);

    /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    checkPermissions("r--");
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the public member function for adding write-only files permissions**
///
/// **Test Steps**
///  #. Construct a new Access Control List object using a file descriptor
///  #. Add to entry list read/write permissions for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for other
///  #. Add to entry list write-only permissions for a specific user having a specific UID, running the process
///  #. Fetches the permission entry list and adds it to the file.
///  #. Check if specific user with UID of the calling process has write-only permissions
///
/// **Expected Result: Write-only permissions are added to a specific user having a specific UID, running the process**
///
/// @endverbatim

TEST_F(AccessControlList_CT, WriteOnlyPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kWrite, getuid()), ReturnCode::kOk);

    /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    checkPermissions("-w-");
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the public member function for adding no files permissions**
///
/// **Test Steps**
///  #. Construct a new Access Control List object using a file descriptor
///  #. Add to entry list read/write permissions for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for other
///  #. Fetches the permission entry list and adds it to the file.
///  #. Check if a specific user having a specific UID does not have any permissions
///
/// **Expected Result: Specific user having a specific UID does not have any permissions**
///
/// @endverbatim

TEST_F(AccessControlList_CT, NoPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kNone, getuid()), ReturnCode::kOk);

    /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    checkPermissions("---");
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct a new Access Control List object using a string and check the public member functions for
/// adding read/write permissions**
///
/// **Test Steps**
///  #. Construct a new Access Control List object using a string
///  #. Add to entry list read/write permissions for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permissions for other
///  #. Add to entry list read/write permissions for a specific user having a specific UID, running the process
///  #. Fetches the permission entry list and adds it to the file.
///  #. Check if specific user with UID of the calling process has read/write permissions
///
/// **Expected Result**
/// Specific user having a specific UID has read/write permissions
///
/// @endverbatim

TEST_F(AccessControlList_CT, CheckStringConstructor)
{
    psx::AccessControlList acl(pipc::utils::StringView{TESTFILE_PATH});
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite), getuid()),
              ReturnCode::kOk);

    /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    checkPermissions("rw-");
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the public member functions for adding different files permissions for different users**
///
/// **Test Steps**
///  #. Construct a new Access Control List object using a file descriptor
///  #. Add to entry list read/write permission for user with UID 0xFFFFFFFF
///  #. Add to entry list read-only permission for group with GID 0xFFFFFFFF
///  #. Add to entry list read-only permission for other
///  #. Add to entry list write-only permission for a specific user with UID 1234
///  #. Add to entry list read-only permission for a specific user with UID 2345
///  #. Add to entry list no permission for a specific user with UID 3456
///  #. Fetches the permission entry list and adds it to the file.
///  #. Check write-only permissions are set for a specific user with UID 1234
///  #. Check read-only permissions are set for a specific user with UID 2345
///  #. Check no permissions are set for a specific user with UID 3456
///
/// **Expected Result**
///
///  #. Specific user with UID 1234 will have write-only permissions
///  #. Specific user with UID 2345 will have read-only permissions
///  #. Specific user with UID 3456 will not have permissions
///
/// @endverbatim

TEST_F(AccessControlList_CT, CheckEffectivePermissions)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER_OBJ, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)),
              ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_OTHER, Permission::kRead), ReturnCode::kOk);

    /* Specific Permission */
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kWrite, 1234), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kRead, 2345), ReturnCode::kOk);
    EXPECT_EQ(acl.addPermissionEntry(ACL_USER, Permission::kNone, 3456), ReturnCode::kOk);

    /* Write to file */
    EXPECT_EQ(acl.writePermissionsToFile(), ReturnCode::kOk);

    /* Check file permissions */
    // Write-only for 1234
    {
        ASSERT_EQ(seteuid(1234), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_RDONLY);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_WRONLY);
        ASSERT_NE(fd, -1);
        close(fd);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
    // Read-only for 2345
    {
        ASSERT_EQ(seteuid(2345), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_RDONLY);
        ASSERT_NE(fd, -1);
        close(fd);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
    // None for 3456
    {
        ASSERT_EQ(seteuid(3456), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_RDONLY);
        ASSERT_EQ(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function signatures of the
/// class AccessControlList excluding constructors**
///
/// **Test Steps**
///  #. Check that the move constructor is marked with noexcept.
///  #. Check that the move assignment operator is marked with noexcept.
///  #. Check that setFd() is marked with noexcept.
///  #. Check that addPermissionEntry() is marked with noexcept.
///  #. Check that writePermissionsToFile() is marked with noexcept.
///  #. Check that resetPermissions() is marked with noexcept.
///
/// **Expected Result**
///
///  All public member function signatures are marked with noexcept excluding
///  constructors.
///
/// @endverbatim

TEST_F(AccessControlList_CT, noexceptPublicFunctions)
{
    using psx::AccessControlList;

    EXPECT_TRUE(noexcept(AccessControlList(std::declval<AccessControlList&&>())));
    EXPECT_TRUE(noexcept(std::declval<AccessControlList>().operator=(std::declval<AccessControlList&&>())));
    EXPECT_TRUE(noexcept(std::declval<AccessControlList>().setFd(std::declval<int32_t>())));
    EXPECT_TRUE(noexcept(std::declval<AccessControlList>().addPermissionEntry(std::declval<acl_tag_t>(),
                                                                              std::declval<utils::Permission>(),
                                                                              std::declval<uid_t>(),
                                                                              std::declval<bool>())));
    EXPECT_TRUE(noexcept(std::declval<AccessControlList>().writePermissionsToFile()));
    EXPECT_TRUE(noexcept(std::declval<AccessControlList>().resetPermissions()));
}

/// @addtogroup CT_AccessControlList_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the public member function return type**
///
/// **Test Steps**
///  #. Check that addPermissionEntry() has return type ReturnCode.
///  #. Check that writePermissionsToFile() has return type ReturnCode.
///
/// **Expected Result**
///  All public member functions have ReturnCode as return type.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00001]}
/// @}

TEST_F(AccessControlList_CT, returnTypePublicFunctions)
{
    using psx::AccessControlList;

    EXPECT_TRUE((std::is_same<function_traits<decltype(&AccessControlList::addPermissionEntry)>::return_type,
                              ::pipc::ReturnCode>::value));
    EXPECT_TRUE((std::is_same<function_traits<decltype(&AccessControlList::writePermissionsToFile)>::return_type,
                              ::pipc::ReturnCode>::value));
}

struct PsxErrorTestData
{
    int returnedErrnoValue_;
    pipc::ReturnCode expectedReturnCode_;
};

class AddPermissionEntryTranslationPosixErrorReturnCode : public AccessControlList_CT,
                                                          public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(AddPermissionEntryCheckPosixErrorReturnCodeTranslation,
                         AddPermissionEntryTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correctly translated to ReturnCode, in the addPermissionEntry
/// function**
///
/// **Test Steps**
///
///     1. Activate POSIX-mock-interface.
///     2. Set the error (errno) value, which returned by POSIX.
///     3. Prepare mocked POSIX-function-calls to come in error state.
///     4. Call the addPermissionEntry-function.
///     5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///     1. Check if the expected ReturnCode given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(AddPermissionEntryTranslationPosixErrorReturnCode, AddPermissionEntryCheckPosixErrorReturnCodeTranslation)
{
    psx::AccessControlList acl(fd);
    acl_tag_t tag = ACL_USER;

    const auto& returnedErrnoValue = GetParam().returnedErrnoValue_;
    const auto& expectedReturnCode = GetParam().expectedReturnCode_;

    pipc::psx::mock::posixMockActive = true;
    pipc::psx::errno_val             = returnedErrnoValue;

    EXPECT_CALL(psxMock, getpwuid).WillOnce(Return(nullptr));

    EXPECT_EQ(acl.addPermissionEntry(tag, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite), getuid(), true),
              expectedReturnCode);
    pipc::psx::mock::posixMockActive = false;
}

class WritePermissionsToFileTranslationPosixErrorReturnCode : public AccessControlList_CT,
                                                              public ::testing::WithParamInterface<PsxErrorTestData>
{
};

INSTANTIATE_TEST_SUITE_P(WritePermissionsToFileCheckPosixErrorReturnCodeTranslation,
                         WritePermissionsToFileTranslationPosixErrorReturnCode,
                         ::testing::Values(PsxErrorTestData{EACCES, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{EPERM, pipc::ReturnCode::kPermissionDenied},
                                           PsxErrorTestData{ECONNREFUSED, pipc::ReturnCode::kNotAvailable},
                                           PsxErrorTestData{EINVAL, pipc::ReturnCode::kInvalidInput},
                                           PsxErrorTestData{EEXIST, pipc::ReturnCode::kExists},
                                           PsxErrorTestData{ENOENT, pipc::ReturnCode::kNoSuchFileOrDirectory},
                                           PsxErrorTestData{EMFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENFILE, pipc::ReturnCode::kTooManyOpenFiles},
                                           PsxErrorTestData{ENOMEM, pipc::ReturnCode::kOutOfMemory},
                                           PsxErrorTestData{EBADF, pipc::ReturnCode::kBadFileDescriptor},
                                           PsxErrorTestData{ESRCH, pipc::ReturnCode::kNoSuchProcess},
                                           PsxErrorTestData{EPIPE, pipc::ReturnCode::kGeneralError},
                                           PsxErrorTestData{EDOM, pipc::ReturnCode::kGeneralError}));

/// @addtogroup CT_AccessControlList_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the returned error-value (errno) correctly translated to ReturnCode, in the
/// writePermissionsToFile function**
///
/// **Test Steps**
///
///     1. Activate POSIX-mock-interface.
///     2. Set the error (errno) value, which returned by POSIX.
///     3. Prepare mocked POSIX-function-calls to come in error state.
///     4. Call the writePermissionsToFile-function.
///     5. Deactivate POSIX-mock-interface.
///
/// **Expected Result**
///
///     1. Check if the expected ReturnCode given back.
///
/// @endverbatim
/// @ID{[SWS_PIPC_SA_00007, SWS_PIPC_SA_00008]}
TEST_P(WritePermissionsToFileTranslationPosixErrorReturnCode, WritePermissionsToFileCheckPosixErrorReturnCodeTranslation)
{
    psx::AccessControlList acl(fd);

    const auto& returnedErrnoValue = GetParam().returnedErrnoValue_;
    const auto& expectedReturnCode = GetParam().expectedReturnCode_;

    pipc::psx::mock::posixAclMockActive = true;
    pipc::psx::mock::posixMockActive    = true;
    pipc::psx::errno_val                = returnedErrnoValue;

    EXPECT_CALL(aclMock, acl_init).WillOnce(Return(nullptr));
    EXPECT_CALL(aclMock, acl_create_entry).WillOnce(Return(-1));
    EXPECT_CALL(aclMock, acl_free).WillOnce(Return(0));

    EXPECT_EQ(acl.writePermissionsToFile(), expectedReturnCode);
    pipc::psx::mock::posixAclMockActive = false;
    pipc::psx::mock::posixMockActive    = false;
}

} // namespace psx_ut
} // namespace test
