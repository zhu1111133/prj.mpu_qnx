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
const std::string locationFs1 { "/opt/vrte/apps/BtOpenFileStorage/var/fs1/" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtOpenFileStorage/var/fs1/user_data/" };
const std::string locationFs2UserData { "/opt/vrte/apps/BtOpenFileStorage/var/fs2/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtOpenFileStorage/per/initFiles/" };

class BtOpenFileStorage : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileStorage");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "init1", "Some content");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::CreateFile(initLocation + "init3");
        Filesystem::WriteToFile(initLocation + "init4", "Initial content");
        Filesystem::WriteToFile(initLocation + "incorrectInit", "Some content");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());
    }

    static void
    TearDownTestSuite()
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }
};

class BtOpenFileStorageIsolated : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtOpenFileStorage");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "init1", "Some content");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::CreateFile(initLocation + "init3");
        Filesystem::WriteToFile(initLocation + "init4", "Initial content");
        Filesystem::WriteToFile(initLocation + "incorrectInit", "Some content");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());
    }

    static void
    TearDownTestSuite()
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }
};

/// @brief Call OpenFileStorage() with valid FileStorages
TEST_F(BtOpenFileStorage, S1_CallWithValidFileStorage)
{
    // Create instance specifiers for FileStorage1 and FileStorage2
    Result<InstanceSpecifier> insFs1 = InstanceSpecifier::Create("FileStorage1");
    Result<InstanceSpecifier> insFs2 = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFs1);
    ASSERT_RESULT_SUCCESS(insFs2);

    {
        // Open FileStorage1 (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        SharedHandle<FileStorage> fs1 = fs1Result.Value();

        // Verify that File1 for FileStorage1 is immediately available with the expected content
        std::string file1Content {};
        ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs1, "File1", file1Content));
        EXPECT_EQ(file1Content, "Some content");

        // Verify that File2 for FileStorage1 is immediately available with the expected content
        std::string file2Content {};
        ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs1, "File2", file2Content));
        EXPECT_EQ(file2Content, "0123456789");

        // Verify that File3 for FileStorage1 is immediately available with the expected content
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();
        EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadText(), PerErrc::kIsEof);

        // Open FileStorage2
        Result<SharedHandle<FileStorage>> fs2Result = OpenFileStorage(insFs2.Value());
        ASSERT_RESULT_SUCCESS(fs2Result);

        // Verify that File4 for FileStorage2 is immediately available with the expected content
        std::string file4Content {};
        ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs2Result.Value(), "File4", file4Content));
        EXPECT_EQ(file4Content, "Initial content");

    }  // Close the FileStorages

    // Verify the specified files are available after closing the file storages
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Some content");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "0123456789");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File3/master", "");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs2UserData + "File4/master", "Initial content");

    EXPECT_DIR_PERMISSIONS_CORRECT(locationFs1UserData + "File1");  // directory permissions
    EXPECT_FILE_PERMISSIONS_CORRECT(locationFs1UserData + "File1/master");
    EXPECT_DIR_PERMISSIONS_CORRECT(locationFs1UserData + "File2");  // directory permissions
    EXPECT_FILE_PERMISSIONS_CORRECT(locationFs1UserData + "File2/master");
    EXPECT_DIR_PERMISSIONS_CORRECT(locationFs1UserData + "File3");  // directory permissions
    EXPECT_FILE_PERMISSIONS_CORRECT(locationFs1UserData + "File3/master");
    EXPECT_DIR_PERMISSIONS_CORRECT(locationFs2UserData + "File4");  // directory permissions
    EXPECT_FILE_PERMISSIONS_CORRECT(locationFs2UserData + "File4/master");
}

/// @brief Call OpenFileStorage() with a valid KeyValueStorage
TEST_F(BtOpenFileStorage, S2_CallWithValidKeyValueStorage)
{  // Create an instance specifier for KeyValueStorage1
    Result<InstanceSpecifier> insKvs1 = InstanceSpecifier::Create("KeyValueStorage1");
    ASSERT_RESULT_SUCCESS(insKvs1);

    // Open FileStorage (Install manifest)
    Result<SharedHandle<FileStorage>> result = OpenFileStorage(insKvs1.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kStorageNotFound);
}

/// @brief Call OpenFileStorage() with a non-existent FileStorage
TEST_F(BtOpenFileStorage, S3_CallWithNonExistentFileStorage)
{
    // Create an instance specifier for a non-existent FileStorage
    Result<InstanceSpecifier> instanceSpecifier = InstanceSpecifier::Create("ImaginaryFileStorage");
    ASSERT_RESULT_SUCCESS(instanceSpecifier);

    // Open FileStorage (Install manifest)
    Result<SharedHandle<FileStorage>> result = OpenFileStorage(instanceSpecifier.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kStorageNotFound);
}

/// @brief A test scenario to run separately to install FileStorage1 for the next tests
TEST_F(BtOpenFileStorageIsolated, InstallFileStorage1)
{
    // Open FileStorage1 to install it
    Result<InstanceSpecifier> insFs1 = InstanceSpecifier::Create("FileStorage1");
    ASSERT_RESULT_SUCCESS(insFs1);
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs1.Value());
    ASSERT_RESULT_SUCCESS(fsRes);

    // Check that the storage was installed
    Filesystem::PathExists(locationFs1UserData);
}

/// @brief Call OpenFileStorage() after deleting the storage directory
TEST_F(BtOpenFileStorageIsolated, S4_CallAfterDeletingStorageDirectory)
{
    Result<InstanceSpecifier> insFs1 = InstanceSpecifier::Create("FileStorage1");
    ASSERT_RESULT_SUCCESS(insFs1);

    // Delete the storage directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationFs1));

    // Attempt to open FileStorage1
    Result<SharedHandle<FileStorage>> result = OpenFileStorage(insFs1.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kIntegrityCorrupted);
}

/// @brief Call OpenFileStorage() after deleting the user_data directory
TEST_F(BtOpenFileStorageIsolated, S5_CallAfterDeletingUserDataDirectory)
{
    Result<InstanceSpecifier> insFs1 = InstanceSpecifier::Create("FileStorage1");
    ASSERT_RESULT_SUCCESS(insFs1);

    // Delete the user_data directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationFs1UserData));

    // Attempt to open FileStorage1
    Result<SharedHandle<FileStorage>> result = OpenFileStorage(insFs1.Value());
    EXPECT_RESULT_ERRORCODE_EQ(result, PerErrc::kIntegrityCorrupted);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
