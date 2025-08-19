/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

#include <gtest/gtest.h>

#include <string>

// file storages
static ara::per::SharedHandle<ara::per::FileStorage> g_FS_Red_MooN_CRC;
static ara::per::SharedHandle<ara::per::FileStorage> g_FS_Red_MooN;
static ara::per::SharedHandle<ara::per::FileStorage> g_FS_Red_CRC;
static ara::per::SharedHandle<ara::per::FileStorage> g_FS_Red_None;

// file names
static const std::string g_File_Red_MooN_CRC = "File_Red_MooN_CRC";
static const std::string g_File_Red_MooN = "File_Red_MooN";
static const std::string g_File_Red_CRC = "File_Red_CRC";
static const std::string g_File_Red_None = "File_Red_None";
static const std::string g_File_Red_Moon_CRC_NoInit = "File_Red_MooN_CRC_NoInit";
static const std::string g_File_Red_MooN_NoInit = "File_Red_MooN_NoInit";
static const std::string g_File_Red_CRC_NoInit = "File_Red_CRC_NoInit";
static const std::string g_File_Red_None_NoInit = "File_Red_None_NoInit";
static const std::string g_File_Does_Not_Exist = "File_Does_Not_Exist";
static const std::string g_File_New = "File_New";

// file content
static const std::string g_initContent = "init content";
static const std::string g_someText = "some text";
static const std::string g_altText = "alt text";

/// @brief Test suite fixture.
class BtRecoverFile : public ::testing::Test
{
public:
    // data members
    static const std::string name;
    static const std::string initPath;
    static const std::string userDataPath_FS_Red_MooN_CRC;
    static const std::string userDataPath_FS_Red_MooN;
    static const std::string userDataPath_FS_Red_CRC;
    static const std::string userDataPath_FS_Red_None;

protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(name);

        // Setup init file
        Filesystem::CreateFolderRecursive(initPath);
        Filesystem::CreateFile(initPath + "Init");
        Filesystem::WriteToFile(initPath + "Init", g_initContent);
        ASSERT_TRUE(Filesystem::PathExists(initPath + "Init"));
        ASSERT_EQ(Filesystem::ReadFromFile(initPath + "Init"), g_initContent);

        // Initialize persistency
        ASSERT_RESULT_SUCCESS(ara::core::Initialize());

        // Open all FileStorages (install manifest)
        auto fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
        ASSERT_RESULT_SUCCESS(fsRes);
        g_FS_Red_MooN_CRC = fsRes.Value();

        fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN"));
        ASSERT_RESULT_SUCCESS(fsRes);
        g_FS_Red_MooN = fsRes.Value();

        fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
        ASSERT_RESULT_SUCCESS(fsRes);
        g_FS_Red_CRC = fsRes.Value();

        fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_None"));
        ASSERT_RESULT_SUCCESS(fsRes);
        g_FS_Red_None = fsRes.Value();
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestCase() noexcept
    {
        // Close all FileStorages
        const ara::per::SharedHandle<ara::per::FileStorage> empty(nullptr);
        g_FS_Red_MooN_CRC = empty;
        g_FS_Red_MooN = empty;
        g_FS_Red_CRC = empty;
        g_FS_Red_None = empty;

        // De-Initialize persistency
        EXPECT_RESULT_SUCCESS(ara::core::Deinitialize());
    }
};

// define data members
const std::string BtRecoverFile::name = "BtRecoverFile";
const std::string BtRecoverFile::initPath = "/opt/vrte/apps/BtRecoverFile/per/initFiles/";
const std::string BtRecoverFile::userDataPath_FS_Red_MooN_CRC = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/"
                                                                "user_data/";
const std::string BtRecoverFile::userDataPath_FS_Red_MooN = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/user_data/";
const std::string BtRecoverFile::userDataPath_FS_Red_CRC = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/user_data/";
const std::string BtRecoverFile::userDataPath_FS_Red_None = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_None/user_data/";

