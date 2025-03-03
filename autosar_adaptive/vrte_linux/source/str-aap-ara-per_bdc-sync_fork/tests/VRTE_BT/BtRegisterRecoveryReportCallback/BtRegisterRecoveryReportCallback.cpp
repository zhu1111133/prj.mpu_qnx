/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/recovery.h"

#include "ara/core/initialization.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1UserData { "/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/fs1/user_data/" };
const std::string locationKvs1UserData { "/opt/vrte/apps/BtRegisterRecoveryReportCallback/var/kvs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtRegisterRecoveryReportCallback/per/initFiles/" };

static bool recoverCallbackCalled(false);
static ara::per::RecoveryReportKind
    recoveryCallbackReportKind(ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed);
static ara::core::Vector<ara::core::String> recoveryCallbackReportedElements;
static ara::core::Vector<uint8_t> recoveryCallbackReportedInstance;

class BtRegisterRecoveryReportCallback : public ::testing::Test
{
public:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtRegisterRecoveryReportCallback");

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "init1", "Installed content for initial content File 1");

        TestUtils::setBtLoggingParameters("BtRegisterRecoveryReportCallback");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtRegisterRecoveryReportCallback");
    }

    static std::string
    createKeyName(int index)
    {
        char nameBuffer[32];
        snprintf(nameBuffer, sizeof(nameBuffer), "Key%d_test_string", index);
        nameBuffer[sizeof(nameBuffer) - 1] = 0;  // terminate string unconditionally
        return std::string(nameBuffer);
    }

    void
    corruptFile(const bool master, const bool crc, const int redundantFilesCount, const ara::core::String filename)
    {
        std::vector<std::string> corruptFilesList;

        if (crc)
        {
            BinaryHelper::CorruptFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(filename.c_str()));
        }

        if (master)
        {
            corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMasterFilePath(filename.c_str()));
        }

        for (auto i = 1; i <= redundantFilesCount; ++i)
        {
            corruptFilesList.push_back(
                PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(filename.c_str(), std::to_string(i)));
        }
        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            Filesystem::CorruptFile(corruptFilesList.at(i));
        }
        corruptedContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
    }

    void
    corruptFileEnd(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
    {
        std::vector<std::string> corruptFilesList;

        if (crc)
        {
            BinaryHelper::CorruptFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(filename.c_str()));
        }

        if (master)
        {
            corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMasterFilePath(filename.c_str()));
        }

        for (auto i = 1; i <= redundantFilesCount; ++i)
        {
            corruptFilesList.push_back(
                PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(filename.c_str(), std::to_string(i)));
        }

        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            CorruptFileEnds(corruptFilesList.at(i));
        }
        corruptedContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
    }

    void
    CorruptFileEnds(const std::string& filename)
    {
        std::string contents = ReadFromFileEnd(filename);
        auto size = contents.size();
        contents.insert(4097, filename);
        contents.resize(size);
        WriteToFileEnd(filename, contents);
    }

    void
    WriteToFileEnd(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file << content;
        file.close();
    }

    std::string
    ReadFromFileEnd(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file);  // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }

    // Check if the argument at callback is the expected value and clear the callback flag
    // For the argument of this function, set the expected value of the argument at the time of callback
    void
    checkAndResetRecoveryCallback(ara::per::RecoveryReportKind recoveryReportKind,
                                  ara::core::Vector<ara::core::String> reportedElements)
    {
        ASSERT_TRUE(recoverCallbackCalled);
        EXPECT_EQ(recoveryCallbackReportKind, recoveryReportKind);

        ASSERT_EQ(recoveryCallbackReportedElements.size(), reportedElements.size());
        uint32_t i = 0;
        for (auto elements : recoveryCallbackReportedElements)
        {
            EXPECT_EQ(elements, reportedElements[i]);
        }
        EXPECT_TRUE(recoveryCallbackReportedInstance.empty());

        recoverCallbackCalled = false;
    }

    // Sets the arguments of the called callback function to global variables and sets the callback flags
    static void
    recoverCallback(ara::core::InstanceSpecifier storage,
                    ara::per::RecoveryReportKind recoveryReportKind,
                    ara::core::Vector<ara::core::String> reportedElements,
                    ara::core::Vector<uint8_t> reportedInstances)
    {
        (void)storage;
        (void)reportedInstances;

        recoveryCallbackReportKind = recoveryReportKind;
        recoveryCallbackReportedElements.clear();
        for (uint32_t i = 0; i < reportedElements.size(); i++)
        {
            recoveryCallbackReportedElements.push_back(reportedElements[i]);
        }
        recoveryCallbackReportedInstance.clear();
        for (uint32_t i = 0; i < reportedInstances.size(); i++)
        {
            recoveryCallbackReportedInstance.push_back(reportedInstances[i]);
        }
        recoverCallbackCalled = true;
    }

    // Returns the value of the callback flag. Then clear the callback flag
    static bool
    readAndResetRecoverCallbackFlag()
    {
        // store the flag to temporary variable, before resetting
        bool tmpFlag(recoverCallbackCalled);
        // reset the callback flag
        recoverCallbackCalled = false;

        return tmpFlag;
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
    static std::unique_ptr<InstanceSpecifier> insKvs1;
    ara::core::String corruptedContent;
};

