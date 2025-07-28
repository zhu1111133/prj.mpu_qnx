/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/persistency_helper.h"

#include "tests/mocks/mock_ara_core_global.h"
#include "tests/mocks/mock_persistency.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

class persistency_helper_UT : public ::testing::Test
{
protected:
    persistency_helper_UT()
    {
        mockPersistencyPtr = new MockPersistency();
        mockAraCoreGlobalFunction = new MockAraCoreGlobalFunction();
    }

    ~persistency_helper_UT()
    {
        delete mockAraCoreGlobalFunction;
        delete mockPersistencyPtr;
    }

    persistency_helper_UT(const persistency_helper_UT&) noexcept = delete;
    persistency_helper_UT(persistency_helper_UT&&) noexcept = delete;
    persistency_helper_UT&
    operator=(const persistency_helper_UT&) noexcept = delete;
    persistency_helper_UT&
    operator=(persistency_helper_UT&&) noexcept = delete;
};

/// @brief Verify that AbortIfPersistencyNotInitialized succeeds if ara::per is initialized
TEST_F(persistency_helper_UT, CheckNoAbort)
{
    EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(true));
    EXPECT_NO_THROW(utils::AbortIfPersistencyNotInitialized());
}

/// @brief Verify that AbortIfPersistencyNotInitialized aborts if ara::per is not initialized
TEST_F(persistency_helper_UT, CheckAbort)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation { [this]() {
        // Currently the coverage report shows that persistency not initialized case is not covered
        // Actually it is covered by this test, but the CTC is not able to capture the coverage
        // As soon as the Problem 31198 is resolved, CTC would be able to capture complete coverage
        EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(false));
        EXPECT_CALL(*mockAraCoreGlobalFunction, Abort("Persistency not initialized"));
        utils::AbortIfPersistencyNotInitialized();
    } };
    EXPECT_DEATH(operation(), ".*");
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
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
