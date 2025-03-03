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

const std::string g_testName = "BtRecoverFile";
const std::string g_initPath = "/opt/vrte/apps/BtRecoverFile/per/initFiles/";

// User data paths
const std::string g_userDataPath_FS_Red_MooN_CRC = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN_CRC/user_data/";
const std::string g_userDataPath_FS_Red_MooN = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_MooN/user_data/";
const std::string g_userDataPath_FS_Red_CRC = "/opt/vrte/apps/BtRecoverFile/var/FS_Red_CRC/user_data/";

/// @brief Test suite fixture.
class BtRecoverFile : public ::testing::Test
{
protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(g_testName);

        // Setup init file
        Filesystem::CreateFolderRecursive(g_initPath);
        Filesystem::CreateFile(g_initPath + "Init");
        Filesystem::WriteToFile(g_initPath + "Init", g_initContent);
        ASSERT_TRUE(Filesystem::PathExists(g_initPath + "Init"));
        ASSERT_EQ(Filesystem::ReadFromFile(g_initPath + "Init"), g_initContent);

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
    TearDownTestSuite() noexcept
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

/// @brief Test suite fixture.
class BtRecoverFileIsolated : public ::testing::Test
{
protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(g_testName);

        // Setup init file
        Filesystem::CreateFolderRecursive(g_initPath);
        Filesystem::CreateFile(g_initPath + "Init");
        Filesystem::WriteToFile(g_initPath + "Init", g_initContent);
        ASSERT_TRUE(Filesystem::PathExists(g_initPath + "Init"));
        ASSERT_EQ(Filesystem::ReadFromFile(g_initPath + "Init"), g_initContent);

        // Initialize persistency
        ASSERT_RESULT_SUCCESS(ara::core::Initialize());

        // Open all FileStorages (install manifest)
        auto fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
        ASSERT_RESULT_SUCCESS(fsRes);
        g_FS_Red_CRC = fsRes.Value();
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestSuite() noexcept
    {
        // Close all FileStorages
        const ara::per::SharedHandle<ara::per::FileStorage> empty(nullptr);
        g_FS_Red_CRC = empty;

        // De-Initialize persistency
        EXPECT_RESULT_SUCCESS(ara::core::Deinitialize());
    }
};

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
        EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kResourceBusy);
    }

    // at end of scope, file is closed
    {
        // open file as read-write
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(rwaRes);

        // recover file while open for reading and writing
        auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
        EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kResourceBusy);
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
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kFileNotFound);
}

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies corrupted, recovers data.
TEST_F(BtRecoverFile, S3_RecoverAllRedundantCopiesCorrupted)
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

    // corrupt all MOutOfN redundant copies on closed file (N=3)
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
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

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with all MOutOfN redundant copies overwritten, recovers data.
TEST_F(BtRecoverFile, S4_RecoverAllRedundantCopiesOverwritten)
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

    // overwrite all MOutOfN redundant copies on closed file (N=3)
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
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

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling, with master file and all but 1 MOutOfN redundant copies corrupted, recovers data.
TEST_F(BtRecoverFile, S5_RecoverMasterAndMostRedundantCopiesCorrupted)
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

    // corrupt master file and all but one MOutOfN redundant copies (N=3)
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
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
TEST_F(BtRecoverFile, S6_RecoverMasterAndCRCCorrupted)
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
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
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

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy corrupted, recovers data.
TEST_F(BtRecoverFile, S7_RecoverMasterAndSingleRedundantCopyCorrupted)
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

    // corrupt master file and one MOutOfN redundant copy
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File_Red_MooN);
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

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling, with master and 1 MOutOfN redundant copy overwritten, recovers data.
TEST_F(BtRecoverFile, S8_RecoverHalfCopiesIncludingMasterOverwritten)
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

    // overwrite master file and one MOutOfN redundant copy
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File_Red_MooN);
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

