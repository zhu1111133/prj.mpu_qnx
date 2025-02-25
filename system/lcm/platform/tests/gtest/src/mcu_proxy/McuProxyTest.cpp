#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"

#include "global_config.hpp"

#include "McuProxy.hpp"
#include "SysModeHost.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"

namespace stm
{
namespace testing
{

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
        _mcuProxy = std::make_unique<ecu::EcuModeMgr>(
            _event_helper_mgr,);
    }

    virtual void TearDown() override
    {
    }

protected:
    msg_loop::EventHelper _event_helper_mgr;
    std::unique_ptr<mcu::McuProxy> _mcuProxy;
};

// ####               end                    ####

}
}
