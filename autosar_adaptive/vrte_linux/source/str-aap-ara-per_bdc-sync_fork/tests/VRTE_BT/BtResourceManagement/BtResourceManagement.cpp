/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>
#include <thread>

using namespace ara::per;
using namespace ara::core;

// Test name
const std::string testName { "BtResourceManagement" };
const std::string testPath { "/opt/vrte/apps/" + testName + "/" };
const std::string varPath { testPath + "var/" };
const std::string perPath { testPath + "per/" };

// Path to the location of the FileStorage on the storage
const std::string rmfs1Location { varPath + "rmfs1" };
const std::string rmkvs1Location { varPath + "rmkvs1" };
const std::string rm_nocrcfs1Location { varPath + "rm_nocrcfs1" };
const std::string rm_nocrckvs1Location { varPath + "rm_nocrckvs1" };
const std::string rm_wmfs1Location { varPath + "rm_wmfs1" };
const std::string resetrecoverkvs1Location { varPath + "resetrecoverkvs1" };
const std::string resetrecoverkvs1UserDataLocation { resetrecoverkvs1Location + "/user_data/" };
const std::string recoverfs1Location { varPath + "recoverfs1" };
const std::string recoverfs1UserDataLocation { recoverfs1Location + "/user_data/" };
const std::string resetfs1Location { varPath + "resetfs1" };
const std::string resetfs1UserDataLocation { resetfs1Location + "/user_data/" };
const std::string resetallfs1Location { varPath + "resetallfs1" };
const std::string resetallfs1UserDataLocation { resetallfs1Location + "/user_data/" };

// Path to the location of file for initialization
const std::string initLocation { perPath + "initFiles" };

class TestLocalUtil
{
public:
    // Corrupt the file specified by the argument
    static void
    corruptFile(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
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
    }

    // Corrupt the file specified by the argument
    static void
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
    }

    static void
    CorruptFileEnds(const std::string& filename)
    {
        std::string contents = Filesystem::ReadFromFile(filename);
        auto size = contents.size();
        contents.insert(4097, filename);
        contents.resize(size);
        Filesystem::WriteToFile(filename, contents);
    }

    // Open KeyValueStorage
    static testing::AssertionResult
    OpenKVS(SharedHandle<KeyValueStorage>& kvs, const InstanceSpecifier& instspec)
    {
        // Open the KVS
        auto result = OpenKeyValueStorage(instspec);
        if (result)
        {
            kvs = result.Value();
            return testing::AssertionSuccess() << "OpenKVS was executed successfully";
        }
        else
        {
            return testing::AssertionFailure() << "OpenKVS failed with: '" << result.Error().Message()
                                               << "' (Error code: " << result.Error() << ")";
        }
    }

    // Open FileStorage
    static testing::AssertionResult
    OpenFS(SharedHandle<FileStorage>& fs, const InstanceSpecifier& instspec)
    {
        // Open the FS
        auto result = OpenFileStorage(instspec);
        if (result)
        {
            fs = result.Value();
            return testing::AssertionSuccess() << "OpenFS was executed successfully";
        }
        else
        {
            return testing::AssertionFailure()
                   << "OpenFS failed with: '" << result.Error().Message() << "' (Error code: " << result.Error() << ")";
        }
    }

    // Close KeyValueStorage
    static void
    CloseKVS(SharedHandle<KeyValueStorage>& kvs)
    {
        kvs = SharedHandle<KeyValueStorage>(nullptr);
    }

    // Close FileStorage
    static void
    CloseFS(SharedHandle<FileStorage>& fs)
    {
        fs = SharedHandle<FileStorage>(nullptr);
    }
};

class BtKeyValueStorageBase : public testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData(testName);

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(testName);

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);

        uint32_t numInitFiles = 3;
        for (uint32_t i = 0; i < numInitFiles; i++)
        {
            std::string filename { initLocation + "/init" + std::to_string(i + 1) };
            std::string contents { "Initial content in file" + std::to_string(i + 1) };
            Filesystem::WriteToFile(filename, contents);
        }

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("RRKeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData(testName);
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
};

class BtFileStorageBase : public ::testing::Test
{
protected:
    static void
    SetUpTestCase(const uint32_t numInitFiles) noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData(testName);

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(testName);

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);

        for (uint32_t i = 0; i < numInitFiles; i++)
        {
            std::string filename { initLocation + "/init" + std::to_string(i + 1) };
            std::string contents { "Initial content in file" + std::to_string(i + 1) };
            Filesystem::WriteToFile(filename, contents);
        }

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insRecoverFs1Res = InstanceSpecifier::Create("RecoverFileStorage1");
        ASSERT_RESULT_SUCCESS(insRecoverFs1Res);
        insRecoverFs1 = std::make_unique<InstanceSpecifier>(insRecoverFs1Res.Value());
        Result<InstanceSpecifier> insResetFs1Res = InstanceSpecifier::Create("ResetFileStorage1");
        ASSERT_RESULT_SUCCESS(insResetFs1Res);
        insResetFs1 = std::make_unique<InstanceSpecifier>(insResetFs1Res.Value());
        Result<InstanceSpecifier> insResetAllFs1Res = InstanceSpecifier::Create("ResetAllFileStorage1");
        ASSERT_RESULT_SUCCESS(insResetAllFs1Res);
        insResetAllFs1 = std::make_unique<InstanceSpecifier>(insResetAllFs1Res.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData(testName);
    }

    static std::unique_ptr<InstanceSpecifier> insRecoverFs1;
    static std::unique_ptr<InstanceSpecifier> insResetFs1;
    static std::unique_ptr<InstanceSpecifier> insResetAllFs1;
};

