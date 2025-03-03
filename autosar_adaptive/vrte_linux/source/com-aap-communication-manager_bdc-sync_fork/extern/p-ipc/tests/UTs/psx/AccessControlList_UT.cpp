#include "pipc/psx/AccessControlList.hpp"
#include "sys/mman.h"

#include <fcntl.h>
#include <gtest/gtest.h>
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
class AccessControlList_UT : public ::testing::Test
{
public:
    void SetUp() override
    {
        fd = open(filePath.c_str(), O_CREAT | O_RDWR, 0644);
        ASSERT_TRUE(fd > 0);
    }

    void TearDown() override
    {
        close(fd);
        unlink(filePath.c_str());
    }

    void checkPermissions(const utils::String& specificUserPermission)
    {
        utils::String stdUser  = "user::rw-";
        utils::String stdGrp   = "group::r--";
        utils::String stdOther = "other::r--";
        utils::String mask     = "mask::rw-";

        passwd* userInfo = getpwuid(getuid());
        ASSERT_TRUE(userInfo != nullptr);
        utils::String userPerm = utils::String("user:") + userInfo->pw_name + ":" + specificUserPermission;

        utils::String filePermissionAsString{FileAclToString(fd)};
        EXPECT_TRUE(filePermissionAsString.find(stdUser) != utils::String::npos);
        EXPECT_TRUE(filePermissionAsString.find(stdGrp) != utils::String::npos);
        EXPECT_TRUE(filePermissionAsString.find(stdOther) != utils::String::npos);
        EXPECT_TRUE(filePermissionAsString.find(mask) != utils::String::npos);
        EXPECT_TRUE(filePermissionAsString.find(userPerm) != utils::String::npos);
    }

    /**
     * @brief Retrieve the ACL of a file descriptor and return it as string.
     *
     * @param fd The file descriptor of the file.
     * @return utils::String The ACL as string.
     */
    static utils::String FileAclToString(int fd)
    {
        acl_t acl = acl_get_fd(fd);
        char* tmp = acl_to_text(acl, nullptr);
        utils::String ret{tmp};
        acl_free(tmp);
        acl_free(acl);
        return ret;
    }

    int fd{-1};
    utils::String filePath{TESTFILE_PATH};
};

TEST_F(AccessControlList_UT, RWPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead));

    // /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, getuid()));

    // /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    checkPermissions("rw-");
}

TEST_F(AccessControlList_UT, ReadOnlyPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead));

    /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kRead, getuid()));

    /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    checkPermissions("r--");
}

TEST_F(AccessControlList_UT, WriteOnlyPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead));

    /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kWrite, getuid()));

    /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    checkPermissions("-w-");
}

TEST_F(AccessControlList_UT, NoPermission)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead));

    /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kNone, getuid()));

    /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    checkPermissions("---");
}

TEST_F(AccessControlList_UT, CheckStringConstructor)
{
    psx::AccessControlList acl(filePath);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead));

    /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, getuid()));

    /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    checkPermissions("rw-");
}
TEST_F(AccessControlList_UT, CheckEffectivePermissions)
{
    psx::AccessControlList acl(fd);
    /* Standard Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kRead));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kRead | Permission::kWrite));

    /* Specific Permission */
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kWrite, 1234));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kRead, 2345));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kNone, 3456));

    /* Write to file */
    EXPECT_TRUE(acl.writePermissionsToFile());

    /* Check file permissions */
    // Write-only for 1234
    {
        ASSERT_EQ(seteuid(1234), 0);
        auto fd = open(filePath.c_str(), O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(filePath.c_str(), O_RDONLY);
        ASSERT_EQ(fd, -1);
        fd = open(filePath.c_str(), O_WRONLY);
        ASSERT_NE(fd, -1);
        close(fd);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
    // Read-only for 2345
    {
        ASSERT_EQ(seteuid(2345), 0);
        auto fd = open(filePath.c_str(), O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(filePath.c_str(), O_RDONLY);
        ASSERT_NE(fd, -1);
        close(fd);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
    // None for 3456
    {
        ASSERT_EQ(seteuid(3456), 0);
        auto fd = open(filePath.c_str(), O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(filePath.c_str(), O_RDONLY);
        ASSERT_EQ(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
}
} // namespace psx_ut
} // namespace test
