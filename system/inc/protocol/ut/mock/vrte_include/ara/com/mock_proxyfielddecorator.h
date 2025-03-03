//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/com/mock_fieldreceiverdecorator.h
/// @brief     Mock implementation of ara::com::FieldReceiverDecorator
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_FIELDRECEIVERDECORATOR_H_INCLUDED
#define MOCK_FIELDRECEIVERDECORATOR_H_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.hpp"
#include "ara/core/result.h"
#include "ara/nm/networkstatetype.h"
#include "mocktypes.h"

namespace ara
{
namespace com
{
namespace mock
{
/// @brief: Mock implementation of ara::com::FieldReceiverDecorator
template <typename SampleType_T> class CMockProxyFieldDecorator
{

public:
    MOCK_METHOD1_T(Set, ara::core::Future<SampleType_T>(ara::nm::NetworkStateType));
    MOCK_METHOD0_T(Get, ara::core::Future<SampleType_T>());
    MOCK_METHOD1_T(Subscribe, ara::core::Result<void>(std::size_t));
    MOCK_METHOD0_T(Unsubscribe, void());
    MOCK_METHOD0_T(GetSubscriptionState, ara::com::SubscriptionState());
    MOCK_METHOD1_T(GetNewSamples,
                   ara::core::Result<std::size_t>(std::function<void(ara::com::SamplePtr<SampleType_T const>)>));
    MOCK_METHOD1_T(SetReceiveHandler, void(std::function<void(void)>));
};
}  // namespace mock
}  // namespace com
}  // namespace ara

#endif  // MOCK_FIELDRECEIVERDECORATOR_H_INCLUDED
