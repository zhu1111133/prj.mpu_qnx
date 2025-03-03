/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string_view.h"

#include "tests/common/RandomData.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1UserData { "/opt/vrte/apps/BtWriteText/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtWriteText/per/initFiles/" };

class BtWriteText : public ::testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtWriteText");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtWriteText");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::WriteToFile(initLocation + "init3", "Partial overwrite");
        Filesystem::WriteToFile(initLocation + "init4", "Append to this");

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

        TestUtils::deleteExistingBtData("BtWriteText");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtWriteText::fs1;

/// @brief WriteText() called on an empty file
TEST_F(BtWriteText, S1_CallOnEmptyFile)
{
    const StringView writtenContent = "Test content";
    {
        // Open File1 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File1");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteText
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteText(writtenContent));
    }  // Close the file

    // Read File1 and check the value is the same as what was written
    EXPECT_EQ(writtenContent, StringView(Filesystem::ReadFromFile(locationFs1UserData + "File1/master")));
}

/// @brief WriteText() called on file with pre-existing content
TEST_F(BtWriteText, S2_CallOnFileWithPreExistingContent)
{
    const StringView writtenContent = "Some text to write";
    {
        // Open File2 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteText
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteText(writtenContent));
    }  // Close the file

    // Read File2 and check the value is the same as what was written
    EXPECT_EQ(writtenContent, StringView(Filesystem::ReadFromFile(locationFs1UserData + "File2/master")));
}

/// @brief WriteText() called when there is no more storage space
TEST_F(BtWriteText, S3_CallWhenStorageSpaceExhausted)
{
    GTEST_SKIP() << "Disabled until Work Item 18531 delivers usage of maximumAllowedSize to limit resources in a FS";
    // Note that maximumAllowedSize must be defined in the FS manifest in order for this test to succeed

    // Open File2 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteText
    EXPECT_RESULT_ERRORCODE_EQ(
        readWriteAccessor->WriteText(RandomData::GenerateRandomString(1024)), PerErrc::kOutOfStorageSpace);
}

/// @brief WriteText() called, then SyncToFile() is called to flush the file content
TEST_F(BtWriteText, S4_CallThenCallSyncToFile)
{
    // Open File2 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteText
    const StringView writtenContent = "Content for test file";
    EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteText(writtenContent));

    // Call SyncToFile
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Read File2 and check the value is the same as what was written
    EXPECT_EQ(writtenContent, StringView(Filesystem::ReadFromFile(locationFs1UserData + "File2/master")));
}

/// @brief WriteText() called to partially overwrite initial text
TEST_F(BtWriteText, S5_CallToPartiallyOverwrite)
{
    {
        // Open File3 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File3");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call SetPosition
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(7));

        // Call WriteText
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteText("ly overwritten content"));
    }  // Close the file

    // Read File3 and check the value is as expected
    EXPECT_EQ(
        "Partially overwritten content", StringView(Filesystem::ReadFromFile(locationFs1UserData + "File3/master")));
}

/// @brief WriteText() called to append to initial text
TEST_F(BtWriteText, S6_CallToAppend)
{
    {
        // Open File4 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File4");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call SetPosition
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(14));

        // Call WriteText
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteText(" successfully"));
    }  // Close the file

    // Read File4 and check the value is as expected
    EXPECT_EQ("Append to this successfully", StringView(Filesystem::ReadFromFile(locationFs1UserData + "File4/master")));
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
