/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#ifdef ENABLE_LOGGER
    #include "dlt/dlt.h"

    #include "ara/log/logger.h"
using namespace ara::log;
#endif

#include <gmock/gmock.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtGetFileInfo/var/fs1" };
const std::string locationFs1UserData { locationFs1 + "/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtGetFileInfo/per/initFiles" };

class BtGetFileInfo : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetFileInfo");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    void
    setUpInitialFiles()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetFileInfo");

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Installed content from FileStorage1 initial content init1");
        Filesystem::WriteToFile(initLocation + "/init2", "Installed content from FileStorage1 initial content init2");
        Filesystem::WriteToFile(initLocation + "/init3", "Installed content from FileStorage1 initial content init3");
        Filesystem::WriteToFile(initLocation + "/init4", "Installed content from FileStorage1 initial content init4");
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
};

std::unique_ptr<InstanceSpecifier> BtGetFileInfo::insFs1;

/// @brief GetFileInfo() called after UpdatePersistency() called with original manifest
TEST_F(BtGetFileInfo, S1_CallAfterUpdateWithOriginalManifest)
{
    // Create the initial files
    setUpInitialFiles();

    // Check if storage folder exists
    ASSERT_FALSE(Filesystem::PathExists(locationFs1));

    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check the file info before UpdatePersistency is called
        auto fileInfo = fs->GetFileInfo("File1");
        ASSERT_RESULT_SUCCESS(fileInfo);
        ASSERT_FILE_STATE_EQ(
            fileInfo, FileCreationState::kCreatedDuringInstallion, FileModificationState::kModifiedDuringUpdate);
    }  // Close FileStorage

    // Call UpdatePersistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Check if storage folder exists
    ASSERT_TRUE(Filesystem::PathExists(locationFs1));
    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check the file info after UpdatePersistency is called
        auto fileInfo = fs->GetFileInfo("File1");
        ASSERT_RESULT_SUCCESS(fileInfo);
        ASSERT_FILE_STATE_EQ(
            fileInfo, FileCreationState::kCreatedDuringInstallion, FileModificationState::kModifiedDuringUpdate);

        // Check creationTime, modificationTime and accessTime values are valid times
        struct stat st;
        String masterFile = locationFs1UserData + "File1/master";
        ASSERT_NE(stat((masterFile.c_str()), &st), -1);
        std::uint64_t realCreationTime = 0;
        std::uint64_t realModificationTime = (st.st_mtim.tv_sec * 1000000000) + st.st_mtim.tv_nsec;
        std::uint64_t realAccessTime = (st.st_atim.tv_sec * 1000000000) + st.st_atim.tv_nsec;

        ASSERT_EQ(fileInfo.Value().creationTime, realCreationTime);
        ASSERT_EQ(fileInfo.Value().modificationTime, realModificationTime);
        ASSERT_EQ(fileInfo.Value().accessTime, realAccessTime);
    }
}

/// @brief GetFileInfo() called after UpdatePersistency() called with new manifest
TEST_F(BtGetFileInfo, S2_CallAfterUpdateWithNewManifest)
{
    // Check if storage folder still exists
    ASSERT_TRUE(Filesystem::PathExists(locationFs1));

    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check the file info before UpdatePersistency is called
        auto fileInfo = fs->GetFileInfo("File1");
        ASSERT_RESULT_SUCCESS(fileInfo);
        ASSERT_FILE_STATE_EQ(
            fileInfo, FileCreationState::kCreatedDuringInstallion, FileModificationState::kModifiedDuringUpdate);
    }  // Close FileStorage

    // Call UpdatePersistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Check if storage folder exists
    ASSERT_TRUE(Filesystem::PathExists(locationFs1));

    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check the file info after UpdatePersistency is called
        auto fileInfo = fs->GetFileInfo("File1");
        ASSERT_RESULT_SUCCESS(fileInfo);

        // Check the file info after OpenFileReadWrite is called with a new file
        ASSERT_FILE_STATE_EQ(
            fileInfo, FileCreationState::kCreatedDuringInstallion, FileModificationState::kModifiedDuringUpdate);

        auto file2Info = fs->GetFileInfo("File2");
        ASSERT_RESULT_SUCCESS(file2Info);
        ASSERT_FILE_STATE_EQ(
            file2Info, FileCreationState::kCreatedDuringUpdate, FileModificationState::kModifiedDuringUpdate);

        ASSERT_RESULT_SUCCESS(fs->OpenFileReadWrite("File3"));
        auto file3Info = fs->GetFileInfo("File3");
        ASSERT_RESULT_SUCCESS(file3Info);
        ASSERT_FILE_STATE_EQ(
            file3Info, FileCreationState::kCreatedByApplication, FileModificationState::kModifiedByApplication);
    }
}