/// @brief RecoverFile(...) called on an already opened file -> kResourceBusy.
TEST_F(BtRecoverFile, S1_AlreadyOpenFile)
{
    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);

        // recover file while open for reading
        auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
        EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kResourceBusy);
    }

    // at end of scope, file is closed
    {
        // open file as read-write
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(rwaRes);

        // recover file while open for reading and writing
        auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
        EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kResourceBusy);
    }
}

/// @brief RecoverFile(...) called on a non-existent file -> kFileNotFound
TEST_F(BtRecoverFile, S2_NonExistentFile)
{
    // check that file does not exist
    auto existsRes = g_FS_Red_MooN_CRC->FileExists(g_File_Does_Not_Exist);
    ASSERT_RESULT_VALUE_EQ(existsRes, false);

    // attempt to recover non-existent file
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Does_Not_Exist);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kFileNotFound);
}

/// @brief RecoverFile(...) called on inaccessible file (EACCESS) -> kPhysicalStorageFailure.
/// @note Skipped because chmod doesn't affect root - enable when this can be run as non-root user (check WI #29307).
TEST_F(BtRecoverFile, S3_InaccessibleFile)
{
    /// @attention Test is currently skipped.
    GTEST_SKIP() << "Skipped because chmod doesn't affect root - enable when this can be run as non-root user "
                    "(check WI #29307)";
}

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups corrupted, recovers data.
TEST_F(BtRecoverFile, S4_RecoverAllBackupsCorrupted)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt all MOutOfN backups on closed file (N=3)
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    ASSERT_TRUE(rh.CorruptMOutOfNRange(1, 3));

    // recover file with corrupted implementation files
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    for (int i = 1; i <= 3; ++i)
    {
        EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN backups overwritten, recovers data.
TEST_F(BtRecoverFile, S5_RecoverAllBackupsOverwritten)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // overwrite all MOutOfN backups on closed file (N=3)
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    ASSERT_TRUE(rh.TruncateMOutOfNRange(1, 3));
    ASSERT_TRUE(rh.OverwriteMOutOfNRange(1, 3, g_altText));

    // recover file with overwritten implementation files
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    for (int i = 1; i <= 3; ++i)
    {
        EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN backups corrupted, recovers data.
TEST_F(BtRecoverFile, S6_RecoverMasterAndMostBackupsCorrupted)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt master file and all but one MOutOfN backups (N=3)
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    ASSERT_TRUE(rh.CorruptMOutOfNRange(1, 2));
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation files
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    for (int i = 1; i <= 2; ++i)
    {
        EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }
    EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with master and CRC file corrupted, recovers data.
TEST_F(BtRecoverFile, S7_RecoverMasterAndCRCCorrupted)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt master and CRC files
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    const std::string oldCRCContent = Filesystem::ReadFromFile(rh.GetPathCRC());
    ASSERT_TRUE(rh.CorruptCRC());
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation files
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    EXPECT_EQ(oldCRCContent, Filesystem::ReadFromFile(rh.GetPathCRC()));
    EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups corrupted, recovers data.
TEST_F(BtRecoverFile, S8_RecoverMasterAndSingleBackupCorrupted)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN->OpenFileReadWrite(g_File_Red_MooN, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt master file and one MOutOfN backup
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN, g_File_Red_MooN);
    ASSERT_TRUE(rh.CorruptMOutOfNSingle(1));
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation files
    auto recRes = g_FS_Red_MooN->RecoverFile(g_File_Red_MooN);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(1)));
    EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN->OpenFileReadOnly(g_File_Red_MooN);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN backups overwritten, recovers data.
