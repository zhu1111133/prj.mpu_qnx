/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/recovery.h"

#include "ara/core/initialization.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <vector>

using ara::per::RecoveryReportKind;

// file names
// MOutOfN & CRC
static const std::string g_File1_Red_MooN_CRC = "File1_Red_MooN_CRC";
static const std::string g_File2_Red_MooN_CRC = "File2_Red_MooN_CRC";
static const std::string g_File3_Red_MooN_CRC = "File3_Red_MooN_CRC";
static const std::string g_File4_Red_MooN_CRC = "File4_Red_MooN_CRC";
static const std::string g_File5_Red_MooN_CRC = "File5_Red_MooN_CRC";
static const std::string g_File6_Red_MooN_CRC = "File6_Red_MooN_CRC";
static const std::string g_File7_Red_MooN_CRC_New = "File7_Red_MooN_CRC_New";
// Files installed in the storage when it is opened
static const std::vector<std::string> g_Red_MooN_CRC_files = { g_File1_Red_MooN_CRC, g_File2_Red_MooN_CRC,
                                                               g_File3_Red_MooN_CRC, g_File4_Red_MooN_CRC,
                                                               g_File5_Red_MooN_CRC, g_File6_Red_MooN_CRC };
// MOutOfN
static const std::string g_File1_Red_MooN = "File1_Red_MooN";
static const std::string g_File2_Red_MooN = "File2_Red_MooN";
static const std::string g_File3_Red_MooN = "File3_Red_MooN";
static const std::string g_File4_Red_MooN_NoInit = "File4_Red_MooN_NoInit";
// CRC
static const std::string g_File1_Red_CRC = "File1_Red_CRC";
static const std::string g_File2_Red_CRC = "File2_Red_CRC";
static const std::string g_File3_Red_CRC_New = "File3_Red_CRC_New";
static const std::string g_File4_Red_CRC_NoInit = "File4_Red_CRC_NoInit";
static const std::string g_File5_Red_CRC_NoInit = "File5_Red_CRC_NoInit";
// None
static const std::string g_File1_Red_None = "File1_Red_None";
static const std::string g_File2_Red_None_New = "File2_Red_None_New";

// file content
static const std::string g_initContent = "init content";
static const std::string g_someText = "some text";
static const std::string g_altText = "alt text";

// user_data
const std::string g_testName = "BtRecoverAllFiles";
const std::string g_initPath = "/opt/vrte/apps/BtRecoverAllFiles/per/initFiles/";
const std::string g_userDataPath_FS_Red_MooN_CRC = "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN_CRC/user_data/";
const std::string g_userDataPath_FS_Red_MooN = "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_MooN/user_data/";
const std::string g_userDataPath_FS_Red_CRC = "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_CRC/user_data/";
const std::string g_userDataPath_FS_Red_None = "/opt/vrte/apps/BtRecoverAllFiles/var/FS_Red_None/user_data/";

// Expectation variables
std::map<ara::core::String, ara::per::RecoveryReportKind> g_expectedReportedElements;

/// @brief Test suite fixture.
class BtRecoverAllFiles : public ::testing::Test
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
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestSuite() noexcept
    {
        // De-Initialize persistency
        EXPECT_RESULT_SUCCESS(ara::core::Deinitialize());
    }
};

/// @brief Test suite fixture.
class BtRecoverAllFilesIsolated : public ::testing::Test
{
protected:
    // Sets the arguments of the called callback function to global variables and sets the callback flags
    static void
    recoverCallback(ara::core::InstanceSpecifier storage,
                    ara::per::RecoveryReportKind recoveryReportKind,
                    ara::core::Vector<ara::core::String> reportedElements,
                    ara::core::Vector<uint8_t> reportedInstances)
    {
        (void)storage;
        (void)reportedInstances;

        if (g_expectedReportedElements.empty())
        {
            // If there are no expected elements, there's no need to do anything
            return;
        }

        for (auto& reportedElement : reportedElements)
        {
            auto it = g_expectedReportedElements.find(reportedElement);
            if (it != g_expectedReportedElements.end())
            {
                // Reported element was added to the expected elements map, check if RecoveryReportKind is a match
                if (it->second == recoveryReportKind)
                {
                    // Perfect match, remove the entry from the map to indicate that it was reported as expected
                    g_expectedReportedElements.erase(it);
                }
            }
        }
    }

