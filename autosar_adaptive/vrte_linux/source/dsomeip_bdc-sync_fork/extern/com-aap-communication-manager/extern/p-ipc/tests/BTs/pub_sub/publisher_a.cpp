#include "common.hpp"
#include "pipc/network/Listener.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

class T_PubSub_Publisher_a : public testing::Test
{
public:
    T_PubSub_Publisher_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();
        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        Barrier.wait();
    }

    ~T_PubSub_Publisher_a()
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
    rte::App<pub_sub::Publisher<DATA_CONTAINER>> publisher{TopicA};
};

TEST_F(T_PubSub_Publisher_a, Subscribe_Send_Receive)
{
    std::cout << "Transport is set up and reachable" << std::endl;
    // Wait until the subscribers are successfully subscribed before sending data
    Barrier.wait();

    // Send something and quit
    std::cout << "proc_a: Publishing data" << std::endl;
    DATA_CONTAINER valTx{42};
    publisher.send(valTx);
    publisher.send({43});
}
