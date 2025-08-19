//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/upadtefg/triggerinout_stateupdatefg_skeleton.h
/// @brief     Mock implementation of TriggerInOut_StateUpdateFG Service interface
/// @copyright Denso Corporation 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGERINOUT_STATEUPDATEFG_SKELETON_H_INCLUDED
#define TRIGGERINOUT_STATEUPDATEFG_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/mocktypes.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_functiongroupstateresulttype.h"
#include "ara/sm/impl_type_functiongroupstatetype.h"

namespace ara
{
namespace sm
{
namespace updatefg
{
namespace skeleton
{
namespace fields
{

using Trigger  = ::testing::NiceMock<ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateType>>;
using Notifier = ::testing::NiceMock<ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateResultType>>;

}  // namespace fields

class TriggerInOut_StateUpdateFGSkeletonMock
{

public:
    explicit TriggerInOut_StateUpdateFGSkeletonMock(
        const ara::com::InstanceIdentifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
    };

    ~TriggerInOut_StateUpdateFGSkeletonMock(){};

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    /*fields*/
    fields::Notifier Notifier;
    fields::Trigger  Trigger;
};

using TriggerInOut_StateUpdateFgSkeleton = ::testing::NiceMock<TriggerInOut_StateUpdateFGSkeletonMock>;

}  // namespace skeleton
}  // namespace updatefg
}  // namespace sm
}  // namespace ara

#endif  // TRIGGERINOUT_STATEUPDATEFG_SKELETON_H_INCLUDED
