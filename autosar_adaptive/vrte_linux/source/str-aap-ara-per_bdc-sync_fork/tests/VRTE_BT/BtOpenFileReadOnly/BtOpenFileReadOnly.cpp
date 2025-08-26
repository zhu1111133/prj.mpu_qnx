/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtOpenFileReadOnly/var/fs1/" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtOpenFileReadOnly/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtOpenFileReadOnly/per/initFiles/" };

class BtOpenFileReadOnly : public ::testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileReadOnly");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init4", "0123456789");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Open FileStorage (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1Res.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        fs1 = fs1Result.Value();
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtOpenFileReadOnly::fs1;

/// @brief Call OpenFileReadOnly(fileName) on non-existent file
TEST_F(BtOpenFileReadOnly, S1_CallOnNonExistentFile)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("NonExistentFile"), PerErrc::kFileNotFound);
}

/// @brief Call OpenFileReadOnly(fileName) on a valid file
TEST_F(BtOpenFileReadOnly, S2_CallOnValidFile)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value());
}

/// @brief Call OpenFileReadOnly(fileName) on a file that is already open
TEST_F(BtOpenFileReadOnly, S3_CallOnFileThatIsAlreadyOpen)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value());

    // Call OpenFileReadOnly again
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File1"), PerErrc::kResourceBusy);
}

/// @brief Call OpenFileReadOnly(fileName) on a file with corrupted CRC
TEST_F(BtOpenFileReadOnly, S4_CallOnFileWithCorruptedCrc)
{
    GTEST_SKIP() << "Test is disabled due to "
                    "Problem 27897 (Some ara::per functions do not return kValidationFailed when reading corrupted "
                    "files)";

    // Corrupt File2 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1UserData + "File2/crc");

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File2"), PerErrc::kValidationFailed);
}

/// @brief Call OpenFileReadOnly(fileName) on a file with no CRC file available
TEST_F(BtOpenFileReadOnly, S5_CallOnFileWithNoCrcFileAvailable)
{
    // Delete the crc portion of File3 by using non-ara::per functionality
    Filesystem::DeleteFile(locationFs1UserData + "File3/crc");

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File3"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileReadOnly, S6_CallWithAtTheBeginning)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", OpenMode::kAtTheBeginning);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 0);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadOnly, S7_CallWithAtTheEnd)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", OpenMode::kAtTheEnd);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 10);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kTruncate
TEST_F(BtOpenFileReadOnly, S8_CallWithTruncate)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", OpenMode::kTruncate);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 0);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAppend
TEST_F(BtOpenFileReadOnly, S9_CallWithAppend)
{
    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 0);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheEnd | OpenMode::kTruncate
TEST_F(BtOpenFileReadOnly, S10_CallWithAtTheEndAndTruncate)
{
    GTEST_SKIP() << "Skipped due to Defect 30234 (kInvalidOpenMode not returned from APIs when using incorrect "
                    "OpenMode combinations)";
    const OpenMode openMode { OpenMode::kAtTheEnd | OpenMode::kTruncate };

    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadOnly, S11_CallWithAtTheBeginningAndAtTheEnd)
{
    GTEST_SKIP() << "Skipped due to Defect 30234 (kInvalidOpenMode not returned from APIs when using incorrect "
                    "OpenMode combinations)";
    const OpenMode openMode = { OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd };

    // Call OpenFileReadOnly
    Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadOnly(fileName) on a file with no init data
TEST_F(BtOpenFileReadOnly, S12_CallOnFileWithNoInitContent)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File5"), PerErrc::kFileNotFound);
}

/// @brief Call OpenFileReadOnly(fileName) on a file in an installed storage after calling DeleteFile
TEST_F(BtOpenFileReadOnly, S13_RunIsolated_CallOnFileWithInitContentAfterCallingDeleteFile)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadOnly("File1"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File1"));

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File1"), PerErrc::kFileNotFound);
}

/// @brief Call OpenFileReadOnly(fileName) on a file in an installed storage after deleting the file directory
TEST_F(BtOpenFileReadOnly, S14_RunIsolated_CallOnFileWithInitContentAfterDeletingFileDir)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadOnly("File1"));

    // Delete the file directory
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File1");

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadOnly(fileName) on a file in an installed storage after deleting the user_data directory
TEST_F(BtOpenFileReadOnly, S15_RunIsolated_CallOnFileWithInitContentAfterDeletingUserData)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadOnly("File1"));

    // Delete the user data directory
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadOnly(fileName) on a file in an installed storage after deleting the storage directory
TEST_F(BtOpenFileReadOnly, S16_RunIsolated_CallOnFileWithInitContentAfterDeletingStorageDir)
{
    // Call OpenFileReadOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadOnly("File1"));

    // Delete the user data directory
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadOnly("File1"), PerErrc::kIntegrityCorrupted);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