    static testing::AssertionResult
    verifyRecoveryCallbackExpectation()
    {
        if (g_expectedReportedElements.empty())
        {
            // If the g_expectedReportedElements vector is empty, all the expected values have been cleared by callbacks
            return testing::AssertionSuccess() << "All expected reported elements cleared";
        }
        else
        {
            ara::core::String missedExpectations {};
            for (auto& expectedElement : g_expectedReportedElements)
            {
                missedExpectations += expectedElement.first;
                missedExpectations += ", ";
            }

            return testing::AssertionFailure()
                   << "the following expected elements were not found in the recovery callback: " << missedExpectations;
        }
    }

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
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestSuite() noexcept
    {
        // De-Initialize persistency
        EXPECT_RESULT_SUCCESS(ara::core::Deinitialize());
    }
};

/// @brief RecoverAllFiles(...) called on already opened file storage -> kResourceBusy.
TEST_F(BtRecoverAllFiles, S1_AlreadyOpenFileStorage)
{
    const ara::core::InstanceSpecifier is_Red_MooN_CRC("FS_Red_MooN_CRC");

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // recover all files in opened storage
        auto recRes = ara::per::RecoverAllFiles(is_Red_MooN_CRC);
        EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kResourceBusy);
    }
}

/// @brief RecoverAllFiles(...) called on a non-existent file storage -> kStorageNotFound.
TEST_F(BtRecoverAllFiles, S2_NonExistentFileStorage)
{
    const ara::core::InstanceSpecifier is_Does_Not_Exist("FS_Does_Not_Exist");

    // attempt to recover all files in non-existent storage
    // unfortunately there is no way to check (through ara-per) that the storage does not exist beforehand
    auto recRes = ara::per::RecoverAllFiles(is_Does_Not_Exist);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kStorageNotFound);
}

/// @brief RecoverAllFiles(...) called on file storage with a variety of new and existing modified files with MOutOfN and CRC redundancyHandling.
TEST_F(BtRecoverAllFiles, S3_RecoverMOutOfNAndCRC)
{
    // storage specifier
    const ara::core::InstanceSpecifier is_Red_MooN_CRC("FS_Red_MooN_CRC");

    // store initial CRC value
    // all files should have the same value, since they have the same initial content and CRC algorithm
    std::string initContentCRC;
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File1_Red_MooN_CRC);
        initContentCRC = Filesystem::ReadFromFile(rh.GetPathCRC());
    }

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // names of all files we want to use
        const std::array<std::string, 7> FileArray_Red_MooN_CRC {
            // these files exist in the manifest and are created on installation
            g_File1_Red_MooN_CRC,
            g_File2_Red_MooN_CRC,
            g_File3_Red_MooN_CRC,
            g_File4_Red_MooN_CRC,
            g_File5_Red_MooN_CRC,
            g_File6_Red_MooN_CRC,
            // this file does not exist in the manifest, and opening it will create it
            g_File7_Red_MooN_CRC_New
        };

        // go through all the files we want to use
        for (auto&& fileName : FileArray_Red_MooN_CRC)
        {
            SCOPED_TRACE(fileName);

            // at end of scope, files are closed
            {
                // open files as read-write
                // this will also create any files that don't already exist
                constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
                auto rwaRes = FS_Red_MooN_CRC->OpenFileReadWrite(fileName, mode);
                ASSERT_RESULT_SUCCESS(rwaRes);
                auto rwa = std::move(rwaRes).Value();

                // write data to opened files
                ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
                ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

                // check opened files' content according to ara::per
                ASSERT_RESULT_SUCCESS(rwa->SetPosition(0ULL));
                auto contentRes = rwa->ReadText();
                ASSERT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }
    }

    // store someText CRC value
    // all files should have the same value, since they have the same content and CRC algorithm
    std::string someTextCRC;

    // corrupt all MOutOfN redundant copies on File1 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File1_Red_MooN_CRC);
        someTextCRC = Filesystem::ReadFromFile(rh.GetPathCRC());
        EXPECT_TRUE(rh.CorruptMOutOfNRange(1, 3));
    }

    // overwrite all MOutOfN redundant copies on File2 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File2_Red_MooN_CRC);
        EXPECT_TRUE(rh.TruncateMOutOfNRange(1, 3));
        EXPECT_TRUE(rh.OverwriteMOutOfNRange(1, 3, g_altText));
    }

    // corrupt master file and all but one MOutOfN redundant copies on File3 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File3_Red_MooN_CRC);
        EXPECT_TRUE(rh.CorruptMaster());
        EXPECT_TRUE(rh.CorruptMOutOfNRange(1, 2));
    }

    // corrupt master and CRC files on File4
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File4_Red_MooN_CRC);
        EXPECT_TRUE(rh.CorruptMaster());
        EXPECT_TRUE(rh.CorruptCRC());
    }

    // corrupt master and CRC files and all MOutOfN redundant copies on File5 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File5_Red_MooN_CRC);
        EXPECT_TRUE(rh.CorruptMaster());
        EXPECT_TRUE(rh.CorruptCRC());
        EXPECT_TRUE(rh.CorruptMOutOfNRange(1, 3));
    }

    // don't modify File6 or File7

    // recover all files in closed storage
    auto recRes = ara::per::RecoverAllFiles(is_Red_MooN_CRC);
    ASSERT_RESULT_SUCCESS(recRes);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // names of files we expect to be recovered or unmodified
        const std::array<std::string, 6> FilesRecUnm_Red_MooN_CRC = { g_File1_Red_MooN_CRC,
                                                                      g_File2_Red_MooN_CRC,
                                                                      g_File3_Red_MooN_CRC,
                                                                      g_File4_Red_MooN_CRC,
                                                                      // not File5
                                                                      g_File6_Red_MooN_CRC,
                                                                      g_File7_Red_MooN_CRC_New };

        // go through all files we expect to be recovered or unmodified
        for (auto&& fileName : FilesRecUnm_Red_MooN_CRC)
        {
            SCOPED_TRACE(fileName);

            // check all implementation files have original value (recovered/unmodified) (N=3)
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, fileName);
            EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));
            EXPECT_EQ(someTextCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));
            for (int i = 1; i <= 3; ++i)
            {
                EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
            }

            // at end of scope, file is closed
            {
                // open files as read-only
                auto raRes = FS_Red_MooN_CRC->OpenFileReadOnly(fileName);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened files' content according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }

        // check all implementation files were reverted to initial content (N=3)
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, g_File5_Red_MooN_CRC);
        EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
        EXPECT_EQ(initContentCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));
        for (int i = 1; i <= 3; ++i)
        {
            EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
        }

        // at end of scope, file is closed
        {
            // open file as read-only
            auto raRes = FS_Red_MooN_CRC->OpenFileReadOnly(g_File5_Red_MooN_CRC);
            ASSERT_RESULT_SUCCESS(raRes);
            auto ra = std::move(raRes).Value();

            // check opened file contents according to ara::per
            auto contentRes = ra->ReadText();
            EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
        }
    }
}

