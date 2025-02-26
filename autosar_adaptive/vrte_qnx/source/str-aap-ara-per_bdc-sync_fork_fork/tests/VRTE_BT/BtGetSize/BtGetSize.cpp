/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include <ara/per/key_value_storage.h>

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <iostream>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string initLocation { "/opt/vrte/apps/BtGetSize/per/initFiles/" };

class BtGetSize : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetSize");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetSize");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetSize");

        // Create test files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Open FileStorage (Install manifest)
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

        TestUtils::deleteExistingBtData("BtGetSize");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtGetSize::fs1;

/// @brief GetSize() called on an empty file
TEST_F(BtGetSize, S1_CallOnEmptyFile)
{
    // Open File1 in read-write mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File1");
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 0);
}

/// @brief GetSize() called on a file with initial content
TEST_F(BtGetSize, S2_CallOnFileWithInitialContent)
{
    // Open File2 in read-write mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 10);
}

/// @brief GetSize() called on a file before and after writing data to it, without syncing
TEST_F(BtGetSize, S3_CallBeforeAndAfterAppendingDataToFileNoSync)
{
    // Open File5 in read-write mode with append mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File3", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 10);

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(rwAccessor->WriteText("somecontent"));

    // Call GetSize() again
    EXPECT_EQ(rwAccessor->GetSize(), 21);
}

/// @brief GetSize() called on a file before and after writing data to it, after syncing
TEST_F(BtGetSize, S4_CallBeforeAndAfterAppendingDataToFileAfterSync)
{
    // Open File5 in read-write mode with append mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File4", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 10);

    // Call WriteText()
    ASSERT_RESULT_SUCCESS(rwAccessor->WriteText("somecontent"));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(rwAccessor->SyncToFile());

    // Call GetSize() again
    EXPECT_EQ(rwAccessor->GetSize(), 21);
}

/// @brief GetSize() called on a file before and after a large amount of writing data to it
TEST_F(BtGetSize, S5_CallBeforeAndAfterAppendingLargeDataToFile)
{
    // Open File5 in read-write mode with append mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File5", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 10);

    // Call WriteText() to write a large amount of data
    const std::string strToWrite(4096ULL, 'b');
    ASSERT_RESULT_SUCCESS(rwAccessor->WriteText(strToWrite));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(rwAccessor->SyncToFile());

    // Call GetSize() again
    EXPECT_EQ(rwAccessor->GetSize(), 4106);
}

/// @brief GetSize() called on a file before and after moving position in the file
TEST_F(BtGetSize, S6_CallBeforeAndAfterMovingPosition)
{
    // Open File6 in read-write mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File6");
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call GetSize()
    EXPECT_EQ(rwAccessor->GetSize(), 10);

    // Move the cursor position to the end
    ASSERT_RESULT_SUCCESS(rwAccessor->MovePosition(ara::per::Origin::kEnd, 0));

    // Call GetSize() again
    EXPECT_EQ(rwAccessor->GetSize(), 10);
}

/// @brief GetSize() called on a file after writing over existing data
TEST_F(BtGetSize, S7_CallAfterWritingOverExistingData)
{
    // Open File7 in read-write mode
    auto rwAccessorRes = fs1->OpenFileReadWrite("File7");
    ASSERT_RESULT_SUCCESS(rwAccessorRes);
    UniqueHandle<ReadWriteAccessor> rwAccessor = std::move(rwAccessorRes).Value();

    // Call WriteText() with data shorter than the initial content
    ASSERT_RESULT_SUCCESS(rwAccessor->WriteText("newdata"));

    // Call GetSize() again
    EXPECT_EQ(rwAccessor->GetSize(), 10);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