class BtGetSizeOfStorages : public ::testing::Test
{
public:
    // configured file size for resource management
    const uint64_t FILE_MIN_SIZE_KVS = 614400;
    const uint64_t FILE_MAX_SIZE_KVS = 1800000;
    const uint64_t FILE_MIN_SIZE_FS = 85000;
    const uint64_t FILE_MAX_SIZE_FS = 220000;

protected:
    static void
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters(testName);

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create init file
        Filesystem::CreateFolderRecursive(initLocation);

        uint32_t numInitFiles = 3;
        for (uint32_t i = 0; i < numInitFiles; i++)
        {
            std::string filename { initLocation + "/init" + std::to_string(i + 1) };
            std::string contents { "Initial content in file" + std::to_string(i + 1) };
            Filesystem::WriteToFile(filename, contents);
        }

        EXPECT_TRUE(Filesystem::CreateFolderRecursive(testPath));

        // Calculate directory size according to file system
        GetSizeOfEmptyDirectory();
        InitBuffer();
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    void
    SetUp() override
    {
        // Enable test thread
        threadTerminate = false;
    }

    void
    TearDown() override
    {
        // Disable test thread
        threadTerminate = true;
        // Close the FS
        TestLocalUtil::CloseFS(fs1);  // close fs
        TestLocalUtil::CloseFS(fs2);  // close fs
        // Close the KVS
        TestLocalUtil::CloseKVS(kvs1);  // close kvs
        TestLocalUtil::CloseKVS(kvs2);  // close kvs
    }

public:
    static void
    threadfuncFwrite(StringView fileName, uint64_t size)
    {
        SharedHandle<FileStorage> fs;
        // Create instance specifiers
        auto instSpec = InstanceSpecifier("RM_WM_FS_R_Port1");
        // Open FileStorage
        ASSERT_TRUE(TestLocalUtil::OpenFS(fs, instSpec));
        {
            std::vector<char> buff(size, 'a');
            buff.push_back(0);
            // Open file write only
            auto fileAccessorRes = fs->OpenFileWriteOnly(fileName);
            ASSERT_RESULT_SUCCESS(fileAccessorRes);
            auto file_w = std::move(fileAccessorRes).Value();

            for (uint64_t i = 0; i < 10; ++i)
            {
                auto writeResult = file_w->WriteText(buff.data());
                ASSERT_RESULT_SUCCESS(writeResult);
            }
        }
        // Close FileStorage
        TestLocalUtil::CloseFS(fs);
    }

    static uint64_t sizeOfEmptyDirectory;
    SharedHandle<FileStorage> fs1;
    SharedHandle<KeyValueStorage> kvs1;
    SharedHandle<FileStorage> fs2;
    SharedHandle<KeyValueStorage> kvs2;
    static std::vector<char> buffer;
    static bool threadTerminate;

private:
    static void
    GetSizeOfEmptyDirectory()
    {
        // temp directory only created to get size of an empty directory in this file system
        std::string dirTemplate { testPath + "tmpdir.XXXXXX" };
        char* dirName = mkdtemp(const_cast<char*>(dirTemplate.c_str()));
        ASSERT_TRUE(dirName != nullptr);
        auto dirStr = std::string(dirName);
        auto size = Filesystem::DirSize(dirStr);
        // temp directory can now be deleted again
        Filesystem::DeleteFolder(dirStr);
        ASSERT_TRUE(size != -1);
        sizeOfEmptyDirectory = static_cast<uint64_t>(size);
    }

    static void
    InitBuffer()
    {
        buffer.resize(sizeOfEmptyDirectory, 'a');
        buffer.push_back(0);
    }
};

class BtRecoverKeyValueStorage : public BtKeyValueStorageBase
{ };

class BtResetKey : public BtKeyValueStorageBase
{ };

class BtResetKeyValueStorage : public BtKeyValueStorageBase
{ };

class BtRecoverAllFiles : public BtFileStorageBase
{
public:
    static void
    SetUpTestCase() noexcept
    {
        BtFileStorageBase::SetUpTestCase(3);
    }
};

class BtResetFile : public BtFileStorageBase
{
public:
    static void
    SetUpTestCase() noexcept
    {
        BtFileStorageBase::SetUpTestCase(3);
    }
};

class BtResetAllFiles : public BtFileStorageBase
{
public:
    static void
    SetUpTestCase() noexcept
    {
        BtFileStorageBase::SetUpTestCase(3);
    }
};

std::unique_ptr<InstanceSpecifier> BtKeyValueStorageBase::insKvs1;
std::unique_ptr<InstanceSpecifier> BtFileStorageBase::insRecoverFs1;
std::unique_ptr<InstanceSpecifier> BtFileStorageBase::insResetFs1;
std::unique_ptr<InstanceSpecifier> BtFileStorageBase::insResetAllFs1;

uint64_t BtGetSizeOfStorages::sizeOfEmptyDirectory;
std::vector<char> BtGetSizeOfStorages::buffer;
bool BtGetSizeOfStorages::threadTerminate = false;

/// @brief If MinimumSize of KeyValueStorage is defined and KeyValueStorage is empty, confirm that the storage size is
/// MinimumSize
TEST_F(BtGetSizeOfStorages, S1_KeyValueStorageEmpty)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_KVS_R_Port1");
    // Open KeyValueStorage
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs1, instSpec));
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());
    // Close KeyValueStorage
    TestLocalUtil::CloseKVS(kvs1);
    // Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize
    EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_KVS);
}

