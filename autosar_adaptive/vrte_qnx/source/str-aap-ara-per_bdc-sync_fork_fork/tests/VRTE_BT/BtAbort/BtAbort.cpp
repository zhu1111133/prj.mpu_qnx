/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

class BtAbortStandAlone : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtAbort");

        // Create init file
        const std::string initLocation { "/opt/vrte/apps/BtAbort/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res { InstanceSpecifier::Create("KeyValueStorage1") };
        Result<InstanceSpecifier> insFs1Res { InstanceSpecifier::Create("FileStorage1") };
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
    }

    static void
    TearDownTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insFs1;
};

// The key value storage valid instance specifier
std::unique_ptr<InstanceSpecifier> BtAbortStandAlone::insKvs1;
// The file storage valid instance specifier
std::unique_ptr<InstanceSpecifier> BtAbortStandAlone::insFs1;

/// @brief OpenKeyValueStorage() aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S1_OpenKeyValueStorageAborts)
{
    EXPECT_DEATH(OpenKeyValueStorage(*insKvs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(OpenKeyValueStorage(*insKvs1), ".*");
}

/// @brief ResetKeyValueStorage() aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S2_ResetKeyValueStorageAborts)
{
    EXPECT_DEATH(ResetKeyValueStorage(*insKvs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(ResetKeyValueStorage(*insKvs1), ".*");
}

/// @brief GetCurrentFileStorageSize() aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S3_GetCurrentFileStorageSizeAborts)
{
    EXPECT_DEATH(GetCurrentFileStorageSize(*insKvs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(GetCurrentFileStorageSize(*insKvs1), ".*");
}

/// @brief OpenFileStorage() of FS aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S4_OpenFileStorageAborts)
{
    EXPECT_DEATH(OpenFileStorage(*insFs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(OpenFileStorage(*insFs1), ".*");
}

/// @brief ResetAllFiles() of FS aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S5_ResetAllFilesAborts)
{
    EXPECT_DEATH(ResetAllFiles(*insFs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(ResetAllFiles(*insFs1), ".*");
}

/// @brief RecoverAllFiles() of FS aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S6_RecoverAllFilesAborts)
{
    EXPECT_DEATH(RecoverAllFiles(*insFs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(RecoverAllFiles(*insFs1), ".*");
}

/// @brief GetCurrentKeyValueStorageSize() of KVS aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S7_GetCurrentKeyValueStorageSizeAborts)
{
    EXPECT_DEATH(GetCurrentKeyValueStorageSize(*insKvs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(GetCurrentKeyValueStorageSize(*insKvs1), ".*");
}

/// @brief RecoverKeyValueStorage() of KVS aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S8_RecoverKeyValueStorageAborts)
{
    EXPECT_DEATH(RecoverKeyValueStorage(*insKvs1), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(RecoverKeyValueStorage(*insKvs1), ".*");
}

/// @brief UpdatePersistency() aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S9_UpdatePersistencyAborts)
{
    EXPECT_DEATH(UpdatePersistency(), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(UpdatePersistency(), ".*");
}

/// @brief ResetPersistency() aborts when called before Initialize or after Deinitialize
TEST_F(BtAbortStandAlone, S10_ResetPersistencyAborts)
{
    EXPECT_DEATH(ResetPersistency(), ".*");
    EXPECT_TRUE(Initialize());
    EXPECT_TRUE(Deinitialize());
    EXPECT_DEATH(ResetPersistency(), ".*");
}

class BtAbortKVS : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtAbort");

        // Create init file
        const std::string initLocation { "/opt/vrte/apps/BtAbort/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");

        // Create instance specifier
        Result<InstanceSpecifier> insKvs1Res { InstanceSpecifier::Create("KeyValueStorage1") };
        ASSERT_RESULT_SUCCESS(insKvs1Res);

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Call OpenKeyValueStorage with valid instance specifier
        Result<SharedHandle<KeyValueStorage>> kvsResult { OpenKeyValueStorage(insKvs1Res.Value()) };
        ASSERT_RESULT_SUCCESS(kvsResult);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Move the key value storage shared handle
        kvs = std::move(kvsResult.Value());
    }

    static void
    TearDownTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");
    }

    static SharedHandle<KeyValueStorage> kvs;
};

// The key value storage shared handle
SharedHandle<KeyValueStorage> BtAbortKVS::kvs;

/// @brief GetValue<T>() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S1_GetValueAborts)
{
    EXPECT_DEATH(kvs->GetValue<int8_t>("Key1_i8"), ".*");
}

/// @brief SetValue<T>() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S2_SetValueAborts)
{
    EXPECT_DEATH(kvs->SetValue("Key1_i8", 0), ".*");
}

/// @brief GetAllKey() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S3_GetAllKeyAborts)
{
    EXPECT_DEATH(kvs->GetAllKeys(), ".*");
}

/// @brief KeyExists() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S4_KeyExistsAborts)
{
    EXPECT_DEATH(kvs->KeyExists("key1"), ".*");
}

/// @brief RemoveKey() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S5_RemoveKeyAborts)
{
    EXPECT_DEATH(kvs->RemoveKey("key1"), ".*");
}

/// @brief RemoveAllKeys() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S6_RemoveAllKeysAborts)
{
    EXPECT_DEATH(kvs->RemoveAllKeys(), ".*");
}

/// @brief SyncToStorage() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S7_SyncToStorageAborts)
{
    EXPECT_DEATH(kvs->SyncToStorage(), ".*");
}

/// @brief DiscardPendingChanges() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S8_DiscardPendingChangesAborts)
{
    EXPECT_DEATH(kvs->DiscardPendingChanges(), ".*");
}

/// @brief ResetKey() of KVS aborts when called after Deinitialize
TEST_F(BtAbortKVS, S9_ResetKeyAborts)
{
    EXPECT_DEATH(kvs->ResetKey("key1"), ".*");
}

class BtAbortFS : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtAbort");

        // Create init file
        const std::string initLocation { "/opt/vrte/apps/BtAbort/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res { InstanceSpecifier::Create("FileStorage1") };
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Call OpenFileStorage with valid instance specifier
        Result<SharedHandle<FileStorage>> fsResult { OpenFileStorage(insFs1Res.Value()) };
        ASSERT_RESULT_SUCCESS(fsResult);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Move file storage shared handle
        fs = std::move(fsResult.Value());
    }

    static void
    TearDownTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");
    }

    const std::string kFileName { "File1" };
    static SharedHandle<FileStorage> fs;
};

// The file storage shared handle
SharedHandle<FileStorage> BtAbortFS::fs;

/// @brief OpenFileReadWrite() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S1_OpenFileReadWriteAborts)
{
    EXPECT_DEATH(fs->OpenFileReadWrite(kFileName), ".*");
}

/// @brief OpenFileReadOnly() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S2_OpenFileReadOnlyAborts)
{
    EXPECT_DEATH(fs->OpenFileReadOnly(kFileName), ".*");
}

/// @brief OpenFileWriteOnly() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S3_OpenFileWriteOnlyAborts)
{
    EXPECT_DEATH(fs->OpenFileWriteOnly(kFileName), ".*");
}

/// @brief GetAllFileNames() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S4_GetAllFileNamesAborts)
{
    EXPECT_DEATH(fs->GetAllFileNames(), ".*");
}

/// @brief DeleteFile() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S5_DeleteFileAborts)
{
    EXPECT_DEATH(fs->DeleteFile(kFileName), ".*");
}

/// @brief FileExists() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S6_FileExistsAborts)
{
    EXPECT_DEATH(fs->FileExists(kFileName), ".*");
}

/// @brief RecoverFile() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S7_RecoverFileAborts)
{
    EXPECT_DEATH(fs->RecoverFile(kFileName), ".*");
}

/// @brief ResetFile() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S8_ResetFileAborts)
{
    EXPECT_DEATH(fs->ResetFile(kFileName), ".*");
}

/// @brief GetCurrentFileSize() of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S9_GetCurrentFileSizeAborts)
{
    EXPECT_DEATH(fs->GetCurrentFileSize(kFileName), ".*");
}

/// @brief OpenFileReadWrite() with open mode of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S10_OpenFileReadWriteWithOpenModeAborts)
{
    EXPECT_DEATH(fs->OpenFileReadWrite(kFileName, OpenMode::kAtTheBeginning), ".*");
}

/// @brief OpenFileReadOnly() with open mode of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S11_OpenFileReadOnlyWithOpenModeAborts)
{
    EXPECT_DEATH(fs->OpenFileReadOnly(kFileName, OpenMode::kAtTheBeginning), ".*");
}

/// @brief OpenFileWriteOnly() with open mode of FS aborts when called after Deinitialize
TEST_F(BtAbortFS, S12_OpenFileWriteOnlyWithOpenModeAborts)
{
    EXPECT_DEATH(fs->OpenFileWriteOnly(kFileName, OpenMode::kAtTheBeginning), ".*");
}

class BtAbortReadAccessor : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtAbort");

        // Create init file
        const std::string initLocation { "/opt/vrte/apps/BtAbort/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res { InstanceSpecifier::Create("FileStorage1") };
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Call OpenFileStorage with valid instance specifier
        Result<SharedHandle<FileStorage>> fsResult { OpenFileStorage(insFs1Res.Value()) };
        ASSERT_RESULT_SUCCESS(fsResult);

        // Move file storage shared handle
        fs = std::move(fsResult.Value());

        // Open File1 for read only
        Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs->OpenFileReadOnly("File1");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        fileReadAccessor = std::move(fileReadAccessorRes).Value();

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static void
    TearDownTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");
    }

    static SharedHandle<FileStorage> fs;
    static UniqueHandle<ReadAccessor> fileReadAccessor;
};

// The file storage shared handle
SharedHandle<FileStorage> BtAbortReadAccessor::fs;
// The read accessor unique handle
UniqueHandle<ReadAccessor> BtAbortReadAccessor::fileReadAccessor;

/// @brief PeekChar() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S1_PeekCharAborts)
{
    EXPECT_DEATH(fileReadAccessor->PeekChar(), ".*");
}

/// @brief PeekByte() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S2_PeekByteAborts)
{
    EXPECT_DEATH(fileReadAccessor->PeekByte(), ".*");
}

/// @brief GetChar() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S3_GetCharAborts)
{
    EXPECT_DEATH(fileReadAccessor->GetChar(), ".*");
}

/// @brief GetByte() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S4_GetByteAborts)
{
    EXPECT_DEATH(fileReadAccessor->GetByte(), ".*");
}

/// @brief ReadText() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S5_ReadTextAborts)
{
    EXPECT_DEATH(fileReadAccessor->ReadText(), ".*");
}

/// @brief ReadText() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S6_ReadText_N_Aborts)
{
    EXPECT_DEATH(fileReadAccessor->ReadText(5), ".*");
}

/// @brief ReadBinary() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S7_ReadBinaryAborts)
{
    EXPECT_DEATH(fileReadAccessor->ReadBinary(), ".*");
}

/// @brief ReadBinary() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S8_ReadBinary_N_Aborts)
{
    EXPECT_DEATH(fileReadAccessor->ReadBinary(5), ".*");
}

/// @brief ReadLine() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S9_ReadLineAborts)
{
    EXPECT_DEATH(fileReadAccessor->ReadLine('\n'), ".*");
}

/// @brief GetPosition() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S10_GetPositionAborts)
{
    EXPECT_DEATH(fileReadAccessor->GetPosition(), ".*");
}

/// @brief SetPosition() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S11_SetPositionAborts)
{
    EXPECT_DEATH(fileReadAccessor->SetPosition(4), ".*");
}

/// @brief MovePosition() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S12_MovePositionAborts)
{
    EXPECT_DEATH(fileReadAccessor->MovePosition(Origin::kBeginning, 5), ".*");
}

/// @brief IsEof() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S13_IsEofAborts)
{
    EXPECT_DEATH(fileReadAccessor->IsEof(), ".*");
}

/// @brief GetSize() of ReadAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadAccessor, S14_GetSizeAborts)
{
    EXPECT_DEATH(fileReadAccessor->GetSize(), ".*");
}

class BtAbortReadWriteAccessor : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtAbort");

        // Create init file
        const std::string initLocation { "/opt/vrte/apps/BtAbort/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res { InstanceSpecifier::Create("FileStorage1") };
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Call OpenFileStorage with valid instance specifier
        Result<SharedHandle<FileStorage>> fsResult { OpenFileStorage(insFs1Res.Value()) };
        ASSERT_RESULT_SUCCESS(fsResult);

        // Move file storage shared handle
        fs = std::move(fsResult.Value());

        // Open File1 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> fileReadWriteAccessorRes { fs->OpenFileReadWrite("File1") };
        ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
        fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    static void
    TearDownTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtAbort");
    }

    static SharedHandle<FileStorage> fs;
    static UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor;
};

// The file storage shared handle
SharedHandle<FileStorage> BtAbortReadWriteAccessor::fs;
// The read write accessor unique handle
UniqueHandle<ReadWriteAccessor> BtAbortReadWriteAccessor::fileReadWriteAccessor;

/// @brief SyncToFile() of ReadWriteAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadWriteAccessor, S1_SyncToFileAborts)
{
    EXPECT_DEATH(fileReadWriteAccessor->SyncToFile(), ".*");
}

/// @brief SetFileSize() of ReadWriteAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadWriteAccessor, S2_SetFileSizeAborts)
{
    EXPECT_DEATH(fileReadWriteAccessor->SetFileSize(10), ".*");
}

/// @brief WriteText() of ReadWriteAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadWriteAccessor, S3_WriteTextAborts)
{
    EXPECT_DEATH(fileReadWriteAccessor->WriteText("test string"), ".*");
}

/// @brief WriteBinary() of ReadWriteAccessor aborts when called after Deinitialize
TEST_F(BtAbortReadWriteAccessor, S4_WriteBinaryAborts)
{
    const std::string strToWrite { "Test string" };
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());
    EXPECT_DEATH(fileReadWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))), ".*");
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
