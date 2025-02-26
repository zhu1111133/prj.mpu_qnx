//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Common includes for this test
#include "Common.hpp"
#include "pipc/Config.hpp"

#include <cstdint>

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#undef protected
#include "pipc/utils/Optional.hpp"

using namespace loan;

static ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ct
{

/// @defgroup CT_LoanPublisher_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LoanPublisher_CT
///     :id: TS_CT_LoanPublisher
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_interface, test_equi_class
///
///      **Test Design**
///        This component test verifies the initialization of LoanPublisher with different constructors with or
///        without specifying the number of sample slots. Additionally, it tests the LoanPublisher's methods of offering services and
///        sending loan messages.
///
///     **Test techniques rationale:**
///         - **equivalence classes method** is applicable because we use different values for number of active loan messages for Publisher.
///         - **interface method** is applicable because we are checking the functions of the pub_sub components.
///         - **boundary testing method** is not applicable, no boundary testing in scope of this CT.
///         - **requirement based method** is not applicable, no requirements traced here, they are tested in COM.
///
///     **Extended Test Method Rational**
///         - constexpr SamplePtr allocate()
///             - equivalence class testing method: not applicable, allocated chunks are the same size.
///             - interface testing: is applicable, tested method to allocate loans messages for publisher
///
///         - ReturnCode startOffer()
///             - equivalence class testing method: not applicable, we are testing startOffer() method for a single publisher and with the same return value(ReturnCode::kOk).
///             - interface testing: is applicable, tested method for the publisher to start offering services.
///
///         - inline ReturnCode send(const T& value)
///             - equivalence class testing method: not applicable, publisher send only one data to subscriber, no tested partitions founded.
///             - interface testing: is applicable, the tested methods are to verify the sending of messages from the publisher to the subscribers.
///
///         - inline void receiveRestitution(Socket& socket, transport::Datagram<RestituteMsg>& msg)
///             - equivalence class testing method: not applicable, the publisher receives the restitution of loan messages from the subscriber only once, no tested partitions founded
///             - interface testing: is applicable, tested methods are to check restitution of loan messages from subscribers
///
///         - inline bool hasSubscribers()
///             - equivalence class testing method: not applicable, function to test if publisher has active subscribers is tested only in one case.
///             - interface testing: is applicable, tested methods are to check if publisher has active subscribers.
///        
///         - size_t pipc::loan::Creditor::getActiveLoans()
///             - equivalence class testing method: is applicable. Equivalence classes:
///                 - publisher has 0 active loan messages
///                 - publisher has 1 active loan message
///
///             - interface testing: is applicable, the tested methods are check how many loaned messages are active for the publisher.
///
///         .. doxygengroup:: CT_LoanPublisher_Test_Cases
///             :project: PIPC
/// @endverbatim
class LoanPublisher_CT : public ::testing::Test
{
public:
    LoanPublisher_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(PublisherPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(PublisherPort));
        publisher.emplace(MyProviderId);
    }

    /** @brief One socket to the subscriber. */
    Socket socket0;

    /**
     * @brief Unit under test.
     *
     * Needs to be in the test, as we need to add the EXPECT_CALLs for the MsgDispatcher first.
     * We can change this if we have optional...
     */
    utils::Optional<rte::App<LoanPublisher<size_t>>> publisher;

    static constexpr Port PublisherPort  = 10;
    static constexpr Port SubscriberPort = 11;
};

/// @addtogroup CT_LoanPublisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proper initialization for publisher**
///
/// **Test Steps**
///
///  #. Check if construction with a standalone runtime lead to immediate idle state
///  #. Check if the allocation work immediately
///  #. Check if the publisher starts offering
///  #. Check if state of publisher session will be in Valid state
///
/// **Expected Result**
///
///  #. Publisher starts to offer service
///  #. Publisher has session layer will in valid state
///
/// @endverbatim