/// @brief If MinimumSize and MaximumSize of KeyValueStorage are defined, confirm that MinimumSize and MaximumSize are
/// guaranteed
TEST_F(BtGetSizeOfStorages, S2_KeyValueStorageWithMaximumSizeAndMinimumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_KVS_R_Port1");
    // Open KeyValueStorage
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs1, instSpec));
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());
    auto getSizeOldResult = GetCurrentKeyValueStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);

    int index = 0;
    for (uint64_t i = 0; i < 10; ++i)
    {
        // Set new keys
        for (int j = 0; j < 1000; ++j)
        {
            auto keyName = "Key" + std::to_string(index++);
            auto kvsAccessorRes = kvs1->SetValue(keyName, static_cast<uint32_t>(index));
            ASSERT_RESULT_SUCCESS(kvsAccessorRes);
        }
        auto syncResult = kvs1->SyncToStorage();

        // Get the size of KeyValueStorage
        auto getSizeResult = GetCurrentKeyValueStorageSize(instSpec);
        ASSERT_RESULT_SUCCESS(getSizeResult);

        auto newSize = getSizeResult.Value();
        auto oldSize = getSizeOldResult.Value();
        uint32_t minSizeTime = 2;
        uint32_t maxSizeTime = 7;
        if (i < minSizeTime)
        {
            // Confirm that MinimumSize is guaranteed
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_EQ(newSize, FILE_MIN_SIZE_KVS);
        }
        else if ((minSizeTime <= i) && (i <= maxSizeTime))
        {
            // Confirm that Storage size is increase
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_GT(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_GT(newSize, FILE_MIN_SIZE_KVS);
            EXPECT_GT(newSize, oldSize);
        }
        else
        {
            // Confirm that SyncToStorage fails if the storage size exceeds the MaximumSize
            ASSERT_RESULT_ERROR(syncResult);
            EXPECT_RESULT_ERRORCODE_EQ(syncResult, PerErrc::kOutOfStorageSpace);
            EXPECT_GE(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_EQ(oldSize, newSize);
        }
        getSizeOldResult = getSizeResult;
    }
    // Call RemoveAllKeys
    ASSERT_RESULT_SUCCESS(kvs1->RemoveAllKeys());
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());
    // Close KeyValueStorage
    TestLocalUtil::CloseKVS(kvs1);
    // Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize
    EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_KVS);
}

/// @brief If MaximumSize of KeyValueStorage is defined and MinimumSize of KeyValueStorage is not, confirm that the
/// MinimumSize is not guaranteed and the MaximumSize is guaranteed
TEST_F(BtGetSizeOfStorages, S3_KeyValueStorageWithoutMinimumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_NoMin_KVS_R_Port1");
    // Open KeyValueStorage
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs1, instSpec));
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());

    // Get the size of KeyValueStorage
    auto getSizeOldResult = GetCurrentKeyValueStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);

    int index = 0;
    for (uint64_t i = 0; i < 10; ++i)
    {
        // Set new keys
        for (int j = 0; j < 1000; ++j)
        {
            auto keyName = "Key" + std::to_string(index++);
            auto kvsAccessorRes = kvs1->SetValue(keyName, static_cast<uint32_t>(index));
            ASSERT_RESULT_SUCCESS(kvsAccessorRes);
        }
        auto syncResult = kvs1->SyncToStorage();

        // Get the size of KeyValueStorage
        auto getSizeResult = GetCurrentKeyValueStorageSize(instSpec);
        ASSERT_RESULT_SUCCESS(getSizeResult);

        auto newSize = getSizeResult.Value();
        auto oldSize = getSizeOldResult.Value();
        uint32_t minSizeTime = 2;
        uint32_t maxSizeTime = 7;
        if (i < minSizeTime)
        {
            // Confirm that MinimumSize is not guaranteed
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_LT(newSize, FILE_MIN_SIZE_KVS);
        }
        else if ((minSizeTime <= i) && (i <= maxSizeTime))
        {
            // Confirm that Storage size is increase
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_GT(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_GT(newSize, FILE_MIN_SIZE_KVS);
            EXPECT_GT(newSize, oldSize);
        }
        else
        {
            // Confirm that SyncToStorage fails if the storage size exceeds the MaximumSize
            ASSERT_RESULT_ERROR(syncResult);
            EXPECT_RESULT_ERRORCODE_EQ(syncResult, PerErrc::kOutOfStorageSpace);
            EXPECT_GE(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_EQ(oldSize, newSize);
        }
        getSizeOldResult = getSizeResult;
    }
    // Call RemoveAllKeys
    kvs1->RemoveAllKeys();
    // Sync the changes
    kvs1->SyncToStorage();
    // Close KeyValueStorage
    TestLocalUtil::CloseKVS(kvs1);
    // Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is smaller than MinimumSize
    EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_GT(instSpec, FILE_MIN_SIZE_KVS);
}

/// @brief If MinimumSize of KeyValueStorage is defined and MaximumSize of KeyValueStorage is not, confirm that the
/// MinimumSize is guaranteed and the MaximumSize is not guaranteed
TEST_F(BtGetSizeOfStorages, S4_KeyValueStorageWithoutMaximumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_NoMax_KVS_R_Port1");
    // Open KeyValueStorage
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs1, instSpec));
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());
    // Get the size of KeyValueStorage
    auto getSizeOldResult = GetCurrentKeyValueStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);

    int index = 0;
    for (uint64_t i = 0; i < 10; ++i)
    {
        // Set new keys
        for (int j = 0; j < 1000; ++j)
        {
            auto keyName = "Key" + std::to_string(index++);
            auto kvsAccessorRes = kvs1->SetValue(keyName, static_cast<uint32_t>(index));
            ASSERT_RESULT_SUCCESS(kvsAccessorRes);
        }
        auto syncResult = kvs1->SyncToStorage();

        // Get the size of KeyValueStorage
        auto getSizeResult = GetCurrentKeyValueStorageSize(instSpec);
        ASSERT_RESULT_SUCCESS(getSizeResult);

        auto newSize = getSizeResult.Value();
        auto oldSize = getSizeOldResult.Value();
        uint32_t minSizeTime = 2;
        uint32_t maxSizeTime = 7;
        if (i < minSizeTime)
        {
            // Confirm that MinimumSize is guaranteed
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_EQ(newSize, FILE_MIN_SIZE_KVS);
        }
        else if ((minSizeTime <= i) && (i <= maxSizeTime))
        {
            // Confirm that Storage size is increase
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_GT(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_GT(newSize, FILE_MIN_SIZE_KVS);
            EXPECT_GT(newSize, oldSize);
        }
        else
        {
            // Confirm that MaximumSize is not guaranteed
            ASSERT_RESULT_SUCCESS(syncResult);
            EXPECT_LT(FILE_MAX_SIZE_KVS, newSize);
            EXPECT_GT(newSize, oldSize);
        }
        getSizeOldResult = getSizeResult;
    }
    // Call RemoveAllKeys
    kvs1->RemoveAllKeys();
    // Sync the changes
    kvs1->SyncToStorage();
    // Close KeyValueStorage
    TestLocalUtil::CloseKVS(kvs1);
    // Get the size of KeyValueStorage and Confirm that the size of KeyValueStorage is MinimumSize
    EXPECT_KEYVALUE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_KVS);
}

