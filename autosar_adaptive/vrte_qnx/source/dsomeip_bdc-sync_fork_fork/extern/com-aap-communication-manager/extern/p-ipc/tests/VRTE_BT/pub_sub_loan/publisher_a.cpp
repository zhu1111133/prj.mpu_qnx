//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#define private public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <iostream>

// clang-format off
/// @defgroup Pub_sub_loan_IT_publisher_a_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Pub_sub_loan_IT_publisher_a
///     :id: TS_BT_Pub_sub_loan_IT_publisher_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - ReturnCode pipc::pub_sub::LoanPublisher::send(const T& value)
///         - equivalence classes testing: applicable, sending of different values (0 to 5) to two different clients (that have different configurations), as such, only partition that is in scope of this BT is *valid values are sent*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *send* is a public function of the class LoanPublisher and it is used here
///
///     - network::Socket / transport::Msg_Dispatcher / network::Listener classes and methods
///         - equivalence class testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///         - boundary testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///         - requirement based testing: not applicable, as the classes are not tested in this BT.
///         - interface testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, Listener_UT, MsgDispatcher_UT).
///
///     .. doxygengroup:: Pub_sub_loan_IT_publisher_a_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on
class Pub_sub_loan_IT_publisher_a : public testing::Test
{
public:
    Pub_sub_loan_IT_publisher_a()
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

    ~Pub_sub_loan_IT_publisher_a()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
        listener_a_c.stop();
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
    loan::ServerConfiguration publisherConfiguration{sizeof(DATA_CONTAINER), MAX_LOANS};
    rte::App<pub_sub::LoanPublisher<DATA_CONTAINER>> publisher{TopicA,
                                                               rte::StandaloneRuntime::GetInstance(),
                                                               publisherConfiguration};
};

/// @addtogroup Pub_sub_loan_IT_publisher_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test subscribe and send/receive data**
///
/// **Test Steps**
///     #. Provider registers
///     #. Subscriber registers
///     #. Provider starts offering
///     #. Subscriber receives a providerOnlineNotification and sends connection request
///     #. Provider processes the connection request
///     #. Subscriber sends subscription indication
///     #. Provider sends subscription acknowledgement
///     #. Connection is established and the publisher can send data that is received at the subscriber side
///     #. Wait for all restitutions before shutting down
///
/// **Expected Result:**
///     Clients are able to subscribe to the publisher and the sender is able to receive the data
///     that was sent from the publisher
/// @endverbatim
TEST_F(Pub_sub_loan_IT_publisher_a, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";
    // Wait until the subscribers are successfully subscribed before sending data
    Barrier.wait();

    // Send something and quit
    PIPC_LOG_DEBUG() << "proc_a: Publishing data";
    for (size_t i = 0; i < N_MSGS; i++)
    {
        publisher.send({i});
    }

    PIPC_LOG_DEBUG() << "proc_a: Waiting for all restitutions";
    do
    {
    } while (!publisher.samplePool_.freeList_.full());
}
