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
/// @file      tests/VRTE_UT/mocks/ara/com/mock_eventsenderdecorator.h
/// @brief     Mock implementation of ara::com::EventSenderDecorator
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_EVENTSENDERDECORATOR_H_INCLUDED
#define MOCK_EVENTSENDERDECORATOR_H_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.hpp"
#include "ara/core/promise.hpp"
#include "mocktypes.h"

#include <functional>

namespace ara
{
namespace com
{
namespace mock
{
/// @brief: Mock implementation of ara::com::EventSenderDecorator
template <typename SampleType_T> class CMockEventSenderDecorator
{
public:
    MOCK_METHOD1_T(SetReceiveHandler, void(std::function<ara::core::Future<SampleType_T>()> handle));
    MOCK_METHOD1_T(Send, void(ara::com::SamplePtr<SampleType_T>&& data));
    MOCK_METHOD0_T(Allocate, ara::com::SamplePtr<SampleType_T> && ());
};
}  // namespace mock

}  // namespace com

}  // namespace ara

#endif  // MOCK_EVENTSENDERDECORATOR_H_INCLUDED
