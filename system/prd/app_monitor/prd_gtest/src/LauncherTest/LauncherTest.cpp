#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include <thread>
#include "prd_gtest_context.hpp"

#include "mocks/MockAppInstanceLauncher.hpp"
#include "mocks/Mock_IPidTracer.hpp"
#include "function_replacement/Time.hpp"

#define private public
#include "lr/Launcher.hpp"
#undef private
#include "ShutdownHandler.hpp"
extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{
class LauncherTest : public ::testing::Test
{
    public:

    LauncherTest()
        : shutdown_handler_{}
        , app_launcher_()
        , launcher_("PRD_StarterLauncher", app_launcher_, g_prd_cfg_utils, shutdown_handler_, 9u)
    {
        launcher_.set_app_running_state_receiver(&pid_tracer_);

    }
    ~LauncherTest() noexcept override
    {
    }
    virtual void SetUp() override
    {
        launcher_.start();
    }

    virtual void TearDown() override
    {
        launcher_.cancel();
        launcher_.join();
    }
    sh::ShutdownHandler shutdown_handler_;
    NiceMock<MockAppInstanceLauncher> app_launcher_;
    lr::Launcher launcher_;
    Mock_IPidTracer pid_tracer_;

};



TEST_F(LauncherTest, SetStateNotInitialized)
{
    launcher_.set_state_internal({},{});
}

TEST_F(LauncherTest, app_status_changedNotInitialized)
{
    launcher_.app_status_changed(AppInstId::FIRST_VALID_ID,AppInstStatus::RUNNING);
}

TEST_F(LauncherTest, app_status_changedMutexFails)
{
    launcher_.app_status_changed(AppInstId::FIRST_VALID_ID,AppInstStatus::RUNNING);
}

TEST_F(LauncherTest, app_status_changedhandle_app_status_changeFails)
{
    launcher_.current_state_ = LauncherState::IN_TRANSITION;
    launcher_.app_status_changed(AppInstId::FIRST_VALID_ID,static_cast<AppInstStatus>(-3));
}

TEST_F(LauncherTest, process_state_transtitionNoTransition)
{
    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::NOT_IN_TRANSITION;
    ASSERT_ERR(launcher_.process_state_transtition());

    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::START_APPIDS;
    launcher_.process_state_transtition();

    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::WAIT_START_APPIDS;
    launcher_.process_state_transtition();
}

TEST_F(LauncherTest, process_state_transtitionStartAppIds)
{
    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);

    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::START_APPIDS;
    launcher_.process_state_transtition();
}

TEST_F(LauncherTest, process_state_transtitionStopAppIds)
{
    launcher_.expected_stop_appids_.clear();
    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::STOP_APPIDS;
    launcher_.process_state_transtition();

    launcher_.transition_sub_state_ = static_cast<lr::Launcher::TransitionSubState>(UINT8_MAX);
    launcher_.process_state_transtition();
}

TEST_F(LauncherTest, process_state_transtitionStopTransmitted)
{
    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);
    launcher_.expected_stop_appids_[0].transmitted = true;
    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::STOP_APPIDS;
    launcher_.process_state_transtition();
}

TEST_F(LauncherTest, process_state_transtitionStartTransmitted)
{
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);
    launcher_.expected_start_appids_[0].transmitted = true;
    launcher_.transition_sub_state_ = lr::Launcher::TransitionSubState::START_APPIDS;
    launcher_.process_state_transtition();
}

TEST_F(LauncherTest, is_flagged_for_restart)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    
    launcher_.is_flagged_for_restart(id);

    ASSERT_EQ(launcher_.is_flagged_for_restart(id), false);

    launcher_.is_flagged_for_restart(AppInstId::INVALID);
}

TEST_F(LauncherTest, flag_for_restartFailsInvalidId)
{
    AppInstId id = AppInstId::INVALID;
    launcher_.flag_for_restart(id);
}

TEST_F(LauncherTest, flag_for_restartFails0Restarts)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;

    launcher_.restart_details_[id] = lr::Launcher::AppInstanceRestartDetails(0, false);

    launcher_.flag_for_restart(id);
}

TEST_F(LauncherTest, flag_for_restartSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;

    launcher_.flag_for_restart(id);
}

TEST_F(LauncherTest, unflag_for_restartFails)
{
    AppInstId id = AppInstId::INVALID;
    launcher_.unflag_for_restart(id);
}

TEST_F(LauncherTest, unflag_for_restartSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    
    launcher_.restart_details_[id].restarts_left = 1;
    launcher_.restart_details_[id].will_restart = true;

    launcher_.unflag_for_restart(id);
}

TEST_F(LauncherTest, decrease_available_restartsZero)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    launcher_.restart_details_[id] = lr::Launcher::AppInstanceRestartDetails(0, false);
    launcher_.decrease_available_restarts(id);
}

TEST_F(LauncherTest, restart_is_availableCorrectReturnTrue)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;

    launcher_.restart_is_available(id);
}

TEST_F(LauncherTest, restart_is_availableCorrectReturnFalse)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;

    ASSERT_TRUE(launcher_.restart_is_available(id));
}

TEST_F(LauncherTest, restart_is_availableInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    ASSERT_EQ(launcher_.restart_is_available(id), false);
}

TEST_F(LauncherTest, get_app_restarts_leftInvalidAppId)
{
    AppInstId id = AppInstId::INVALID;
    int32_t restarts_left;
    ASSERT_ERR(launcher_.get_app_restarts_left(id, restarts_left));
}

TEST_F(LauncherTest, get_app_restarts_leftSuccess)
{
    AppInstId id = AppInstId::FIRST_VALID_ID;
    int32_t restarts_left = 0;
    
    launcher_.get_app_restarts_left(id, restarts_left);
}

TEST_F(LauncherTest, build_app_actionsNoOfNewAppsExceeds)
{
    launcher_.build_app_actions({AppInstId::INVALID},{});
}

TEST_F(LauncherTest, build_app_actionsWithInvalidId)
{
    launcher_.build_app_actions({},{AppInstId::INVALID});
}

TEST_F(LauncherTest, finish_transition_if_possibleWaitForMore)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    launcher_.expected_stop_appids_.clear();
    launcher_.expected_start_appids_.clear();

    launcher_.finish_transition_if_possible();
}

TEST_F(LauncherTest, finish_transition_if_possibleOK)
{
    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);
    launcher_.finish_transition_if_possible();
}

TEST_F(LauncherTest, fulfill_expected_action_in_listEmptyList)
{
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);
}

TEST_F(LauncherTest, fulfill_expected_action_in_listWrongAction)
{
    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);    
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);

    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);
    launcher_.add_expected_start_actions(app_inst_id::FromId(2));
}

TEST_F(LauncherTest, add_expected_action_to_listActionAlreadyExists)
{
    launcher_.expected_start_appids_.clear();
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);    
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);

    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);    
    launcher_.add_expected_stop_actions(AppInstId::FIRST_VALID_ID);    
}

TEST_F(LauncherTest, cancel_set_stateInvalidId)
{
    launcher_.add_expected_start_actions(AppInstId::INVALID);
    launcher_.process_state_transtition();
    launcher_.cancel_pending_apps({});
}

TEST_F(LauncherTest, cancel_set_stateNotStarted)
{
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);
    launcher_.add_expected_stop_actions(app_inst_id::FromId(2));
    launcher_.cancel_pending_apps({});
}

TEST_F(LauncherTest, cancel_pending_apps)
{
    launcher_.add_expected_start_actions(AppInstId::FIRST_VALID_ID);

    launcher_.set_state_internal({}, {AppInstId::FIRST_VALID_ID});
    launcher_.cancel_pending_apps({AppInstId::FIRST_VALID_ID, app_inst_id::FromId(2)});
}

TEST_F(LauncherTest, handle_app_status_changeTerminated)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.restart_details_[app_id] = lr::Launcher::AppInstanceRestartDetails(2, false);

    launcher_.current_state_ = LauncherState::IN_TRANSITION;

    launcher_.flag_for_restart(app_id);
    launcher_.handle_app_status_change(app_id, AppInstStatus::TERMINATED);

    launcher_.flag_for_restart(app_id);
    launcher_.handle_app_status_change(app_id, AppInstStatus::TERMINATED);
}

TEST_F(LauncherTest, handle_app_status_changeError)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.restart_details_[app_id] = lr::Launcher::AppInstanceRestartDetails(1, false);

    launcher_.set_state_internal({}, {app_id});

    launcher_.handle_app_status_change(app_id, AppInstStatus::ERROR);
    launcher_.handle_app_status_change(app_id, AppInstStatus::ERROR);
}