std::unique_ptr<InstanceSpecifier> BtRegisterRecoveryReportCallback::insFs1;
std::unique_ptr<InstanceSpecifier> BtRegisterRecoveryReportCallback::insKvs1;

/// @brief recoveryReportCallback() is not called if all redundant files in File Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S1_Fs_CorruptAllRedundantFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Actual Data written in file");

    // Corrupt files (all the redundant files)
    corruptFile(false, false, 3, locationFs1UserData + "File1");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_SUCCESS(file_r->ReadText());

        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";  // install phase
    }
    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
}

/// @brief recoveryReportCallback() is called if master and crc files in File Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S2_Fs_CorruptMasterAndCrcFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Actual Data written in file");

    // Corrupt files (master and crc files)
    corruptFile(true, true, 0, locationFs1UserData + "File1");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_SUCCESS(file_r->ReadText());

        ara::core::Vector<ara::core::String> elements { locationFs1UserData + "File1" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecovered, elements);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
}

/// @brief recoveryReportCallback() is called if master and all the redundant files but one in File Storage are
/// corrupted
TEST_F(BtRegisterRecoveryReportCallback, S3_Fs_CorruptMasterAndSomeRedundantFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Actual Data written in file");

    // Corrupt files (master and two of three the redundant files)
    corruptFile(true, false, 2, locationFs1UserData + "File1");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);

        ara::core::Vector<ara::core::String> elements { locationFs1UserData + "File1" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecoveryFailed, elements);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
}

/// @brief recoveryReportCallback() is called if master and all of redundant files in File Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S4_Fs_CorruptMasterAndAllRedundantFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Actual Data written in file");

    // Corrupt files (master and all the redundant files)
    corruptFile(true, false, 3, locationFs1UserData + "File1");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);

        ara::core::Vector<ara::core::String> elements { locationFs1UserData + "File1" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecoveryFailed, elements);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
}

/// @brief recoveryReportCallback() is called if master and all of redundant files in File Storage are corrupted with no
/// initial content
TEST_F(BtRegisterRecoveryReportCallback, S5_Fs_CorruptMasterAndAllRedundantFilesWithNonInitialContent)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "randomFile"
    TestUtils::writeToFileUsingPersistency(fs, "randomFile", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "randomFile/master", "Actual Data written in file");

    // Corrupt files (master and all the redundant files)
    corruptFile(true, false, 3, locationFs1UserData + "randomFile");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("randomFile");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);

        ara::core::Vector<ara::core::String> elements { locationFs1UserData + "randomFile" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecoveryFailed, elements);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("randomFile"));
}

/// @brief recoveryReportCallback() is called with each file if two files in File Storage are corrupted and opened at
/// the same time
TEST_F(BtRegisterRecoveryReportCallback, S6_Fs_CorruptTwoFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1" and "randomFile"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");
    TestUtils::writeToFileUsingPersistency(fs, "randomFile", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "Actual Data written in file");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "randomFile/master", "Actual Data written in file");

    // Corrupt files (master and all the redundant files)
    corruptFile(true, false, 3, locationFs1UserData + "File1");
    corruptFile(true, false, 3, locationFs1UserData + "randomFile");

    // Check if the recovery callback has been called (after reading corrupt files)
    {
        Result<UniqueHandle<ReadAccessor>> file1ReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(file1ReadAccessorRes);
        UniqueHandle<ReadAccessor> file1_r = std::move(file1ReadAccessorRes).Value();

        Result<UniqueHandle<ReadAccessor>> randomFileReadAccessorRes = fs->OpenFileReadOnly("randomFile");
        ASSERT_RESULT_SUCCESS(randomFileReadAccessorRes);
        UniqueHandle<ReadAccessor> randomFile_r = std::move(randomFileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file1_r->ReadText(), ara::per::PerErrc::kValidationFailed);
        ara::core::Vector<ara::core::String> elements { locationFs1UserData + "File1" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecoveryFailed, elements);

        ASSERT_RESULT_ERRORCODE_EQ(randomFile_r->ReadText(), ara::per::PerErrc::kValidationFailed);
        ara::core::Vector<ara::core::String> elements2 { locationFs1UserData + "randomFile" };
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kFileRecoveryFailed, elements2);
    }

    // Recover the files
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("randomFile"));
}

