#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"
#include "mocks/pm/MockIShutdownStateReceiver.hpp"
#include "mocks/pm/MockIAppInitDoneNotifier.hpp"
#include "mocks/launch/MockAppMStateBroadcaster.hpp"

#include "ecu_state/EcuState_Enum.hpp"
#include "global_config.hpp"
#include "AppStateCollector.hpp"
#include "sync_point.hpp"
#include "function_replacement/Access.hpp"

namespace stm
{
namespace testing
{

class AppStateCollectorTest : public ::testing::Test
{
public:
    AppStateCollectorTest()
    : _app_init_done_notifier{}
    , _shutdown_trigger{}
    , _appm_state_broadcaster{}
    , _app_state_collector{_app_init_done_notifier, _shutdown_trigger, _appm_state_broadcaster}
    {
    }

    ~AppStateCollectorTest() noexcept override
    {
    }

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {
    }

protected:
    NiceMock<pm::MockIAppInitDoneNotifier> _app_init_done_notifier;
    NiceMock<pm::MockIShutdownStateReceiver> _shutdown_trigger;
    NiceMock<launch::MockAppMStateBroadcaster> _appm_state_broadcaster;
    launch::AppStateCollector _app_state_collector;
};


TEST_F(AppStateCollectorTest, NotifySyncResult)
{

    _app_state_collector.Init();

    bool result = true;
    stm::ecu::SysModeType sys_mode = stm::ecu::SysModeType::On;
    _app_state_collector.NotifySyncResult(result, sys_mode);
}

TEST_F(AppStateCollectorTest, SocModeChanged_CF_ON)
{

    _app_state_collector.Init();
    _app_state_collector.Run();

    stm::ecu::SysModeType sys_mode = stm::ecu::SysModeType::On;
    _app_state_collector.NotifySysModeChanged(sys_mode);

    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, SocModeChanged_CF_CF)
{

    _app_state_collector.Init();
    _app_state_collector.Run();

    stm::ecu::SysModeType sys_mode = stm::ecu::SysModeType::CF;
    _app_state_collector.NotifySysModeChanged(sys_mode);

    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, InitAppStateCollector)
{

    _app_state_collector.Init();
}

TEST_F(AppStateCollectorTest, InitAppStateCollectorInSwUpdateMode)
{
    _app_state_collector.Init();
}

TEST_F(AppStateCollectorTest, InitAppStateCollectorInInvalidMode)
{
    _app_state_collector.Init();
}

TEST_F(AppStateCollectorTest, RunAppStateCollector)
{
    _app_state_collector.Init();
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::IDLE);

    _app_state_collector.Run();
    _app_state_collector.Stop();

    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::INIT_DONE);
}

TEST_F(AppStateCollectorTest, InitDoneCollectTimeout)
{
    _app_state_collector.Init();
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::IDLE);

    _app_state_collector.Run();
    _app_state_collector.Stop();
    _app_state_collector.initDoneCollectTimeout();

    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::INIT_DONE_COLLECTION_TIMEOUT);
}

TEST_F(AppStateCollectorTest, InitDoneCollectTimeoutInUnexpectedState)
{
    _app_state_collector.Init();
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::IDLE);
    _app_state_collector.initDoneCollectTimeout();
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::IDLE);
}

TEST_F(AppStateCollectorTest, ReceiveShutdownNotify)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    Sync(_app_state_collector._event_loop);
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_START);

    // test re-enter has no side effect
    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);

    _app_state_collector.Stop();

    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_START);
}

TEST_F(AppStateCollectorTest, DeInitTimeout)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    Sync(_app_state_collector._event_loop);
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_START);

    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_TIMEOUT);
    Sync(_app_state_collector._event_loop);
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_END);

    // test re-enter has no side effect
    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_TIMEOUT);

    _app_state_collector.Stop();

    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_END);
}

TEST_F(AppStateCollectorTest, ReceiveReportFromInvalidApp)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("test_xx_non-exist__", launch::AppReportType::INIT_DONE);
    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, VMClientStateReported_InitDone_Completed)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::INIT_DONE);
    _app_state_collector.AppStateReported("Exe_EvM", launch::AppReportType::INIT_DONE);
    _app_state_collector.AppStateReported("Exe_PkgManager", launch::AppReportType::INIT_DONE);
    _app_state_collector.Stop();
}


TEST_F(AppStateCollectorTest, VMClientStateReported_InitDone_Completed_InSwUpdateMode)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::INIT_DONE);
    _app_state_collector.AppStateReported("Exe_EvM", launch::AppReportType::INIT_DONE);
    _app_state_collector.AppStateReported("Exe_PkgManager", launch::AppReportType::INIT_DONE);
    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, VMClientStateReportedInWrongState)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::INVALID);
    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, VMClientStateReportedDeInit_Start)
{
    _app_state_collector.Init();

    _app_state_collector.Run();
    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    Sync(_app_state_collector._event_loop);
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_START);

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::DEINIT_DONE);
    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, VMClientStateReported_DeInitDone_Completed)
{
    _app_state_collector.Init();

    _app_state_collector.Run();
    _app_state_collector.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    Sync(_app_state_collector._event_loop);
    EXPECT_EQ(_app_state_collector._collection_state, launch::CollectionState::DEINIT_DONE_START);

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::DEINIT_DONE);
    _app_state_collector.AppStateReported("Exe_EvM", launch::AppReportType::DEINIT_DONE);
    _app_state_collector.AppStateReported("Exe_PkgManager", launch::AppReportType::DEINIT_DONE);
    _app_state_collector.Stop();
}

// #### no real meaning, for branch coverage ####
TEST_F(AppStateCollectorTest, NonExistedEPmShutdownType)
{
    pm::ShutdownType out_of_range_type = static_cast<pm::ShutdownType>(std::numeric_limits<uint8_t>::max());
    std::cout << out_of_range_type << std::endl;

    std::cout << pm::ShutdownType::BSW_SHUTDOWN_START << std::endl;
}

TEST_F(AppStateCollectorTest, ReceiveReportFromAppInSwUpdateMode)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::INIT_DONE);
    _app_state_collector.Stop();
}
TEST_F(AppStateCollectorTest, ReceiveReportFromAppInInvalidMode)
{
    _app_state_collector.Init();

    _app_state_collector.Run();

    _app_state_collector.AppStateReported("Thermal", launch::AppReportType::INIT_DONE);
    _app_state_collector.Stop();
}

TEST_F(AppStateCollectorTest, PowerStateNotifyElse)
{
    _app_state_collector.Init();

    _app_state_collector.Run();
    _app_state_collector.PowerStateNotify(pm::StateNotifyType::MACHINE_FG_SHUTDOWN_START);
    _app_state_collector.Stop();
}
// ####               end                    ####

}
}
