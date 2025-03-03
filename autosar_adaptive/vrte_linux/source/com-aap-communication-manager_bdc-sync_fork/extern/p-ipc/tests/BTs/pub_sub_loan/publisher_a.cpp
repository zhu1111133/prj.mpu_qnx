#include "common.hpp"
#define private public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

class pub_sub_loan_IT_publisher_a : public testing::Test
{
public:
    pub_sub_loan_IT_publisher_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();
        EXPECT_EQ(publisher.getTransportLayer().getSrcPort(), PublisherPort);
        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        Barrier.wait();
    }

    ~pub_sub_loan_IT_publisher_a()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_b;
    network::Listener<transport::MsgDispatcher> listener_a_b{socket_a_b, dispatcher};
    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_c;
    network::Listener<transport::MsgDispatcher> listener_a_c{socket_a_c, dispatcher};

    // The publisher
    rte::App<pub_sub::LoanPublisher<DATA_CONTAINER>> publisher{TopicA};
};

TEST_F(pub_sub_loan_IT_publisher_a, Subscribe_Send_Receive)
{
    std::cout << "Transport is set up and reachable" << std::endl;
    // Wait until the subscribers are successfully subscribed before sending data
    Barrier.wait();

    // Send something and quit
    std::cout << "proc_a: Publishing data" << std::endl;
    for (size_t i = 0; i < N_MSGS; i++)
    {
        publisher.send({i});
    }

    std::cout << "proc_a: Waiting for all restitutions" << std::endl;
    do
    {
    } while (!publisher.samplePool_.freeList_.full());
}