/// @brief When CRC is set only in one KeyValueStorage and the same data is written to two KeyValueStorages, confirm
/// that the size of KeyValueStorage with CRC setting is larger.(Confirm that the CRC file size is managed by
/// RsourceManagement)
TEST_F(BtGetSizeOfStorages, S5_KeyValueStorageWithoutCrcDefined)
{
    // Create instance specifiers
    auto instSpec1 = InstanceSpecifier("RM_KVS_R_Port1");
    auto instSpec2 = InstanceSpecifier("RM_NO_CRC_KVS_R_Port1");
    // Open KeyValueStorages
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs1, instSpec1));
    ASSERT_TRUE(TestLocalUtil::OpenKVS(kvs2, instSpec2));
    // Sync the changes
    ASSERT_RESULT_SUCCESS(kvs1->SyncToStorage());
    ASSERT_RESULT_SUCCESS(kvs2->SyncToStorage());

    int index = 0;
    for (uint64_t i = 0; i < 5; ++i)
    {
        // Set new keys
        for (int j = 0; j < 1000; ++j)
        {
            auto keyName = "Key" + std::to_string(index++);
            auto kvsAccessorRes = kvs1->SetValue(keyName, static_cast<uint32_t>(index));
            auto kvs2AccessorRes = kvs2->SetValue(keyName, static_cast<uint32_t>(index));
            ASSERT_RESULT_SUCCESS(kvsAccessorRes);
            ASSERT_RESULT_SUCCESS(kvs2AccessorRes);
        }
        auto syncResult = kvs1->SyncToStorage();
        auto sync2Result = kvs2->SyncToStorage();
        ASSERT_RESULT_SUCCESS(syncResult);
        ASSERT_RESULT_SUCCESS(sync2Result);
    }
    // Close KeyValueStorages
    TestLocalUtil::CloseKVS(kvs1);
    TestLocalUtil::CloseKVS(kvs2);
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(rmkvs1Location, instSpec1);
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(rm_nocrckvs1Location, instSpec2);
    // Get the size of KeyValueStorage1 & KeyValueStorage2 and Confirm that the size of KeyValueStorage1(with CRC) is
    // larger than the size of KeyValueStorage2(without CRC)
    EXPECT_KEYVALUE_STORAGE_SIZE_GT(instSpec1, instSpec2);
}

/// @brief If MinimumSize of FileStorage is defined and FileStorage is empty, confirm that the storage size is
/// MinimumSize
TEST_F(BtGetSizeOfStorages, S6_FileStorageEmpty)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_FS_R_Port1");
    // Open FileStorage
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec));
    // Close FileStorage
    TestLocalUtil::CloseFS(fs1);
    // Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize
    EXPECT_FILE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_FS);
}

/// @brief If MinimumSize and MaximumSize of FileStorage are defined, confirm that MinimumSize and MaximumSize are
/// guaranteed
TEST_F(BtGetSizeOfStorages, S7_FileStorageWithMaximumSizeAndMinimumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_FS_R_Port1");
    // Open FileStorage
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec));
    // Get the size of FileStorage
    auto getSizeOldResult = GetCurrentFileStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);
    {
        // Open file write only
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1");
        auto file_w = std::move(fileAccessorRes).Value();
        for (uint64_t i = 0; i < 10; ++i)
        {
            // Write content
            auto writeResult = file_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(file_w->SyncToFile());
            // Get the size of FileStorage
            auto getSizeResult = GetCurrentFileStorageSize(instSpec);
            ASSERT_RESULT_SUCCESS(getSizeResult);

            auto newSize = getSizeResult.Value();
            auto oldSize = getSizeOldResult.Value();
            uint32_t minSizeTime = 2;
            uint32_t maxSizeTime = 7;
            if (i < minSizeTime)
            {
                // Confirm that MinimumSize is guaranteed
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_EQ(newSize, FILE_MIN_SIZE_FS);
            }
            else if ((minSizeTime <= i) && (i <= maxSizeTime))
            {
                // Confirm that Storage size is increase
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_GT(FILE_MAX_SIZE_FS, newSize);
                EXPECT_GT(newSize, FILE_MIN_SIZE_FS);
                EXPECT_GT(newSize, oldSize);
            }
            else
            {
                // Confirm that WriteText fails if the storage size exceeds the MaximumSize
                ASSERT_RESULT_ERROR(writeResult);
                EXPECT_RESULT_ERRORCODE_EQ(writeResult, PerErrc::kOutOfStorageSpace);
                EXPECT_GE(FILE_MAX_SIZE_FS, newSize);
                EXPECT_EQ(oldSize, newSize);
            }
            getSizeOldResult = getSizeResult;
        }
    }
    // Close FileStorage
    TestLocalUtil::CloseFS(fs1);
    // Reset all files in FileStorage
    ASSERT_RESULT_SUCCESS(ResetAllFiles(instSpec));
    // Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize
    EXPECT_FILE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_FS);
}

