//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Common.hpp"

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/pub_sub/PublisherBase.hpp"
#undef private
#undef protected
#include "pipc/protocol/Layer.hpp"
#include "pipc/pub_sub/SubscriberMsg.hpp"
#include "pipc/session/UserMsg.hpp"

// Test helpers
#include "Matchers.hpp"
#include "Messages.hpp"

#include <functional>
#include <gtest/gtest.h>
#include <iostream>

using namespace network;
using namespace protocol;
using namespace pub_sub;
using namespace pub_sub::internal;
using namespace transport;
using namespace ::testing;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{

/// @defgroup CT_PublisherBase_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PublisherBase_CT
///     :id: TS_CT_PublisherBase
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_interface, test_equi_class
///
///      **Test Design**
///
///         This component test verify the PublisherBase's methods for offering services, subscription
///         verification of two subscribers at the same time and to test the number of active subscriptions before and
///         after subscribers become inactive.
///
///     **Test techniques rationale:**
///         - **equivalence classes method** is applicable, because we are testing function to disable sockets for two different clients.
///         - **interface method** is applicable because we are checking the functions of the pub_sub components.
///         - **boundary testing method** is not applicable, no boundary testing in scope of this CT.
///         - **requirement based method** is not applicable, no requirements traced here, they are tested in COM.
///
///     **Extended Test Method Rational**
///         - inline pipc::ReturnCode pipc::rte::Provider<64UL, pipc::protocol::DefaultLayer, pipc::pub_sub::PublisherPtmpLayer<>>::startOffer()
///             - equivalence class testing method: not applicable, we are testing startOffer() method for a single publisher and with the same return value(ReturnCode::kOk).
///             - interface testing: is applicable, testing the function in which publisher start to offer services.
///
///         - inline void pipc::rte::Provider<64UL, pipc::protocol::DefaultLayer, pipc::pub_sub::PublisherPtmpLayer<>>::stopOffer()
///             - equivalence class testing method: not applicable, we test the function of stopping the offer of services only once.
///             - interface testing: is applicable, testing the function in which publisher start to offer services.
///
///         - inline virtual void pipc::rte::Provider<64UL, pipc::protocol::DefaultLayer, pipc::pub_sub::PublisherPtmpLayer<>>::onSocketOffline(pipc::rte::IApp::Socket &socket) override
///             - equivalence class testing method: is applicable, because we disable two sockets for two different clients.
///             - interface testing: is applicable, testing the function for deactivating the sockets.
///
///         .. doxygengroup:: CT_PublisherBase_Test_Cases
///             :project: PIPC
/// @endverbatim

class PublisherBase_CT : public ::testing::Test
{
public:
    PublisherBase_CT()
    {
        // Register manually, as PublisherBase doesn't initiate registration upon construction
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(PublisherPort));
        publisher.endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(PublisherPort);
        EXPECT_EQ(publisher.endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().state_,
                  LayerState::kBusy);
        publisher.runtime_.registerProvider(publisher);
        EXPECT_EQ(publisher.endpoint_.getSessionLayer().state_, protocol::LayerState::kIdle);
        EXPECT_EQ(publisher.startOffer(), ReturnCode::kOk);
        EXPECT_EQ(publisher.endpoint_.getSessionLayer().state_, protocol::LayerState::kValid);
    }

    ~PublisherBase_CT()
    {
        publisher.doUnregistration();
    }

    /** @brief Two sockets with 2 endpoints each. */
    Socket socket0;
    Socket socket1;

    /**
     * @brief Unit under Test.
     *
     * @todo
     * Mock the runtime to add EXPECT_CALLs.
     */
    PublisherBase<> publisher{MyProviderId};

    static constexpr Port SubscriberPort0 = 0;
    static constexpr Port SubscriberPort1 = 1;
    static constexpr Port PublisherPort   = 1;
};

/// @addtogroup CT_PublisherBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic function tests for offering**
///
/// **Test Steps**
///
///  #. Check if publisher start offering the service
///  #. Check if publisher change state in Valid after offering the service
///  #. Publisher stop offering the service
///  #. Check if publisher change state in Idle after stop offering the service
///
/// **Expected Result**
///
///  After stop offering the service publisher will have Idle status
///
/// @endverbatim

TEST_F(PublisherBase_CT, Offer)
{
    ASSERT_EQ(publisher.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(publisher.endpoint_.getSessionLayer().state_, protocol::LayerState::kValid);
    publisher.stopOffer();
    EXPECT_EQ(publisher.endpoint_.getSessionLayer().state_, protocol::LayerState::kIdle);
}

/// @addtogroup CT_PublisherBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic function tests for subscription**
///
/// **Test Steps**
///
///  #. Connect two subscribers
///  #. Check the connection for subscribers
///  #. Subscribe 2 subscribers to publisher
///  #. Check active subscribers
///
/// **Expected Result**
///
/// Both subscribers are subscribed to publisher
///
/// @endverbatim

TEST_F(PublisherBase_CT, Subscription)
{
    // Connect two subscribers
    // TODO: Match two connect ACK messages
    EXPECT_CALL(socket0, trySend_).Times(2);
    ASSERT_EQ(publisher.endpoint_.receive(ConnectionRequestMsg(PublisherPort, SubscriberPort0, MyProviderId), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.receive(ConnectionRequestMsg(PublisherPort, SubscriberPort1, MyProviderId), socket0),
              ReturnCode::kOk);

    // Now subscribe them
    // TODO: Match two subscribe ACK messages
    EXPECT_CALL(socket0, trySend_).Times(2);
    ASSERT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 0);
    ASSERT_EQ(publisher.endpoint_.receive(SubscriptionRequestMsg(PublisherPort, SubscriberPort0, 0), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 1);
    ASSERT_EQ(publisher.endpoint_.receive(SubscriptionRequestMsg(PublisherPort, SubscriberPort1, 1), socket0),
              ReturnCode::kOk);
    ASSERT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 3);
}

/// @addtogroup CT_PublisherBase_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic function tests for notify socket offline.**
///
/// **Test Steps**
///
///  #. Connect and subscribe 2 subscribers to a publisher
///  #. Check active subscribers before calling notify offline
///  #. Set socket0 to unavailable
///  #. Check if Subscriber 0 that uses the socket0 is deactivated
///  #. Set socket1 to unavailable
///  #. Check if Subscriber 1 that uses the socket1 is deactivated
///
/// **Expected Result**
///
///  Both Subscriber 0 and Subscriber 1 are deactivated after socket0 and socket1 are unavailable
///
/// @endverbatim

TEST_F(PublisherBase_CT, OnSocketOffline)
{
    ConnectThenSubscribe(publisher, socket0, SubscriberPort0, 0);
    ConnectThenSubscribe(publisher, socket1, SubscriberPort1, 1);

    // Check active subscribers before calling notify offline
    EXPECT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 0b11);
    EXPECT_CALL(socket0, getName).WillRepeatedly(Return(pipc::utils::StringView{""}));

    publisher.onSocketOffline(socket0);
    // Subscriber 0 should be deactivated
    EXPECT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 0b10);
    EXPECT_CALL(socket1, getName).WillRepeatedly(Return(pipc::utils::StringView{""}));

    publisher.onSocketOffline(socket1);
    // Subscriber 1 should be deactivated
    EXPECT_EQ(publisher.endpoint_.getAppLayer().activeSubscribers_, 0b00);
}

} // namespace pub_sub_ct
} // namespace test
