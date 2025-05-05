#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"

#include "global_config.hpp"

#include "McuProxy.hpp"
#include "SysModeHost.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"
#include "fgutils.hpp"

namespace stm
{
namespace testing
{

class DummySysModeChangedFromHostNotifier : public mcu::ISysModeProxy {
public:
    void notifySysModeUpdate(ecu::SysModeType sys_mode) override {}

    virtual ~DummySysModeChangedFromHostNotifier() noexcept = default;
};

class McuProxyTest : public ::testing::Test
{
public:
    McuProxyTest()
    {
    }

    ~McuProxyTest() noexcept override
    {

    }

    virtual void SetUp() override
    {
        // _mcuProxy = std::make_unique<mcu::McuProxy>(_event_helper_mgr, _mock_sys_mode_notifier);
        _mcuProxy = stm_make_unique<mcu::McuProxy>(_event_helper_mgr, _dummy_sys_mode_notifier);
        _mcuProxy->Init();
    }

    virtual void TearDown() override
    {
        _mcuProxy->DeInit();
    }

protected:
    msg_loop::EventHelper _event_helper_mgr{msg_loop::EventId::EventEcuModeManager};
    DummySysModeChangedFromHostNotifier _dummy_sys_mode_notifier;
    std::unique_ptr<mcu::McuProxy> _mcuProxy;
};

TEST_F(McuProxyTest, setSysMode)
{
    _mcuProxy->setSysMode(ecu::SysModeType::On);
}

TEST_F(McuProxyTest, setMasterMcuSysModeSucceed)
{
    _mcuProxy->setMasterMcuSysModeSucceed();
}

TEST_F(McuProxyTest, getMasterMcuSysModeSucceed)
{
    _mcuProxy->getMasterMcuSysModeSucceed(ecu::SysModeType::On);
}

TEST_F(McuProxyTest, recvHotSwitchedSysMode)
{
    _mcuProxy->recvHotSwitchedSysMode(ecu::SysModeType::On);
}

TEST_F(McuProxyTest, Online)
{
    _mcuProxy->Online();
}

TEST_F(McuProxyTest, Reset)
{
    _mcuProxy->Reset();
}

TEST_F(McuProxyTest, DebugIf_SetHost)
{
    mcu::SysModeHost *host = nullptr; 
    _mcuProxy->DebugIf_SetHost(host);
}

TEST_F(McuProxyTest, getPairedSysModeFailed)
{
    _mcuProxy->getPairedSysModeFailed();
}

TEST_F(McuProxyTest, handleSysMode)
{
    _mcuProxy->handleSysMode(ecu::SysModeType::On);
}

// ####               end                    ####

}
}