/// @brief If MaximumSize of FileStorage is defined and MinimumSize of FileStorage is not, confirm that the MinimumSize
/// is not guaranteed and the MaximumSize is guaranteed
TEST_F(BtGetSizeOfStorages, S8_FileStorageWithoutMinimumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_NoMin_FS_R_Port1");
    // Open FileStorage
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec));
    // Get the size of FileStorage
    auto getSizeOldResult = GetCurrentFileStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);
    {
        // Open file write only
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1");
        auto file_w = std::move(fileAccessorRes).Value();
        for (uint64_t i = 0; i < 10; ++i)
        {
            // Write content
            auto writeResult = file_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(file_w->SyncToFile());
            // Get the size of FileStorage
            auto getSizeResult = GetCurrentFileStorageSize(instSpec);
            ASSERT_RESULT_SUCCESS(getSizeResult);

            auto newSize = getSizeResult.Value();
            auto oldSize = getSizeOldResult.Value();
            uint32_t minSizeTime = 2;
            uint32_t maxSizeTime = 7;
            if (i < minSizeTime)
            {
                // Confirm that MinimumSize is not guaranteed
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_LT(newSize, FILE_MIN_SIZE_FS);
            }
            else if ((minSizeTime <= i) && (i <= maxSizeTime))
            {
                // Confirm that Storage size is increase
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_GT(FILE_MAX_SIZE_FS, newSize);
                EXPECT_GT(newSize, FILE_MIN_SIZE_FS);
                EXPECT_GT(newSize, oldSize);
            }
            else
            {
                // Confirm that WriteText fails if the storage size exceeds the MaximumSize
                ASSERT_RESULT_ERROR(writeResult);
                EXPECT_RESULT_ERRORCODE_EQ(writeResult, PerErrc::kOutOfStorageSpace);
                EXPECT_GE(FILE_MAX_SIZE_FS, newSize);
                EXPECT_EQ(oldSize, newSize);
            }
            getSizeOldResult = getSizeResult;
        }
    }
    // Close FileStorage
    TestLocalUtil::CloseFS(fs1);
    // Reset all files in FileStorage
    ASSERT_RESULT_SUCCESS(ResetAllFiles(instSpec));
    // Get the size of FileStorage and Confirm that the size of FileStorage is smaller than MinimumSize
    EXPECT_FILE_STORAGE_SIZE_EXPECT_GT(instSpec, FILE_MIN_SIZE_FS);
}

/// @brief If MinimumSize of FileStorage is defined and MaximumSize of FileStorage is not, confirm that the MinimumSize
/// is guaranteed and the MaximumSize is not guaranteed
TEST_F(BtGetSizeOfStorages, S9_FileStorageWithoutMaximumSizeDefined)
{
    // Create instance specifier
    auto instSpec = InstanceSpecifier("RM_NoMax_FS_R_Port1");
    // Open FileStorage
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec));
    // Get the size of FileStorage
    auto getSizeOldResult = GetCurrentFileStorageSize(instSpec);
    ASSERT_RESULT_SUCCESS(getSizeOldResult);
    {
        // Open file write only
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1");
        auto file_w = std::move(fileAccessorRes).Value();
        for (uint64_t i = 0; i < 10; ++i)
        {
            // Write content
            auto writeResult = file_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(file_w->SyncToFile());
            // Get the size of FileStorage
            auto getSizeResult = GetCurrentFileStorageSize(instSpec);
            ASSERT_RESULT_SUCCESS(getSizeResult);

            auto newSize = getSizeResult.Value();
            auto oldSize = getSizeOldResult.Value();
            uint32_t minSizeTime = 2;
            uint32_t maxSizeTime = 7;
            if (i < minSizeTime)
            {
                // Confirm that MinimumSize is guaranteed
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_EQ(newSize, FILE_MIN_SIZE_FS);
            }
            else if ((minSizeTime <= i) && (i <= maxSizeTime))
            {
                // Confirm that Storage size is increase
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_GT(FILE_MAX_SIZE_FS, newSize);
                EXPECT_GT(newSize, FILE_MIN_SIZE_FS);
                EXPECT_GT(newSize, oldSize);
            }
            else
            {
                // verify the size is increase after write
                ASSERT_RESULT_SUCCESS(writeResult);
                EXPECT_LT(FILE_MAX_SIZE_FS, newSize);
                EXPECT_GT(newSize, oldSize);
            }
            getSizeOldResult = getSizeResult;
        }
    }
    // Close FileStorage
    TestLocalUtil::CloseFS(fs1);
    // Reset all files in FileStorage
    ASSERT_RESULT_SUCCESS(ResetAllFiles(instSpec));
    // Get the size of FileStorage and Confirm that the size of FileStorage is MinimumSize
    EXPECT_FILE_STORAGE_SIZE_EXPECT_EQ(instSpec, FILE_MIN_SIZE_FS);
}

