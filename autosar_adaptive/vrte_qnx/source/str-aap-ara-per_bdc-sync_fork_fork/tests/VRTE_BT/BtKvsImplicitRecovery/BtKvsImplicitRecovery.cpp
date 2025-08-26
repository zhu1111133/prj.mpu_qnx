/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

const std::string kvsPath { "/opt/vrte/apps/BtKvsImplicitRecovery/var/kvs1/user_data/" };

struct TestParameters
{
    std::string scenarioName;
    std::function<void(tests::RedundancyHelper&)> corruptFn;
};

class BtKvsImplicitRecovery
    : public ::testing::Test
    , public testing::WithParamInterface<TestParameters>
{
protected:
    BtKvsImplicitRecovery() : redundancyHelper(kvsPath, "") {};

    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtKvsImplicitRecovery");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtKvsImplicitRecovery");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtKvsImplicitRecovery");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorage1");
        ASSERT_RESULT_SUCCESS(insKvsRes);
        insKvs = std::make_unique<InstanceSpecifier>(insKvsRes.Value());
    }

    static void
    TearDownTestSuite()
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtKvsImplicitRecovery");
    }

    static std::unique_ptr<InstanceSpecifier> insKvs;
    tests::RedundancyHelper redundancyHelper;
};

std::unique_ptr<InstanceSpecifier> BtKvsImplicitRecovery::insKvs;

/// @brief Parameterized tests for S1 to S4
TEST_P(BtKvsImplicitRecovery, parametrizedTest)
{
    TestParameters config = GetParam();

    // Reset KeyValueStorage1
    ASSERT_RESULT_SUCCESS(ResetKeyValueStorage(*insKvs));

    {
        // Open KeyValueStorage1
        auto kvsResult = OpenKeyValueStorage(*insKvs);
        ASSERT_RESULT_SUCCESS(kvsResult);
        SharedHandle<KeyValueStorage> kvs = kvsResult.Value();

        // Write data to KeyValueStorage1
        ASSERT_RESULT_SUCCESS(kvs->SetValue<std::int8_t>("Key1_i8", 123));
    }  // Close KeyValueStorage1

    // Change variable corruption
    config.corruptFn(redundancyHelper);

    // Invoke implicit recovery by opening the storage and trying to sync it
    auto kvsResult = OpenKeyValueStorage(*insKvs);
    ASSERT_RESULT_SUCCESS(kvsResult);
    SharedHandle<KeyValueStorage> kvs = kvsResult.Value();
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Check that the master file and all redundant files exist and have the same contents
    EXPECT_TRUE(Filesystem::PathExists(redundancyHelper.GetPathMaster()));
    const std::string masterContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMaster());
    for (int i = 1; i <= 3; ++i)
    {
        const std::string copiedContent = Filesystem::ReadFromFile(redundancyHelper.GetPathMOutOfN(i));
        EXPECT_EQ(masterContent, copiedContent);
    }
}

/// @brief Invoke implicit recovery on a KeyValueStorage by corrupting a redundant copy
auto S1Params = TestParameters { "Scenario1", [](tests::RedundancyHelper& rh) {
                                    // Corrupt KeyValueStorage1 redundant copy 1
                                    ASSERT_TRUE(rh.CorruptMOutOfNSingle(1));
                                } };

/// @brief Invoke implicit recovery on a KeyValueStorage by deleting a redundant copy
auto S2Params = TestParameters { "Scenario2", [](tests::RedundancyHelper& rh) {
                                    // Delete KeyValueStorage1 redundant copy 1
                                    Filesystem::DeleteFile(rh.GetPathMOutOfN(1));
                                } };

/// @brief Invoke implicit recovery on a KeyValueStorage by corrupting the master copy
auto S3Params = TestParameters { "Scenario3", [](tests::RedundancyHelper& rh) {
                                    // Corrupt KeyValueStorage1 master copy
                                    ASSERT_TRUE(rh.CorruptMaster());
                                } };

/// @brief Invoke implicit recovery on a KeyValueStorage by deleting the master copy
auto S4Params = TestParameters { "Scenario4", [](tests::RedundancyHelper& rh) {
                                    // Delete KeyValueStorage1 master copy
                                    Filesystem::DeleteFile(rh.GetPathMaster());
                                } };

// Run the parameterized test with the given values
INSTANTIATE_TEST_SUITE_P(Test,
                         BtKvsImplicitRecovery,
                         ::testing::Values(S1Params, S2Params, S3Params, S4Params),
                         [](const ::testing::TestParamInfo<BtKvsImplicitRecovery::ParamType>& info) {
                             return info.param.scenarioName;
                         });

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
