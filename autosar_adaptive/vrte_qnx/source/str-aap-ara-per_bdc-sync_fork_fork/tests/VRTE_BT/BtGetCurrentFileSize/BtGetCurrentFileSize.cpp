/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtGetCurrentFileSize/var/fs1/user_data/" };

// Values for m-out-of-n redundancy
const uint8_t moon_n = 3;

class BtGetCurrentFileSize : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetCurrentFileSize");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetCurrentFileSize");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetCurrentFileSize");

        // Create init file
        Filesystem::CreateFolderRecursive("/opt/vrte/apps/BtGetCurrentFileSize/per/initFiles");
        Filesystem::WriteToFile("/opt/vrte/apps/BtGetCurrentFileSize/per/initFiles/init1", std::string(3761, 'R'));
        Filesystem::WriteToFile("/opt/vrte/apps/BtGetCurrentFileSize/per/initFiles/init2", std::string(2490, 'x'));
        Filesystem::WriteToFile("/opt/vrte/apps/BtGetCurrentFileSize/per/initFiles/init3", std::string(4096, 'y'));
        Filesystem::WriteToFile("/opt/vrte/apps/BtGetCurrentFileSize/per/initFiles/init4", std::string(8000, 'z'));

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        ASSERT_RESULT_SUCCESS(insFs2Res);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
        insFs2 = std::make_unique<InstanceSpecifier>(insFs2Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtGetCurrentFileSize");
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
    static std::unique_ptr<InstanceSpecifier> insFs2;
};

std::unique_ptr<InstanceSpecifier> BtGetCurrentFileSize::insFs1;
std::unique_ptr<InstanceSpecifier> BtGetCurrentFileSize::insFs2;

/// @brief Call function with a file that does not exist
TEST_F(BtGetCurrentFileSize, S1_CallWithNonExistingFile)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetCurrentFileSize
    EXPECT_RESULT_ERRORCODE_EQ(fs->GetCurrentFileSize("file_notInFS"), PerErrc::kFileNotFound);
}

/// @brief Call function with an existing file that is not part of the FS
TEST_F(BtGetCurrentFileSize, S2_CallWithNonFsFile)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();
    {
        auto fileWriteAccessorRes = fs->OpenFileWriteOnly("file_not_part_of_cfg");
        ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();
        ASSERT_RESULT_SUCCESS(file_w->WriteText(ara::core::String(4567, 'C')));
        EXPECT_RESULT_SUCCESS(file_w->SyncToFile());
    }

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("file_not_part_of_cfg");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(4567, getSizeResult.Value());
}

/// @brief Call function with an existing file that is part of the FS
TEST_F(BtGetCurrentFileSize, S3_CallWithFsFile)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File1");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(3761, getSizeResult.Value());
}

/// @brief Call function with an existing file that is part of the FS but has no redundancy configured (no M-out-of-N)
TEST_F(BtGetCurrentFileSize, S4_CallWithFsFileNoMooN)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File2");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(2490, getSizeResult.Value());
}

/// @brief Call function while the file is already open elsewhere
TEST_F(BtGetCurrentFileSize, S5_CallWithOpenFile)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Open the file
    Result<UniqueHandle<ReadAccessor>> fileAccessor = fs->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileAccessor);

    UniqueHandle<ReadAccessor> file_rw = std::move(fileAccessor).Value();

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File1");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(3761, getSizeResult.Value());
}

/// @brief Call function while master copy of the file is missing and other copies are there
TEST_F(BtGetCurrentFileSize, S6_CallWithMasterCopyMissing)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Delete the master-file
    Filesystem::DeleteFile(locationFs1 + "File1/master");

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File1");

    // Expect correct value
    ASSERT_RESULT_ERROR(getSizeResult);
    EXPECT_RESULT_ERRORCODE_EQ(getSizeResult, PerErrc::kIntegrityCorrupted);
}

/// @brief Call function while only master copy of the file is existing
TEST_F(BtGetCurrentFileSize, S7_CallWithRedundantCopiesMissing)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();
    Filesystem::WriteToFile(locationFs1 + "File1/master", std::string(4567, 'C'));
    // Delete the redundant files
    for (uint8_t i = 1; i <= moon_n; ++i)
    {
        Filesystem::DeleteFile(locationFs1 + "File1/" + to_string(i));
    }

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File1");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(4567, getSizeResult.Value());
}

/// @brief Call function while the master and the other copies have different sizes
TEST_F(BtGetCurrentFileSize, S8_CallWithDifferingFilesizes)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    Filesystem::WriteToFile(locationFs1 + "File1/master", std::string(4567, 'C'));

    // Delete the redundant files
    for (uint8_t i = 1; i <= moon_n; ++i)
    {
        Filesystem::WriteToFile(locationFs1 + "File1/" + to_string(i), std::string(3761 + i * 100, 'D'));
    }

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File1");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(4567, getSizeResult.Value());
}

/// @brief Call function with an existing file that is equal to the block size
TEST_F(BtGetCurrentFileSize, S9_CallWithFileSizeEqualToBlockSize)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File3");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(4096, getSizeResult.Value());
}

/// @brief Call function with an existing file that is larger than the block size
TEST_F(BtGetCurrentFileSize, S10_CallWithFileSizeLargerThanBlockSize)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetCurrentFileSize
    ara::core::Result<uint64_t> getSizeResult = fs->GetCurrentFileSize("File4");

    // Expect correct value
    ASSERT_RESULT_SUCCESS(getSizeResult);
    EXPECT_EQ(8000, getSizeResult.Value());
}

/// @brief Call function after deinitialize was called
TEST_F(BtGetCurrentFileSize, S11_CallAfterDeinit)
{
    // Open the FS
    auto fsResult = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    auto Operation { [this](SharedHandle<FileStorage> fs) {
        ASSERT_RESULT_SUCCESS(ara::core::Deinitialize());
        fs->GetCurrentFileSize("File1");
    } };

    EXPECT_DEATH(Operation(fs), ".*");

    ASSERT_RESULT_SUCCESS(ara::core::Initialize());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
