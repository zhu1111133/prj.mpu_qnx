/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/loan/Debitor.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanSubscriberBase.hpp"
#undef private
#undef protected
#include "DataContainer.hpp"
#include "MockFunctionWrapper.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace transport;
using namespace ::testing;
using namespace pub_sub;

static constexpr session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for a LoanSubscriberBase.
 */
class LoanSubscriberBase_UT : public ::testing::Test
{
public:
    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    LoanSubscriberBase loanSubscriberBase{MyProviderId, rte::StandaloneRuntime::GetInstance(), sizeof(size_t)};
};

/** @test Call to doRegistration. */
TEST_F(LoanSubscriberBase_UT, doRegistration)
{
    loanSubscriberBase.doRegistration();
}

/**
 * @test Check sendRestitution.
 */
TEST_F(LoanSubscriberBase_UT, SendRestitution)
{
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);

    EXPECT_CALL(socket, trySend_);
    loanSubscriberBase.sendRestitution(23);
}

/**
 * @test Calling receiveLoan with Debitor returning an invalid samplePtr.
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_nullSamplePtr)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/**
 * @test Calling receiveLoan with a "wrong" socket.
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_WrongSocket)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    network::Socket wrongSocket;
    loanSubscriberBase.receiveLoan(wrongSocket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/**
 * @test Calling receiveLoan while not subscribed.
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_NotSubscribed)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/**
 * @test Calling receiveLoan while subscription is pending.
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_SubscriptionPending)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);

    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscriptionPending;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillOnce(Return(&data));

    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should be empty
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kQueueEmpty);
}

/**
 * @test Calling receiveLoan with a "good case".
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Ok)
{
    loan::LoanedSamplePtr<const protocol::Placeholder> tmp;
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillRepeatedly(Return(&data));

    // Call one without a receiveHandler
    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should contain a msg
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kOk);

    // Now do the same with a receiveHandler
    MockFunctionWrapper<void()> eventReceiveHandler;
    loanSubscriberBase.registerEventReceivedCbk(eventReceiveHandler.AsStdFunction());
    EXPECT_CALL(eventReceiveHandler, Call);
    loanSubscriberBase.receiveLoan(socket, msg);
    // mailbox should contain a msg
    ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_pop(tmp), ReturnCode::kOk);
}

/**
 * @test Calling ReceiveLoan.
 *
 * @remark
 * No real test, just for covering the function call.
 */
TEST_F(LoanSubscriberBase_UT, ReceiveLoan)
{
    transport::Datagram<loan::LoanMsg> msg;
    pub_sub::LoanSubscriberBase::ReceiveLoan(loanSubscriberBase, socket, &msg);
}

/**
 * @test Calling receiveLoan while Mailbox queue is full.
 */
TEST_F(LoanSubscriberBase_UT, receiveLoan_Err_MailboxFull)
{
    transport::Datagram<loan::LoanMsg> msg;
    msg.payload() = 23;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), openSampleStorage);
    loanSubscriberBase.onProviderOnline(socket, 42);
    loanSubscriberBase.getAppLayer().subscriptionState_ = SubscriberPublicState::kSubscribed;
    utils::Placeholder data;
    EXPECT_CALL(loanSubscriberBase.getAppLayer().getDebitor(), getSamplePtr_).WillRepeatedly(Return(&data));

    // fill up the mailbox with messages
    for (uint8_t i = 0; i < PIPC_MAX_CONCURRENT_SUBSCRIBER_MSGS; i++)
    {
        loan::LoanedSamplePtr<const protocol::Placeholder> ptr;
        ASSERT_EQ(loanSubscriberBase.getAppLayer().getMailbox().try_push(std::move(ptr)), ReturnCode::kOk);
    }

    // Mailbox queue is full , a restitution should be sent
    EXPECT_CALL(socket, trySend_).Times(1);
    loanSubscriberBase.receiveLoan(socket, msg);
}

} // namespace pub_sub_ut
} // namespace test
