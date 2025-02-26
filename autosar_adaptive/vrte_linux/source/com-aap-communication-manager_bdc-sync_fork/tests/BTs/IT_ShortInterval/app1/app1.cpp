#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "com/bosch/vrte/com/it/short_interval/opstatenotifier_skeleton.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventtcp_proxy.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventtcp_skeleton.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventudp_proxy.h"
#include "com/bosch/vrte/com/it/short_interval/vectordataeventudp_skeleton.h"
#include "utils.h"

#include "gtest/gtest.h"
#include <atomic>
#include <chrono>
#include <getopt.h>
#include <iostream>
#include <thread>

/* Unique absolute path for application */
#define MQ_APP_NAME "/app1"

namespace it_short_interval = com::bosch::vrte::com::it::short_interval;

/* Interval in msec for sending data (can be configured by command line parameter '-i'*/
uint64_t interval_msec = 0;

///
/// @defgroup BT_ShortInterval_tests Short interval tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_ShortInterval
///     :id: TS_BT_ShortInterval
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF, SC_COM_BINDING, SC_COM_ARA_COM,
///             BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Data can be sent properly without delay and that data can be received.
///             The protocol is TCP/UDP, and the data size is 1byte and 8Kbyte.
///             App2 launches two threads for receiving TCP and UDP data respectively.
///             App1 sends data to App2.
///             App2 sends the received data to App1.
///
///             Test case of EVENT_UDP_8KB is possibility of FAIL on result.
///             There is 32/100 chance of FAIL, if interval_msec is 0. (NumberOfSend 10)
///             There is not FAIL, if interval_msec is 3000. (NumberOfSend 10)
///
///             - CPU : Intel(R) Core(TM) i7-9700 CPU @ 3.00GHz
///             - memory : 32 GB
///             - Virtual environment : Oracle VM VirtualBox 6.1.12 r139181 (Qt5.6.2)
///               -CPU allocation : 4
///               -memory allocation : 16GB
///             - TEST environment : QEMU
///
///         **Test Steps**
///             Each is implemented using the TCP/UDP protocol.
///             XSize: 1byte or 8Kbyte
///
///             1. App1 sends XSize data 10 times in a row
///             2. App2 sends the data to App1 after receiving the data from App1
///             3. App1 confirms that the data received from App2 is appropriate
///
///         .. doxygengroup:: BT_ShortInterval_Test_Cases
///             :project: VRTE
/// @endverbatim

class OpStateNotifierSkeletonImpl : public it_short_interval::skeleton::OpStateNotifierSkeleton
{
public:
    OpStateNotifierSkeletonImpl(const ara::com::InstanceIdentifier& instanceId)
        /* Init both state to Idle */
        : it_short_interval::skeleton::OpStateNotifierSkeleton(instanceId),
          SendState(OpState::Idle),
          RecvState(OpState::Idle)
    {
    }
    ~OpStateNotifierSkeletonImpl()
    {
    }
    /* Return current state of Sender(VectorDataEvent Skeleton in App1) */
    ara::core::Future<it_short_interval::OutputGetOpState> GetOpState()
    {
        ara::core::Promise<it_short_interval::OutputGetOpState> promise;
        it_short_interval::OutputGetOpState result;
        result.state = SendState.load(std::memory_order_acquire);
        promise.set_value(result);

        return promise.get_future();
    }
    /* Set current state of Receiver(VectorDataEvent Proxy in App2) */
    void SetOpState(OpState in_state)
    {
        RecvState.store(in_state, std::memory_order_release);
    }
    /* Operation state of VectorDataEvent Skeleton in App1 */
    std::atomic<OpState> SendState;
    /* Operation state of VectorDataEvent Proxy in App2 */
    std::atomic<OpState> RecvState;
};

