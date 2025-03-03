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
#include <chrono>
#include <iostream>

using namespace std::chrono_literals;

// clang-format off
/// @defgroup BT_pub_sub_loan_maxSampleCount_publisher_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_pub_sub_loan_maxSampleCount_publisher_a
///     :id: TS_BT_pub_sub_loan_maxSampleCount_publisher_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     - ReturnCode LoanPublisher\::send(const DATA_CONTAINER\& msg)
///         - equivalence classes for values: applicable. The identified equivalence classes are:
///             - nullptr
///             - msg{}: empty msg
///             - msg{val_elements...}: val_elements which are elements of the DATA_CONTAINER representing valid values.
///             - msg{invalid_val_elements}: val_elements which are invalid.
///
///           The msg{} and msg{val_elements} equi classes are tested in this BT; All others are tested in LoanPublisher_UT or the LoanPublisher Parent classes UTs.
///         - equivalence classes for sequences: applicable. The identified equivalence classes are:
///             - sending of a message while not offering (failing) and offering (success)
///             - sending while an underlying layer (protocol stack) is invalid (failing) and valid (success).
///             - sending if
///                 - all subscriber have free slots
///                 - some subscribers have free slots
///                 - none of the subscribers have free slots
///
///           The first sequence is tested in this BT, the second in the LoanPublisher_UT or the LoanPublisher parent classes UTs. 
///           The third equi class "sending if" is the test goal of this BT. The situation that some subscribers have free slots is tested in this BT. The other two situations are tested in COM BT_SlowEventReceiver. 
///         - boundary testing: applicable. The reached upper boundary is the maxSampleCount passed as parameter of the publisherConfiguration. 
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: applicable. The send interface of the LoanPublisher is used according to its interface specification. 
///
///     - rte\::App\<pub_sub\::LoanPublisher\<DATA_CONTAINER\>\> publisher
///         - equivalence class testing: not applicable, applicable equi classes are described in LoanPublisher::send rationale. The test goal is to test the slow event receiver mechanism. Thus, the equivalence classes of the LoanPublisher class which do not belong to the send sequence are out of scope of this BT. The LoanPublisher is tested in the BTs pub_sub_loan and pub_sub_loan_check_memory.
///         - boundary testing: not applicable, applicable boundaries are described in LoanPublisher::send rationale. The test goal is to test the slow event receiver mechanism. Thus, the boundaries of the LoanPublisher class which do not belong to the send sequence are out of scope of this BT. The LoanPublisher is tested in the BTs pub_sub_loan and pub_sub_loan_check_memory.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the proper creation of the scenario of the test (by using various methods on the object)
///
///     .. doxygengroup:: BT_pub_sub_loan_maxSampleCount_publisher_a_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class BT_pub_sub_loan_maxSampleCount_publisher_a : public testing::Test
{
public:
    BT_pub_sub_loan_maxSampleCount_publisher_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();
        EXPECT_EQ(socket_a_d.create("sock_a_d"), ReturnCode::kOk);
        listener_a_d.start();
        EXPECT_EQ(socket_a_e.create("sock_a_e"), ReturnCode::kOk);
        listener_a_e.start();
        EXPECT_EQ(publisher.getTransportLayer().getSrcPort(), PublisherPort);
        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        Barrier.wait();
    }

    ~BT_pub_sub_loan_maxSampleCount_publisher_a()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
        listener_a_c.stop();
        listener_a_d.stop();
        listener_a_e.stop();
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
    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_d;
    network::Listener<transport::MsgDispatcher> listener_a_d{socket_a_d, dispatcher};
    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_e;
    network::Listener<transport::MsgDispatcher> listener_a_e{socket_a_e, dispatcher};

    // The publisher
    loan::ServerConfiguration publisherConfiguration{sizeof(DATA_CONTAINER), MAX_LOANS};
    rte::App<pub_sub::LoanPublisher<DATA_CONTAINER>> publisher{TopicA,
                                                               rte::StandaloneRuntime::GetInstance(),
                                                               publisherConfiguration};
};

/// @addtogroup BT_pub_sub_loan_maxSampleCount_publisher_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Publisher A sending events**
///
/// **Test Steps**
///     #. create sockets for subscribers and start listeners.
///     #. Wait for the subscription state change.
///     #. Send a number of messages N_MSGS then quit.
///
/// **Expected Result:**
///     Subscribers receive the message according to their maxSampleCount and speed.
///
/// @endverbatim
TEST_F(BT_pub_sub_loan_maxSampleCount_publisher_a, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";
    // Wait until the subscribers are successfully subscribed before sending data
    Barrier.wait();

    // Send something and quit

    for (size_t j = 0; j < N_MSGS; j++)
    {
        publisher.send({j});
        std::this_thread::sleep_for(1ms);
    }

    PIPC_LOG_DEBUG() << "proc_a: Waiting for all restitutions";
    do
    {
    } while (!publisher.samplePool_.freeList_.full());
}
