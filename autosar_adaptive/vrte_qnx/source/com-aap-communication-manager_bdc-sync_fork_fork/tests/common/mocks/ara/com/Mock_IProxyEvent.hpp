//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      Mock_IProxyEvent.hpp
/// @brief     Declaration/Definition of Mock_IProxyEvent
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_IPROXY_EVENT_HPP
#define ARA_COM_TESTING_MOCK_IPROXY_EVENT_HPP

#include "ara/com/IProxyEvent.hpp"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
template<typename SampleType_T>
class Mock_IProxyEvent : public IProxyEvent<SampleType_T>
{
public:
    using SampleType    = SampleType_T;
    using SamplePointer = SamplePtr<const SampleType>;
    using typename IProxyEvent<SampleType>::GetSampleReturnCode;
    MOCK_METHOD0_T(init, void());
    MOCK_METHOD0_T(deinit, void());
    MOCK_CONST_METHOD0_T(GetSubscriptionState, SubscriptionState());
    MOCK_METHOD1_T(Subscribe, ara::core::Result<void>(size_t maxSampleCount));
    MOCK_METHOD0_T(Unsubscribe, void());
    MOCK_METHOD1_T(SetSubscriptionStateChangeHandler, ara::core::Result<void>(SubscriptionStateChangeHandler handler));
    MOCK_METHOD0_T(UnsetSubscriptionStateChangeHandler, void());
    MOCK_METHOD1_T(SetReceiveHandler, ara::core::Result<void>(EventReceiveHandler handler));
    MOCK_METHOD0_T(UnsetReceiveHandler, ara::core::Result<void>());
    MOCK_CONST_METHOD0_T(GetFreeSampleCount, size_t());
    MOCK_CONST_METHOD0_T(GetE2EStateMachineState, e2e::SMState());
    MOCK_METHOD1_T(GetSample, ara::core::Result<SamplePointer, GetSampleReturnCode>(bool isFirstCalls));
    MOCK_METHOD(bool, isGrantDenied, (), (const));
};

} // namespace testing
} // namespace com
} // namespace ara

#endif // ARA_COM_TESTING_MOCK_IPROXY_EVENT_HPP
