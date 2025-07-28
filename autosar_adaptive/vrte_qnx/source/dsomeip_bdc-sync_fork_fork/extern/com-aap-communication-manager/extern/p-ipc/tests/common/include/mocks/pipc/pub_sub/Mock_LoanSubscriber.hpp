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
    using EventReceivedCmd = utils::Command<void(utils::Placeholder&)>;

    Mock_LoanSubscriber() = default;

    Mock_LoanSubscriber(session::ProviderId, pipc::sd::mock::Mock_Runtime&)
    {
    }
    Mock_LoanSubscriber(session::ProviderId, pipc::sd::mock::Mock_Runtime&, size_t)
    {
    }

    // MOCK_METHOD0(doRegistration, void());
    MOCK_METHOD(void, doRegistration, ());
    MOCK_METHOD(void, doUnregistration, ());
    // MOCK_METHOD0(doUnregistration, void());
    // MOCK_METHOD1(tryReceive, bool(SamplePtr& ptr));
    MOCK_METHOD(bool, tryReceive, (SamplePtr&));
    // MOCK_METHOD2(tryReceive, bool(SamplePtr& ptr, pipc::utils::NoLock));
    MOCK_METHOD(bool, tryReceive, (SamplePtr&, pipc::utils::NoLock));
    MOCK_METHOD(void, subscribe, (size_t));
    MOCK_METHOD(void, unsubscribe, ());
    MOCK_METHOD(SubscriberPublicState, getSubscriptionState, (), (const));
    // MOCK_METHOD1(registerEventReceivedCbk, void(utils::Command<void(utils::Placeholder&)>));
    void registerEventReceivedCbk(EventReceivedCmd callback)
    {
        (void)callback;
    }
    MOCK_METHOD(size_t, getSubscriptionMaxSampleCount, (), (const));
    MOCK_METHOD(LoanSubscriberPtpLayer&, getAppLayer, ());
    MOCK_METHOD(bool, isGrantDenied, (), (const));
};
} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif
