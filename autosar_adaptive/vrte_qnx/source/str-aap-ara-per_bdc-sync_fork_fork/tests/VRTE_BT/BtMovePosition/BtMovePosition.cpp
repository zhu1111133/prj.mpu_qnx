/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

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
const std::string initLocation { "/opt/vrte/apps/BtMovePosition/per/initFiles/" };

struct TestParameters
{
    std::string scenarioName;
    std::string fileName;
    Origin origin;
    std::int64_t offset;
    bool expectSuccess;

    friend ostream&
    operator<<(ostream& os, const TestParameters& tp)
    {
        std::string originStr {};

        if (tp.origin == Origin::kBeginning)
        {
            originStr = "kBeginning";
        }
        else if (tp.origin == Origin::kCurrent)
        {
            originStr = "kCurrent";
        }
        else
        {
            originStr = "kEnd";
        }

        os << "fileName: " << tp.fileName << ", origin: " << originStr << ", offset: " << tp.offset
           << ", expect success: " << tp.expectSuccess;
        return os;
    }
};

class BtMovePosition
    : public ::testing::Test
    , public testing::WithParamInterface<TestParameters>
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtMovePosition");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtMovePosition");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtMovePosition");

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

        TestUtils::deleteExistingBtData("BtMovePosition");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtMovePosition::fs1;

TestParameters s1Params = { "Scenario1", "File1", Origin::kBeginning, 5, false };
TestParameters s2Params = { "Scenario2", "File2", Origin::kBeginning, 0, true };
TestParameters s3Params = { "Scenario3", "File2", Origin::kBeginning, -1, false };
TestParameters s4Params = { "Scenario4", "File2", Origin::kBeginning, 5, true };
TestParameters s5Params = { "Scenario5", "File2", Origin::kBeginning, 10, true };
TestParameters s6Params = { "Scenario6", "File2", Origin::kBeginning, 15, false };
TestParameters s7Params = { "Scenario7", "File2", Origin::kCurrent, 0, true };
TestParameters s8Params = { "Scenario8", "File2", Origin::kCurrent, -1, true };
TestParameters s9Params = { "Scenario9", "File2", Origin::kCurrent, -5, true };
TestParameters s10Params = { "Scenario10", "File2", Origin::kCurrent, -10, false };
TestParameters s11Params = { "Scenario11", "File2", Origin::kCurrent, 1, true };
TestParameters s12Params = { "Scenario12", "File2", Origin::kCurrent, 5, true };
TestParameters s13Params = { "Scenario13", "File2", Origin::kCurrent, 10, false };
TestParameters s14Params = { "Scenario14", "File2", Origin::kEnd, 0, true };
TestParameters s15Params = { "Scenario15", "File2", Origin::kEnd, -5, true };
TestParameters s16Params = { "Scenario16", "File2", Origin::kEnd, -10, true };
TestParameters s17Params = { "Scenario17", "File2", Origin::kEnd, -15, false };
TestParameters s18Params = { "Scenario18", "File2", Origin::kEnd, 1, false };

// @brief Parameterized test for all test scenarios
TEST_P(BtMovePosition, ParameterisedTests)
{
    const TestParameters params = GetParam();

    // Open File for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly(params.fileName);
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    std::int64_t currentPosition = 0;

    // Set the current position to the middle of the file so that origin == kCurrent will be from position 5
    if (params.fileName == "File2")
    {
        ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));
        currentPosition = 5;
    }

    // Call MovePosition
    Result<std::uint64_t> res = fileReadAccessor->MovePosition(params.origin, params.offset);

    if (params.expectSuccess)
    {
        std::int64_t expectedPosition = 0;

        // Set the expected position based on the used parameters
        if (params.origin == Origin::kBeginning)
        {
            expectedPosition = params.offset;
        }
        else if (params.origin == Origin::kCurrent)
        {
            expectedPosition = currentPosition + params.offset;
        }
        else
        {
            // End position for File1 is 0 because it's an empty file, for File2 it's 10
            const int fileEndPosition = (params.fileName == "File2") ? 10 : 0;
            expectedPosition = fileEndPosition + params.offset;
        }

        // Check that the position was moved as expected
        EXPECT_EQ(res.Value(), static_cast<std::uint64_t>(expectedPosition));
    }
    else
    {
        EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kInvalidPosition);
    }
}

// Run the parameterized test with the given values
INSTANTIATE_TEST_SUITE_P(Test,
                         BtMovePosition,
                         ::testing::Values(s1Params,
                                           s2Params,
                                           s3Params,
                                           s4Params,
                                           s5Params,
                                           s6Params,
                                           s7Params,
                                           s8Params,
                                           s9Params,
                                           s10Params,
                                           s11Params,
                                           s12Params,
                                           s13Params,
                                           s14Params,
                                           s15Params,
                                           s16Params,
                                           s17Params,
                                           s18Params),
                         [](const ::testing::TestParamInfo<BtMovePosition::ParamType>& info) {
                             return info.param.scenarioName;
                         });

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
