/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

#include "tests/mocks/mock_executionclient_ext.h"

#include "utils/execution_client.cpp"

namespace exm
{
namespace exclt
{

class ExecutionClientImpl
{
public:
    ExecutionClientImpl() = default;
};

}  // namespace exclt
}  // namespace exm

exm::exclt::ExecutionClientImpl dummy;

ara::exec::ExecutionClient::ExecutionClient() noexcept : client(dummy)
{ }

ara::exec::ExecutionClient::~ExecutionClient()
{ }

ara::core::Result<void>
ara::exec::ExecutionClient::ReportExecutionState(ara::exec::ExecutionState) const noexcept
{
    return ara::core::Result<void>::FromValue();
}

class execution_client_UT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestCase()
    { }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestCase()
    { }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    { }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    { }
};

/// @brief call make_ExecutionClient factory method
TEST_F(execution_client_UT, make_ExecutionClient)
{
    EXPECT_NE(nullptr, utils::make_ExecutionClient());
}

/// @brief call make_ExecutionClientExt factory method
TEST_F(execution_client_UT, make_ExecutionClientExt)
{
    EXPECT_NE(nullptr, utils::make_ExecutionClientExt());
}

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