TEST_F(LauncherTest, handle_app_status_changeErrorAppIdNotMatched)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.restart_details_[app_id] = lr::Launcher::AppInstanceRestartDetails(0, false);

    launcher_.set_state_internal({}, {app_id});

    launcher_.handle_app_status_change(app_inst_id::FromId(20), AppInstStatus::ERROR);
}


TEST_F(LauncherTest, handle_app_status_changeErrorExpectActionStop)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.restart_details_[app_id] = lr::Launcher::AppInstanceRestartDetails(0, false);

    launcher_.set_state_internal({app_id}, {});

    launcher_.handle_app_status_change(app_id, AppInstStatus::ERROR);
}

TEST_F(LauncherTest, handle_app_status_change)
{
    launcher_.current_state_ = LauncherState::IN_TRANSITION;
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    AppInstId app_id2 = AppInstId::INVALID;
    AppInstStatus app_status_RUNNING = AppInstStatus::RUNNING;
    AppInstStatus app_status_TERMINATED = AppInstStatus::TERMINATED;
    AppInstStatus app_status_ERROR = AppInstStatus::ERROR;
    AppInstStatus app_status_CANCELLED = AppInstStatus::CANCELLED;
    AppInstStatus app_status_OTHER = static_cast<AppInstStatus>(100);

    launcher_.restart_details_[app_id] = lr::Launcher::AppInstanceRestartDetails(5, false);

    launcher_.handle_app_status_change(app_id,app_status_RUNNING);
    launcher_.handle_app_status_change(app_id,app_status_TERMINATED);
    launcher_.handle_app_status_change(app_id,app_status_ERROR);
    launcher_.handle_app_status_change(app_id,app_status_CANCELLED);
    launcher_.handle_app_status_change(app_id,app_status_OTHER);

    launcher_.handle_app_status_change(app_id2,app_status_RUNNING);
    launcher_.handle_app_status_change(app_id2,app_status_TERMINATED);
    launcher_.handle_app_status_change(app_id2,app_status_ERROR);
    launcher_.handle_app_status_change(app_id2,app_status_CANCELLED);
    launcher_.handle_app_status_change(app_id2,app_status_OTHER);

    launcher_.current_state_ = LauncherState::OFF;
    launcher_.handle_app_status_change(app_id,app_status_RUNNING);
}

TEST_F(LauncherTest, start_transition)
{
    launcher_.start_transition();
}

TEST_F(LauncherTest, restart_apps)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.restart_apps(app_id);
}


TEST_F(LauncherTest, restart_appsINVALIDAppId)
{
    AppInstId app_id = AppInstId::INVALID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.restart_apps(app_id);
}

TEST_F(LauncherTest, restart_appsHavingSessionResolvers)
{
    AppInstId app_id = AppInstId::INVALID;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        AppInstIds alive_session_appids;
        launcher_.collect_session_resovlers_recursively(node.app_id, alive_session_appids);
        if (not alive_session_appids.empty()) {
            app_id = node.app_id;
            break;
        }
    }
    ASSERT_NE(app_id, AppInstId::INVALID);

    launcher_.restart_apps(app_id);
}

TEST_F(LauncherTest, collect_session_resovlers_recursivelyHavingSessionResolvers)
{
    AppInstId app_id = AppInstId::INVALID;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        AppInstIds alive_session_appids;
        launcher_.collect_session_resovlers_recursively(node.app_id, alive_session_appids);
        if (not alive_session_appids.empty()) {
            app_id = node.app_id;
            for (auto& alive_session_appid : alive_session_appids) {
                launcher_.restart_details_[alive_session_appid].restarts_left = 0;
            }
            break;
        }
    }
    ASSERT_NE(app_id, AppInstId::INVALID);

    launcher_.restart_apps(app_id);
}


TEST_F(LauncherTest, restart_appsInShutdownPhase)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.in_shutdown_ = true;
    launcher_.restart_apps(app_id);
}

TEST_F(LauncherTest, restart_appsNoAttempts)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.restart_details_[app_id].restarts_left = 0;
    launcher_.restart_apps(app_id);

}

