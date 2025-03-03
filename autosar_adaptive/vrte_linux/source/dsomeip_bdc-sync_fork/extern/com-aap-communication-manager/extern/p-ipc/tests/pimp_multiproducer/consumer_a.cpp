#include "common.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;

class T_PimpMultiProducer_Consumer_a : public testing::Test
{
public:
    T_PimpMultiProducer_Consumer_a()
    {
        EXPECT_EQ(socketABC.create("socketABC"), ReturnCode::kOk);
        ConnectBarrier.wait();
    }

    ~T_PimpMultiProducer_Consumer_a()
    {
    }

    static const uint16_t NrOfCounters  = 30000;
    const uint16_t expectedCounterValue = 100;
    const uint32_t nrOfReceivedValues   = 3 * nrOfSendValues;

    pimp::Socket<sizeof(uint64_t), INT16_MAX + 1, true> socketABC;
    uint16_t counters[NrOfCounters]{0};
};

TEST_F(T_PimpMultiProducer_Consumer_a, ConsumeData)
{
    StartTestBarrier.wait();

    uint64_t acceptableFailureCount = 0;
    uint32_t i                      = 0;

    while (i != nrOfReceivedValues)
    {
        uint64_t recvValue = 0;
        auto recvReturn    = socketABC.tryReceive(recvValue);

        ASSERT_TRUE((recvReturn == ReturnCode::kOk) || (recvReturn == ReturnCode::kQueueEmpty));

        if (recvReturn == ReturnCode::kOk)
        {
            i++;
            counters[recvValue % NrOfCounters]++;
        }
        else
        {
            acceptableFailureCount++;
        }

        ASSERT_LT(acceptableFailureCount, UINT32_MAX);
    }

    for (uint16_t i = 0; i < NrOfCounters; i++)
    {
        EXPECT_EQ(counters[i], expectedCounterValue) << "Failure at i=" << i;
    }
}
