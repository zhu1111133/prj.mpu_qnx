/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_MOCK_LOAN_SUBSCRIBER_HPP
#define PIPC_PUB_SUB_MOCK_LOAN_SUBSCRIBER_HPP

// #include "mocks/pipc/loan/Mock_SamplePtr.hpp"
#include "mocks/pipc/sd/Mock_Runtime.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/loan/LoanedSamplePtr.hpp"
#include "pipc/pub_sub/LoanSubscriberPtpLayer.hpp"
#include "pipc/pub_sub/SubscriberPublicState.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Tags.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace pub_sub
{
namespace mock
{
template<typename T>
class Mock_LoanSubscriber
{
public:
    using SamplePtr        = pipc::loan::LoanedSamplePtr<T>;
    using EventReceivedCmd = utils::Command<void*, void(void*)>;

    Mock_LoanSubscriber() = default;

    Mock_LoanSubscriber(session::ProviderId, pipc::sd::mock::Mock_Runtime&)
    {
    }
    Mock_LoanSubscriber(session::ProviderId, pipc::sd::mock::Mock_Runtime&, size_t stride)
    {
    }

    MOCK_METHOD0(doRegistration, void());
    MOCK_METHOD0(doUnregistration, void());
    MOCK_METHOD1(tryReceive, bool(SamplePtr& ptr));
    MOCK_METHOD2(tryReceive, bool(SamplePtr& ptr, pipc::utils::NoLock));
    MOCK_METHOD0(subscribe, void());
    MOCK_METHOD0(unsubscribe, void());
    MOCK_CONST_METHOD0(getSubscriptionState, SubscriberPublicState());
    // MOCK_METHOD1(registerEventReceivedCbk, void(utils::Command<void*, void(void*)>));
    void registerEventReceivedCbk(EventReceivedCmd callback)
    {
        (void)callback;
    }
    MOCK_METHOD0(getMailboxMaxSize, size_t());
    MOCK_METHOD0_T(getAppLayer, LoanSubscriberPtpLayer&());
};
} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif
