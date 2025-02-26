#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <nm_timer.h>
#include <NetworkModeState.h>
#include <PrepareSleepModeState.h>
#include <SleepModeState.h>
#include <mutex>
#include <memory>
#include "MockFlags.h"
#include <chrono>

using ::testing::_;
using ::testing::Return;

using namespace nm;

/// @defgroup CT_states_InitTerminate_Tests states InitTerminate tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CT_states_InitTerminate
///     :id: TS_CT_states_InitTerminate
///     :status: accepted
///     :tests: SC_NM_STATES
///     :tags: test_interface
///
///         **Test Design**
///             Tests that the initialize and terminate sequence in states component is working correctly.
///
///         .. doxygengroup:: CT_states_InitTerminate_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace nm
{
// target
extern CNmTimer s_nmTimer;
}

class CT_states_InitTerminate : public testing::Test
{
public:
    CT_states_InitTerminate()
    {
        // clear Mocks
        clearMocks();
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    // target
    std::vector<std::shared_ptr<CState>> nm_statesCT;
    CNmChannelConfig config;
    CNmMessage message;
    double waitBusSleepPeriod{0.0};
};

/// @addtogroup CT_states_InitTerminate_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Initialize nm::CNmTimer that is part of the states component.**
///
/// **Test Steps**
///     1. Call methods to initialize nm::CNmTimer
///
/// **Expected Result:**
///     | Step1: Calls the nm::CNmTimer initialize method without error(has no return value and does not affect other components)
///
/// @endverbatim
TEST_F(CT_states_InitTerminate, InitNmTimer)
{
    /////////////////////////////////////////////////
    // Step1: Call methods to initialize nm::CNmTimer
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(s_nmTimer.initialize());
}

/// @addtogroup CT_states_InitTerminate_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Initialize and terminate nm::CState that is part of the states component.**
///
/// **Test Steps**
///     1. Call methods to create and initialize instances of classes derived from nm::CState
///     2. Call methods to terminate and delete instances of classes derived from nm::CState
///
/// **Expected Result:**
///     | Step1: Returned without error(has no return value and does not affect other components)
///     | Step2: Returned without error(has no return value and does not affect other components)
///
/// @endverbatim
TEST_F(CT_states_InitTerminate, InitTerminateStates)
{
    // initialize parameters
    clearConfig(config);

    /////////////////////////////////////////////////
    // Step1: Call methods to create and initialize instances of classes derived from nm::CState
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(nm_statesCT.push_back(std::make_shared<CSleepModeState>()));
    EXPECT_NO_THROW(nm_statesCT.push_back(std::make_shared<CPrepareSleepModeState>(waitBusSleepPeriod)));
    EXPECT_NO_THROW(nm_statesCT.push_back(std::make_shared<CNetworkModeState>(config, message)));

    for(const auto& state : nm_statesCT){
        EXPECT_NO_THROW(state->initialize());
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    /////////////////////////////////////////////////
    // Step2: Call methods to terminate and delete instances of classes derived from nm::CState
    /////////////////////////////////////////////////
    for(const auto& state : nm_statesCT){
        EXPECT_NO_THROW(state->terminate());
    }
    EXPECT_NO_THROW(nm_statesCT.clear());
}

/// @addtogroup CT_states_InitTerminate_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Terminate nm::CNmTimer that is part of the states component.**
///
/// **Test Steps**
///     1. Call methods to terminate nm::CNmTimer
///
/// **Expected Result:**
///     | Step1: Calls the nm::CNmTimer terminate method without error(has no return value and does not affect other components)
///
/// @endverbatim
TEST_F(CT_states_InitTerminate, TerminateNmTimer)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    /////////////////////////////////////////////////
    // Step1: Call methods to terminate nm::CNmTimer
    /////////////////////////////////////////////////
    EXPECT_NO_THROW(s_nmTimer.terminate());
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleMock(&argc, argv);
    auto ret = RUN_ALL_TESTS();
    return ret;
}
