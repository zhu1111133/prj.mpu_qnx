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
/// @file      tests/VRTE_UT/mocks/ara/com/mock_fieldreceiverdecorator.hpp
/// @brief     Mock implementation of ara::com::FieldReceiverDecorator
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_FIELDRECEIVERDECORATOR_HPP_INCLUDED
#define MOCK_FIELDRECEIVERDECORATOR_HPP_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.hpp"
#include "ara/core/promise.hpp"
#include "ara/core/result.h"
#include "mock_types.hpp"
#include <functional>
#include <memory>

namespace ara
{
namespace com
{
namespace mock
{
/// @brief: Mock implementation of ara::com::FieldReceiverDecorator
template <typename SampleType_T> class CMockFieldReceiverDecorator
{

public:
    MOCK_METHOD0_T(Get, ara::core::Future<SampleType_T>());
    MOCK_METHOD1_T(Set, ara::core::Future<SampleType_T>(SampleType_T));
    MOCK_METHOD1_T(Subscribe, ara::core::Result<void>(std::size_t));
    MOCK_METHOD1_T(GetNewSamples,
                   ara::core::Result<std::size_t>(std::function<void(ara::com::SamplePtr<SampleType_T const>)>));
    MOCK_METHOD1_T(SetReceiveHandler, ara::core::Result<void>(std::function<void(void)>));
    MOCK_METHOD0_T(Unsubscribe, void());
    MOCK_METHOD0_T(UnsetSubscriptionStateChangeHandler, void());
    MOCK_METHOD0_T(GetSubscriptionState, ara::com::SubscriptionState());
    MOCK_METHOD0_T(Update, bool());
};
}  // namespace mock
}  // namespace com
}  // namespace ara

#endif  // MOCK_FIELDRECEIVERDECORATOR_HPP_INCLUDED
