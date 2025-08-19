/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/span.h"

#include "tests/common/RandomData.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1UserData { "/opt/vrte/apps/BtWriteBinary/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtWriteBinary/per/initFiles/" };

class BtWriteBinary : public ::testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtWriteBinary");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtWriteBinary");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Open FileStorages (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1Res.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        fs1 = fs1Result.Value();
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtWriteBinary");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtWriteBinary::fs1;

/// @brief WriteBinary() called on an empty file
TEST_F(BtWriteBinary, S1_CallOnEmptyFile)
{
    const std::string strToWrite = "Test content";
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    {
        // Open File1 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File1");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteBinary
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));
    }  // Close the file

    // Read File1 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", strToWrite);
}

/// @brief WriteBinary() called on file with pre-existing content
TEST_F(BtWriteBinary, S2_CallOnFileWithPreExistingContent)
{
    const std::string strToWrite = "Some text to write";
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    {
        // Open File2 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteBinary
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));
    }  // Close the file

    // Read File2 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", strToWrite);
}

/// @brief WriteBinary() called when there is no more storage space
TEST_F(BtWriteBinary, S3_CallWhenStorageSpaceExhausted)
{
    GTEST_SKIP() << "Disabled until Work Item 18531 delivers usage of maximumAllowedSize to limit resources in a FS";
    // Note that maximumAllowedSize must be defined in the FS manifest in order for this test to succeed

    const std::string strToWrite = RandomData::GenerateRandomString(1024);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File2 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteBinary with too large input string
    EXPECT_RESULT_ERRORCODE_EQ(
        readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))), PerErrc::kOutOfStorageSpace);
}

/// @brief WriteBinary() called, then SyncToFile() is called to flush the file content
TEST_F(BtWriteBinary, S4_CallThenCallSyncToFile)
{
    const std::string strToWrite = "Content for test file";
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File2 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteBinary on File2
    EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Read File2 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", strToWrite);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
