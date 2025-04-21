#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "pm/IShutdownStateReceiver.hpp"
#include "pm/PowerManager.hpp"
#include "evt/message_power_manager.hpp"
#include "evt/message_sh.hpp"
#include "evt/message_fgm.hpp"

#include "pm/PowerManagerHelper.hpp"
#include "mocks/pm/MockIErrorReporter.hpp"
#include "mocks/pm/MockIPowerStateNotifier.hpp"

namespace stm
{
namespace testing
{

class PowerManagerTest : public ::testing::Test
{
public:
    PowerManagerTest()
    : epl_reporter{}, event_helper{msg_loop::EventId::EventPowerManager}
    {
    }
    ~PowerManagerTest()
    {
        if (nullptr != power_mgr)
        {
            delete power_mgr;
            power_mgr = nullptr;
        }
    }
    virtual void SetUp() override
    {
        power_mgr = new stm::pm::PowerManager(epl_reporter, event_helper);
    }

    virtual void TearDown() override
    {
    }

protected:
    stm::pm::TestIErrorReporter epl_reporter;
    msg_loop::EventHelper event_helper;
    stm::pm::PowerManager* power_mgr;
};

TEST_F(PowerManagerTest, Init)
{
    power_mgr->Init();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, IPC_mcuResetRspMsgHander)
{
    power_mgr->Init();
    power_mgr->IPC_mcuResetRspMsgHander();
    power_mgr->IPC_shutdownP2MsgHandler();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, handleAliveTokenReqMsg)
{
    stm::msg_loop::Message msg(stm::msg_loop::MsgId::kFgmExecutionError);
    power_mgr->handleAliveTokenReqMsg(msg);
}

TEST_F(PowerManagerTest, handleFgmExecutionErrorMsg)
{
    power_mgr->_shutdown_type = stm::pm::ShutdownType::IDLE;
    stm::msg_loop::Message msg(stm::msg_loop::MsgId::kFgmExecutionError);
    power_mgr->handleFgmExecutionErrorMsg(msg);

    power_mgr->_shutdown_type = stm::pm::ShutdownType::APP_SHUTDOWN_START;
    power_mgr->handleFgmExecutionErrorMsg(msg);

}

TEST_F(PowerManagerTest, postRunTimeout)
{
    power_mgr->Init();
    power_mgr->postRunTimeout();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, prepareShutdownTimeout)
{
    power_mgr->Init();
    power_mgr->prepareShutdownTimeout();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, machinefgShutdownTimeout)
{
    power_mgr->Init();
    power_mgr->machinefgShutdownTimeout();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, p2StartTimeout)
{
    power_mgr->Init();
    power_mgr->p2StartTimeout();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, Run)
{
    power_mgr->Run();
}

TEST_F(PowerManagerTest, AddObserver)
{
    stm::pm::MockIPowerStateNotifier notifier;
    power_mgr->AddObserver(&notifier);
}

TEST_F(PowerManagerTest, ShutdownSignalReceived)
{
    power_mgr->Init();
    power_mgr->_shutdown_type = stm::pm::ShutdownType::APP_SHUTDOWN_START;
    power_mgr->ShutdownSignalReceived();
    power_mgr->_shutdown_type = stm::pm::ShutdownType::IDLE;
    power_mgr->ShutdownSignalReceived();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, FinishedFunction)
{
    power_mgr->Init();
    stm::pm::MockIPowerStateNotifier notifier;
    power_mgr->AddObserver(&notifier);
    EXPECT_EQ(power_mgr->_observers.size(), 1);

    power_mgr->_shutdown_type = stm::pm::ShutdownType::APP_SHUTDOWN_START;
    power_mgr->AppShutdownPhaseFinished();
    power_mgr->BSWShutdownPhaseFinished();
    power_mgr->MachineFgShutdownPhaseFinished();
    power_mgr->P2ShutdownStart();
    power_mgr->Stop();
}

TEST_F(PowerManagerTest, message_power_manager)
{
    stm::evt::FgmExecutionErrorMsg _msg(evt::SupervisionType::NO_TYPE);
}

TEST_F(PowerManagerTest, message_sh)
{
    stm::evt::AliveTokenReq _msg_req;

    std::string ret = "TEST_LCM_PM_MODULE";
    stm::evt::AliveTokenRsp _msg("TEST_LCM_PM_MODULE");
    EXPECT_EQ(ret , _msg.getReponseCompoentName());
}

TEST_F(PowerManagerTest, message_fgm)
{
    uint64_t resultType = 0;
    std::string resultVal1 = "test1";
    stm::evt::FgmFGStateSetResult _fgm1(resultType, resultVal1);
    EXPECT_EQ(resultType, _fgm1.getFgmResultType());
    EXPECT_EQ(resultVal1, _fgm1.getFgmResultInfo());

    std::string resultVal2 = "test2";
    stm::evt::FgmSetFGState _fgm2(resultVal2);
    EXPECT_EQ(resultVal2, _fgm2.getFGSetInfo());

    stm::evt::InitialMachineStateReq _machReq;

    stm::evt::MachineInitStatus status = stm::evt::MachineInitStatus::MACHINESTATE_TRANSITION_FAIL;
    stm::evt::InitialMachineStateRsp _machRsp(status);
    EXPECT_EQ(status, _machRsp.getMachineInitStatus());

    stm::evt::StartUpFinishSts _finishSts;
}

// TEST_F(PowerManagerTest, isShutdownTypeAllowed)
// {
//     bool ret = false;
//     stm::pm::ShutdownType from = stm::pm::ShutdownType::kShutDownOS;
//     stm::pm::ShutdownType end = stm::pm::ShutdownType::kShutDownOS;
//     ret = power_mgr->isShutdownTypeAllowed(from, end);
//     EXPECT_EQ(false, ret);

//     from = stm::pm::ShutdownType::kShutDownIdle;
//     end  = stm::pm::ShutdownType::kShutDownReceived;
//     ret = power_mgr->isShutdownTypeAllowed(from, end);
//     EXPECT_EQ(true, ret);

//     from = stm::pm::ShutdownType::kShutDownIdle;
//     end  = stm::pm::ShutdownType::kShutDownIdle;
//     ret = power_mgr->isShutdownTypeAllowed(from, end);
//     EXPECT_EQ(false, ret);
// }

// TEST_F(PowerManagerTest, MachineShutdownNotified)
// {
//     power_mgr->Init();
//     stm::pm::MockIPowerStateNotifier notifier;
//     power_mgr->registerPMStateObserver(&notifier);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kShutDownOS;
//     stm::pm::ShutdownType end = stm::pm::ShutdownType::kShutDownOS;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kShutDownIdle;
//     end = stm::pm::ShutdownType::kShutDownReceived;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kPostRunTimeout;
//     end = stm::pm::ShutdownType::kAppShutdownStart;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kAppShutdownTimeout;
//     end = stm::pm::ShutdownType::kBswShutdownStart;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kBswShutdownTimeout;
//     end = stm::pm::ShutdownType::kShutDownOS;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->_shutdown_type = stm::pm::ShutdownType::kShutDownReceived;
//     end = stm::pm::ShutdownType::kPostRunTimeout;
//     power_mgr->MachineShutdownNotified(end);

//     power_mgr->Stop();
// }

}
}
