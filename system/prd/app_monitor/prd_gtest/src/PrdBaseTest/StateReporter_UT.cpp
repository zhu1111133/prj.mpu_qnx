#include "prd_gtest_context.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_env_vars.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "utils/Expectations.hpp"
#include "node_parser/node.hpp"

#include <pthread.h>

#define private public
#include "pm_base/StateReporter.hpp" // component under test
#undef private

namespace prd
{
namespace testing
{

struct T_StateReporter : public ::testing::Test
{
    T_StateReporter()
    {
    }
    ~T_StateReporter() noexcept override
    {
    }
    void start() 
    { 
        state_reporter_.start(iprocess_);  
    }

    void cancel_and_join()
    {
        state_reporter_.cancel();
        state_reporter_.join();
    }

    Mock_IProcess iprocess_;

    pm::StateReporter state_reporter_;

};

TEST_F(T_StateReporter, FailStartWhenItsAlreadyStarted)
{
    start();
    state_reporter_.start(iprocess_);
    cancel_and_join();
}

TEST_F(T_StateReporter, FailStartWhenStartingStateReporterThreadFails)
{
    state_reporter_.start(iprocess_);
}

TEST_F(T_StateReporter, FailJoinWhenUnstarted) { state_reporter_.join(); }


TEST_F(T_StateReporter, FailJoinWhenJoiningFails)
{
    start();
    state_reporter_.cancel();
    state_reporter_.join();
}

TEST_F(T_StateReporter, FailJoinWhenJoiningStateNotificationThreadFails)
{
    start();
    state_reporter_.cancel();
    state_reporter_.join();
}

TEST_F(T_StateReporter, FailCancelWhenUnstarted) { state_reporter_.cancel(); }

TEST_F(T_StateReporter, FailDirectreport_stateWhenlockingFails1)
{
    state_reporter_.report_state_running(AppInstId::FIRST_VALID_ID);
}

TEST_F(T_StateReporter, report_state)
{
    state_reporter_.report_state_terminating(AppInstId::FIRST_VALID_ID);
    state_reporter_.report_state_terminated(AppInstId::FIRST_VALID_ID, apl::IProcess::AppTermState::TERM_SUCCESS);

    state_reporter_.iprocess_ = &iprocess_;
    state_reporter_.report_state_running(AppInstId::FIRST_VALID_ID);
    state_reporter_.report_state_terminating(AppInstId::FIRST_VALID_ID);
    state_reporter_.report_state_terminated(AppInstId::FIRST_VALID_ID, apl::IProcess::AppTermState::TERM_SUCCESS);    
}

}
}
