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
#include "pipc/field/LoanPublisher.hpp"
#undef private
#include "pipc/network/Listener.hpp"
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"
#include <chrono>
#include <iostream>

using namespace std::chrono_literals;

// clang-format off
/// @defgroup BT_field_loan_publisher_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_field_loan_publisher_a
///     :id: TS_BT_field_loan_publisher_a
///     :status: accepted
///     :tests: SB_EXE_PIPC_DAEMON, SB_LIB_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///     - ReturnCode field::LoanPublisher::send(const DATA_CONTAINER& msg)
///         - equivalence classes for values: applicable. The identified equivalence classes are:
///             - nullptr
///             - msg{}: empty msg
///             - msg{val_elements...}: val_elements which are elements of the DATA_CONTAINER representing valid values.
///             - msg{invalid_val_elements}: val_elements which are invalid.
///
///            The msg{} and msg{val_elements} equi classes are tested in this BT; All others are tested in LoanPublisher_UT or the LoanPublisher Parent classes UTs.
///            The sequence above is tested in this BT.
///
///         - interface testing: applicable. The send interface of the LoanPublisher is used according to its interface specification.
/// 
///     - rte::App<pub_sub::LoanPublisher<DATA_CONTAINER>> publisher
///         - equivalence class testing: not applicable, applicable equi classes are described in LoanPublisher::send rationale. The test goal is to test the slow event receiver mechanism. Thus, the equivalence classes of the LoanPublisher class which do not belong to the send sequence are out of scope of this BT. The LoanPublisher is tested in the BTs pub_sub_loan and pub_sub_loan_check_memory.
///         - boundary testing: not applicable, applicable boundaries are described in LoanPublisher::send rationale. The test goal is to test the slow event receiver mechanism. Thus, the boundaries of the LoanPublisher class which do not belong to the send sequence are out of scope of this BT. The LoanPublisher is tested in the BTs pub_sub_loan and pub_sub_loan_check_memory.
///         - requirements testing: not applicable, no requirements defined for PUB-SUB in PIPC. Requirements affecting the sending of Events (COM) affect PUB-SUB (PIPC). The requirements are tested in COM.
///         - interface testing: it is applicable, however not being directly tested; it rather contributes to the proper creation of the scenario of the test (by using various methods on the object)
///
///     .. doxygengroup:: BT_field_loan_publisher_a_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class BT_field_loan_publisher_a : public testing::Test
{
public:
    BT_field_loan_publisher_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();
        EXPECT_EQ(publisher.getTransportLayer().getSrcPort(), PublisherPort);

        // call send once to initialize the field. CurrentLoanId is set to the initial value 42.
        publisher.send({42});

        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        Barrier.wait();
    }

    ~BT_field_loan_publisher_a()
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
    rte::App<field::LoanPublisher<DATA_CONTAINER>> publisher{TopicA};
};

// clang-format off
/// @addtogroup BT_field_loan_publisher_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Wait to receive all subscribe requests and send back the subscribe ACKs. Wait for the restitution of the messages.**
///
/// **Test Steps**
///
///  #. Wait until all subscribers are successfully subscribed.
///  #. Send the data (the loans) through the publisher. Send exactly N_MSGS samples (see Test Design to understand how this is configured).
///  #. Wait for all restitutions to be done (list should be full).
///
/// **Expected Result**
///
///  Samples are sent successfully to the subscribers and the pool of the publisher is full
///  at the end of the test.
///
/// @endverbatim
// clang-format on
TEST_F(BT_field_loan_publisher_a, Subscribe_Send_Receive)
{
    PIPC_LOG_DEBUG() << "Transport is set up and reachable";
    // Wait until the subscribers are successfully subscribed before sending data
    Barrier.wait();

    // Send something and quit
    PIPC_LOG_DEBUG() << "proc_a: Publishing data";
    for (size_t i = 0; i < N_MSGS; i++)
    {
        PIPC_LOG_DEBUG() << publisher.samplePool_.size();
        publisher.send({i});
    }
    PIPC_LOG_DEBUG() << "proc_a: Waiting for all restitutions";
    do
    {
        // The field holds always the last loan to be able to send it to potential new subscribers. Thus, it is always
        // at least one sample allocated in the samplePool_. That means, checking until !freeList_.full() does not work here.
    } while (publisher.samplePool_.freeList_.size() != (PIPC_MAX_CONCURRENT_PUBLISHER_MSGS - 1));
}
