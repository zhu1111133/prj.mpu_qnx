/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/psx/Psx.hpp"

// Unit under Test
#define PIPC_NORETURN
#define private public
#include "pipc/utils/ErrorHandler.hpp"
#undef private

// Other includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/**
 * @brief Basic function test.
 */
class ErrorHandler_UT : public testing::Test
{
public:
    ErrorHandler_UT()
    {
        psx::mock::MockPsx = &mockPsx;
        testing::Mock::AllowLeak(&mockPsx);
    }

    ~ErrorHandler_UT()
    {
        mockPsx.setDefaultExpectations();
    }

    /** @brief The mocked(-in) posix callouts. */
    psx::mock::Mock_Psx mockPsx;

    /** @brief Unit under test */
    ErrorHandler errorHandler;
};

TEST_F(ErrorHandler_UT, CriticalErrorOK)
{
    EXPECT_CALL(mockPsx, abort).Times(1);
    errorHandler.CriticalError(ErrorType::kPosix, "test");

    EXPECT_CALL(mockPsx, abort).Times(1);
    errorHandler.CriticalError(ErrorType::kGeneral, "test");
}

TEST_F(ErrorHandler_UT, ErrorOK)
{
    EXPECT_NO_FATAL_FAILURE(errorHandler.Error(ErrorType::kGeneral, "test"));
    EXPECT_NO_FATAL_FAILURE(errorHandler.Error(ErrorType::kPosix, "test"));
}
} // namespace utils_ut
} // namespace test
