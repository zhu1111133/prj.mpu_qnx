#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "AswLauncher.hpp"
#include "FgStateCollector.hpp"

#include "mocks/esm/MockIEcuModeEventNotifier.hpp"
#include "mocks/pm/MockIShutdownStateReceiver.hpp"
#include "mocks/pm/MockIProcessIntegrityNotifier.hpp"

#include "global_config.hpp"
namespace stm
{
namespace testing
{

class AswLauncherTest : public ::testing::Test
{
public:
    AswLauncherTest()
    : _event_helper{EventId::EventLauncher}
    , _fg_state_collector{_shutdown_state_receiver, _shutdown_state_receiver, &_process_integrity_notifier}
    {
    }

    ~AswLauncherTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
    msg_loop::EventHelper _event_helper;
    NiceMock<pm::MockIProcessIntegrityNotifier> _process_integrity_notifier{};
    NiceMock<pm::MockIShutdownStateReceiver> _shutdown_state_receiver{};
    launch::FgStateCollector _fg_state_collector;
};

TEST_F(AswLauncherTest, CloneFlagSet)
{
    launch::AswLauncher asw_launcher{_event_helper, true, {ecu::SysModeType::On}};

    stm::launch::AswLauncher::ConditionMetHelper asw_condition_met_helper{asw_launcher};
    asw_condition_met_helper.AddCondition<stm::launch::AswLaunchCondition::SYSMODE_FG_STARTUP>();
    asw_launcher.SetConditionMetHelper(asw_condition_met_helper);

    asw_launcher.AddObserver(&_fg_state_collector);
    asw_launcher.Init();

    EXPECT_EQ(asw_launcher._condition_met_helper->GetState(), CheckState::CHECK_FAILED);
}

TEST_F(AswLauncherTest, InitWithNoTimerCreated)
{
    launch::AswLauncher asw_launcher{_event_helper, false, {ecu::SysModeType::On}};
    asw_launcher.AddObserver(&_fg_state_collector);
    asw_launcher.Init();
    EXPECT_EQ(asw_launcher._parameter_timer, nullptr);
    EXPECT_EQ(asw_launcher._ecu_mode_sync_timer, nullptr);
}

TEST_F(AswLauncherTest, AddCondition)
{
    launch::AswLauncher asw_launcher{_event_helper, false, {ecu::SysModeType::On}};
    asw_launcher.AddObserver(&_fg_state_collector);

    stm::launch::AswLauncher::ConditionMetHelper asw_condition_met_helper{asw_launcher};
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::MACHINE_INIT_DONE>();
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::ECU_MODE_MODE_CHECK_PASS>();
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::PARAMETER_UPDATE_OK>();
    asw_launcher.SetConditionMetHelper(asw_condition_met_helper);

    _event_helper.Start();

    asw_launcher.Init();
    EXPECT_NE(asw_launcher._parameter_timer, nullptr);
    EXPECT_NE(asw_launcher._ecu_mode_sync_timer, nullptr);
    _event_helper.Stop();
}


TEST_F(AswLauncherTest, ConditionSatisfied)
{
    launch::AswLauncher asw_launcher{_event_helper, false, {ecu::SysModeType::On}};
    asw_launcher.AddObserver(&_fg_state_collector);

    stm::launch::AswLauncher::ConditionMetHelper asw_condition_met_helper{asw_launcher};
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::MACHINE_INIT_DONE>();
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::ECU_MODE_MODE_CHECK_PASS>();
    asw_condition_met_helper.AddCondition<launch::AswLaunchCondition::PARAMETER_UPDATE_OK>();
    asw_launcher.SetConditionMetHelper(asw_condition_met_helper);

    asw_launcher.Init();

    _event_helper.Start();

    asw_launcher.InitDone();
    asw_launcher.ParameterUpdated();
    
    _event_helper.PostTask([&asw_launcher] ()
    {
        asw_launcher.HandleSocModeSyncResult(true);
    });

    _event_helper.Stop();

    // all conditions met
    EXPECT_EQ(asw_launcher._condition_met_helper->GetState(), CheckState::CHECK_OK);
}

TEST_F(AswLauncherTest, TestWithHILMode) {
}

TEST_F(AswLauncherTest, Test_CheckFGStartAndNotifyNoHlappFG)
{
}

TEST_F(AswLauncherTest, Test_FGStopNotifies)
{
}

TEST_F(AswLauncherTest, Test_MachineFGStopNotifies)
{
}

}
}