/// @brief RecoverAllFiles(...) called on file storage with a variety of new and existing modified files with only MOutOfN redundancyHandling.
TEST_F(BtRecoverAllFiles, S4_RecoverMOutOfN)
{
    // storage specifier
    const ara::core::InstanceSpecifier is_Red_MooN("FS_Red_MooN");

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN = fsRes.Value();

        // names of all files we want to use
        const std::array<std::string, 4> FileArray_Red_MooN {
            // these files exist in the manifest and are created on installation
            g_File1_Red_MooN,
            g_File2_Red_MooN,
            g_File3_Red_MooN,
            // this file exists in the manifest but is not created on installation, and opening it will create it
            g_File4_Red_MooN_NoInit
        };

        // go through all files we want to use
        for (auto&& fileName : FileArray_Red_MooN)
        {
            SCOPED_TRACE(fileName);

            // at end of scope, file is closed
            {
                // open file as read-write
                // this will also create any files that don't already exist
                constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
                auto rwaRes = FS_Red_MooN->OpenFileReadWrite(fileName, mode);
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
        }
    }

    // corrupt master file and one MOutOfN redundant copy on File1
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File1_Red_MooN);
        EXPECT_TRUE(rh.CorruptMaster());
        EXPECT_TRUE(rh.CorruptMOutOfNSingle(1));
    }

    // overwrite two MOutOfN redundant copies on File2
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File2_Red_MooN);
        EXPECT_TRUE(rh.OverwriteMOutOfNSingle(2, g_altText));
        EXPECT_TRUE(rh.OverwriteMOutOfNSingle(3, g_altText));
    }

    // corrupt all MOutOfN redundant copies on File3 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File3_Red_MooN);
        EXPECT_TRUE(rh.CorruptMOutOfNRange(1, 3));
    }

    // corrupt all MOutOfN redundant copies on File4 (N=3)
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File4_Red_MooN_NoInit);
        EXPECT_TRUE(rh.CorruptMOutOfNRange(1, 3));
    }

    // recover all files in closed storage
    auto recRes = ara::per::RecoverAllFiles(is_Red_MooN);
    EXPECT_TRUE(recRes);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN = fsRes.Value();

        // File1, recovered
        {
            // check all implementation files have original values (N=3)
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File1_Red_MooN);
            EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));
            for (int i = 1; i <= 3; ++i)
            {
                EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
            }

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_MooN->OpenFileReadOnly(g_File1_Red_MooN);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }

        // File2, recovered
        {
            // check all implementation files have new values (N=3)
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File2_Red_MooN);
            EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));
            for (int i = 1; i <= 3; ++i)
            {
                EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
            }

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_MooN->OpenFileReadOnly(g_File2_Red_MooN);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }

        // File3, reverted
        {
            // check all implementation files have initial content (N=3)
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN, g_File3_Red_MooN);
            EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
            for (int i = 1; i <= 3; ++i)
            {
                EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMOutOfN(i)));
            }

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_MooN->OpenFileReadOnly(g_File3_Red_MooN);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
            }
        }

        // File4, deleted
        {
            // check that the file no longer exists
            auto existsRes = FS_Red_MooN->FileExists(g_File4_Red_MooN_NoInit);
            EXPECT_RESULT_VALUE_EQ(existsRes, false);
        }
    }
}

