/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/persistency/mock_persistency.h"
#include "utils/persistency_helper.h"

#include "ara/core/abort.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

class persistency_helper_UT : public ::testing::Test
{
protected:
    static const int32_t EXIT_CODE;

    persistency_helper_UT()
    {
        mockPersistencyPtr = new MockPersistency();
    }

    ~persistency_helper_UT()
    {
        delete mockPersistencyPtr;
    }

    void
    SetUp() override
    {
        // install abort handler for our death tests
        ara::core::SetAbortHandler(&AbortHandler);
    }

    void
    TearDown() override
    {
        ara::core::SetAbortHandler(nullptr);
    }

    static void
    AbortHandler() noexcept
    {
        // The mocks have to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        delete mockPersistencyPtr;

        std::exit(EXIT_CODE);
    }
};

const int32_t persistency_helper_UT::EXIT_CODE = 42;

namespace pers_help_ut
{

/// @brief Unit tests of the persistency helper class implementation
///
/// @page PersHelpUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersHelp_UT
///      :id: TS_UT_PERSHELP
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Helper Framework implementation together with its Functions are
///  tested.
///
/// @endverbatim
/// @}

/// @brief Verify that AbortIfPersistencyNotInitialized succeeds if ara::per is initialized
TEST_F(persistency_helper_UT, CheckNoAbort)
{
    EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(true));
    EXPECT_NO_THROW(utils::AbortIfPersistencyNotInitialized());
}

/// @brief Verify that AbortIfPersistencyNotInitialized aborts if ara::per is not initialized
TEST_F(persistency_helper_UT, CheckAbort)
{
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(false));

            // Act
            utils::AbortIfPersistencyNotInitialized();
        },
        ::testing::ExitedWithCode(persistency_helper_UT::EXIT_CODE),
        ".*");
}

}  // namespace pers_help_ut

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
