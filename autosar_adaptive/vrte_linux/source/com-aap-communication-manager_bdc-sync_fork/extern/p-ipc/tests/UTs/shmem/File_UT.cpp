/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// mockins
#include "mockins/pipc/psx/Psx.hpp"

// File under test
#define private public
#include "pipc/shmem/File.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ut
{
/**
 * @brief Basic function test.
 */
class File_UT : public ::testing::Test
{
public:
    File_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    /**
     * @brief posix Mock
     *
     * Note: the Mock must be declared before the File, because on File destruction the Mock must still be available.
     */
    pipc::psx::mock::Mock_Psx psxMock;

    /** @brief Unit Under Test. */
    File file;
};

/**
 * @test Test close Ok.
 */
TEST_F(File_UT, closeOk)
{
    EXPECT_CALL(psxMock, close).WillOnce(Return(0));
    EXPECT_TRUE(file.close());
}

/**
 * @test Test close NOk.
 */
TEST_F(File_UT, closeNOk)
{
    EXPECT_CALL(psxMock, close).WillOnce(Return(-1));
    EXPECT_FALSE(file.close());
}

/**
 * @test Test unlink Ok.
 */
TEST_F(File_UT, unlinkOk)
{
    EXPECT_CALL(psxMock, unlink).WillOnce(Return(0));
    EXPECT_TRUE(file.unlink());
}

/**
 * @test Test unlink NOk.
 */
TEST_F(File_UT, unlinkNOk)
{
    EXPECT_CALL(psxMock, unlink).WillOnce(Return(-1));
    EXPECT_FALSE(file.unlink());
}

/**
 * @test Test create with ::open failure.
 */
TEST_F(File_UT, createOpenFail)
{
    EXPECT_CALL(psxMock, open).WillOnce(Return(-1));
    EXPECT_FALSE(file.create("file", 0666, 1024UL));
    EXPECT_EQ(file.getFd(), -1);
}

/**
 * @test Test create with ::ftruncate failure.
 */
TEST_F(File_UT, createFtruncateFail)
{
    EXPECT_CALL(psxMock, open).WillOnce(Return(9));
    EXPECT_CALL(psxMock, ftruncate).WillOnce(Return(-1));
    EXPECT_FALSE(file.create("file", 0666, 1024UL));

    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
}

/**
 * @test Test create ok.
 */
TEST_F(File_UT, createOk)
{
    EXPECT_CALL(psxMock, open).WillOnce([](const char* path, int flags, mode_t mode) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        EXPECT_EQ(flags, (O_CREAT | O_RDWR));
        EXPECT_EQ(mode, 0764);
        return 9;
    });

    EXPECT_CALL(psxMock, ftruncate).WillOnce([](int fd, off_t length) {
        EXPECT_EQ(fd, 9);
        EXPECT_EQ(length, 0x1FFFFFFFFUL);
        return 0;
    });

    EXPECT_TRUE(file.create("file", 0764, 0x1FFFFFFFFUL));
    EXPECT_EQ(file.getFd(), 9);
    EXPECT_EQ(file.getSize(), 0x1FFFFFFFFUL);

    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
}

/**
 * @test Test create with exclusive flag.
 */
TEST_F(File_UT, createOkWithExclusiveFlag)
{
    EXPECT_CALL(psxMock, open).WillOnce([](const char* path, int flags, mode_t mode) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        EXPECT_EQ(flags, (O_CREAT | O_RDWR | O_EXCL));
        EXPECT_EQ(mode, 0764);
        return 9;
    });

    EXPECT_CALL(psxMock, ftruncate).WillOnce([](int fd, off_t length) {
        EXPECT_EQ(fd, 9);
        EXPECT_EQ(length, 10240UL);
        return 0;
    });

    EXPECT_TRUE(file.create("file", 0764, 10240UL, true));
    EXPECT_EQ(file.getFd(), 9);
    EXPECT_EQ(file.getSize(), 10240UL);

    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
}

/**
 * @test Test get ok.
 */
TEST_F(File_UT, getOk)
{
    file.path_  = "test";
    auto result = file.getPath();
    EXPECT_EQ("test", result);
}
} // namespace shmem_ut
} // namespace test
