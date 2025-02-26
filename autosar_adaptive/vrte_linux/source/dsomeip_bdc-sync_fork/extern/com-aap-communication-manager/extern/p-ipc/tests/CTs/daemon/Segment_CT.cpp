#include "pipc/daemon/Segment.hpp"

#include <gtest/gtest.h>
#include <iostream>

using namespace daemon;
using namespace utils;
using namespace ::testing;

#ifdef __QNX__
#    define TESTFILE_PATH "/dev/shmem/TestFile.txt"
#else
#    define TESTFILE_PATH "/dev/shm/TestFile.txt"
#endif

/**
 * @brief Basic function test.
 */
class Segment_UT : public ::testing::Test
{
public:
    Segment_UT()
    {
        // Remove the test file, if present
        auto ret = unlink(TESTFILE_PATH);
        EXPECT_TRUE((ret == 0) || (errno == ENOENT));
        EXPECT_TRUE(segment.create(TESTFILE_PATH, 420));
        EXPECT_TRUE(segment.hasValue());
    }

    /** @brief Unit Under Test. */
    Segment segment;
};

/**
 * @test Check correct configuration of access permissions.
 */
TEST_F(Segment_UT, AccessPermission)
{
    // Allow UID 42 R/W access and UID 43 R-only access
    segment.addPermissionEntry(42, Permission::kRead | Permission::kWrite);
    segment.addPermissionEntry(43, Permission::kRead);

    // Check permissions for UID 42
    {
        ASSERT_EQ(seteuid(42), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_NE(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
    // Check permissions for UID 43
    {
        ASSERT_EQ(seteuid(43), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_RDONLY);
        ASSERT_NE(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }

    // Upgrade UID 43 with write access and check it
    segment.addPermissionEntry(43, Permission::kWrite);
    {
        ASSERT_EQ(seteuid(43), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_NE(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }

    // Make sure other UIDs don't have access
    {
        ASSERT_EQ(seteuid(44), 0);
        auto fd = open(TESTFILE_PATH, O_RDWR);
        ASSERT_EQ(fd, -1);
        fd = open(TESTFILE_PATH, O_RDONLY);
        ASSERT_EQ(fd, -1);
        ASSERT_EQ(seteuid(getuid()), 0);
    }

}
