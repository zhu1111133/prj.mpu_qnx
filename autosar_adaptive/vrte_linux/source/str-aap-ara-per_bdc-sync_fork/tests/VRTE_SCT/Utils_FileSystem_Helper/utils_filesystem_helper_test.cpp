/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/per_error_domain.h"

#include "ara/core/result.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
using ara::per::PerErrc;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

#define private public
#define protected public

#include "utils/file_system_helper.h"

#include "tests/common/filesystem.h"

#include "tests/mocks/mock_chrono_measurement.h"
#include "tests/mocks/mock_executionclient.h"
#include "tests/mocks/mock_logging.h"

using utils::FileSystemHelper;
const std::string validFilePath { "/opt/vrte/share/FileSystemHelperTest" };
const std::string validFile { validFilePath + "/file1" };
const std::string inValidFilePath { "/file-not-exist" };

class FileSystemHelper_SCT : public testing::Test
{
public:
    static constexpr const mode_t SPECIAL_MODE = 0xffffffff;

    static void
    SetUpTestCase()
    { }

    static void
    TearDownTestCase()
    { }

    void
    SetUp() override
    {
        ASSERT_TRUE(Filesystem::CreateFolderRecursive(validFilePath));
    }

    void
    TearDown() override
    {
        Filesystem::DeleteFolder(validFilePath);
    }
};

TEST_F(FileSystemHelper_SCT, getFileSize_fails)
{
    EXPECT_EQ(FileSystemHelper::getFileSize(inValidFilePath.data()).Error(), PerErrc::kFileNotFound);
}

TEST_F(FileSystemHelper_SCT, getFileSize_success)
{
    constexpr auto size = 3761;
    Filesystem::WriteToFile(validFile, std::string(size, 'R'));
    ASSERT_EQ(size, Filesystem::FileSize(validFile));

    auto sizeRes = FileSystemHelper::getFileSize(validFile.data());
    ASSERT_TRUE(sizeRes) << sizeRes.Error().Message();
    EXPECT_EQ(sizeRes.Value(), size);
}

//////////////////////////////////////////////

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