/// @brief RecoverAllFiles(...) called on file storage with a variety of new and existing modified files with only CRC redundancyHandling.
TEST_F(BtRecoverAllFiles, S5_RecoverCRC)
{
    // storage specifier
    const ara::core::InstanceSpecifier is_Red_CRC("FS_Red_CRC");

    // store initial CRC value
    // all files should have the same value, since they have the same initial content and CRC algorithm
    std::string initContentCRC;
    {
        // open store to ensure it's installed
        ASSERT_RESULT_SUCCESS(ara::per::OpenFileStorage(is_Red_CRC));
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File1_Red_CRC);
        initContentCRC = Filesystem::ReadFromFile(rh.GetPathCRC());
    }

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // names of all files we want to use
        const std::array<std::string, 5> FileArray_Red_CRC {
            // these files exist in the manifest and are created on installation
            g_File1_Red_CRC,
            g_File2_Red_CRC,
            // this file does not exist in the manifest, and opening it will create it
            g_File3_Red_CRC_New,
            // these files exist in the manifest but are not created on installation, and opening them will create them
            g_File4_Red_CRC_NoInit,
            g_File5_Red_CRC_NoInit
        };

        // go through all files we want to use
        for (auto&& fileName : FileArray_Red_CRC)
        {
            SCOPED_TRACE(fileName);

            // at end of scope, file is closed
            {
                // open file as read-write
                // this will also create any files that don't already exist
                constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
                auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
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
        }
    }

    // corrupt master file on File1
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File1_Red_CRC);
        EXPECT_TRUE(rh.CorruptMaster());
    }

    // corrupt CRC file on File2
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File2_Red_CRC);
        EXPECT_TRUE(rh.CorruptCRC());
    }

    // corrupt CRC file on File3
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File3_Red_CRC_New);
        EXPECT_TRUE(rh.CorruptCRC());
    }

    // corrupt master file on File4
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File4_Red_CRC_NoInit);
        EXPECT_TRUE(rh.CorruptMaster());
    }

    // corrupt CRC file on File5
    {
        tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File5_Red_CRC_NoInit);
        EXPECT_TRUE(rh.CorruptCRC());
    }

    // recover all files in closed storage
    auto recRes = ara::per::RecoverAllFiles(is_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtPartialRecovery);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // File1, reverted
        {
            // check all implementation files have initial content
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File1_Red_CRC);
            EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
            EXPECT_EQ(initContentCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_CRC->OpenFileReadOnly(g_File1_Red_CRC);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
            }
        }

        // File2, reverted
        {
            // check all implementation files have initial content
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, g_File2_Red_CRC);
            EXPECT_EQ(g_initContent, Filesystem::ReadFromFile(rh.GetPathMaster()));
            EXPECT_EQ(initContentCRC, Filesystem::ReadFromFile(rh.GetPathCRC()));

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_CRC->OpenFileReadOnly(g_File2_Red_CRC);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_initContent);
            }
        }

        // File3, deleted
        // TODO: check WI #35382 to see if ResetFile works correctly and we can uncomment New file stuff
        // {
        //     // check that file no longer exists
        //     auto existsRes = FS_Red_CRC->FileExists(g_File3_Red_CRC_New);
        //     EXPECT_RESULT_VALUE_EQ(existsRes, false);
        // }

        // File4, deleted
        {
            // check that file no longer exists
            auto existsRes = FS_Red_CRC->FileExists(g_File4_Red_CRC_NoInit);
            EXPECT_RESULT_VALUE_EQ(existsRes, false);
        }

        // File5, deleted
        {
            // check that file no longer exists
            auto existsRes = FS_Red_CRC->FileExists(g_File5_Red_CRC_NoInit);
            EXPECT_RESULT_VALUE_EQ(existsRes, false);
        }
    }
}

/// RecoverAllFiles(...) called on file storage with a variety of new and existing modified files with no redundancyHandling.
TEST_F(BtRecoverAllFiles, S6_RecoverNoRedundancy)
{
    // storage specifier
    const ara::core::InstanceSpecifier is_Red_None("FS_Red_None");

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_None);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_None = fsRes.Value();

        // names of all files we want to use
        const std::array<std::string, 2> FileArray_Red_None {
            // this file exists in the manifest and is created on installation
            g_File1_Red_None,
            // this file does not exist in the manifest, and opening it will create it
            g_File2_Red_None_New
        };

        // go through all files we want to use
        for (auto&& fileName : FileArray_Red_None)
        {
            SCOPED_TRACE(fileName);

            // at end of scope, file is closed
            {
                // open file as read-write
                // this will create any files that don't already exist
                constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
                auto rwaRes = FS_Red_None->OpenFileReadWrite(fileName, mode);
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
        }
    }

    // don't modify File1 or File2

    // recover all files in closed storage
    auto recRes = ara::per::RecoverAllFiles(is_Red_None);
    ASSERT_RESULT_SUCCESS(recRes);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_None);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_None = fsRes.Value();

        // File1, unmodified
        {
            // check all implementation files have original values
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_None, g_File1_Red_None);
            EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_None->OpenFileReadOnly(g_File1_Red_None);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }

        // File2, unmodified
        {
            // check all implementation files have original values
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_None, g_File1_Red_None);
            EXPECT_EQ(g_someText, Filesystem::ReadFromFile(rh.GetPathMaster()));

            // at end of scope, file is closed
            {
                // open file as read-only
                auto raRes = FS_Red_None->OpenFileReadOnly(g_File1_Red_None);
                ASSERT_RESULT_SUCCESS(raRes);
                auto ra = std::move(raRes).Value();

                // check opened file contents according to ara::per
                auto contentRes = ra->ReadText();
                EXPECT_RESULT_VALUE_EQ(contentRes, g_someText);
            }
        }
    }
}

/// @brief A test scenario to run separately to install FS_Red_CRC for the next tests
TEST_F(BtRecoverAllFilesIsolated, InstallFileStorageCrcOnly)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Open FS_Red_CRC to install it
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto FS_Red_CRC = fsRes.Value();

    // Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
    for (auto&& fileName : std::array<std::string, 2> { g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit })
    {
        SCOPED_TRACE(fileName);

        constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
        auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
        ASSERT_RESULT_SUCCESS(rwaRes);
        auto rwa = std::move(rwaRes).Value();
        ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
        ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
    }

    // Check the content
    EXPECT_FILE_CONTENT_AND_STRING_EQ(g_userDataPath_FS_Red_CRC + g_File1_Red_CRC + "/master", g_initContent);
    EXPECT_FILE_CONTENT_AND_STRING_EQ(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC + "/master", g_initContent);
    EXPECT_FILE_CONTENT_AND_STRING_EQ(g_userDataPath_FS_Red_CRC + g_File4_Red_CRC_NoInit + "/master", g_someText);
    EXPECT_FILE_CONTENT_AND_STRING_EQ(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit + "/master", g_someText);
}

