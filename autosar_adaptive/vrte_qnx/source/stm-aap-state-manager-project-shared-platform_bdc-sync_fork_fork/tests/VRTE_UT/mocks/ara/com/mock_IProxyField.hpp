//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      mock_IProxyField.hpp
/// @brief     Declaration/Definition of mock_IProxyField
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_TESTING_MOCK_IPROXY_FIELD_HPP
#define ARA_COM_TESTING_MOCK_IPROXY_FIELD_HPP

#include "ara/com/IProxyField.hpp"

#include "gmock/gmock.h"

namespace ara
{
namespace com
{
namespace testing
{
template <typename FieldType_T> class mock_IProxyField : public IProxyField<FieldType_T>
{
public:
    using FieldType     = FieldType_T;
    using SamplePointer = SamplePtr<const FieldType>;
    using typename IProxyEvent<FieldType>::GetSampleReturnCode;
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
    MOCK_METHOD1_T(GetNewSamples, ara::core::Result<std::size_t>(std::function<void(SamplePointer)>));
    MOCK_METHOD0_T(Get, ara::core::Future<FieldType>());
    MOCK_METHOD1_T(Set, ara::core::Future<FieldType>(const FieldType& value));
};

}  // namespace testing
}  // namespace com
}  // namespace ara

#endif  // ARA_COM_TESTING_MOCK_IPROXY_FIELD_HPP