/// @brief When CRC is set only in one FileStorage and the same data is written to two FileStorages, confirm that the
/// size of FileStorage with CRC setting is larger.(Confirm that the CRC file size is managed by RsourceManagement)
TEST_F(BtGetSizeOfStorages, S10_FileStorageWithoutCrcDefined)
{
    // Create instance specifiers
    auto instSpec1 = InstanceSpecifier("RM_FS_R_Port1");
    auto instSpec2 = InstanceSpecifier("RM_NO_CRC_FS_R_Port1");
    // Open FileStorages
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec1));
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs2, instSpec2));
    {
        // Open file write only
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1");
        auto file_w = std::move(fileAccessorRes).Value();
        auto fileAccessor2Res = fs2->OpenFileWriteOnly("File1");
        auto file2_w = std::move(fileAccessor2Res).Value();

        for (uint64_t i = 0; i < 5; ++i)
        {
            // Write content in FileStorage1
            auto writeResult = file_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(writeResult);
            ASSERT_RESULT_SUCCESS(file_w->SyncToFile());
            // Write content in FileStorage2
            auto write2Result = file2_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(write2Result);
            ASSERT_RESULT_SUCCESS(file2_w->SyncToFile());
        }
    }
    // Close FileStorages
    TestLocalUtil::CloseFS(fs1);
    TestLocalUtil::CloseFS(fs2);
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, instSpec1);
    EXPECT_FILE_STORAGE_SIZE_EQ(rm_nocrcfs1Location, instSpec2);
    // Get the size of FileStorage1 & FileStorage2 and Confirm that the size of FileStorage1(with CRC) is larger than
    // the size of FileStorage2(without CRC)
    EXPECT_FILE_STORAGE_SIZE_GT(instSpec1, instSpec2);
}

/// @brief Confirm that the size managed by ResourceManagemet matches the actual size when multiple threads write to one
/// FileStorage at the same time
TEST_F(BtGetSizeOfStorages, S11_WritingFromMultipleThreads)
{
    // Skip this test as it will fail due to the following defects
    // Failure to create storage path in AAA class when multiple files are opened in the same FileStorage
    // (due to the check for already existing is enabled).
    GTEST_SKIP();

    std::thread testThread1(threadfuncFwrite, "File1", 4096);
    std::thread testThread2(threadfuncFwrite, "File2", 2048);
    testThread1.join();
    testThread2.join();
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(rm_wmfs1Location, InstanceSpecifier("RM_WM_FS_R_Port1"));
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// RecoverKeyValueStorage() for files that are corrupted redundancies
TEST_F(BtRecoverKeyValueStorage, S12_CorruptAllRedundantFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KVS

    // Corrupt all the redundant files
    TestLocalUtil::corruptFile(false, false, 3, resetrecoverkvs1UserDataLocation);

    // Open KeyValueStorage
    // try to open after corruption Open should succeed, as implicit recovery will succeed
    // But this will not persist the change
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(*insKvs1));

    // Recover the KeyValueStorage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// RecoverKeyValueStorage() for files that are corrupted master and crc
TEST_F(BtRecoverKeyValueStorage, S13_CorruptMasterAndCrcFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(1)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(15)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(1)));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // Corrupt master and crc files
    TestLocalUtil::corruptFile(true, true, 0, resetrecoverkvs1UserDataLocation);

    // Open KeyValueStorage
    // try to open after corruption Open should succeed, as implicit recovery will succeed
    // But this will not persist the change
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(*insKvs1));

    // Recover the KeyValueStorage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check storage size
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// RecoverKeyValueStorage() for files that are corrupted master and one redundancy
TEST_F(BtRecoverKeyValueStorage, S14_CorruptMasterAndOneRedundantFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // corrupt master and one of redundant files. crc and all the redundant files but one are valid
    TestLocalUtil::corruptFile(true, false, 1, resetrecoverkvs1UserDataLocation);

    // try to open after corruption Open should succeed, as implicit recovery will succeed
    // But this will not persist the change
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(*insKvs1));

    // Recover the KeyValueStorage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Check storage size
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// RecoverKeyValueStorage() for files that are corrupted master, crc and redundancies
TEST_F(BtRecoverKeyValueStorage, S15_CorruptMasterAndCrcAndAllRedundantFiles)
{
    Result<ara::core::Vector<ara::core::String>> KvsPairs = Result<ara::core::Vector<ara::core::String>>::FromValue();
    ara::core::Vector<ara::core::String> KvsKeys;

    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new keys and get all keys
        ara::core::String teststr(500, 'a');
        int index = 11;
        for (int j = 0; j < 35; ++j)
        {
            auto keyName = "Key" + std::to_string(index++) + "_test_string";
            ASSERT_RESULT_SUCCESS(kvs->SetValue(keyName, teststr));
        }
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
        KvsPairs = kvs->GetAllKeys();
        ASSERT_RESULT_SUCCESS(KvsPairs);
    }

    // Corrupt master, crc and all the redundant files
    TestLocalUtil::corruptFileEnd(true, true, 3, resetrecoverkvs1UserDataLocation);

    // Open KeyValueStorage
    // try to read after corruption Read should fail with kValidationError
    EXPECT_RESULT_ERRORCODE_EQ(OpenKeyValueStorage(*insKvs1), PerErrc::kValidationFailed);

    // Recover the KeyValueStorage
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetKey() for
/// modified keys
TEST_F(BtResetKey, S16_ModifiedKeys)
{
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);

    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        // Remove keys
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key7_float"));
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key8_double"));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KVS

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);

    {
        // Open KVS
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Call ResetKey and check that the KVS content is as expected
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key1_i8"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key2_i16"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key3_i32"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key7_float"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key8_double"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key9_bool"));
        ASSERT_RESULT_SUCCESS(kvs->ResetKey("Key10_string"));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // Check storage size after ResetKey
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// ResetKeyValueStorage() for empty storage
TEST_F(BtResetKeyValueStorage, S17_EmptyKeyValueStorage)
{
    // Call ResetKeyValueStorage
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// ResetKeyValueStorage() for modified storage
TEST_F(BtResetKeyValueStorage, S18_ModifiedKeyValueStorage)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        // Remove keys
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key7_float"));
        ASSERT_RESULT_SUCCESS(kvs->RemoveKey("Key8_double"));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KVS

    // Call ResetKeyValueStorage
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs1));

    // Check storage size
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(resetrecoverkvs1Location, *insKvs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after RecoverFile()
/// for files that are corrupted all redundancies
TEST_F(BtRecoverAllFiles, S19_CorruptAllRedundantFiles)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(recoverfs1UserDataLocation + "/File1/master", "Actual Data written in file");

    // Corrupt all the redundant files
    TestLocalUtil::corruptFile(false, false, 3, recoverfs1UserDataLocation + "/File1");

    // Open and Read FileStorage
    // try to read after corruption Read should succeed, as implicit recovery will succeed
    // But this will not persist the change
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_SUCCESS(file_r->ReadText());
    }
    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after RecoverFile()
