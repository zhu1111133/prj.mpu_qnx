#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"
#include "mocks/esm/MockErrorReporter.hpp"
#include "mocks/esm/MockIEcuModeUpdateReceiver.hpp"
#include "mocks/esm/MockIEcuModeEventNotifier.hpp"
#include "mocks/esm/MockIEcuModeCustomer.hpp"
#include "mocks/persistency/MockPersistencyHandler.hpp"
#include "EcuModeHypervisor.hpp"
#include "EcuModeMgr.hpp"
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
        _esm = std::make_unique<ecu::EcuModeMgr>(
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
    std::unique_ptr<ecu::EcuModeMgr> _esm;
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

    _esm->_getInternal().ReceiveSysModeFromHost(sys_mode);

#ifdef ECU_MODE_HAS_SLAVE
    // receive peer ecu mode
    _esm->_getInternal().IPC_receivePeerEcuMode(1, sys_mode);
#endif

    _esm->Stop();

    // expect ecu mode sync success
    EXPECT_TRUE(_hypervisor._isAllEcuModesReceived());

    for (auto& soc : _hypervisor._getSocModes()) {
        EXPECT_NE(soc, ecu::SysModeType::Reserved);
    }
}

#ifdef ECU_MODE_HAS_SLAVE
TEST_F(EcuModeMgrTest, QueryEcuModeOKButSocModeNotMatched)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::RCM);

    // receive peer ecu mode
    _esm->_getInternal().IPC_receivePeerEcuMode(1, ecu::SysModeType::RCM);

    _esm->Stop();

    // expect ecu mode sync success
    ASSERT_TRUE(_hypervisor._isAllEcuModesReceived());

    for (auto& soc : _hypervisor._getSocModes()) {
        ASSERT_NE(soc, ecu::SysModeType::Reserved);
    }
    auto& soc_modes = _hypervisor._getSocModes();
    ASSERT_NE(soc_modes[0], soc_modes[1]);
}
#endif

TEST_F(EcuModeMgrTest, QueryEcuModeTimeout)
{
    _esm->Init();
    _esm->Run();

    _esm->Stop();

    // sync timeout
    ASSERT_FALSE(_hypervisor._isAllEcuModesReceived());
}

TEST_F(EcuModeMgrTest, SetSocMode)
{
    _esm->Init();
    _esm->Run();

    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::Reserved);
    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::RCM);
    _esm->Stop();


    // after stopped
    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::RCM);

}

#ifdef ECU_MODE_HAS_SLAVE
TEST_F(EcuModeMgrTest, PeerRunningEcuModeUpdated)
{
    _esm->Init();
    _esm->Run();

    constexpr uint8_t index = 1;
    ASSERT_EQ(_hypervisor._getSocModes()[index], ecu::SysModeType::Reserved);
    _esm->IPC_updateProvidedSocMode(index, ecu::SysModeType::SWUpdate);

    _esm->Stop();

    ASSERT_EQ(_hypervisor._getSocModes()[index], ecu::SysModeType::SWUpdate);
}
#endif

TEST_F(EcuModeMgrTest, CurrentRunningEcuModeUpdated)
{
    _esm->Init();
    _esm->Run();

    ASSERT_EQ(_esm->_getInternal()._sys_mode, ecu::SysModeType::Reserved);
    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::SWUpdate);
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

    _hypervisor.UpdateProvidedSysMode(0xFF, ecu::SysModeType::On);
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
    EXPECT_FALSE(_hypervisor._isAllEcuModesReceived());

    _esm->Stop();
}

// #### no real meaning, for branch coverage ####
#ifdef ECU_MODE_HAS_SLAVE
TEST_F(EcuModeMgrTest, IPC_receivePeerEcuModeMoreThanTwice)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().IPC_receivePeerEcuMode(1, ecu::SysModeType::On);
    _esm->_getInternal().IPC_receivePeerEcuMode(1, ecu::SysModeType::On);

    _esm->Stop();
}
TEST_F(EcuModeMgrTest, IPC_receivePeerEcuModeWithObserver)
{
    ecu::MockIEcuModeEventNotifier event_notifier;
    _esm->Init();
    _esm->Run();

    _esm->RegisterEventNotifier(&event_notifier);

    _esm->_getInternal().IPC_receivePeerEcuMode(1, ecu::SysModeType::On);

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, IPC_handleRequestEcuModeGeneric)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().IPC_handleRequestEcuMode();

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, IPC_handleRequestEcuModeWithSocModeReserved)
{
    _esm->_getInternal()._sys_mode = ecu::SysModeType::Reserved;

    _esm->Init();
    _esm->Run();

    _esm->_getInternal().IPC_handleRequestEcuMode();

    _esm->Stop();
}

TEST_F(EcuModeMgrTest, IPC_handleRequestEcuModeWithMcuMode)
{
    _esm->_getInternal()._mcu_mode = 0;

    _esm->Init();
    _esm->Run();

    _esm->_getInternal().IPC_handleRequestEcuMode();

    _esm->Stop();
}

#endif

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
    _esm->RegisterEventNotifier(&event_notifier);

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
    _esm->RegisterEventNotifier(&event_notifier);

    _esm->Init();
    _esm->Run();

    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::On);

    _esm->Stop();
}


TEST_F(EcuModeMgrTest, ReceiveMcuModeNotificationMoreThanTwice)
{
    _esm->Init();
    _esm->Run();

    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::On);
    _esm->_getInternal().ReceiveSysModeFromHost(ecu::SysModeType::On);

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

TEST_F(EcuModeMgrTest, RegisterEventNotifier)
{
    ecu::MockIEcuModeEventNotifier event_notifier;
    _esm->Init();
    _esm->Run();

    _esm->RegisterEventNotifier(&event_notifier);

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
