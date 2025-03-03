#include "pipc/pub_sub/Publisher.hpp"

#include "common.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"

class T_SD_Pub_Sub : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("Publisher_1");
    }
};

TEST_F(T_SD_Pub_Sub, Subscribe_Send_Receive)
{
    // The publisher
    sd::App<pub_sub::Publisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    while (!publisher.hasSubscribers())
    {
        usleep(100000);
    }

    std::cout << "Publisher_1 Sending data" << std::endl;
    DATA_CONTAINER valTx{42};
    publisher.send(valTx);
    publisher.send({43});

    endTestBarrier.wait();
}