template<typename Skeleton_t, typename Proxy_t, typename Data_t>
class App1EventHandler
{
public:
    App1EventHandler(const char* SenderInstanceId, const char* RecvInstanceId, const char* OpStateInstanceId)
    {
        /* Offer OpStateNotifier for Operation State Management */
        ara::com::InstanceIdentifier OpStateNotifierInstance(OpStateInstanceId);
        OpStateNotifierSkeleton = std::make_unique<OpStateNotifierSkeletonImpl>(OpStateNotifierInstance);
        OpStateNotifierSkeleton->OfferService();
        INFO_PRINTF("App1: Offered OpStateNotifierSkeleton\n");

        /* Offer skeleton for Event of VecotrData_t (aka vector<uint8_t>) */
        ara::com::InstanceIdentifier VectorDataEventSkeletonInstance(SenderInstanceId);
        VectorDataEventSkeleton = std::make_unique<Skeleton_t>(VectorDataEventSkeletonInstance);
        VectorDataEventSkeleton->OfferService();
        INFO_PRINTF("App1: Offered VectorDataEventSkeleton\n");

        /* Find&Subscribe Proxy for Event of VecotrData_t (aka vector<uint8_t>) */
        ara::com::InstanceIdentifier VectorDataEventProxyInstance(RecvInstanceId);
        VectorDataEventProxy.reset(FindProxyInTime<Proxy_t>(VectorDataEventProxyInstance, ProxyFindTime));
        INFO_PRINTF("App1: Found VectorDataEventProxy\n");
        VectorDataEventProxy->Data.Subscribe(SubscribeSize);
        INFO_PRINTF("App1: Subscribed VectorDataEventProxy->Data\n");

        /* Set Receive handler */
        VectorDataEventProxy->Data.SetReceiveHandler(std::bind(&App1EventHandler::ReceiveHandler, this));
    }
    ~App1EventHandler() = default;

    void waitForRecvState(OpState state)
    {
        uint8_t i = 0;
        do
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            i++;
        } while (OpStateNotifierSkeleton->RecvState.load(std::memory_order_acquire) != state && i < 60);
        ASSERT_EQ(OpStateNotifierSkeleton->RecvState.load(std::memory_order_relaxed), state);
    }

    void SendEvent(uint64_t size)
    {
        RecvDataCnt = 0;
        /* Wait until Proxy in App2 subscribed */
        waitForRecvState(OpState::Subscribed);

        /* We are currently in Sending State */
        OpStateNotifierSkeleton->SendState.store(OpState::Sending, std::memory_order_release);

        /* Send 0~(NumberOfSend-1) in uint8_t with interval */
        for (uint8_t i = 0; i < NumberOfSend; i++)
        {
            INFO_PRINTF("App1: Sending data ID:%x\n", i);
            auto data = VectorDataEventSkeleton->Data.Allocate();
            for (uint64_t j = 0; j < size; j++)
            {
                /* Send ID(first element of vector data) */
                data.Value()->push_back(static_cast<uint8_t>(i + j));
            }
            /* Send data */
            VectorDataEventSkeleton->Data.Send(std::move(data).Value());
            std::this_thread::sleep_for(std::chrono::milliseconds(interval_msec));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        INFO_PRINTF("App1: Sending Done\n");
        /* We are currently in Send Done State */
        OpStateNotifierSkeleton->SendState.store(OpState::SendDone, std::memory_order_release);
    }

    void ReceiveHandler(void)
    {
        auto result = VectorDataEventProxy->Data.GetNewSamples(
            [&](ara::com::SamplePtr<Data_t const> sampleptr) {
                uint8_t id = sampleptr->at(0);

                INFO_PRINTF("App1: Receiving Data ID: %x, Data Size: %u\n", id, sampleptr->size());
                for (uint64_t i = 0; i < sampleptr->size(); i++)
                {
                    ASSERT_EQ(sampleptr->at(i), static_cast<uint8_t>(RecvDataCnt + i));
                }
                RecvDataCnt++;
            },
            1);
    }

    std::unique_ptr<OpStateNotifierSkeletonImpl> OpStateNotifierSkeleton{nullptr};
    std::unique_ptr<Skeleton_t> VectorDataEventSkeleton{nullptr};
    std::unique_ptr<Proxy_t> VectorDataEventProxy{nullptr};

    const uint64_t NumberOfSend = 10;
    uint8_t RecvDataCnt         = 0;

private:
    const uint32_t ProxyFindTime = 20;
    const uint64_t SubscribeSize = 1;
};

std::unique_ptr<App1EventHandler<it_short_interval::skeleton::VectorDataEventTCPSkeleton,
                                 it_short_interval::proxy::VectorDataEventTCPProxy,
                                 VectorData_t>>
    TCPEHandler{nullptr};

std::unique_ptr<App1EventHandler<it_short_interval::skeleton::VectorDataEventUDPSkeleton,
                                 it_short_interval::proxy::VectorDataEventUDPProxy,
                                 VectorData_t>>
    UDPEHandler{nullptr};

class BT_ShortInterval : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        TCPEHandler = std::make_unique<App1EventHandler<it_short_interval::skeleton::VectorDataEventTCPSkeleton,
                                                        it_short_interval::proxy::VectorDataEventTCPProxy,
                                                        VectorData_t>>("1", "2", "3");

        UDPEHandler = std::make_unique<App1EventHandler<it_short_interval::skeleton::VectorDataEventUDPSkeleton,
                                                        it_short_interval::proxy::VectorDataEventUDPProxy,
                                                        VectorData_t>>("10", "11", "4");
    }

    static void TearDownTestSuite()
    {
        TCPEHandler.reset(nullptr);
        UDPEHandler.reset(nullptr);
    }

    void SetUp() override
    {
    }
    void TearDown() override
    {
    }
};