/// @brief recoveryReportCallback() is not called if reading an empty file
TEST_F(BtRegisterRecoveryReportCallback, S7_Fs_EmptyFile)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write empty data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "");

    // Check the content before reading
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", "");

    // Check if the recovery callback has been called (after reading empty file)
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();
        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kIsEof);

        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));
}

/// @brief recoveryReportCallback() is not called if all redundant files in Key-Value Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S8_Kvs_CorruptAllRedundantFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Check if the recovery callback has been called (before the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";  // install phase
    }                                                                                  // Close KeyValueStorage

    // Corrupt files (all the redundant files)
    corruptFile(false, false, 3, locationKvs1UserData);

    // Check if the recovery callback has been called (after the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }  // Close KeyValueStorage

    // Recover the storage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check if the recovery callback has been called (after the storage is recovered)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }  // Close KeyValueStorage
}

/// @brief recoveryReportCallback() is called if master and crc files in Key-Value Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S9_Kvs_CorruptMasterAndCrcFiles)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Check if the recovery callback has been called (before the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Update callback called";  // install phase
    }                                                                                 // Close KeyValueStorage

    // Corrupt files (master and crc files)
    corruptFile(true, true, 0, locationKvs1UserData);

    // Check if the recovery callback has been called (after the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        ara::core::Vector<ara::core::String> elements {};
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kKeyValueStorageRecovered, elements);
    }  // Close KeyValueStorage

    // Recover the storage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check if the recovery callback has been called (after the storage is recovered)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }  // Close KeyValueStorage
}

/// @brief recoveryReportCallback() is called if master and one of redundant files in Key-Value Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S10_Kvs_CorruptMasterAndOneRedundantFile)
{
    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Check if the recovery callback has been called (before the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Update callback called";  // install phase
    }                                                                                 // Close KeyValueStorage

    // Corrupt files (master and one of redundant files)
    corruptFile(true, false, 1, locationKvs1UserData);

    // Check if the recovery callback has been called (after the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        ara::core::Vector<ara::core::String> elements {};
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kKeyValueStorageRecovered, elements);
    }  // Close KeyValueStorage

    // Recover the storage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check if the recovery callback has been called (after the storage is recovered)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }  // Close KeyValueStorage
}

/// @brief recoveryReportCallback() is called if master, crc and all redundant files in Key-Value Storage are corrupted
TEST_F(BtRegisterRecoveryReportCallback, S11_Kvs_CorruptMasterAndCrcFilesAndAllRedundantFiles)
{
    Result<ara::core::Vector<ara::core::String>> KvsPairs = Result<ara::core::Vector<ara::core::String>>::FromValue();

    // Register recovery callback
    ara::per::RegisterRecoveryReportCallback(recoverCallback);

    // Check if the recovery callback has been called (before the files corrupts)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Update callback called";  // install phase
        SharedHandle<KeyValueStorage> kvs = open.Value();

        ara::core::String teststr(500, 'a');
        int index = 11;
        for (int j = 0; j < 35; ++j)
        {
            auto keyName = createKeyName(index++);
            ASSERT_RESULT_SUCCESS(kvs->SetValue(keyName, teststr));
        }

        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage

    // Corrupt files (master, crc and all the redundant files)
    corruptFileEnd(true, true, 3, locationKvs1UserData);

    // Check if the recovery callback has been called (after the files corrupts)
    {
        EXPECT_RESULT_ERRORCODE_EQ(OpenKeyValueStorage(*insKvs1), PerErrc::kValidationFailed);

        ara::core::Vector<ara::core::String> elements {};
        checkAndResetRecoveryCallback(ara::per::RecoveryReportKind::kKeyValueStorageRecoveryFailed, elements);
    }

    // Recover the storage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check if the recovery callback has been called (after the storage is recovered)
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);
        EXPECT_FALSE(readAndResetRecoverCallbackFlag()) << "Recover callback called";
    }  // Close KeyValueStorage
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
