/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/RandomData.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtDeleteFile/var/fs1/user_data/" };
const std::string locationFs2 { "/opt/vrte/apps/BtDeleteFile/var/fs2/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtDeleteFile/per/initFiles/" };

class BtDeleteFile : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtDeleteFile");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtDeleteFile");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtDeleteFile");

        const std::string largeFileContent = RandomData::GenerateRandomString(1024);

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", largeFileContent);
        Filesystem::WriteToFile(initLocation + "init3", "0123456789");
        Filesystem::WriteToFile(initLocation + "init4", "Some content");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        ASSERT_RESULT_SUCCESS(insFs2Res);

        // Open FileStorages (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1Res.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        fs1 = fs1Result.Value();
        Result<SharedHandle<FileStorage>> fs2Result = OpenFileStorage(insFs2Res.Value());
        ASSERT_RESULT_SUCCESS(fs2Result);
        fs2 = fs2Result.Value();
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandles
        fs1 = SharedHandle<FileStorage>(nullptr);
        fs2 = SharedHandle<FileStorage>(nullptr);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtDeleteFile");
    }

    static SharedHandle<FileStorage> fs1;
    static SharedHandle<FileStorage> fs2;
};

SharedHandle<FileStorage> BtDeleteFile::fs1;
SharedHandle<FileStorage> BtDeleteFile::fs2;

/// @brief DeleteFile() called on an empty file
TEST_F(BtDeleteFile, S1_CallOnEmptyFile)
{
    // Call DeleteFile on File1 in FileStorage1
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File1"));

    // Check that File1 has been deleted
    EXPECT_FALSE(Filesystem::PathExists(locationFs1 + "File1"));
}

/// @brief DeleteFile() called on a large file
TEST_F(BtDeleteFile, S2_CallOnLargeFile)
{
    // Call DeleteFile on File2 in FileStorage1
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File2"));

    // Check that File2 has been deleted
    EXPECT_FALSE(Filesystem::PathExists(locationFs1 + "File2"));
}

/// @brief DeleteFile() called on a file that is open
TEST_F(BtDeleteFile, S3_CallOnOpenFile)
{
    // Open File3
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

    // Call DeleteFile on File3 in FileStorage1
    EXPECT_RESULT_ERRORCODE_EQ(fs1->DeleteFile("File3"), PerErrc::kResourceBusy);

    // Check that File3 has not been deleted
    EXPECT_TRUE(Filesystem::PathExists(locationFs1 + "File3"));
}

/// @brief DeleteFile() called on a file that doesn't exist
TEST_F(BtDeleteFile, S4_CallOnNonExistentFile)
{
    // Call DeleteFile on FileX in FileStorage1
    EXPECT_RESULT_ERRORCODE_EQ(fs1->DeleteFile("FileX"), PerErrc::kFileNotFound);
}

/// @brief DeleteFile() called on a non-existing file in a read-only FS
TEST_F(BtDeleteFile, S5_CallOnReadOnlyFsNonExistingFile)
{
    // Call DeleteFile on FileX in FileStorage2
    EXPECT_RESULT_ERRORCODE_EQ(fs2->DeleteFile("FileX"), PerErrc::kFileNotFound);
}

/// @brief DeleteFile() called on an existing file in a read-only FS
TEST_F(BtDeleteFile, S6_CallOnReadOnlyFsExistingFile)
{
    // Call DeleteFile on File4 in FileStorage2
    EXPECT_RESULT_ERRORCODE_EQ(fs2->DeleteFile("File4"), PerErrc::kIllegalWriteAccess);

    // Check that File4 has not been deleted
    EXPECT_TRUE(Filesystem::PathExists(locationFs2 + "File4"));
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