/// for files that are corrupted master and crc
TEST_F(BtRecoverAllFiles, S20_CorruptMasterAndCrcFiles)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(recoverfs1UserDataLocation + "/File1/master", "Actual Data written in file");

    // Corrupt master and crc files
    TestLocalUtil::corruptFile(true, true, 0, recoverfs1UserDataLocation + "/File1");

    // Open and Read FileStorage
    // try to read after corruption Read should succeed, as implicit recovery will succeed
    // But this will not persist the change
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_SUCCESS(file_r->ReadText());
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after RecoverFile()
/// for files that are corrupted master and two of three redundancies
TEST_F(BtRecoverAllFiles, S21_CorruptMasterAndSomeRedundantFiles)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(recoverfs1UserDataLocation + "/File1/master", "Actual Data written in file");

    // Corrupt master and all the redundant files but one
    TestLocalUtil::corruptFile(true, false, 2, recoverfs1UserDataLocation + "/File1");

    // Open and Read FileStorage
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after RecoverFile()
/// for files that are corrupted master and all redundancies
TEST_F(BtRecoverAllFiles, S22_CorruptMasterAndAllRedundantFiles)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1"
    TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(recoverfs1UserDataLocation + "/File1/master", "Actual Data written in file");

    // Corrupt master and all the redundant files
    TestLocalUtil::corruptFile(true, false, 3, recoverfs1UserDataLocation + "/File1");

    // Open and Read FileStorage
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("File1"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after RecoverFile()
/// for files that are corrupted master and all redundancies in case of no initial content
TEST_F(BtRecoverAllFiles, S23_CorruptMasterAndAllRedundantFilesWithNonInitialContent)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "randomFile"
    TestUtils::writeToFileUsingPersistency(fs, "randomFile", "Actual Data written in file");

    // Check the content before corruption
    EXPECT_FILE_CONTENT_AND_STRING_EQ(recoverfs1UserDataLocation + "/randomFile/master", "Actual Data written in file");

    // Corrupt master and all the redundant files
    TestLocalUtil::corruptFile(true, false, 3, recoverfs1UserDataLocation + "/randomFile");

    // Open and Read FileStorage
    {
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("randomFile");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);
    }

    // Recover the file
    ASSERT_RESULT_SUCCESS(fs->RecoverFile("randomFile"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after
/// RecoverAllFiles() for storage where multiple files are corrupted
TEST_F(BtRecoverAllFiles, S24_CorruptMultipleFiles)
{
    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();
        // Write data to "File1"
        TestUtils::writeToFileUsingPersistency(fs, "File1", "Actual Data written in file");

        // Write data to "randomFile"
        TestUtils::writeToFileUsingPersistency(fs, "randomFile", "Temp File Data");
    }

    // Corrupt master and all the redundant files but one
    TestLocalUtil::corruptFile(true, false, 2, recoverfs1UserDataLocation + "/File1");
    TestLocalUtil::corruptFile(true, false, 2, recoverfs1UserDataLocation + "/randomFile");

    // Open and Read File1
    {
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
        ASSERT_RESULT_SUCCESS(fsRes);
        SharedHandle<FileStorage> fs = fsRes.Value();

        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);
    }

    // Open and Read randomFile
    {
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insRecoverFs1);
        ASSERT_RESULT_SUCCESS(fsRes);
        SharedHandle<FileStorage> fs = fsRes.Value();

        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("randomFile");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> file_r = std::move(fileReadAccessorRes).Value();

        ASSERT_RESULT_ERRORCODE_EQ(file_r->ReadText(), ara::per::PerErrc::kValidationFailed);
    }

    // Recover the all files
    ASSERT_RESULT_SUCCESS(ara::per::RecoverAllFiles(*insRecoverFs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(recoverfs1Location, *insRecoverFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetFile() for
/// files that have initial content and their updateStrategy is not DELETE
TEST_F(BtResetFile, S25_InitialContentAndNotDelete)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insResetFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File1" and "File2"
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File1", "Random Data for File1!"));
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "Random Data for File2!"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(resetfs1UserDataLocation + "File1/master", "Random Data for File1!");
    EXPECT_FILE_CONTENT_AND_STRING_EQ(resetfs1UserDataLocation + "File2/master", "Random Data for File2!");

    // Call ResetFile
    EXPECT_RESULT_SUCCESS(fs->ResetFile("File1"));
    EXPECT_RESULT_SUCCESS(fs->ResetFile("File2"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetFile() for
/// a file that has initial content and its updateStrategy is DELETE
TEST_F(BtResetFile, S26_InitialContentAndDelete)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insResetFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write Data to "File3"
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File3", "Random Data for File3!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(resetfs1UserDataLocation + "File3/master", "Random Data for File3!");

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);

    // Call ResetFile
    ASSERT_RESULT_SUCCESS(fs->ResetFile("File3"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetFile() for
/// a file whose initial content file was deleted
TEST_F(BtResetFile, S27_InitialContentDeleted)
{
    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insResetFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    SharedHandle<FileStorage> fs = fsRes.Value();

    // Write data to "File2"
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "Random Data for File2!"));

    // Check that the data was stored
    EXPECT_FILE_CONTENT_AND_STRING_EQ(resetfs1UserDataLocation + "File2/master", "Random Data for File2!");

    // Delete initFile "init2"
    Filesystem::DeleteFile(initLocation + "/init2");
    ASSERT_FALSE(Filesystem::PathExists(initLocation + "/init2"));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);

    // Call ResetFile
    EXPECT_RESULT_ERRORCODE_EQ(fs->ResetFile("File2"), PerErrc::kFileNotFound);

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetfs1Location, *insResetFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetAllFiles()
/// for an empty storage
TEST_F(BtResetAllFiles, S28_EmptyFileStorage)
{
    // Check that the FileStorage does not yet exist
    ASSERT_FALSE(Filesystem::PathExists(resetallfs1Location));

    // Call ResetAllFiles on an empty FileStorage
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insResetAllFs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetallfs1Location, *insResetAllFs1);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after ResetAllFiles()
/// for a modified storage
TEST_F(BtResetAllFiles, S29_ModifiedFileStorage)
{
    {
        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insResetAllFs1);
        ASSERT_RESULT_SUCCESS(fsRes);

        SharedHandle<FileStorage> fs = fsRes.Value();

        // Check that the files are created in FileStorage with content from initial content files
        ASSERT_FILE_CONTENT_AND_STRING_EQ(resetallfs1UserDataLocation + "File1/master", "Initial content in file1");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(resetallfs1UserDataLocation + "File2/master", "Initial content in file2");
        ASSERT_FILE_CONTENT_AND_STRING_EQ(resetallfs1UserDataLocation + "File3/master", "Initial content in file3");

        // Modify files and content
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File1", "This is the modified content for File1"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File2", "This is the modified content for File2"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File10", "This is a new file"));
        ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, "File11", "This is another new file"));

        // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
        EXPECT_FILE_STORAGE_SIZE_EQ(resetallfs1Location, *insResetAllFs1);

        // Delete file
        ASSERT_RESULT_SUCCESS(fs->DeleteFile("File3"));

        // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
        EXPECT_FILE_STORAGE_SIZE_EQ(resetallfs1Location, *insResetAllFs1);
    }

    // Call ResetAllFiles
    ASSERT_RESULT_SUCCESS(ResetAllFiles(*insResetAllFs1));

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(resetallfs1Location, *insResetAllFs1);
}

/// @brief Confirm that the size managed by ResourceManagemet matches the actual size when ResetPersistency.
TEST_F(BtGetSizeOfStorages, S30_ResetPersistency)
{
    // Create instance specifier
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("RM_KVS_R_Port1");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    std::unique_ptr<InstanceSpecifier> insKvs = std::make_unique<InstanceSpecifier>(insKvsRes.Value());
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("RM_FS_R_Port1");
    ASSERT_RESULT_SUCCESS(insFsRes);
    std::unique_ptr<InstanceSpecifier> insFs = std::make_unique<InstanceSpecifier>(insFsRes.Value());

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system before
    // ResetPersistency
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(rmkvs1Location, *insKvs);
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, *insFs);

    // Call ResetPersistency§
    ASSERT_RESULT_SUCCESS(ara::per::ResetPersistency());

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system after
    // ResetPersistency
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(rmkvs1Location, *insKvs);
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, *insFs);

    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs);
        ASSERT_RESULT_SUCCESS(kvsRes);

        // Open FileStorage
        Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs);
        ASSERT_RESULT_SUCCESS(fsRes);
    }

    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system after
    // ResetPersistency and OpenStorage
    EXPECT_KEYVALUE_STORAGE_SIZE_EQ(rmkvs1Location, *insKvs);
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, *insFs);
}

