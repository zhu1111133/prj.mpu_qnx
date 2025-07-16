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
const std::string locationFs1 = "/opt/vrte/apps/BtResetAllFiles/var/fs1";
const std::string locationFs1UserData = "/opt/vrte/apps/BtResetAllFiles/var/fs1/user_data/";
const std::string locationFs2UserData = "/opt/vrte/apps/BtResetAllFiles/var/fs2/user_data/";
const std::string initLocation = "/opt/vrte/apps/BtResetAllFiles/per/initFiles";

//-----------------------------------------------------------------------------------------------------------------------------------

class BtResetAllFiles : public ::testing::Test
{
public:
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetAllFiles");

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");
        Filesystem::WriteToFile(initLocation + "/init2", "Initial content in file2");
        Filesystem::WriteToFile(initLocation + "/init3", "Initial content in file3");

        TestUtils::setBtLoggingParameters("BtResetAllFiles");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        Result<InstanceSpecifier> insFsUnknownRes = InstanceSpecifier::Create("unknown_fs");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        ASSERT_RESULT_SUCCESS(insFs2Res);
        ASSERT_RESULT_SUCCESS(insFsUnknownRes);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
        insFs2 = std::make_unique<InstanceSpecifier>(insFs2Res.Value());
        insFsUnknown = std::make_unique<InstanceSpecifier>(insFsUnknownRes.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
    static std::unique_ptr<InstanceSpecifier> insFs2;
    static std::unique_ptr<InstanceSpecifier> insFsUnknown;
};

std::unique_ptr<InstanceSpecifier> BtResetAllFiles::insFs1;
std::unique_ptr<InstanceSpecifier> BtResetAllFiles::insFs2;
std::unique_ptr<InstanceSpecifier> BtResetAllFiles::insFsUnknown;

/// @brief ResetAllFiles() is called on a FileStorage that is unknown
TEST_F(BtResetAllFiles, S1_FileStorageIsUnknown)
{
    // Call ResetAllFiles on an unknown FileStorage
    ASSERT_RESULT_ERRORCODE_EQ(ResetAllFiles(*insFsUnknown), PerErrc::kStorageNotFound);
}

/// @brief ResetAllFiles() is called on an empty FileStorage
TEST_F(BtResetAllFiles, S2_FileStorageIsEmpty)
{
    // Check that the FS does not yet exist
    ASSERT_FALSE(Filesystem::PathExists(locationFs1));

    // Call ResetAllFiles on an empty FileStorage
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs1));

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Initial content in file1");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Initial content in file2");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File3/master", "Initial content in file3");
    EXPECT_FALSE(Filesystem::PathExists(locationFs1UserData + "File4"));  // Update strategy = DELETE
}

/// @brief ResetAllFiles() is called while FileStorage is in use
TEST_F(BtResetAllFiles, S3_FileStorageIsInUse)
{
    // Open FileStorage (Install manifest)
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    // Call ResetAllFiles
    ASSERT_RESULT_ERRORCODE_EQ(ResetAllFiles(*insFs1), PerErrc::kResourceBusy);
}

/// @brief ResetAllFiles() is called on a modified FileStorage
TEST_F(BtResetAllFiles, S4_FileStorageIsModified)
{
    {
        // Open FileStorage (Install manifest)
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check that the files are created in FileStorage with content from initial content files
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Initial content in file1");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Initial content in file2");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File3/master", "Initial content in file3");

        // Modify files and content
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File1", "This is the modified content for File1"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "This is the modified content for File2"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File10", "This is a new file"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File11", "This is another new file"));
        ASSERT_RESULT_SUCCESS(fs->DeleteFile("File3"));

        // Check the content
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "This is the modified content for File1");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "This is the modified content for File2");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File10/master", "This is a new file");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File11/master", "This is another new file");
        ASSERT_FALSE(Filesystem::PathExists(locationFs1UserData + "File3"));
        ASSERT_FALSE(Filesystem::PathExists(locationFs1UserData + "File4"));
    }

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs1));

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Initial content in file1");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Initial content in file2");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File3/master", "Initial content in file3");
    EXPECT_FALSE(Filesystem::PathExists(locationFs1UserData + "File4"));
    EXPECT_FALSE(Filesystem::PathExists(locationFs1UserData + "File10"));
    EXPECT_FALSE(Filesystem::PathExists(locationFs1UserData + "File11"));
}

/// @brief A test scenario to run separately to install FileStorage2 for the next tests
TEST_F(BtResetAllFiles, RunIsolated_InstallFileStorage2)
{
    // Open FileStorage2 to install it
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs2UserData + "File1/master", "Initial content in file1");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs2UserData + "File2/master", "Initial content in file2");
}

/// @brief ResetAllFiles() is called on a FileStorage where the crc files have been removed before opening the storage
TEST_F(BtResetAllFiles, S5_RunIsolated_CrcFilesRemovedBeforeOpening)
{
    // Delete the CRC file for each file on the filesystem
    std::string crcFile1Path = locationFs2UserData + "File1/crc";
    std::string crcFile2Path = locationFs2UserData + "File2/crc";
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFile1Path));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFile2Path));

    // Attempt to open the FileStorage
    {
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    }

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

/// @brief ResetAllFiles() is called on a FileStorage where the crc files have been removed after opening the storage
TEST_F(BtResetAllFiles, S6_RunIsolated_CrcFilesRemovedAfterOpening)
{
    {
        // Open FileStorage2 to load the config
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
        ASSERT_RESULT_SUCCESS(fsRes);
    }

    // Delete the CRC file for each file on the filesystem
    std::string crcFile1Path = locationFs2UserData + "File1/crc";
    std::string crcFile2Path = locationFs2UserData + "File2/crc";
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFile1Path));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFile2Path));

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

/// @brief ResetAllFiles() is called on a FileStorage where the file directories have been removed before opening the storage
TEST_F(BtResetAllFiles, S7_RunIsolated_FileDirectoriesRemovedBeforeOpening)
{
    // Delete the file directory for each file on the filesystem
    std::string file1DirPath = locationFs2UserData + "File1";
    std::string file2DirPath = locationFs2UserData + "File2";
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(file1DirPath));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(file2DirPath));

    // Attempt to open the FileStorage
    {
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    }

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

/// @brief ResetAllFiles() is called on a FileStorage where the file directories have been removed after opening the storage
TEST_F(BtResetAllFiles, S8_RunIsolated_FileDirectoriesRemovedAfterOpening)
{
    {
        // Open FileStorage2 to load the config
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
        ASSERT_RESULT_SUCCESS(fsRes);
    }

    // Delete the file directory for each file on the filesystem
    std::string file1DirPath = locationFs2UserData + "File1";
    std::string file2DirPath = locationFs2UserData + "File2";
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(file1DirPath));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(file2DirPath));

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

/// @brief ResetAllFiles() is called on a FileStorage where the user_data directory has been removed before opening the storage
TEST_F(BtResetAllFiles, S9_RunIsolated_UserDataDirRemovedBeforeOpening)
{
    // Delete the user_data directory for each file on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationFs2UserData));

    // Attempt to open the FileStorage
    {
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    }

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

/// @brief ResetAllFiles() is called on a FileStorage where the user_data directory has been removed after opening the storage
TEST_F(BtResetAllFiles, S10_RunIsolated_UserDataDirRemovedAfterOpening)
{
    {
        // Open FileStorage2 to load the config
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
        ASSERT_RESULT_SUCCESS(fsRes);
    }

    // Delete the user_data directory for each file on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationFs2UserData));

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs2));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File2", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file2"));
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
