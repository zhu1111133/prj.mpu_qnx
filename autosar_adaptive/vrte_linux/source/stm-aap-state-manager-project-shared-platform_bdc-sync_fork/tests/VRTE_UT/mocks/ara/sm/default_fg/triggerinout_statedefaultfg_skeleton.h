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
/// @file      tests/VRTE_UT/mocks/ara/sm/default_fg/triggerinout_statedefaultfg_skeleton.h
/// @brief     Mock implementation of TriggerInOut_StateDefaultFG Service interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGERINOUT_STATEDEFAULTFG_SKELETON_H_INCLUDED
#define TRIGGERINOUT_STATEDEFAULTFG_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/types.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_functiongroupstateresulttype.h"
#include "ara/sm/impl_type_functiongroupstatetype.h"

namespace ara
{
namespace sm
{
namespace default_fg
{
namespace skeleton
{
namespace fields
{
using Trigger  = ::testing::NiceMock<ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateType>>;
using Notifier = ::testing::NiceMock<ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateResultType>>;

}  // namespace fields

class TriggerInOut_StateDefaultFGSkeletonMock
{

public:
    explicit TriggerInOut_StateDefaultFGSkeletonMock(
        const ara::com::InstanceIdentifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
    };

    ~TriggerInOut_StateDefaultFGSkeletonMock(){};

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::Trigger  Trigger;
    fields::Notifier Notifier;
};
using TriggerInOut_StateDefaultFGSkeleton = ::testing::NiceMock<TriggerInOut_StateDefaultFGSkeletonMock>;
}  // namespace skeleton
}  // namespace default_fg
}  // namespace sm
}  // namespace ara

#endif  // TRIGGERINOUT_STATEDEFAULTFG_SKELETON_H_INCLUDED
