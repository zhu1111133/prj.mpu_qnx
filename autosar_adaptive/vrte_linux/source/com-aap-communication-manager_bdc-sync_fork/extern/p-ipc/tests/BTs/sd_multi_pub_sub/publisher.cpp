#define private public
#define protected public
#include "pipc/pub_sub/Publisher.hpp"
#undef protected
#undef private

#include "common.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"

class T_SD_Multi_Pub_Sub : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("Publisher_1");
    }
};

TEST_F(T_SD_Multi_Pub_Sub, Subscribe_Send_Receive)
{
    // The publisher
    sd::App<pub_sub::Publisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    // wait for 5 subscribers
    while (publisher.getAppLayer().activeSubscribers_ != 0b11111)
    {
        std::cout << publisher.getAppLayer().activeSubscribers_ << std::endl;
        usleep(100000);
    }

    std::cout << "Publisher_1 Sending data" << std::endl;
    DATA_CONTAINER valTx{42};
    publisher.send(valTx);
    publisher.send({43});

    endTestBarrier.wait();
}