/// @brief RecoverFile(...) called on file with only MOutOfN redundancyHandling and initial content, with all redundant copies corrupted, reverted to initial content.
TEST_F(BtRecoverFile, S9_RevertAllRedundantCopiesCorrupted)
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

    // corrupt all MOutOfN redundant copies (N=3)
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File_Red_MooN);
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
TEST_F(BtRecoverFile, S10_RevertMasterCorrupted)
{
    // store copy of CRC file while still in Init state
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File_Red_CRC);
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
TEST_F(BtRecoverFile, S11_RevertCRCCorrupted)
{
    // store copy of CRC file while still in Init state
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File_Red_CRC);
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
TEST_F(BtRecoverFile, S12_DeleteNoInitMasterCorrupted)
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
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File_Red_CRC_NoInit);
    ASSERT_TRUE(rh.CorruptMaster());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC_NoInit);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_CRC->FileExists(g_File_Red_CRC_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on file with only CRC redundancyHandling and no initial content, with CRC file corrupted, deleted.
TEST_F(BtRecoverFile, S13_DeleteNoInitCRCCorrupted)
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
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File_Red_CRC_NoInit);
    ASSERT_TRUE(rh.CorruptCRC());

    // recover file with corrupted implementation file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_Red_CRC_NoInit);
    ASSERT_RESULT_SUCCESS(recRes);

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_CRC->FileExists(g_File_Red_CRC_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on file with initial content but no redundancyHandling, not modified.
TEST_F(BtRecoverFile, S14_NoRedundancyFileNotModified)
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
TEST_F(BtRecoverFile, S15_NoRecoveryNoRedundancyNoInitFile)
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
TEST_F(BtRecoverFile, S16_DeleteNewUnrecoverableFile)
{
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
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File_New);
    ASSERT_TRUE(rh.CorruptCRC());

    // attempt to recover file
    auto recRes = g_FS_Red_CRC->RecoverFile(g_File_New);
    ASSERT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverFile(...) called on non-corrupted file with MOutOfN and CRC redundancyHandling, not modified.
TEST_F(BtRecoverFile, S17_NoChange)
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
TEST_F(BtRecoverFile, S18_NewNoChange)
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

/// @brief RecoverFile(...) called on file with MOutOfN and CRC redundancyHandling and no initial content, with all MOutOfN redundant copies and master copy corrupted, recovery fails
TEST_F(BtRecoverFile, S19_FailRecoveryIfAllFilesCorruptedAndNoInitContent)
{
    // at end of scope, file is closed
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_Moon_CRC_NoInit, mode);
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

    // corrupt master file and all MOutOfN redundant copies (N=3)
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_Moon_CRC_NoInit);
    ASSERT_TRUE(rh.CorruptMOutOfNRange(1, 3));
    ASSERT_TRUE(rh.CorruptMaster());

    // Attempt to recover the file
    EXPECT_RESULT_SUCCESS(g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_Moon_CRC_NoInit));

    // check that recovered file no longer exists
    auto existsRes = g_FS_Red_None->FileExists(g_File_Red_Moon_CRC_NoInit);
    EXPECT_RESULT_VALUE_EQ(existsRes, false);
}

/// @brief RecoverFile(...) called on a file after corrupting the master file and two redundant copies with the same data
TEST_F(BtRecoverFile, S20_CorruptMasterAndTwoRedundantCopiesWithSameData)
{
    // Write to file so that there is init data + new data
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_altText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_altText);
    }

    // Corrupt File_Red_MooN_CRC master and 2 redundant copies by writing into it with non-ara::per functionality
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    rh.OverwriteMaster(std::string("Corrupt data"));
    rh.OverwriteMOutOfNRange(1, 2, std::string("Corrupt data"));

    // Attempt to recover the file
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    for (int i = 1; i <= 3; ++i)
    {
        EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }
    EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_altText);
    }
}

