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
const std::string locationFs1 { "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtOpenFileWriteOnly/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtOpenFileWriteOnly/per/initFiles/" };

class BtOpenFileWriteOnly : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileWriteOnly");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init4", "0123456789");
        Filesystem::WriteToFile(initLocation + "init5", "Some content");
        Filesystem::WriteToFile(initLocation + "init6", "Some text");
        Filesystem::CreateFile(initLocation + "init7");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        ASSERT_RESULT_SUCCESS(insFs2Res);

        // Open FileStorage (Install manifest)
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
    }

    static SharedHandle<FileStorage> fs1;
    static SharedHandle<FileStorage> fs2;
};

SharedHandle<FileStorage> BtOpenFileWriteOnly::fs1;
SharedHandle<FileStorage> BtOpenFileWriteOnly::fs2;

class BtOpenFileWriteOnlyIsolated : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileWriteOnly");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init4", "0123456789");
        Filesystem::WriteToFile(initLocation + "init5", "Some content");
        Filesystem::WriteToFile(initLocation + "init6", "Some text");
        Filesystem::CreateFile(initLocation + "init7");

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
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtOpenFileWriteOnlyIsolated::fs1;

/// @brief Call OpenFileWriteOnly(fileName) on non-existent file
TEST_F(BtOpenFileWriteOnly, S1_CallOnNonExistentFile)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonExistentFile"));

    // Check that NonExistentFile exists in the FileStorage
    Filesystem::PathExists(locationFs1UserData + "NonExistentFile");
}

/// @brief Call OpenFileWriteOnly(fileName) on a valid file
TEST_F(BtOpenFileWriteOnly, S2_CallOnValidFile)
{
    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File1");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value());
}

/// @brief Call OpenFileWriteOnly(fileName) on a file that is already open
TEST_F(BtOpenFileWriteOnly, S3_CallOnFileThatIsAlreadyOpen)
{
    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File1");
    ASSERT_RESULT_SUCCESS(res);
    ASSERT_TRUE(res.Value());

    // Call OpenFileWriteOnly again
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File1"), PerErrc::kResourceBusy);
}

/// @brief Call OpenFileWriteOnly(fileName) on a file with corrupted CRC
TEST_F(BtOpenFileWriteOnly, S4_CallOnFileWithCorruptedCrc)
{
    // Corrupt File2 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1UserData + "File2/crc");

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File2", ara::per::OpenMode::kAtTheBeginning), PerErrc::kValidationFailed);
}