/// @brief A test scenario to run separately to install FS_Red_MooN_CRC for the next tests
TEST_F(BtRecoverAllFilesIsolated, InstallFileStorageCrcAndMoon)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Open FS_Red_MooN_CRC to install it
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();

    // Write some content to the files
    for (auto& file : g_Red_MooN_CRC_files)
    {
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, file, g_someText));
    }

    // Check the content
    std::string fileContent {};
    for (auto& file : g_Red_MooN_CRC_files)
    {
        ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, file, fileContent));
        ASSERT_EQ(fileContent, g_someText);
    }
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage where each file's CRC file is deleted before the storage is opened
TEST_F(BtRecoverAllFilesIsolated, S7_CrcFilesRemovedBeforeOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Delete the CRC files from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File1_Red_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File4_Red_CRC_NoInit + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit + "/crc"));

    // Call RecoverAllFiles
    ASSERT_TRUE(RecoverAllFiles(insFs));
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage where each file's CRC file is deleted after the storage was opened
TEST_F(BtRecoverAllFilesIsolated, S8_CrcFilesRemovedAfterOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    {
        // Open FS_Red_CRC to install it
        auto fsRes = OpenFileStorage(insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
        for (auto&& fileName : std::array<std::string, 2> { g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit })
        {
            SCOPED_TRACE(fileName);

            constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
            auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
            ASSERT_RESULT_SUCCESS(rwaRes);
            auto rwa = std::move(rwaRes).Value();
            ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
            ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
        }
    }

    // Delete the CRC files from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File1_Red_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File4_Red_CRC_NoInit + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit + "/crc"));

    // Call RecoverAllFiles
    ASSERT_TRUE(RecoverAllFiles(insFs));
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage, deleting the file directories before opening the storage
TEST_F(BtRecoverAllFilesIsolated, S9_FileDirectoriesRemovedBeforeOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Delete the file directory for all files in the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File1_Red_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File4_Red_CRC_NoInit));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_SUCCESS(recRes);
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage, deleting the file directories after opening the storage
TEST_F(BtRecoverAllFilesIsolated, S10_FileDirectoriesRemovedAfterOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    {
        // Open FS_Red_CRC to install it
        auto fsRes = OpenFileStorage(insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // Write some data to files "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
        for (auto&& fileName : std::array<std::string, 2> { g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit })
        {
            SCOPED_TRACE(fileName);

            constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
            auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
            ASSERT_RESULT_SUCCESS(rwaRes);
            auto rwa = std::move(rwaRes).Value();
            ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
            ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
        }
    }

    // Delete the file directory for all files in the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File1_Red_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File4_Red_CRC_NoInit));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_SUCCESS(recRes);
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverAllFilesIsolated, S11_UserDataRemovedBeforeOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    // Delete the user_data directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverAllFiles() is called on a CRC only FileStorage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverAllFilesIsolated, S12_UserDataRemovedAfterOpening_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_CRC");

    {
        // Open FS_Red_CRC to install it
        ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs));
    }  // Immediately close the storage

    // Delete the user_data directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage where each file's CRC file is deleted before the storage is opened
TEST_F(BtRecoverAllFilesIsolated, S13_CrcFilesRemovedBeforeOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Delete the CRC files from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File1_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File2_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File3_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File4_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File5_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File6_Red_MooN_CRC + "/crc"));

    // Call RecoverAllFiles
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(insFs));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File1_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File2_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage where each file's CRC file is deleted after the storage was opened
TEST_F(BtRecoverAllFilesIsolated, S14_CrcFilesRemovedAfterOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    {
        // Open FS_Red_MooN_CRC to load the config
        auto fsRes = ara::per::OpenFileStorage(insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto fs = fsRes.Value();

        // Write some content to the files
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File1_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File2_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File3_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File4_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File5_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File6_Red_MooN_CRC, g_someText));
    }  // Immediately close the storage

    // Delete the CRC files from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File1_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File2_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File3_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File4_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File5_Red_MooN_CRC + "/crc"));
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File6_Red_MooN_CRC + "/crc"));

    // Call RecoverAllFiles
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(insFs));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File1_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File2_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File3_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File4_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File5_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File6_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_someText);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage, deleting the file directories before opening the storage
TEST_F(BtRecoverAllFilesIsolated, S15_FileDirectoriesRemovedBeforeOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Delete the file directory for all files in the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File1_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File2_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File3_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File4_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File5_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File6_Red_MooN_CRC));

    // Call RecoverAllFiles
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(insFs));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File1_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File2_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File3_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File4_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File5_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File6_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage, deleting the file directories after opening the storage
TEST_F(BtRecoverAllFilesIsolated, S16_FileDirectoriesRemovedAfterOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    {
        // Open FS_Red_MooN_CRC to load the config
        auto fsRes = ara::per::OpenFileStorage(insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto fs = fsRes.Value();

        // Write some content to the files
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File1_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File2_Red_MooN_CRC, g_someText));
    }  // Immediately close the storage

    // Delete the file directory for all files in the storage using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File1_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File2_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File3_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File4_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File5_Red_MooN_CRC));
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File6_Red_MooN_CRC));

    // Call RecoverAllFiles
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(insFs));

    // Check the content
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsRes);
    auto fs = fsRes.Value();
    std::string fileContent {};
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File1_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File2_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File3_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File4_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File5_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fs, g_File6_Red_MooN_CRC, fileContent));
    ASSERT_EQ(fileContent, g_initContent);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverAllFilesIsolated, S17_UserDataRemovedBeforeOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    // Delete the user_data directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverAllFiles() is called on a CRC and MooN FileStorage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverAllFilesIsolated, S18_UserDataRemovedAfterOpening_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier insFs("FS_Red_MooN_CRC");

    {
        // Open FS_Red_MooN_CRC to load the config
        auto fsRes = ara::per::OpenFileStorage(insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto fs = fsRes.Value();

        // Write some content to the files
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File1_Red_MooN_CRC, g_someText));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, g_File2_Red_MooN_CRC, g_someText));
    }  // Immediately close the storage

    // Delete the user_data directory from the filesystem using a non-ara::per function
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC));

    // Call RecoverAllFiles
    auto recRes = RecoverAllFiles(insFs);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverAllFiles(...) called on a CRC only storage where all files are corrupted, expecting recovery callback
