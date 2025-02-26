/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Mock;

#ifndef ENABLE_LOGGER
    #define ENABLE_LOGGER
#endif
#ifndef ENABLE_CHRONO_MEASUREMENT
    #define ENABLE_CHRONO_MEASUREMENT
#endif
#ifndef ENABLE_CHRONO_CALLORDER
    #define ENABLE_CHRONO_CALLORDER
#endif

// clang-format off
#include "tests/mocks/mock_exit.h"
#include "utils/chrono_measurement.cpp"
#include "tests/mocks/unmock_exit.h"
// clang-format on

using utils::ChronoMeasureGuard;
using utils::ChronoMeasurement;
using utils::ChronoMeasurePoint;

class chrono_measurement_UT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        mockExitPtr = new MockExit();
    }

    static void
    TearDownTestSuite()
    {
        delete mockExitPtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockExitPtr));
    }
};

///
/// @brief testfuncion with all possible macros used
///

void
testfunc()
{
    CHRONO_MEASUREMENT
    {
        CHRONO_NAMED_MEASUREMENT("test");
        {
            CHRONO_MEASUREMENT_START;
            {
                CHRONO_MEASUREMENT_NAMED_START("test");
                CHRONO_MEASUREMENT_STOP;
            }
            CHRONO_MEASUREMENT_STOP;
        }
    }
}

namespace chrono_ut
{

/// @brief Unit tests for the internal chrono utility
///
/// @page ChronoUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Chrono_UT
///      :id: TS_UT_CHRONO
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  ChronoMeasurement implementation together with its funcitons are tested.
///
/// @endverbatim
/// @}

/// @brief call all macro. Call it twice to get also the test case for already
/// existing entries in the statistic
TEST_F(chrono_measurement_UT, DefaultBehaviour)
{
    testfunc();
    CHRONO_MEASUREMENT_PRINTOUT;
    CHRONO_MEASUREMENT_PRINTCALLORDER;
    CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(1);
    CHRONO_MEASUREMENT_RESET;
    testfunc();
}

/// @brief check that "stopMeasure" without start generates an exit
TEST_F(chrono_measurement_UT, FailedBehaviour)
{
    EXPECT_CALL(*mockExitPtr, Exit);
    CATCH_EXIT(ChronoMeasurement::stopMeasure());
}

/// @brief create "ChronoMeasurePoint" with parameter without full path
TEST_F(chrono_measurement_UT, ChronoMeasurePointNoPath)
{
    EXPECT_NO_THROW(ChronoMeasurePoint("a", "file", 10));
}

}  // namespace chrono_ut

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
    // redirect stderr to a file
    freopen("/tmp/output.txt", "w", stderr);
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