/// @brief GetFileInfo() called after RecoverFile() called
TEST_F(BtGetFileInfo, S3_CallAfterRecoverFileForNewFile)
{
    // Create the initial files
    setUpInitialFiles();

    //  Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete File1 master directory so that RecoverFile() resets it
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(locationFs1UserData + "File1/master"));

    // Call RecoverFile
    ASSERT_TRUE(fs->RecoverFile("File1"));

    // Check the file info after RecoverFile is called with a new file
    auto file1Info = fs->GetFileInfo("File1");
    ASSERT_RESULT_SUCCESS(file1Info);
    ASSERT_FILE_STATE_EQ(
        file1Info, FileCreationState::kCreatedDuringRecovery, FileModificationState::kModifiedDuringRecovery);
}

/// @brief GetFileInfo() called after ResetAllFiles() called with deleted file existing
TEST_F(BtGetFileInfo, S4_CallAfterResetAllFilesWithDeletedFileExisting)
{
    auto file1InfoBefore = Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    auto file2InfoBefore = Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    auto file3InfoBefore = Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    auto file1InfoAfter = Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    auto file2InfoAfter = Result<FileInfo>::FromError(PerErrc::kFileNotFound);
    auto file3InfoAfter = Result<FileInfo>::FromError(PerErrc::kFileNotFound);

    // Create the initial files
    setUpInitialFiles();

    // Call ResetAllFiles (on an empty FileStorage)
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs1));

    {
        // Open FileStorage (Install manifest)
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Modify files and content
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File1", "This is the modified content for File1"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "This is the modified content for File2"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File10", "This is a new file"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File11", "This is another new file"));

        // Check the file info
        file1InfoBefore = fs->GetFileInfo("File1");
        file2InfoBefore = fs->GetFileInfo("File2");
        file3InfoBefore = fs->GetFileInfo("File3");

        ASSERT_FILE_STATE_EQ(
            file1InfoBefore, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedByApplication);
        ASSERT_FILE_STATE_EQ(
            file2InfoBefore, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedByApplication);
        ASSERT_FILE_STATE_EQ(
            file3InfoBefore, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedDuringReset);

        ASSERT_RESULT_SUCCESS(fs->DeleteFile("File3"));

        // Call GetFileInfo to deleted file
        file3InfoAfter = fs->GetFileInfo("File3");
        ASSERT_RESULT_ERRORCODE_EQ(file3InfoAfter, PerErrc::kFileNotFound);
    }

    // for times update of GetFileInfo
    sleep(2);

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insFs1));

    {
        // Open FileStorage
        auto fsHdlRes = ara::per::OpenFileStorage(*insFs1);
        ASSERT_TRUE(fsHdlRes);

        auto fs = fsHdlRes.Value();

        // Check the file info
        file1InfoAfter = fs->GetFileInfo("File1");
        file2InfoAfter = fs->GetFileInfo("File2");
        file3InfoAfter = fs->GetFileInfo("File3");

        ASSERT_FILE_TIME_CMP(file1InfoBefore, file1InfoAfter, true);
        ASSERT_FILE_TIME_CMP(file2InfoBefore, file2InfoAfter, true);
        ASSERT_FILE_TIME_CMP(file3InfoBefore, file3InfoAfter, true);
        ASSERT_FILE_STATE_EQ(
            file1InfoAfter, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedDuringReset);
        ASSERT_FILE_STATE_EQ(
            file2InfoAfter, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedDuringReset);
        ASSERT_FILE_STATE_EQ(
            file3InfoAfter, FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedDuringReset);
    }
}

/// @brief GetFileInfo() called before and after a read-only operation will have .accessTime updated
TEST_F(BtGetFileInfo, S5_ReadOnlyOpUpdatesAtime)
{
    // Create the initial files
    setUpInitialFiles();

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Get pre file info
    Result<FileInfo> fileInfoPreRes = fs->GetFileInfo("File1");
    ASSERT_RESULT_SUCCESS(fileInfoPreRes);

    // Perform read-only operation on file (must read at least 1 byte)
    std::string content;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, "File1", content));
    ASSERT_FALSE(content.empty());

    // Get post file info
    Result<FileInfo> fileInfoPostRes = fs->GetFileInfo("File1");
    ASSERT_RESULT_SUCCESS(fileInfoPostRes);

    // Check that accessTime advanced
    ASSERT_GE(fileInfoPostRes->accessTime, fileInfoPreRes->accessTime);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
