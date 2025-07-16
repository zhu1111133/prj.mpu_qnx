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
const std::string locationFs1WorkTransaction { "/opt/vrte/apps/BtWriteText/var/fs1/work_transaction" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtWriteText/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtWriteText/per/initFiles/" };

class BtWriteText : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtWriteText");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtWriteText");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtWriteText");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::WriteToFile(initLocation + "init3", "Partial overwrite");
        Filesystem::WriteToFile(initLocation + "init4", "Append to this");
        Filesystem::CreateFile(initLocation + "init5");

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
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandle
        fs1 = SharedHandle<FileStorage>(nullptr);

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
    // Open File5 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File5");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteText
    EXPECT_RESULT_ERRORCODE_EQ(
        readWriteAccessor->WriteText(RandomData::GenerateRandomString(114688)), PerErrc::kOutOfStorageSpace);

    // This is needed as all files in this test suite use the safe file system.
    // If this test exhausts the storage space then none of the other tests have space to run.
    fs1->ResetFile("File5");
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

/// @brief WriteText() called on file opened with OpenMode::kAppend
TEST_F(BtWriteText, S7_WriteWithAppendMode)
{
    // Open File6 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File6", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText("appendedtext"));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File6/master", "0123456789appendedtext");
}

/// @brief WriteText() called on file opened with OpenMode::kAppend after moving position to the end
TEST_F(BtWriteText, S8_WriteWithAppendModeAfterMovingToEnd)
{
    // Open File7 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File7", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Move the cursor position to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kEnd, 0));

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText("appendedtext"));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File7/master", "0123456789appendedtext");
}

/// @brief WriteText() called on file opened with OpenMode::kAppend after reading and moving position to the end
TEST_F(BtWriteText, S9_WriteWithAppendAfterReadingAndMovingToEnd)
{
    // Open File8 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File8", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadText() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadText());

    // Move the cursor position to the end with MovePosition()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kEnd, 0));

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText("appendedtext"));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File8/master", "0123456789appendedtext");
}

/// @brief WriteText() called on file opened with OpenMode::kAppend after reading and moving position to the beginning
TEST_F(BtWriteText, S10_WriteWithAppendAfterReadingAndMovingToBeginning)
{
    // Open File9 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File9", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadText() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadText());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText("appendedtext"));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File9/master", "0123456789appendedtext");
}

/// @brief WriteText() called on file opened with OpenMode::kAppend with content exceeding the internal buffer size
TEST_F(BtWriteText, S11_WriteWithAppendWithLargeContent)
{
    // Construct a string of size 4090B (internal buffer size is 4096B)
    const std::string strToWrite(4090ULL, 'a');

    // Open File10 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File10", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadText() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadText());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteText() with string content of lenth 4090B
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText(strToWrite));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File10/master", expectedContent);
}

/// @brief WriteText() called on file opened with OpenMode::kAppend with content exceeding the internal buffer size twice
TEST_F(BtWriteText, S12_WriteWithAppendWithExtraLargeContent)
{
    // Construct a string of size 9000B (internal buffer size is 4096B)
    const std::string strToWrite(9000ULL, 'a');

    // Open File11 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File11", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadText() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadText());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteText() with string content of lenth 9000B
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText(strToWrite));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File11/master", expectedContent);
}

/// @brief WriteText() called on file opened with OpenMode::kAppend twice, with position moved to the beginning in between
TEST_F(BtWriteText, S13_WriteTwiceWithAppendAndMovingPositionToBeginningBetweenWrites)
{
    const std::string strToWrite = "appendedtext";

    // Open File12 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File12", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText(strToWrite));

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteText() again
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteText(strToWrite));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = strToWrite + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File12/master", expectedContent);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