TEST_F(LauncherTest, restart_appsNoAttemptsButInStartList)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.restart_details_[app_id].restarts_left = 0;
    launcher_.add_expected_start_actions(app_id);

    launcher_.restart_apps(app_id);

}

TEST_F(LauncherTest, restart_appsNoAttemptsNoTracer)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.restart_details_[app_id].restarts_left = 0;
    launcher_.set_app_running_state_receiver(nullptr);

    launcher_.restart_apps(app_id);

}

TEST_F(LauncherTest, remove_from_launcher)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.remove_from_launcher(app_id);
    launcher_.remove_from_launcher(AppInstId::INVALID);

}

TEST_F(LauncherTest, remove_from_launcherInStartList)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    ASSERT_GT(launcher_.restart_details_.size(), 1u);

    launcher_.add_expected_start_actions(app_id);

    launcher_.remove_from_launcher(app_id);

}


TEST_F(LauncherTest, set_state_internalInTransition)
{
    launcher_.current_state_ = LauncherState::IN_TRANSITION;
    launcher_.set_state_internal({}, {});
}

TEST_F(LauncherTest, set_state_internalInError)
{
    launcher_.current_state_ = LauncherState::ERROR;
    launcher_.set_state_internal({}, {});
}

TEST_F(LauncherTest, handle_app_status_changeOldRunningState)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    launcher_.add_expected_stop_actions(app_id);
    launcher_.current_state_ = LauncherState::IN_TRANSITION;

    launcher_.handle_app_status_change(app_id, AppInstStatus::RUNNING);
}

TEST_F(LauncherTest, handle_app_status_changeNoTracer)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.set_app_running_state_receiver(nullptr);
    launcher_.current_state_ = LauncherState::IN_TRANSITION;


    launcher_.handle_app_status_change(app_id, AppInstStatus::RUNNING);
    launcher_.handle_app_status_change(app_id, AppInstStatus::TERMINATED);
    launcher_.handle_app_status_change(app_id, AppInstStatus::CANCELLED);
}

TEST_F(LauncherTest, fulfill_expected_action)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    launcher_.add_expected_start_actions(app_id);
    lr::Launcher::fulfill_expected_action(app_id, launcher_.expected_start_appids_);

}

TEST_F(LauncherTest, collect_session_resovlers_recursivelyOverflow)
{
    AppInstId app_id = AppInstId::INVALID;
    AppInstIds app_ids;
    launcher_.collect_session_resovlers_recursively(app_id, app_ids);

}

TEST_F(LauncherTest, collect_session_resovlers_recursivelyDuplicateAppId)
{
    AppInstId app_id = AppInstId::INVALID;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.component == "being_dependent_session_root") {
            app_id = node.app_id;
            break;
        }
    }
    ASSERT_NE(app_id, AppInstId::INVALID);
    
    AppInstIds app_ids;
    launcher_.collect_session_resovlers_recursively(app_id, app_ids);
}

bool ensure_sleep_for_at_least(uint64_t ms)
{
    utils::Time start;
    auto result = start.now();
    if (not result) {
        return false;
    }

    do {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        utils::Time end;
        auto result = end.now();
        if (not result) {
            return false;
        }
        if (end.get_ms() - start.get_ms() > ms) {
            break;
        }
    } while (true);

    return true;
}
TEST_F(LauncherTest, ResetStartAppTimeOutOfBound)
{
    AppInstId app_id = AppInstId::INVALID;

    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}

TEST_F(LauncherTest, ResetStartAppTimeGetNowFailed)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    FailGetTimeIn(1);
    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}

TEST_F(LauncherTest, ResetStartAppTime)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
    ASSERT_TRUE(ensure_sleep_for_at_least(10));
    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}


TEST_F(LauncherTest, ResetStartAppTimeWithTimeoutOK)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
    ASSERT_TRUE(ensure_sleep_for_at_least(10));
    launcher_.restart_details_[app_id].restarts_left = 0;

    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}

TEST_F(LauncherTest, ResetStartAppTimeWithTimeoutFailed)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
    launcher_.restart_details_[app_id].restarts_left = 0;
    launcher_.crash_time_span_ = lr::CRASH_TIME_SPAN;
    launcher_.reset_restart_attempts_if_timespan_exceeds_threshold(app_id);
}

} // testing
} // prd