TEST_F(BtRecoverAllFilesIsolated, S19_SuccessfulRecoveryCallbackAfterCorruption_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier is_Red_CRC("FS_Red_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
        std::vector<std::string> fileList = { g_File3_Red_CRC_New, g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit };
        for (auto&& fileName : fileList)
        {
            SCOPED_TRACE(fileName);

            constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
            auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
            ASSERT_RESULT_SUCCESS(rwaRes);
            auto rwa = std::move(rwaRes).Value();
            ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
            ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
        }

        fileList.emplace_back(g_File1_Red_CRC);
        fileList.emplace_back(g_File2_Red_CRC);

        // corrupt master file for all files in the storage
        for (auto& fileName : fileList)
        {
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_CRC, fileName);
            EXPECT_TRUE(rh.CorruptMaster());
        }

        // Add expectations for registered recovery callback
        g_expectedReportedElements.insert({ g_File1_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File2_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File3_Red_CRC_New, RecoveryReportKind::kFileRecoveryFailed });
        g_expectedReportedElements.insert({ g_File4_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File5_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
    }

    // recover all files in opened storage
    auto recRes = RecoverAllFiles(is_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtPartialRecovery);

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief RecoverAllFiles(...) called on a CRC only storage where only some of the files are successfully recovered after corruption
TEST_F(BtRecoverAllFilesIsolated, S20_PartiallySuccessfulRecoveryCallbackAfterCorruption_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier is_Red_CRC("FS_Red_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
        std::vector<std::string> fileList = { g_File3_Red_CRC_New, g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit };
        for (auto&& fileName : fileList)
        {
            SCOPED_TRACE(fileName);

            constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
            auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
            ASSERT_RESULT_SUCCESS(rwaRes);
            auto rwa = std::move(rwaRes).Value();
            ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
            ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
        }

        // delete the file directories for File2, File3 and File5 in the storage
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File2_Red_CRC));
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File3_Red_CRC_New));
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + g_File5_Red_CRC_NoInit));

        // Add expectations for registered recovery callback
        g_expectedReportedElements.insert({ g_File1_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File2_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File3_Red_CRC_New, RecoveryReportKind::kFileRecoveryFailed });
        g_expectedReportedElements.insert({ g_File4_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File5_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
    }

    // recover all files in opened storage
    auto recRes = RecoverAllFiles(is_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtPartialRecovery);

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief RecoverAllFiles(...) called on a CRC only storage where none of the files are successfully recovered after corruption
TEST_F(BtRecoverAllFilesIsolated, S21_FailedRecoveryCallbackAfterCorruption_CrcOnlyFs)
{
    const ara::core::InstanceSpecifier is_Red_CRC("FS_Red_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_CRC = fsRes.Value();

        // Write some data to files "File3_Red_CRC_New", "File4_Red_CRC_NoInit" and "File5_Red_CRC_NoInit"
        std::vector<std::string> fileList = { g_File3_Red_CRC_New, g_File4_Red_CRC_NoInit, g_File5_Red_CRC_NoInit };
        for (auto&& fileName : fileList)
        {
            SCOPED_TRACE(fileName);

            constexpr auto mode = ara::per::OpenMode::kTruncate | ara::per::OpenMode::kAtTheBeginning;
            auto rwaRes = FS_Red_CRC->OpenFileReadWrite(fileName, mode);
            ASSERT_RESULT_SUCCESS(rwaRes);
            auto rwa = std::move(rwaRes).Value();
            ASSERT_RESULT_SUCCESS(rwa->WriteText(g_someText));
            ASSERT_RESULT_SUCCESS(rwa->SyncToFile());
        }

        fileList.emplace_back(g_File1_Red_CRC);
        fileList.emplace_back(g_File2_Red_CRC);

        // delete the file directories for all files in the storage
        for (auto& fileName : fileList)
        {
            ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_CRC + fileName));
        }

        // Add expectations for registered recovery callback
        g_expectedReportedElements.insert({ g_File1_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File2_Red_CRC, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File3_Red_CRC_New, RecoveryReportKind::kFileRecoveryFailed });
        g_expectedReportedElements.insert({ g_File4_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
        g_expectedReportedElements.insert({ g_File5_Red_CRC_NoInit, RecoveryReportKind::kFileRecovered });
    }

    // recover all files in opened storage
    auto recRes = RecoverAllFiles(is_Red_CRC);
    EXPECT_RESULT_ERRORCODE_EQ(recRes, PerErrc::kExtPartialRecovery);

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief RecoverAllFiles(...) called on a CRC and MooN storage where all files are successfully recovered after corruption
TEST_F(BtRecoverAllFilesIsolated, S22_SuccessfulRecoveryCallbackAfterCorruption_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier is_Red_MooN_CRC("FS_Red_MooN_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // corrupt master file for all files in the storage
        for (auto& fileName : g_Red_MooN_CRC_files)
        {
            tests::RedundancyHelper rh(g_userDataPath_FS_Red_MooN_CRC, fileName);
            EXPECT_TRUE(rh.CorruptMaster());

            // Also add an expectation for the registered recovery callback
            g_expectedReportedElements.insert({ fileName, RecoveryReportKind::kFileRecovered });
        }
    }

    // recover all files in opened storage
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(is_Red_MooN_CRC));

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief RecoverAllFiles(...) called on a CRC and MooN storage where only some of the files are successfully recovered after corruption
TEST_F(BtRecoverAllFilesIsolated, S23_PartiallySuccessfulRecoveryCallbackAfterCorruption_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier is_Red_MooN_CRC("FS_Red_MooN_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // delete the file directories for File1, File2 and File3 in the storage
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File1_Red_MooN_CRC));
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File2_Red_MooN_CRC));
        ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + g_File3_Red_MooN_CRC));

        // Add expectations for registered recovery callback
        for (auto& fileName : g_Red_MooN_CRC_files)
        {
            // Also add an expectation for the registered recovery callback
            g_expectedReportedElements.insert({ fileName, RecoveryReportKind::kFileRecovered });
        }
    }

    // recover all files in opened storage
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(is_Red_MooN_CRC));

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief RecoverAllFiles(...) called on a CRC and MooN storage where none of the files are successfully recovered after corruption
TEST_F(BtRecoverAllFilesIsolated, S24_FailedRecoveryCallbackAfterCorruption_CrcAndMoonFs)
{
    const ara::core::InstanceSpecifier is_Red_MooN_CRC("FS_Red_MooN_CRC");

    // Clear any expectations set to the expected reported elements map
    g_expectedReportedElements.clear();

    // Register a recovery report callback function
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // at end of scope, storage is closed
    {
        // open file storage
        auto fsRes = ara::per::OpenFileStorage(is_Red_MooN_CRC);
        ASSERT_RESULT_SUCCESS(fsRes);
        auto FS_Red_MooN_CRC = fsRes.Value();

        // delete the file directories for all files in the storage
        for (auto& fileName : g_Red_MooN_CRC_files)
        {
            ASSERT_TRUE(TestUtils::deleteDirAndVerify(g_userDataPath_FS_Red_MooN_CRC + fileName));

            // Also add an expectation for the registered recovery callback
            g_expectedReportedElements.insert({ fileName, RecoveryReportKind::kFileRecovered });
        }
    }

    // recover all files in opened storage
    ASSERT_RESULT_SUCCESS(RecoverAllFiles(is_Red_MooN_CRC));

    // verify that the recovery report callback has listed the recovery status of all of the files
    EXPECT_TRUE(verifyRecoveryCallbackExpectation());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully.
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
