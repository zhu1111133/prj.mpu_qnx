/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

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
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtOpenFileReadWrite");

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
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtOpenFileReadWrite");
    }

    static SharedHandle<FileStorage> fs1;
    static SharedHandle<FileStorage> fs2;
};

SharedHandle<FileStorage> BtOpenFileReadWrite::fs1;
SharedHandle<FileStorage> BtOpenFileReadWrite::fs2;

class BtOpenFileReadWriteIsolated : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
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

        // Open FileStorages (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1Res.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        fs1 = fs1Result.Value();
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtOpenFileReadWriteIsolated::fs1;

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

/// @brief Call OpenFileReadWrite(fileName) on an existing file in a read-only filestorage
TEST_F(BtOpenFileReadWrite, S6_CallOnFileInReadOnlyFsExistingFile)
{
    // Call OpenFileReadWrite with filename only
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileReadWrite("File7"), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileReadWrite(fileName, mode) on an existing file in a read-only filestorage
TEST_F(BtOpenFileReadWrite, S7_CallOnFileInReadOnlyFsExistingFileWithOpenMode)
{
    // Call OpenFileReadWrite with filename and open mode
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileReadWrite("File7", OpenMode::kAtTheBeginning), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileReadWrite(fileName) on a non-existing file in a read-only filestorage
TEST_F(BtOpenFileReadWrite, S8_CallOnFileInReadOnlyFsNonExistingFile)
{
    // Call OpenFileReadWrite with filename only
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileReadWrite("FileX"), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileReadWrite(fileName, mode) on a non-existing file in a read-only filestorage
TEST_F(BtOpenFileReadWrite, S9_CallOnFileInReadOnlyFsNonExistingFileWithOpenMode)
{
    // Call OpenFileReadWrite with filename and open mode
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileReadWrite("FileX", OpenMode::kAtTheBeginning), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileReadWrite, S10_CallWithAtTheBeginning)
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
TEST_F(BtOpenFileReadWrite, S11_CallWithAtTheEnd)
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
TEST_F(BtOpenFileReadWrite, S12_CallWithTruncate)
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
TEST_F(BtOpenFileReadWrite, S13_CallWithAppend)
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
TEST_F(BtOpenFileReadWrite, S14_CallWithAtTheEndAndTruncate)
{
    const OpenMode openMode = { OpenMode::kAtTheEnd | OpenMode::kTruncate };

    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadWrite, S15_CallWithAtTheBeginningAndAtTheEnd)
{
    const OpenMode openMode = { OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd };

    // Call OpenFileReadWrite
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheBeginning + OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd
TEST_F(BtOpenFileReadWrite, S16_OpenFileReadOnly_kAtTheBeginning_OpenFileReadWrite_kAtTheEnd)
{
    {
        // Call OpenFileReadOnly
        Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Check position
        EXPECT_EQ(resValue->GetPosition(), 0);
    }  // Close the file

    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Check position
        EXPECT_EQ(resValue->GetPosition(), 19);
    }  // Close the file
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kTruncate, then with OpenMode::kAppend + OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileReadWrite, S17_OpenFileReadWrite_kTruncate_kAppend_OpenFileReadOnly_kAtTheBeginning)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File6", OpenMode::kTruncate);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
    }  // Close the file
    // Read File6 and check that the file content is as expected
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File6/master")), StringView(""));

    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File6", OpenMode::kAppend);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Call WriteText
        ASSERT_TRUE(resValue->WriteText("String1"));
    }  // Close the file
    // Read File6 and check that the file content is as expected
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File6/master")), StringView("String1"));

    {
        // Call OpenFileReadOnly
        Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Check position
        EXPECT_EQ(resValue->GetPosition(), 0);
    }  // Close the file
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd + OpenFileReadOnly(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileReadWrite, S18_OpenFileReadWrite_kAtTheEnd_OpenFileReadOnly_kAtTheBeginning)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Check position
        EXPECT_EQ(resValue->GetPosition(), 7);
    }  // Close the file

    {
        // Call OpenFileReadOnly
        Result<UniqueHandle<ReadAccessor>> res = fs1->OpenFileReadOnly("File6", OpenMode::kAtTheBeginning);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
        // Check position
        EXPECT_EQ(resValue->GetPosition(), 0);
    }  // Close the file
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd + WriteText()
TEST_F(BtOpenFileReadWrite, S19_OpenFileReadWrite_kAtTheEnd_WriteText)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res1 = fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd);
        ASSERT_RESULT_SUCCESS(res1);
        UniqueHandle<ReadWriteAccessor> resValue1 = std::move(res1).Value();
        ASSERT_TRUE(resValue1);
        // Check position
        EXPECT_EQ(resValue1->GetPosition(), 7);
        // Call WriteText
        ASSERT_TRUE(resValue1->WriteText(" String2"));
    }  // Close the file
    // Read File6 and check that the file content is as expected
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File6/master")), StringView("String1 String2"));
}