/// @brief Confirm match between the storage size managed by ResourceManagemet and the actual size after Call
/// OpenFileWriteOnly(fileName, mode) with OpenMode::kTruncate
TEST_F(BtGetSizeOfStorages, S31_OpenFileWithTruncate)
{
    // Create instance specifiers
    auto instSpec1 = InstanceSpecifier("RM_FS_R_Port1");
    // Open FileStorages
    ASSERT_TRUE(TestLocalUtil::OpenFS(fs1, instSpec1));
    {
        // Open file write only
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1");
        auto file_w = std::move(fileAccessorRes).Value();

        for (uint64_t i = 0; i < 5; ++i)
        {
            // Write content in RM_FileStorage1
            auto writeResult = file_w->WriteText(buffer.data());
            ASSERT_RESULT_SUCCESS(writeResult);
            ASSERT_RESULT_SUCCESS(file_w->SyncToFile());
        }
    }
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, instSpec1);
    {
        // Open file write only with openmode kTruncate
        auto fileAccessorRes = fs1->OpenFileWriteOnly("File1", OpenMode::kTruncate);
    }
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, instSpec1);
    // Close FileStorages
    TestLocalUtil::CloseFS(fs1);
    // Confirm that the storage size managed by Resource Managemant is equal to the storage size from file system
    EXPECT_FILE_STORAGE_SIZE_EQ(rmfs1Location, instSpec1);
}

///
/// @brief main function
///
/// The main function uses the google test framework to start all test.
/// The runtime of each test can be added by the caller by adding a number as an argument.
/// If this is omitted, 60 seconds will be the default
///
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