/// @brief RecoverFile(...) called on a file after corrupting three redundant copies with the same data
TEST_F(BtRecoverFile, S21_CorruptThreeRedundantCopiesWithSameData)
{
    // Write to file so that there is init data + new data
    {
        // open file as read-write
        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = g_FS_Red_MooN_CRC->OpenFileReadWrite(g_File_Red_MooN_CRC, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();

        // write data to opened file
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_altText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

        // check opened file contents according to ara::per
        ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
        auto contentRes = rwa->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, g_altText);
    }

    // Corrupt three redundant copies of File_Red_MooN_CRC by writing into it with non-ara::per functionality
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    rh.OverwriteMOutOfNRange(1, 3, std::string("Corrupt data"));

    // Attempt to recover the file
    auto recRes = g_FS_Red_MooN_CRC->RecoverFile(g_File_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // check all corrupted implementation files were recovered
    for (int i = 1; i <= 3; ++i)
    {
        EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
    }
    EXPECT_EQ(g_altText, Filesystem::ReadFromFile(rh.GetPathMaster()));

    // at end of scope, file is closed
    {
        // open file as read-only
        auto raRes = g_FS_Red_MooN_CRC->OpenFileReadOnly(g_File_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check opened file contents according to ara::per
        auto contentRes = ra->ReadText();
        EXPECT_RESULT_VALUE_EQ(contentRes, g_altText);
    }
}

/// @brief RecoverFile(...) called on a file with only CRC redundancyHandling that has had its crc file deleted
TEST_F(BtRecoverFileIsolated, S22_RemoveCrcFile_CrcOnlyFs)
{
    // Open FS_Red_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to the opened file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File_Red_CRC, g_someText));

    // Delete the crc file from the storage using a non-ara::per function
    std::string crcFilePath { g_userDataPath_FS_Red_CRC + g_File_Red_CRC + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Attempt to recover the file
    ASSERT_TRUE(fs->RecoverFile(g_File_Red_CRC));

    // Open file as read-only
    auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(raRes);
    auto ra = std::move(raRes).Value();

    // Check opened file contents according to ara::per
    auto contentRes = ra->ReadText();
    EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
}

/// @brief RecoverFile(...) called on a file with only CRC redundancyHandling that has had the file's directory deleted
TEST_F(BtRecoverFileIsolated, S23_RemoveFileDir_CrcOnlyFs)
{
    // Open FS_Red_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the file's directory from the storage using a non-ara::per function
    std::string filePath { g_userDataPath_FS_Red_CRC + g_File_Red_CRC };
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(filePath));

    // Attempt to recover the file
    ASSERT_TRUE(fs->RecoverFile(g_File_Red_CRC));

    // Open file as read-only
    auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(raRes);
    auto ra = std::move(raRes).Value();

    // Check opened file contents according to ara::per
    auto contentRes = ra->ReadText();
    EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
}

/// @brief RecoverFile(...) called on a file with only CRC redundancyHandling that has had the user_data directory deleted
TEST_F(BtRecoverFileIsolated, S24_RemoveUserDataDir_CrcOnlyFs)
{
    // Open FS_Red_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the user_data directory from the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC));

    // Attempt to recover the file
    ASSERT_TRUE(fs->RecoverFile(g_File_Red_CRC));

    // Open file as read-only
    auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(raRes);
    auto ra = std::move(raRes).Value();

    // Check opened file contents according to ara::per
    auto contentRes = ra->ReadText();
    EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
}

/// @brief RecoverFile(...) called on a file with only CRC redundancyHandling after calling DeleteFile() on it
TEST_F(BtRecoverFileIsolated, S25_CallDeleteFile_CrcOnlyFs)
{
    // Open FS_Red_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Call DeleteFile() to delete the file from storage
    ASSERT_TRUE(fs->DeleteFile(g_File_Red_CRC));

    // Attempt to recover the file
    auto recRes = fs->RecoverFile(g_File_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kFileNotFound);
}

/// @brief RecoverFile(...) called on a file with MOutOfN and CRC redundancyHandling that has had its crc file deleted
TEST_F(BtRecoverFileIsolated, S26_RemoveCrcFile_CrcAndMoonFs)
{
    // Open FS_Red_MooN_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to the opened file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File_Red_MooN_CRC, g_someText));

    // Delete the crc file from the storage using a non-ara::per function and keep the contents
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    const std::string crc_content = Filesystem::ReadFromFile(rh.GetPathCRC());
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(rh.GetPathCRC()));

    // Attempt to recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile(g_File_Red_MooN_CRC));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);

    // Check CRC has been recovered and has the correct value
    ASSERT_TRUE(Filesystem::PathExists(rh.GetPathCRC()));
    ASSERT_EQ(Filesystem::ReadFromFile(rh.GetPathCRC()), crc_content);
}

/// @brief RecoverFile(...) called on a file with MOutOfN and CRC redundancyHandling that has had its crc corrupted.
TEST_F(BtRecoverFileIsolated, S27_CorruptCrcFile_CrcAndMoonFs)
{
    // Open FS_Red_MooN_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to the opened file
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File_Red_MooN_CRC, g_someText));

    // Corrupt the CRC file and take keep the original contents
    tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File_Red_MooN_CRC);
    const std::string crc_content = Filesystem::ReadFromFile(rh.GetPathCRC());
    ASSERT_TRUE(rh.CorruptCRC());

    // Attempt to recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile(g_File_Red_MooN_CRC));

    // Check the content
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);

    // Check CRC has been recovered and has the correct value
    ASSERT_TRUE(Filesystem::PathExists(rh.GetPathCRC()));
    ASSERT_EQ(Filesystem::ReadFromFile(rh.GetPathCRC()), crc_content);
}