TEST_F(LoanPublisher_CT, Initialization)
{
    // Construction with a standalone runtime shall lead to immediate idle state
    EXPECT_EQ(publisher->getSessionLayer().state_, protocol::LayerState::kIdle);

    // Allocation shall also work immediately
    ASSERT_TRUE(publisher->allocate());

    // Starting to offer shall change the state accordingly
    ASSERT_EQ(publisher->startOffer(), ReturnCode::kOk);
    EXPECT_EQ(publisher->getSessionLayer().state_, protocol::LayerState::kValid);
}

/// @addtogroup CT_LoanPublisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the publisher's active loan messages before and after restitution**
///
/// **Test Steps**
///
///  #. A publisher start offer
///  #. Connect and subscribe to publisher
///  #. Check if publisher has active subscribers
///  #. Check if the publisher will send a loan message to subscriber
///  #. Check if publisher will have one active loan message
///  #. Publisher receive a restitution of loan message from subscriber
///  #. Check if Publisher does not have active loan messages
///
/// **Expected Result**
///
///  Publisher does not have active loan messages
///
/// @endverbatim

TEST_F(LoanPublisher_CT, SubscribeThenSend)
{
    publisher->startOffer();

    // Connect & subscribe
    ConnectThenSubscribe(*publisher, socket0, SubscriberPort, 0);
    publisher->endpoint_.getEndpointEntries()[0]
        .getEndpoint()
        .getLayer<static_cast<size_t>(LayerType::kApp)>()
        .maxSampleCount()
        .set(1UL);
    ASSERT_TRUE(publisher->hasSubscribers());

    // Now publish something and capture the loan message to send it back
    Datagram<LoanMsg> loanMsg;
    EXPECT_CALL(socket0, trySend_(_)).WillOnce(WithArg<0>(Invoke([&](const void* msg) {
        const Datagram<LoanMsg>* tmp = reinterpret_cast<const Datagram<LoanMsg>*>(msg);
        loanMsg                      = *tmp;
        static_cast<void>(msg);
        return ReturnCode::kOk;
    })));
    publisher->send(42);
    ASSERT_EQ(publisher->getAppLayer().getCreditor().getActiveLoans(), 1);

    // Now send the restitution
    publisher->receiveRestitution(socket0, loanMsg);
    ASSERT_EQ(publisher->getAppLayer().getCreditor().getActiveLoans(), 0);
}

/// @addtogroup CT_LoanPublisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test constructor with explicit stride and explicit number of sample slots**
///
/// **Test Steps**
///
///  #. Construct a new LoanPublisher object using a constructor with size per element equal with 4 Byte and number of sample slots equal with 10
///  #. Check if the stride for loanPublisher is adjusted to be 8 Byte
///  #. Check if loanPublisher sampleSlots is setted accordingly with constructor configuration
///  #. Check if loanPublisher loanSlots setted accordingly with constructor configuration (equal with 10)
///
/// **Expected Result**
///  Check if loanPublisher is setted accordingly with constructor configuration, stride value is 8 Byte and number of
///  sample slots equal with 10
///
///
/// @endverbatim

TEST_F(LoanPublisher_CT, constructorSampleConfig)
{
    loan::ServerConfiguration publisherConfig{sizeof(uint32_t), 10U};
    pub_sub::LoanPublisher<uint32_t, 1U, 12U> loanPublisher{MyProviderId,
                                                            rte::StandaloneRuntime::GetInstance(),
                                                            publisherConfig};
    // The stride shall be adjusted to be a multiple of 64Bit == 8 Byte. The uint32_t is 4 Byte, thus the expected
    // stride_ value is 8 Byte.
    ASSERT_EQ(loanPublisher.samplePool_.stride_, alignof(uint64_t));
    ASSERT_EQ(loanPublisher.samplePool_.sampleSlots_, publisherConfig.sampleSlots);
    ASSERT_EQ(loanPublisher.getAppLayer().getCreditor().loanSlots_, 10U);
}

} // namespace pub_sub_ct
} // namespace test