/// @brief Call OpenFileReadWrite(fileName, mode) with OpenMode::kAtTheEnd + WriteBinary()
TEST_F(BtOpenFileReadWrite, S20_OpenFileReadWrite_kAtTheEnd_WriteBinary)
{
    {
        // Call OpenFileReadWrite
        Result<UniqueHandle<ReadWriteAccessor>> res1 = fs1->OpenFileReadWrite("File6", OpenMode::kAtTheEnd);
        ASSERT_RESULT_SUCCESS(res1);
        UniqueHandle<ReadWriteAccessor> resValue1 = std::move(res1).Value();
        ASSERT_TRUE(resValue1);
        // Check position
        EXPECT_EQ(resValue1->GetPosition(), 15);
        // Call WriteBinary
        const std::string strToWrite = " String3";
        Byte buffer[strToWrite.length()];
        memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());
        ASSERT_TRUE(resValue1->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    }  // Close the file
    // Read File6 and check that the file content is as expected
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File6/master")),
              StringView("String1 String2 String3"));
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with initial content after calling DeleteFile
TEST_F(BtOpenFileReadWriteIsolated, S21_CallOnFileWithInitContentAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File1"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with initial content after deleting the file directory
TEST_F(BtOpenFileReadWriteIsolated, S22_CallOnFileWithInitContentAfterDeletingFileDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File1");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with initial content after deleting the user_data directory
TEST_F(BtOpenFileReadWriteIsolated, S23_CallOnFileWithInitContentAfterDeletingUserData)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with initial content after deleting the storage directory
TEST_F(BtOpenFileReadWriteIsolated, S24_CallOnFileWithInitContentAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File1"));

    // Delete the storage directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File1"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with no initial content after calling DeleteFile
TEST_F(BtOpenFileReadWriteIsolated, S25_CallOnFileWithNoInitContentAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File7"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with no initial content after deleting the file directory
TEST_F(BtOpenFileReadWriteIsolated, S26_CallOnFileWithNoInitContentAfterDeletingFileDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File7");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with no initial content after deleting the user_data directory
TEST_F(BtOpenFileReadWriteIsolated, S27_CallOnFileWithNoInitContentAfterDeletingUserData)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file with no initial content after deleting the storage directory
TEST_F(BtOpenFileReadWriteIsolated, S28_CallOnFileWithNoInitContentAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("File7"));

    // Delete the storage directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("File7"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file that was not configured in the manifest with after calling DeleteFile
TEST_F(BtOpenFileReadWriteIsolated, S29_CallOnNonConfiguredAfterCallingDeleteFile)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("NonConfiguredFile"));

    // Call OpenFileReadWrite
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file that was not configured in the manifest with after deleting the file directory
TEST_F(BtOpenFileReadWriteIsolated, S30_CallOnNonConfiguredAfterDeletingFileDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "NonConfiguredFile");

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("NonConfiguredFile"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file that was not configured in the manifest with after deleting the user_data directory
TEST_F(BtOpenFileReadWriteIsolated, S31_CallOnNonConfiguredAfterDeletingUserData)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileReadWrite
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileReadWrite("NonConfiguredFile"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileReadWrite(fileName) on a pre-installed file that was not configured in the manifest with after deleting the storage directory
TEST_F(BtOpenFileReadWriteIsolated, S32_CallOnNonConfiguredAfterDeletingStorageDir)
{
    // Call OpenFileReadWrite to install the file
    EXPECT_RESULT_SUCCESS(fs1->OpenFileReadWrite("NonConfiguredFile"));

    // Delete the storage directory from the filesystem using a non-ara::per function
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
