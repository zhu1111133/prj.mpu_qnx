#include <csignal>
#include <sys/types.h>
#include <csignal>
#include "prd_gtest_context.hpp"

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "utils/PrdFdbus.h"

#define private public
#include "lcm_client/LcmClientCb.hpp"
#include "signal_client/SignalClient.hpp"
#undef private

#include "mocks/MockShutdownPrepareListener.hpp"
#include "mocks/Mock_ILcmClient.hpp"

namespace prd
{
namespace testing
{
class SignalClientTest : public ::testing::Test
{
public:
    SignalClientTest()
    {

    }
    ~SignalClientTest() noexcept override
    {
    }
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

TEST_F(SignalClientTest, shutdownPrepare)
{
    Mock_ILcmClient lcm_client;
    lcm::SignalClient client{nullptr};
    std::shared_ptr<prd::lcm::LcmClientCb> cb = std::make_shared<prd::lcm::LcmClientCb>(lcm_client);

    client.shutdownPrepare();

    client.SetCb(cb);
    client.shutdownPrepare();
}

TEST_F(SignalClientTest, init)
{
    MockShutdownPrepareListener *listener = new MockShutdownPrepareListener();
    EXPECT_CALL(*listener, Register)
        .Times(1);
    // EXPECT_CALL(*listener, UnSubscribe)
    //     .Times(1);

    lcm::SignalClient client{listener};
    CBaseWorker worker;
    worker.start();
    client.init(worker);

    client.stop();

    worker.exit(1);
    worker.join();
}

TEST_F(SignalClientTest, doCheckShutdownSignalNoCb)
{
    Mock_ILcmClient lcm_client;
    lcm::SignalClient client{nullptr};

    client.start();  
}

TEST_F(SignalClientTest, doCheckShutdownSignalSIGTERM)
{
    Mock_ILcmClient lcm_client;
    lcm::SignalClient client{nullptr};
    std::shared_ptr<prd::lcm::LcmClientCb> cb = std::make_shared<prd::lcm::LcmClientCb>(lcm_client);

    CBaseWorker worker;
    worker.start();
    client.init(worker);
    client.SetCb(cb);


    auto action = [&client] ()
    { 
        client.start();
    };
    // Sync way to keep s_shutdown_signal as false
    worker.sendAsync(new GenericJob(std::move(action)));

    // ugly code to wait start() call block on signal
    usleep(500*1000);

    // can be only test once as the flag is a static variable and
    // no reset method
    kill(getpid(), SIGTERM);

    worker.exit(1);
    worker.join();
}

TEST_F(SignalClientTest, ResetSoc)
{
    lcm::SignalClient client{nullptr};
    client.ResetSoc("vehicleservice");
}

TEST_F(SignalClientTest, Connected)
{
    lcm::SignalClient client{nullptr};
    client.Connected();
}

TEST_F(SignalClientTest, stop)
{
    lcm::SignalClient client{nullptr};
    client.stop();
}

TEST_F(SignalClientTest, destructWithoutTimer)
{

    CBaseWorker worker;
    worker.start();

    {
        lcm::SignalClient client{nullptr};
        client.init(worker);
    }
    
    worker.exit(1);
    worker.join();
}

} // testing
} // prd

