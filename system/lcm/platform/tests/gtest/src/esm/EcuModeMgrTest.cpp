#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"
#include "mocks/esm/MockErrorReporter.hpp"
#include "mocks/esm/MockIEcuModeUpdateReceiver.hpp"
#include "mocks/esm/MockIEcuModeEventNotifier.hpp"
#include "mocks/esm/MockIEcuModeCustomer.hpp"
#include "mocks/persistency/MockPersistencyHandler.hpp"
#include "EcuModeHypervisor.hpp"
#include "SysModeMgr.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "global_config.hpp"
#include "evt/message_osm.hpp"
#include "evt/message_power_manager.hpp"


namespace stm
{
namespace testing
{

constexpr ecu::SysModeType g_out_of_range_soc_mode = static_cast<ecu::SysModeType>(100);

class EcuModeMgrTest : public ::testing::Test
{
public:
    EcuModeMgrTest()
    : _event_helper_hypervisor{EventId::EventAnonymous}
    , _event_helper_mgr{EventId::EventAnonymous}
    , _hypervisor{_event_helper_hypervisor, _receiver}
    {
    }

    ~EcuModeMgrTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
        _esm = std::make_unique<ecu::SysModeMgr>(
            _event_helper_mgr,
            _error_reporter,
            _hypervisor,
            1000,
            60,
            2000);
    }

    virtual void TearDown() override
    {
    }

protected:
    msg_loop::EventHelper _event_helper_hypervisor;
    msg_loop::EventHelper _event_helper_mgr;

    NiceMock<ecu::MockErrorReporter> _error_reporter;
    NiceMock<ecu::MockIEcuModeUpdateReceiver> _receiver;

    ecu::EcuModeHypervisor _hypervisor;
    std::unique_ptr<ecu::SysModeMgr> _esm;
};

TEST_F(EcuModeMgrTest, InitEcuModeManager)
{
}

TEST_F(EcuModeMgrTest, RunEcuModeManager)
{
    _esm->Init();
    _esm->Run();
    _esm->Stop();
}

TEST_F(EcuModeMgrTest, QueryEcuModeOK)
{
    ecu::SysModeType sys_mode{ecu::SysModeType::On};

    _esm->Init();
    _esm->Run();

    _esm->_getInternal().notifySysModeUpdate(sys_mode);



    _esm->Stop();

    // expect ecu mode sync success
    EXPECT_TRUE(_hypervisor.isAllSysModeUpdated());

    for (auto& soc : _hypervisor._getSocModes()) {
        EXPECT_NE(soc, ecu::SysModeType::Reserved);
    }
}



TEST_F(EcuModeMgrTest, QueryEcuModeTimeout)
{
    _esm->Init();
    _esm->Run();

    _esm->Stop();

    // sync timeout
    ASSERT_FALSE(_hypervisor.isAllSysModeUpdated());
}

TEST_F(EcuModeMgrTest, SetSocMode)
{
    _esm->Init();
    _esm->Run();

    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::Reserved);
    _esm->_getInternal().notifySysModeUpdate(ecu::SysModeType::RCM);
    _esm->Stop();


    // after stopped
    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::RCM);

}



TEST_F(EcuModeMgrTest, CurrentRunningEcuModeUpdated)
{
    _esm->Init();
    _esm->Run();

    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::Reserved);
    _esm->_getInternal().notifySysModeUpdate(ecu::SysModeType::SWUpdate);
     _esm->Stop();

    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::SWUpdate);

    // running ecu mode
    auto& soc_modes = _hypervisor._getSocModes();
    ASSERT_EQ(soc_modes[0], ecu::SysModeType::SWUpdate);
}

// index out of range
TEST_F(EcuModeMgrTest, UpdateEcuModeIndexOutOfRange)
{
    _esm->Init();
    _esm->Run();

    _hypervisor.updateProxySysMode(0xFF, ecu::SysModeType::On);
    _esm->Stop();
}

// mcu not valid, socs are all ok
TEST_F(EcuModeMgrTest, McuModeIsNotReadySocModesReady)
{
    _esm->Init();
    _esm->Run();

    auto& soc_modes = const_cast<ecu::SocSet&>(_hypervisor._getSocModes());
    for (auto& sys_mode : soc_modes) {
        sys_mode = ecu::SysModeType::On;
    }

    // simulate mcu not ready
    EXPECT_FALSE(_hypervisor.isAllSysModeUpdated());

    _esm->Stop();
}

// TEST_F(EcuModeMgrTest, SocModeNotAllowedToSet)
// {
//     MockIEcuModeCustomer customer;
//     auto esm_internal = std::make_unique<ecu::EcuModeMgrInternal>(
//         customer,
//         0,
//         _event_helper_mgr,
//         _error_reporter,
//         1000,
//         60,
//         2000);

//     esm_internal->Init();
//     esm_internal->Run();

//     // esm_internal->Request_setSysMode(ecu::SysModeType::SWUpdate);

//     esm_internal->Stop();
// }

TEST_F(EcuModeMgrTest, HandleSocModeWithObserver)
{
    ecu::MockIEcuModeEventNotifier event_notifier;
    _esm->addSysModeObserver(&event_notifier);

    _esm->Init();
    _esm->Run();


    _esm->Stop();
}

TEST_F(EcuModeMgrTest, HandleSocModeWithInvalidSocMode)
{
    _esm->Init();
    _esm->Run();


    _esm->Stop();
}

TEST_F(EcuModeMgrTest, IPC_handleMcuHeartBeat)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().IPC_handleMcuHeartBeat();

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, IPC_receiveMcuModeWithObserver)
{
    ecu::MockIEcuModeEventNotifier event_notifier;
    _esm->addSysModeObserver(&event_notifier);

    _esm->Init();
    _esm->Run();

    _esm->_getInternal().notifySysModeUpdate(ecu::SysModeType::On);

    _esm->Stop();
}


TEST_F(EcuModeMgrTest, ReceiveMcuModeNotificationMoreThanTwice)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().notifySysModeUpdate(ecu::SysModeType::On);
    _esm->_getInternal().notifySysModeUpdate(ecu::SysModeType::On);

    _esm->Stop();
}
TEST_F(EcuModeMgrTest, RunTriggerHeartbeatManually)
{
    _esm->Init();
    _esm->Run();

    // as the timer is too slow to call the method before the Stop() called
    // manually called here
    _esm->_getInternal().triggerHeartbeat();

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, addSysModeObserver)
{
    ecu::MockIEcuModeEventNotifier event_notifier;
    _esm->Init();
    _esm->Run();

    _esm->addSysModeObserver(&event_notifier);

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, HandlePrepareShutdown)
{
    _esm->Init();
    _esm->Run();

    evt::PrepareShutdownMsg msg{};
    _esm->_getInternal().handlePrepareShutdown(msg);

    _esm->Stop();
}

// ####               end                    ####

}
}
