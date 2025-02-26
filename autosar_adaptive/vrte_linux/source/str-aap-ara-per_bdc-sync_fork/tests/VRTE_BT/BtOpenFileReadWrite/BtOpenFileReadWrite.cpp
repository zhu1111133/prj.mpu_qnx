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
const std::string locationFs1 { "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtOpenFileReadWrite/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtOpenFileReadWrite/per/initFiles/" };

class BtOpenFileReadWrite : public ::testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileReadWrite");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init4", "0123456789");
        Filesystem::WriteToFile(initLocation + "init5", "Some content");
        Filesystem::WriteToFile(initLocation + "init6", "Some text");
        Filesystem::CreateFile(initLocation + "init7");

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
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static SharedHandle<FileStorage> fs1;
    static SharedHandle<FileStorage> fs2;
};

SharedHandle<FileStorage> BtOpenFileReadWrite::fs1;
SharedHandle<FileStorage> BtOpenFileReadWrite::fs2;

/// @brief Call OpenFileReadWrite(fileName) on non-existent file
TEST_F(BtOpenFileReadWrite, S1_CallOnNonExistentFile)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonExistentFile"));

    // Check that NonExistentFile exists in the FileStorage
    Filesystem::PathExists(locationFs1UserData + "NonExistentFile");
}

/// @brief Call OpenFileReadWrite(fileName) on a valid file
TEST_F(BtOpenFileReadWrite, S2_CallOnValidFile)
{
    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File1");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value());
}

/// @brief Call OpenFileReadWrite(fileName) on a file that is already open
TEST_F(BtOpenFileReadWrite, S3_CallOnFileThatIsAlreadyOpen)
{
    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File1");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value());

    // Call OpenFileReadWrite again
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kResourceBusy);
}

/// @brief Call OpenFileReadWrite(fileName) on a file with corrupted CRC
TEST_F(BtOpenFileReadWrite, S4_CallOnFileWithCorruptedCrc)
{
    GTEST_SKIP() << "Test is disabled due to "
                    "Problem 27897 (Some ara::per functions do not return kValidationFailed when reading corrupted "
                    "files)";

    // Corrupt File2 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1UserData + "File2/crc");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File2"), PerErrc::kValidationFailed);
}

/// @brief Call OpenFileReadWrite(fileName) on a file with no CRC file available
TEST_F(BtOpenFileReadWrite, S5_CallOnFileWithNoCrcFileAvailable)
{
    // Delete the crc portion of File3 by using non-ara::per functionality
    Filesystem::DeleteFile(locationFs1UserData + "File3/crc");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File3"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in a read-only filestorage
TEST_F(BtOpenFileReadWrite, S6_CallOnFileInReadOnlyFs)
{
    GTEST_SKIP() << "Test is disabled due to Problem 28020";

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileReadWrite("File7"), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileReadWrite, S7_CallWithAtTheBeginning)
{
    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", OpenMode::kAtTheBeginning);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 0);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadWrite, S8_CallWithAtTheEnd)
{
    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", OpenMode::kAtTheEnd);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 10);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kTruncate
TEST_F(BtOpenFileReadWrite, S9_CallWithTruncate)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File5", OpenMode::kTruncate);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
    }  // Close the file

    // Read File5 and check that the file content has been removed
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File5/master")), StringView(""));
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAppend
TEST_F(BtOpenFileReadWrite, S10_CallWithAppend)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File6", OpenMode::kAppend);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);

        // Call WriteText
        ASSERT_TRUE(resValue->WriteText(" to append"));
    }  // Close the file

    // Read File6 and check that the file content is as expected
    EXPECT_EQ(
        StringView(Filesystem::ReadFromFile(locationFs1UserData + "File6/master")), StringView("Some text to append"));
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd | OpenMode::kTruncate
TEST_F(BtOpenFileReadWrite, S11_CallWithAtTheEndAndTruncate)
{
    GTEST_SKIP() << "Skipped due to Defect 30234 (kInvalidOpenMode not returned from APIs when using incorrect "
                    "OpenMode combinations)";
    const OpenMode openMode = { OpenMode::kAtTheEnd | OpenMode::kTruncate };

    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadWrite, S12_CallWithAtTheBeginningAndAtTheEnd)
{
    GTEST_SKIP() << "Skipped due to Defect 30234 (kInvalidOpenMode not returned from APIs when using incorrect "
                    "OpenMode combinations)";
    const OpenMode openMode = { OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd };

    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after calling DeleteFile
TEST_F(BtOpenFileReadWrite, S13_RunIsolated_CallOnFileWithInitContentAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File1"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the file directory
TEST_F(BtOpenFileReadWrite, S14_RunIsolated_CallOnFileWithInitContentAfterDeletingFileDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the file directory
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File1");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the user_data directory
TEST_F(BtOpenFileReadWrite, S15_RunIsolated_CallOnFileWithInitContentAfterDeletingUserData)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the user data directory
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the storage directory
TEST_F(BtOpenFileReadWrite, S16_RunIsolated_CallOnFileWithInitContentAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the storage directory
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after calling DeleteFile
TEST_F(BtOpenFileReadWrite, S17_RunIsolated_CallOnFileWithInitContentAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File7"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the file directory
TEST_F(BtOpenFileReadWrite, S18_RunIsolated_CallOnFileWithNoInitContentAfterDeletingFileDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the file directory
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File7");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the user_data directory
TEST_F(BtOpenFileReadWrite, S19_RunIsolated_CallOnFileWithNoInitContentAfterDeletingUserData)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the user data directory
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the storage directory
TEST_F(BtOpenFileReadWrite, S20_RunIsolated_CallOnFileWithNoInitContentAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the storage directory
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after calling DeleteFile
TEST_F(BtOpenFileReadWrite, S21_RunIsolated_CallOnNonConfiguredAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("NonConfiguredFile"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the file directory
TEST_F(BtOpenFileReadWrite, S22_RunIsolated_CallOnNonConfiguredAfterDeletingFileDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the file directory
    TestUtils::deleteDirAndVerify(locationFs1UserData + "NonConfiguredFile");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("NonConfiguredFile"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the user_data directory
TEST_F(BtOpenFileReadWrite, S23_RunIsolated_CallOnNonConfiguredAfterDeletingUserData)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the user data directory
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("NonConfiguredFile"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a file in an installed storage after deleting the storage directory
TEST_F(BtOpenFileReadWrite, S24_RunIsolated_CallOnNonConfiguredAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the storage directory
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("NonConfiguredFile"), PerErrc::kIntegrityCorrupted);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
