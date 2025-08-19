/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include <ara/per/key_value_storage.h>

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string initLocation { "/opt/vrte/apps/BtIsEof/per/initFiles/" };

class BtIsEof : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtIsEof");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtIsEof");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtIsEof");

        // Create init files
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

        TestUtils::deleteExistingBtData("BtIsEof");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtIsEof::fs1;

/// @brief IsEof() called on an empty file
TEST_F(BtIsEof, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

    // Call IsEof
    EXPECT_TRUE(fileReadAccessorRes.Value()->IsEof());
}

/// @brief IsEof() called on file opened at position 0
TEST_F(BtIsEof, S2_CallAtPositionZero)
{
    // Open File2 for read only at the beginning of the file
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2", OpenMode::kAtTheBeginning);
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

    // Call IsEof
    EXPECT_FALSE(fileReadAccessorRes.Value()->IsEof());
}

/// @brief IsEof() called after trying to read past EOF
TEST_F(BtIsEof, S3_CallAtHardEndOfFile)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText() to try to read past EOF, triggering a failed read call
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText());

    // Call IsEof
    EXPECT_TRUE(fileReadAccessor->IsEof());
}

/// @brief IsEof() called at end of file position, before trying to read past EOF
TEST_F(BtIsEof, S4_CallAtSoftEndOfFile)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText(10) to move the position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText(10));

    // Call IsEof
    EXPECT_TRUE(fileReadAccessor->IsEof());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
