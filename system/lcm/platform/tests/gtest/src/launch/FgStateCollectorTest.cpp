#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "FgStateCollector.hpp"

#include "mocks/esm/MockIEcuModeEventNotifier.hpp"
#include "mocks/pm/MockIShutdownStateReceiver.hpp"
#include "mocks/pm/MockIProcessIntegrityNotifier.hpp"

#include "global_config.hpp"
namespace stm
{
namespace testing
{
constexpr const uint8_t PROCESS_INTEGRITY_OK = 0x55;
constexpr const uint8_t PROCESS_INTEGRITY_NOK = 0xAA;

class FgStateCollectorTest : public ::testing::Test
{
public:
    FgStateCollectorTest()
    : _fg_state_collector{_shutdown_state_receiver, _shutdown_state_receiver, &_process_integrity_notifier}
    {
    }

    ~FgStateCollectorTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
    NiceMock<pm::MockIProcessIntegrityNotifier> _process_integrity_notifier;
    NiceMock<pm::MockIShutdownStateReceiver> _shutdown_state_receiver;
    launch::FgStateCollector _fg_state_collector;
};

TEST_F(FgStateCollectorTest, AswLaunchResult)
{
    EXPECT_EQ(_fg_state_collector._start_func_groups_checkinglist.size(), 3);
    EXPECT_EQ(_fg_state_collector._stop_func_groups_checkinglist.size(), 3);

    _fg_state_collector.AswLaunchResult(false);

    EXPECT_EQ(_fg_state_collector._start_func_groups_checkinglist.size(), 2);
    EXPECT_EQ(_fg_state_collector._stop_func_groups_checkinglist.size(), 2);
}

TEST_F(FgStateCollectorTest, Test_CheckFGStartAndNotify)
{
    EXPECT_CALL(_process_integrity_notifier, NotifyProcessIntegrity(PROCESS_INTEGRITY_OK)).Times(1);

    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupHlAppFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupSysModeFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, "On");
}

TEST_F(FgStateCollectorTest, TestWithHILMode)
{
    EXPECT_CALL(_process_integrity_notifier, NotifyProcessIntegrity(PROCESS_INTEGRITY_OK)).Times(1);

    // if HIL mode, AswLaunchResult() will be called by asw launcher
    _fg_state_collector.AswLaunchResult(false);

    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupSysModeFG::NAME, "HIL");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, "HIL");
}

TEST_F(FgStateCollectorTest, Test_CheckFGStartAndNotifyNoHlappFG)
{
    EXPECT_CALL(_process_integrity_notifier, NotifyProcessIntegrity(PROCESS_INTEGRITY_OK)).Times(1);

    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupSysModeFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, "On");
    _fg_state_collector.AswLaunchResult(false);
}

TEST_F(FgStateCollectorTest, Test_FGStopNotifies)
{
    EXPECT_CALL(_shutdown_state_receiver, BSWShutdownPhaseFinished()).Times(1);
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupHlAppFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupSysModeFG::NAME, "On");
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, "On");

    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupHlAppFG::NAME, FunctionGroupCommon::OFF);
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupSysModeFG::NAME, FunctionGroupCommon::OFF);
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, FunctionGroupCommon::OFF);
    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupPlatformFG::NAME, FunctionGroupCommon::OFF);
}

TEST_F(FgStateCollectorTest, Test_MachineFGStopNotifies)
{
    EXPECT_CALL(_shutdown_state_receiver, MachineFgShutdownPhaseFinished()).Times(1);

    _fg_state_collector.ReceiveFgStateSetOK(FunctionGroupMachineFG::NAME, FunctionGroupMachineFGState::SHUTDOWN);
}

TEST_F(FgStateCollectorTest, ReportFgStateSetFailed)
{
    EXPECT_CALL(_process_integrity_notifier, NotifyProcessIntegrity(PROCESS_INTEGRITY_NOK)).Times(2);

    EXPECT_EQ(_fg_state_collector._stop_func_groups_checkinglist.size(), 3);

    _fg_state_collector.ReportFgStateSetFailed(FunctionGroupHlAppFG::NAME);

    // do nothing but std::find failed
    _fg_state_collector.ReportFgStateSetFailed(FunctionGroupHlAppFG::NAME);

    EXPECT_EQ(_fg_state_collector._stop_func_groups_checkinglist.size(), 2);

}

}
}