/// @addtogroup BT_ShortInterval_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: TCP 1byte data can be sent properly without delay and that data can be received.**
///
/// **Expected Result:**
///     1. It is correct that the data received from App2 is the same as the data sent by App1.
/// @endverbatim
TEST_F(BT_ShortInterval, EVENT_TCP_1B)
{
    TCPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Idle, std::memory_order_release);

    const uint64_t size = 1;
    INFO_PRINTF("App1: TCP Test of SIZE(%d) is started\n", size);
    TCPEHandler->SendEvent(size);

    /* Wait for App2 data */
    TCPEHandler->waitForRecvState(OpState::SendDone);

    /* We are currently in Done State */
    TCPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Done, std::memory_order_release);

    ASSERT_EQ(TCPEHandler->RecvDataCnt, TCPEHandler->NumberOfSend);
}

/// @addtogroup BT_ShortInterval_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: TCP 8Kbyte Data can be sent properly without delay and that data can be received.**
///
/// **Expected Result:**
///     1. It is correct that the data received from App2 is the same as the data sent by App1.
/// @endverbatim
TEST_F(BT_ShortInterval, EVENT_TCP_8KB)
{
    TCPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Idle, std::memory_order_release);

    const uint64_t size = 8192;
    INFO_PRINTF("App1: TCP Test of SIZE(%d) is started\n", size);
    TCPEHandler->SendEvent(size);

    /* Wait for App2 data */
    TCPEHandler->waitForRecvState(OpState::SendDone);

    /* We are currently in Done State */
    TCPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Done, std::memory_order_release);

    ASSERT_EQ(TCPEHandler->RecvDataCnt, TCPEHandler->NumberOfSend);
}

/// @addtogroup BT_ShortInterval_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UDP 1byte data can be sent properly without delay and that data can be received.**
///
/// **Expected Result:**
///     1. It is correct that the data received from App2 is the same as the data sent by App1.
/// @endverbatim
TEST_F(BT_ShortInterval, EVENT_UDP_1B)
{
    UDPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Idle, std::memory_order_release);

    const uint64_t size = 1;
    INFO_PRINTF("App1: UDP Test of SIZE(%d) is started\n", size);
    UDPEHandler->SendEvent(size);

    /* Wait for App2 data */
    UDPEHandler->waitForRecvState(OpState::SendDone);

    /* We are currently in Done State */
    UDPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Done, std::memory_order_release);

    ASSERT_EQ(UDPEHandler->RecvDataCnt, UDPEHandler->NumberOfSend);
}

/// @addtogroup BT_ShortInterval_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UDP 8KByte data can be sent properly without delay and that data can be received.**
///
/// **Expected Result:**
///     1. It is correct that the data received from App2 is the same as the data sent by App1.
/// @endverbatim
TEST_F(BT_ShortInterval, EVENT_UDP_8KB)
{
    UDPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Idle, std::memory_order_release);

    const uint64_t size = 8192;
    INFO_PRINTF("App1: UDP Test of SIZE(%d) is started\n", size);
    UDPEHandler->SendEvent(size);

    /* Wait for App2 data */
    UDPEHandler->waitForRecvState(OpState::SendDone);

    /* We are currently in Done State */
    UDPEHandler->OpStateNotifierSkeleton->SendState.store(OpState::Done, std::memory_order_release);

    ASSERT_EQ(UDPEHandler->RecvDataCnt, UDPEHandler->NumberOfSend);
}

void usage(void)
{
    /* Usage of this App */
    INFO_PRINTF("%s [OPTIONS]...\n"
                "\t[OPTIONS]\n"
                "\t\t '-i' uint64_t: Set interval for sending data\n");
    return;
}

int main(int argc, char** argv)
{
    log_init();
    ara::Runtime::GetInstance(MQ_APP_NAME);

    int opt;
    /* Initiaize Test env(consume gtest related options) */
    testing::InitGoogleTest(&argc, argv);

    while ((opt = getopt(argc, argv, "i:")) != -1)
    {
        switch (opt)
        {
        case 'i':
        {
            /* Set interval (Not mandatory)*/
            interval_msec = atoi(optarg);
            INFO_PRINTF("Set interval as %u msec\n", interval_msec);
            break;
        }
        default:
        {
            usage();
            exit(EXIT_FAILURE);
        }
        }
    }
    return RUN_ALL_TESTS();
}