TEST_F(BtRecoverFile, S9_RecoverHalfCopiesIncludingMasterOverwritten)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN->OpenFileReadWrite(g_File_Red_MooN, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // overwrite master file and one MOutOfN backup
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN, g_File_Red_MooN);
    ASSERT_TRUE(rh.TruncateMOutOfNSingle(1));
    ASSERT_TRUE(rh.OverwriteMOutOfNSingle(1, g_altText));
    ASSERT_TRUE(rh.TruncateMaster());
    ASSERT_TRUE(rh.OverwriteMaster(g_altText));

    // recover file with overwritten implementation files
    auto recRes = g_FS_Red_MooN->RecoverFile(g_File_Red_MooN);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all implementation files were converted
    EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(1)));
    EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN->OpenFileReadOnly(g_File_Red_MooN);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_altText);
    }
}

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling and initial content, with all backups corrupted, reverted to initial content.
TEST_F(BtRecoverFile, S10_RevertAllBackupsCorrupted)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN->OpenFileReadWrite(g_File_Red_MooN, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt all MOutOfN backups (N=3)
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_MooN, g_File_Red_MooN);
    ASSERT_TRUE(rh.CorruptMOutOfNRange(1, 3));

    // recover file with corrupted implementation files
    auto recRes = g_FS_Red_MooN->RecoverFile(g_File_Red_MooN);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all implementation files were reverted to initial content
    for (int i = 1; i <= 3; ++i)
    {
        EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }
    EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN->OpenFileReadOnly(g_File_Red_MooN);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
    }
}

/// @brief RecoverFile(...) called on file with only CRC redundancyHandling and initial content, with master file corrupted, reverted to initial content.
TEST_F(BtRecoverFile, S11_RevertMasterCorrupted)
{
    // store copy of CRC file while still in Init state
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_CRC, g_File_Red_CRC);
    const std::string initContentCRC = Filesystem::ReadFromFile(rh.GetPathCRC());

    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_CRC->OpenFileReadWrite(g_File_Red_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt master file
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all implementation files were reverted to initial content
    EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
    EXPECT_EQ(initContentCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
    }
}

/// @brief RecoverFile(...) called on file with only CRC redundancyHandling and initial content, with CRC file corrupted, reverted to initial content.
TEST_F(BtRecoverFile, S12_RevertCRCCorrupted)
{
    // store copy of CRC file while still in Init state
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_CRC, g_File_Red_CRC);
    const std::string initContentCRC = Filesystem::ReadFromFile(rh.GetPathCRC());

    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_CRC->OpenFileReadWrite(g_File_Red_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt CRC file
    ASSERT_TRUE(rh.CorruptCRC());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all implementation files were reverted to initial content
    EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
    EXPECT_EQ(initContentCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
    }
}

