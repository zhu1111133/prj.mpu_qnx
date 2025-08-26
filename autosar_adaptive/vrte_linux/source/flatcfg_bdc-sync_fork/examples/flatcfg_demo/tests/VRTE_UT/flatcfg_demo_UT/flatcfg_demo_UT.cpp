/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock_flatcfg.h"

#include "mock_posix.h"
// Rename main() function as otherwise there are two
#define main demoMain
#include "flatcfg_demo.cpp"
#undef main
#include "unmock_posix.h"

using ::testing::_;
using ::testing::InSequence;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace std;
using namespace ara::core;
using namespace flatcfg;

///
/// UT class to test flatcfg_demo
class flatcfg_demo_UT : public testing::Test
{
public:
    static void SetUpTestCase()
    {
        mockFlatCfgPtr = new MockFlatCfg();
        mockPosixPtr = new MockPosix();
    }
    static void TearDownTestCase()
    {
        delete mockPosixPtr;
        delete mockFlatCfgPtr;
    }
    void SetUp() override {}
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockPosixPtr);
        Mock::VerifyAndClearExpectations(mockFlatCfgPtr);
    }
};

///
/// Test "main()": getSwClusterList() fails
TEST_F(flatcfg_demo_UT, mainGetSwClusterListFails)
{
    InSequence sequence;

    // ~~~~~ Setup ~~~~~

    // ~~~~~ Expectations ~~~~~
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(nullptr));

    EXPECT_CALL(*mockPosixPtr, SetEnv(_, _, 1)).WillOnce(Return(0));

    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return((char*)"some/directory"));

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromError(FlatCfgErrorCode::kInvalidConfigPath)));

    // ~~~~~ Call ~~~~~
    auto retVal = demoMain(0, NULL);

    // ~~~~~ Check ~~~~~
    EXPECT_EQ(retVal, 1);
}

///
/// Test "main()": getSwClusterList() returns empty list
TEST_F(flatcfg_demo_UT, mainGetSwClusterListEmpty)
{
    InSequence sequence;

    // ~~~~~ Setup ~~~~~

    // ~~~~~ Expectations ~~~~~
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).Times(2).WillRepeatedly(Return((char*)"path/to/config"));

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String>()))); // Empty vector

    // ~~~~~ Call ~~~~~
    auto retVal = demoMain(0, NULL);

    // ~~~~~ Check ~~~~~
    EXPECT_EQ(retVal, 1);
}

///
/// Test "main()": load() fails
TEST_F(flatcfg_demo_UT, mainLoadFails)
{
    InSequence sequence;

    // ~~~~~ Setup ~~~~~

    // ~~~~~ Expectations ~~~~~
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).Times(2).WillRepeatedly(Return((char*)"path/to/config"));

    EXPECT_CALL(*mockFlatCfgPtr, getSwClusterList())
        .WillOnce(Return(Result<Vector<String>>::FromValue(Vector<String> { "", "SWCL1", "SWCL2", "anotherSWCL" })));

    EXPECT_CALL(*mockFlatCfgPtr, load(_))
        .WillOnce(Return(Result<std::shared_ptr<void>>::FromError(FlatCfgErrorCode::kInvalidSWCLName)));

    // ~~~~~ Call ~~~~~
    auto retVal = demoMain(0, NULL);

    // ~~~~~ Check ~~~~~
    EXPECT_EQ(retVal, 1);
}

// All other tests have been skipped for now, as these would test flatbuffers and not flatcfg.
// This code was meant to demonstrate how to use the flatcfg mocks

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