/// @brief Call OpenFileWriteOnly(fileName) on a file with no CRC file available
TEST_F(BtOpenFileWriteOnly, S5_CallOnFileWithNoCrcFileAvailable)
{
    // Delete the crc portion of File3 by using non-ara::per functionality
    Filesystem::DeleteFile(locationFs1UserData + "File3/crc");

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File3"), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on an existing file in a read-only filestorage
TEST_F(BtOpenFileWriteOnly, S6_CallOnFileInReadOnlyFsExistingFile)
{
    // Call OpenFileWriteOnly with filename only
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileWriteOnly("File7"), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) on an existing file in a read-only filestorage
TEST_F(BtOpenFileWriteOnly, S7_CallOnFileInReadOnlyFsExistingFileWithOpenMode)
{
    // Call OpenFileWriteOnly with filename and open mode
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileWriteOnly(fileName) on a non-existing file in a read-only filestorage
TEST_F(BtOpenFileWriteOnly, S8_CallOnFileInReadOnlyFsNonExistingFile)
{
    // Call OpenFileWriteOnly with filename only
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileWriteOnly("FileX"), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) on a non-existing file in a read-only filestorage
TEST_F(BtOpenFileWriteOnly, S9_CallOnFileInReadOnlyFsNonExistingFileWithOpenMode)
{
    // Call OpenFileWriteOnly with filename and open mode
    EXPECT_RESULT_ERRORCODE_EQ(fs2->OpenFileWriteOnly("FileX", OpenMode::kAtTheBeginning), PerErrc::kIllegalWriteAccess);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kAtTheBeginning
TEST_F(BtOpenFileWriteOnly, S10_CallWithAtTheBeginning)
{
    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheBeginning);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 0);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kAtTheEnd
TEST_F(BtOpenFileWriteOnly, S11_CallWithAtTheEnd)
{
    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File4", OpenMode::kAtTheEnd);
    ASSERT_RESULT_SUCCESS(res);
    UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
    ASSERT_TRUE(resValue);

    // Check position
    EXPECT_EQ(resValue->GetPosition(), 10);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kTruncate
TEST_F(BtOpenFileWriteOnly, S12_CallWithTruncate)
{
    {
        // Call OpenFileWriteOnly
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File5", OpenMode::kTruncate);
        ASSERT_RESULT_SUCCESS(res);
        UniqueHandle<ReadWriteAccessor> resValue = std::move(res).Value();
        ASSERT_TRUE(resValue);
    }  // Close the file

    // Read File5 and check that the file content has been removed
    EXPECT_EQ(StringView(Filesystem::ReadFromFile(locationFs1UserData + "File5/master")), StringView(""));
}

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kAppend
TEST_F(BtOpenFileWriteOnly, S13_CallWithAppend)
{
    {
        // Call OpenFileWriteOnly
        Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File6", OpenMode::kAppend);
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

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kAtTheEnd | OpenMode::kTruncate
TEST_F(BtOpenFileWriteOnly, S14_CallWithAtTheEndAndTruncate)
{
    const OpenMode openMode = { OpenMode::kAtTheEnd | OpenMode::kTruncate };

    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileWriteOnly(fileName, mode) with OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd
TEST_F(BtOpenFileWriteOnly, S15_CallWithAtTheBeginningAndAtTheEnd)
{
    const OpenMode openMode = { OpenMode::kAtTheBeginning | OpenMode::kAtTheEnd };

    // Call OpenFileWriteOnly
    Result<UniqueHandle<ReadWriteAccessor>> res = fs1->OpenFileWriteOnly("File4", openMode);
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidOpenMode);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with initial content after calling DeleteFile
TEST_F(BtOpenFileWriteOnlyIsolated, S16_CallOnFileWithInitContentAfterCallingDeleteFile)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File1"));

    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning));
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with initial content after deleting the file directory
TEST_F(BtOpenFileWriteOnlyIsolated, S17_CallOnFileWithInitContentAfterDeletingFileDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File1");

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with initial content after deleting the user_data directory
TEST_F(BtOpenFileWriteOnlyIsolated, S18_CallOnFileWithInitContentAfterDeletingUserData)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with initial content after deleting the storage directory
TEST_F(BtOpenFileWriteOnlyIsolated, S19_CallOnFileWithInitContentAfterDeletingStorageDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with no initial content after calling DeleteFile
TEST_F(BtOpenFileWriteOnlyIsolated, S20_CallOnFileWithNoInitContentAfterCallingDeleteFile)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("File7"));

    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning));
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with no initial content after deleting the file directory
TEST_F(BtOpenFileWriteOnlyIsolated, S21_CallOnFileWithNoInitContentAfterDeletingFileDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "File7");

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with no initial content after deleting the user_data directory
TEST_F(BtOpenFileWriteOnlyIsolated, S22_CallOnFileWithNoInitContentAfterDeletingUserData)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file with no initial content after deleting the storage directory
TEST_F(BtOpenFileWriteOnlyIsolated, S23_CallOnFileWithNoInitContentAfterDeletingStorageDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning));

    // Delete the storage directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(fs1->OpenFileWriteOnly("File7", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file that was not configured in the manifest with after calling DeleteFile
TEST_F(BtOpenFileWriteOnlyIsolated, S24_CallOnNonConfiguredFileAfterCallingDeleteFile)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning));

    // Call DeleteFile
    EXPECT_RESULT_SUCCESS(fs1->DeleteFile("NonConfiguredFile"));

    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning));
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file that was not configured in the manifest with after deleting the file directory
TEST_F(BtOpenFileWriteOnlyIsolated, S25_CallOnNonConfiguredFileAfterDeletingFileDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning));

    // Delete the file directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData + "NonConfiguredFile");

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(
        fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file that was not configured in the manifest with after deleting the user_data directory
TEST_F(BtOpenFileWriteOnlyIsolated, S26_CallOnNonConfiguredFileAfterDeletingUserData)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning));

    // Delete the user data directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1UserData);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(
        fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileWriteOnly(fileName) on a pre-installed file that was not configured in the manifest with after deleting the storage directory
TEST_F(BtOpenFileWriteOnlyIsolated, S27_CallOnNonConfiguredFileAfterDeletingStorageDir)
{
    // Call OpenFileWriteOnly
    EXPECT_RESULT_SUCCESS(fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning));

    // Delete the storage directory from the filesystem using a non-ara::per function
    TestUtils::deleteDirAndVerify(locationFs1);

    // Call OpenFileWriteOnly
    EXPECT_RESULT_ERRORCODE_EQ(
        fs1->OpenFileWriteOnly("NonConfiguredFile", OpenMode::kAtTheBeginning), PerErrc::kIntegrityCorrupted);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