/// @brief RecoverFile(...) called on file with only CRC redundancyHandling and no initial content, with master file corrupted, deleted.
TEST_F(BtRecoverFile, S13_DeleteNoInitMasterCorrupted)
{
    // at end of scope, file is closed
    {
        // create file and open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_CRC->OpenFileReadWrite(g_File_Red_CRC_NoInit, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt master file
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_CRC, g_File_Red_CRC_NoInit);
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC_NoInit);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_CRC->FileExists(g_File_Red_CRC_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.
TEST_F(BtRecoverFile, S14_DeleteNoInitCRCCorrupted)
{
    // at end of scope, file is closed
    {
        // create open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_CRC->OpenFileReadWrite(g_File_Red_CRC_NoInit, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt CRC file
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_CRC, g_File_Red_CRC_NoInit);
    ASSERT_TRUE(rh.CorruptCRC());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC_NoInit);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_CRC->FileExists(g_File_Red_CRC_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on file with initial content but no redundancyHandling, not modified.
TEST_F(BtRecoverFile, S15_NoRedundancyFileNotModified)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_None->OpenFileReadWrite(g_File_Red_None, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // recover modified file
    auto recRes = g_FS_Red_None->RecoverFile(g_File_Red_None);
    ASSERT_RESULT_SUCCESS(recRes);

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_None->OpenFileReadOnly(g_File_Red_None);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on file with no initial content or redundancyHandling, not modified.
TEST_F(BtRecoverFile, S16_NoRecoveryNoRedundancyNoInitFile)
{
    // at end of scope, file is closed
    {
        // create open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_None->OpenFileReadWrite(g_File_Red_None_NoInit, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // recover modified file
    auto recRes = g_FS_Red_None->RecoverFile(g_File_Red_None_NoInit);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file still exists
    auto existsRes = g_FS_Red_None->FileExists(g_File_Red_None_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, true);

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_None->OpenFileReadOnly(g_File_Red_None_NoInit);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on new file with only CRC redundancyHandling, with CRC file corrupted, deleted.
/// @note Skipped because ResetFile(...) does not delete files that are not mentioned in the manifest (check WI #35382).
TEST_F(BtRecoverFile, S17_DeleteNewUnrecoverableFile)
{
    /// @attention Test is currently skipped.
    GTEST_SKIP() << "Skipped because ResetFile(...) does not delete files that are not mentioned in the manifest "
                 << "(check WI #35382)";

    // at end of scope, file is closed
    {
        // create new file and open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_CRC->OpenFileReadWrite(g_File_New, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // corrupt CRC file
    tests::RedundancyHelper rh(BtRecoverFile::userDataPath_FS_Red_CRC, g_File_New);
    ASSERT_TRUE(rh.CorruptCRC());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_New);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_CRC->FileExists(g_File_New);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
TEST_F(BtRecoverFile, S18_NoChange)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // recover modified file
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief RecoverFile(...) called on new non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
TEST_F(BtRecoverFile, S19_NewNoChange)
{
    // at end of scope, file is closed
    {
        // create new file and open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_New, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
    }

    // recover modified file
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_New);
    ASSERT_RESULT_SUCCESS(recRes);

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_New);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
    }
}

/// @brief Call function on a file that has had its crc file deleted, with only CRC redundancy configured
TEST_F(BtRecoverFile, S19_RunIsolated_RemoveCrcFile_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Open FS_Red_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the CRC file on the filesystem
    std::string crcFilePath { userDataPath_FS_Red_CRC + g_File_Red_CRC + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Call RecoverFile
    ASSERT_RESULT_SUCCESS(fs->RecoverFile(g_File_Red_CRC));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File_Red_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
}

/// @brief Call function on a file that has had the file's directory deleted, with only CRC redundancy configured
TEST_F(BtRecoverFile, S20_RunIsolated_RemoveFileDir_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Open FS_Red_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the whole file's directory on the filesystem
    std::string filePath { userDataPath_FS_Red_CRC + g_File_Red_CRC };
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(filePath));

    // Call RecoverFile
    auto recRes = fs->RecoverFile(g_File_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kFileNotFound);
}

/// @brief Call function on a file that has had the user_data directory deleted, with only CRC redundancy configured
TEST_F(BtRecoverFile, S21_RunIsolated_RemoveUserDataDir_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Open FS_Red_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(userDataPath_FS_Red_CRC));

    // Call RecoverFile
    auto recRes = fs->RecoverFile(g_File_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kFileNotFound);
}

/// @brief Call function on a file that has had its crc file deleted, with redundancy and CRC configured
TEST_F(BtRecoverFile, S22_RunIsolated_RemoveCrcFile_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Open FS_Red_MooN_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write some content to the file
    std::string contentToWrite = "some new text";
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File_Red_MooN_CRC, contentToWrite));

    // Delete the CRC file on the filesystem
    std::string crcFilePath { userDataPath_FS_Red_MooN_CRC + g_File_Red_MooN_CRC + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Call RecoverFile
    ASSERT_RESULT_SUCCESS(fs->RecoverFile(g_File_Red_MooN_CRC));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, contentToWrite);
}

/// @brief Call function on a file that has had the file's directory deleted, with redundancy and CRC configured
TEST_F(BtRecoverFile, S23_RunIsolated_RemoveFileDir_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Open FS_Red_MooN_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the whole file's directory on the filesystem
    std::string filePath { userDataPath_FS_Red_MooN_CRC + g_File_Red_MooN_CRC };
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(filePath));

    // Call RecoverFile
    auto recRes = fs->RecoverFile(g_File_Red_MooN_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kFileNotFound);
}

/// @brief Call function on a file that has had the user_data directory deleted, with redundancy and CRC configured
TEST_F(BtRecoverFile, S24_RunIsolated_RemoveUserDataDir_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Open FS_Red_MooN_CRC to load the config
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(userDataPath_FS_Red_MooN_CRC));

    // Call RecoverFile
    auto recRes = fs->RecoverFile(g_File_Red_MooN_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, ara::per::PerErrc::kFileNotFound);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully.
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
