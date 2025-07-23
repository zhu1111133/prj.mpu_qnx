#define private public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private

#include "common.hpp"

#include "gtest/gtest.h"

using namespace pub_sub;

class T_SD_Pub_Sub_Loan : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9998);
        sd::Runtime::GetInstance("Publisher_1");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRoot();
    }
};

TEST_F(T_SD_Pub_Sub_Loan, Subscribe_Send_Receive)
{
    // The publisher
    sd::App<LoanPublisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    while (!publisher.hasSubscribers())
    {
        usleep(100000);
    }

    std::cout << "Publisher: Publishing data" << std::endl;
    for (size_t i = 0; i < N_MSGS; i++)
    {
        publisher.send({i});
    }

    std::cout << "Publisher: Waiting for all restitutions" << std::endl;
    do
    {
    } while (!publisher.samplePool_.freeList_.full());
}