/// @brief RecoverFile(...) called on a file with MOutOfN and CRC redundancyHandling that has had the file's directory deleted
TEST_F(BtRecoverFileIsolated, S28_RemoveFileDir_CrcAndMoonFs)
{
    // Open FS_Red_MooN_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the file's directory from the storage using a non-ara::per function
    std::string filePath { g_userDataPath_FS_Red_MooN_CRC + g_File_Red_MooN_CRC };
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(filePath));

    // Attempt to recover the file
    ASSERT_TRUE(fs->RecoverFile(g_File_Red_MooN_CRC));

    // Open file as read-only
    auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(raRes);
    auto ra = std::move(raRes).Value();

    // Check opened file contents according to ara::per
    auto contentRes = ra->ReadText();
    EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
}

/// @brief RecoverFile(...) called on a file with MOutOfN and CRC redundancyHandling that has had the user_data directory deleted
TEST_F(BtRecoverFileIsolated, S29_RemoveUserDataDir_CrcAndMoonFs)
{
    // Open FS_Red_MooN_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Delete the user_data directory from the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC));

    // Attempt to recover the file
    ASSERT_TRUE(fs->RecoverFile(g_File_Red_MooN_CRC));

    // Open file as read-only
    auto raRes = g_FS_Red_CRC->OpenFileReadOnly(g_File_Red_CRC);
    ASSERT_RESULT_SUCCESS(raRes);
    auto ra = std::move(raRes).Value();

    // Check opened file contents according to ara::per
    auto contentRes = ra->ReadText();
    EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
}

/// @brief RecoverFile(...) called on a file with MOutOfN and CRC redundancyHandling after calling ``DeleteFile()`` on it
TEST_F(BtRecoverFileIsolated, S30_CallDeleteFile_CrcAndMoonFs)
{
    // Open FS_Red_MooN_CRC to install the storage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(ara::core::InstanceSpecifier("FS_Red_MooN_CRC"));
    ASSERT_RESULT_SUCCESS(fsRes);
    SharedHandle<FileStorage> fs = fsRes.Value();

    // Call DeleteFile() to delete the file from storage
    ASSERT_TRUE(fs->DeleteFile(g_File_Red_MooN_CRC));

    // Attempt to recover the file
    auto recRes = fs->RecoverFile(g_File_Red_MooN_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kFileNotFound);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully.
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
