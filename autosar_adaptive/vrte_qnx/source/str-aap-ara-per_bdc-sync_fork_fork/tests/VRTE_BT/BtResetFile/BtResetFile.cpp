/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1UserData { "/opt/vrte/apps/BtResetFile/var/fs1/user_data/" };
const std::string locationFs2UserData { "/opt/vrte/apps/BtResetFile/var/fs2/user_data/" };
const std::string locationFs3UserData { "/opt/vrte/apps/BtResetFile/var/fs3/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtResetFile/per/initFiles" };

class BtResetFile : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetFile");

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");
        Filesystem::WriteToFile(initLocation + "/init2", "Initial content in file2");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        ASSERT_RESULT_SUCCESS(insFs2Res);
        insFs2 = std::make_unique<InstanceSpecifier>(insFs2Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
    static std::unique_ptr<InstanceSpecifier> insFs2;
};

std::unique_ptr<InstanceSpecifier> BtResetFile::insFs1;
std::unique_ptr<InstanceSpecifier> BtResetFile::insFs2;

class BtResetFileIsolated : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetFile");

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");
        Filesystem::WriteToFile(initLocation + "/init2", "Initial content in file2");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs3Res = InstanceSpecifier::Create("FileStorage3");
        ASSERT_RESULT_SUCCESS(insFs3Res);
        insFs3 = std::make_unique<InstanceSpecifier>(insFs3Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static std::unique_ptr<InstanceSpecifier> insFs3;
};

std::unique_ptr<InstanceSpecifier> BtResetFileIsolated::insFs3;

/// @brief Call function on files that have initial content and their updateStrategy is not DELETE
TEST_F(BtResetFile, S1_InitialContentAndNotDelete)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1" and "File2"
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File1", "Random Data for File1!"));
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "Random Data for File2!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Random Data for File1!");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Random Data for File2!");

    // Call ResetFile
    EXPECT_RESULT_SUCCESS(fs->ResetFile("File1"));
    EXPECT_RESULT_SUCCESS(fs->ResetFile("File2"));

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Initial content in file1");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Initial content in file2");
}

/// @brief Call function on a file that has no initial content and its updateStrategy is DELETE
TEST_F(BtResetFile, S2_NoInitialContentAndDelete)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write Data to file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File3", "Random Data for File3!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File3/master", "Random Data for File3!");

    // Call ResetFile
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File3"));

    // Check if "File3" is deleted
    EXPECT_FALSE(Filesystem::PathExists(locationFs1UserData + "File3"));
}

/// @brief Call function on an already open file
TEST_F(BtResetFile, S3_FileAlreadyOpen)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Open a file
    Result<UniqueHandle<ReadWriteAccessor>> fileHdl = fs->OpenFileReadWrite("File1");
    ASSERT_RESULT_SUCCESS(fileHdl);

    // reset the "File1" while "File1" is currently opened
    EXPECT_RESULT_ERRORCODE_EQ(fs->ResetFile("File1"), PerErrc::kResourceBusy);
}

/// @brief Call function on a file without initial content
TEST_F(BtResetFile, S4_NoInitialFile)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File4", "Random Data for File4!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File4/master", "Random Data for File4!");

    // Call ResetFile
    EXPECT_RESULT_ERRORCODE_EQ(fs->ResetFile("File4"), PerErrc::kInitValueNotAvailable);
}

/// @brief Call function on a file whose initial content file was deleted
TEST_F(BtResetFile, S5_InitialContentDeleted)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "Random Data for File2!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", "Random Data for File2!");

    // Delete initFile "file2"
    Filesystem::DeleteFile(initLocation + "/init2");

    ASSERT_FALSE(Filesystem::PathExists(initLocation + "/init2"));

    // Call ResetFile
    EXPECT_RESULT_ERRORCODE_EQ(fs->ResetFile("File2"), PerErrc::kFileNotFound);
}

/// @brief Call function on a file that has initial content and its updateStrategy is OVERWRITE, in a read-only file storage
TEST_F(BtResetFile, S6_InitialContentAndOverwriteReadOnlyFS)
{
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    Filesystem::WriteToFile(locationFs2UserData + "File1/master", "Random Data for File1!");

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs2UserData + "File1/master", "Random Data for File1!");

    // Call ResetFile
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File1"));

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs2UserData + "File1/master", "Initial content in file1");
}

/// @brief Call function on a file whose crc file was deleted
TEST_F(BtResetFileIsolated, S7_RemoveCrcFile)
{
    // Open FileStorage3 to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs3);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the crc file from the storage using a non-ara::per function
    std::string crcFilePath { locationFs3UserData + "/File1/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Call ResetFile()
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File1"));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
}

/// @brief Call function on a file whose file directory was deleted
TEST_F(BtResetFileIsolated, S8_RemoveFileDir)
{
    // Open FileStorage3 to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs3);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the file's directory from the storage using a non-ara::per function
    std::string filePath { locationFs3UserData + "/File1" };
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(filePath));

    // Call ResetFile
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File1"));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
}

/// @brief Call function on a file whose user_data directory was deleted
TEST_F(BtResetFileIsolated, S9_RemoveUserDataDir)
{
    // Open FileStorage3 to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs3);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the user_data directory from the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationFs3UserData));

    // Call ResetFile
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File1"));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", fileContent));
    ASSERT_EQ(fileContent, std::string("Initial content in file1"));
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
