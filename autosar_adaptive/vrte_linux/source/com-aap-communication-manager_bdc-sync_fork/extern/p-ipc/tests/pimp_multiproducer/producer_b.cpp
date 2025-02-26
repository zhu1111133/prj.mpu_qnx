#include "common.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;

class T_PimpMultiProducer_Producer_b : public testing::Test
{
public:
    T_PimpMultiProducer_Producer_b()
    {
        ConnectBarrier.wait();
        EXPECT_EQ(socketABC.connect("socketABC"), ReturnCode::kOk);
    }

    ~T_PimpMultiProducer_Producer_b()
    {
    }

    pimp::Socket<sizeof(uint64_t), INT16_MAX + 1, true> socketABC;
};

TEST_F(T_PimpMultiProducer_Producer_b, ProduceData)
{
    StartTestBarrier.wait();

    uint64_t acceptableFailureCount = 0;
    uint64_t i                      = 0;

    while (i != nrOfSendValues)
    {
        auto sentReturn = socketABC.trySend(1000000 + i);
        ASSERT_TRUE((sentReturn == ReturnCode::kOk) || (sentReturn == ReturnCode::kQueueFull));

        if (sentReturn == ReturnCode::kOk)
        {
            i++;
        }
        else
        {
            acceptableFailureCount++;
        }

        ASSERT_LT(acceptableFailureCount, UINT32_MAX);
    }
}
