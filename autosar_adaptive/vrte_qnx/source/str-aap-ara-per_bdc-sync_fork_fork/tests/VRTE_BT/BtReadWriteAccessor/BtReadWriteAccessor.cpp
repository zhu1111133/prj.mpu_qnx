/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include <ara/per/key_value_storage.h>

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtReadWriteAccessor/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtReadWriteAccessor/per/initFiles/" };

class BtReadWriteAccessor : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtReadWriteAccessor");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtReadWriteAccessor");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtReadWriteAccessor");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::WriteToFile(initLocation + "init3", "Partial overwrite");
        Filesystem::WriteToFile(initLocation + "init4", "Append to this");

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

        TestUtils::deleteExistingBtData("BtReadWriteAccessor");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtReadWriteAccessor::fs1;

/// @brief ReadWriteAccessor() default constructed
TEST_F(BtReadWriteAccessor, S1_ReadWriteAccessorDefaultConstructed)
{
    // Check that ReadWriteAccessor can not be default constructed
    EXPECT_FALSE(std::is_default_constructible<ReadWriteAccessor>());
}

/// @brief ReadWriteAccessor() operator << called on an empty file
TEST_F(BtReadWriteAccessor, S2_InsertOperatorCalledOnEmptyFile)
{
    const StringView writtenContent = "Test content";
    {
        // Open File1 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File1");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call ReadWriteAccessor operator <<
        *readWriteAccessor << writtenContent;
    }  // Close the file

    // Read File1 and check the value is the same as what was written
    EXPECT_EQ(writtenContent, StringView(Filesystem::ReadFromFile(locationFs1 + "File1/master")));
}

/// @brief ReadWriteAccessor() operator << called on file with pre-existing content
TEST_F(BtReadWriteAccessor, S3_InsertOperatorCalledOnFileWithPreExistingContent)
{
    const StringView writtenContent = "Some text to write";
    {
        // Open File2 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call ReadWriteAccessor operator <<
        *readWriteAccessor << writtenContent;
    }  // Close the file

    // Read File2 and check the value is the same as what was written
    EXPECT_EQ(writtenContent, StringView(Filesystem::ReadFromFile(locationFs1 + "File2/master")));
}

/// @brief ReadWriteAccessor() operator << called to partially overwrite initial text
TEST_F(BtReadWriteAccessor, S4_InsertOperatorCalledToPartiallyOverwrite)
{
    {
        // Open File3 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File3");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call SetPosition
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(7));

        // Call ReadWriteAccessor operator <<
        *readWriteAccessor << "ly overwritten content";
    }  // Close the file

    // Read File3 and check the value is the same as what was written
    EXPECT_EQ("Partially overwritten content", StringView(Filesystem::ReadFromFile(locationFs1 + "File3/master")));
}

/// @brief ReadWriteAccessor() operator << called to append to initial text
TEST_F(BtReadWriteAccessor, S5_InsertOperatorCalledToAppend)
{
    {
        // Open File4 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File4");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call SetPosition
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(14));

        // Call ReadWriteAccessor operator <<
        *readWriteAccessor << " successfully";
    }  // Close the file

    // Read File4 and check the value is the same as what was written
    EXPECT_EQ("Append to this successfully", StringView(Filesystem::ReadFromFile(locationFs1 + "File4/master")));
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
