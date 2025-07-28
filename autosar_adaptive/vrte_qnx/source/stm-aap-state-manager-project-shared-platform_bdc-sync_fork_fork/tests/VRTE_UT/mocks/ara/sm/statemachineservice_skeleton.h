//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/statemachineservice_skeleton.h
/// @brief     Mock implementation of StateMachineService skeleton
///            Service interface
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef STATEMACHINESERVICE_SKELETON_H_INCLUDED
#define STATEMACHINESERVICE_SKELETON_H_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/mock_types.hpp"
#include "ara/common/mock_aracomskeletonbase.h"
#include "ara/core/promise.h"
#include "ara/core/result.h"
#include "ara/sm/statemachineservice_skeleton.h"
#include "ara/sm/statemachineservice_types.h"

using ::testing::_;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace skeleton
{

class Mock_StateMachineServiceSkeleton
{
public:
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());
    MOCK_METHOD1(RequestState, ara::core::Future<OutputRequestState>(const ara::sm::TransitionRequestType));
};

Mock_StateMachineServiceSkeleton* g_mockStateMachineServiceSkeleton = nullptr;
CREATE_MOCK_INSTANCE(Mock_StateMachineServiceSkeleton, g_mockStateMachineServiceSkeleton);

/// @brief Mock implementation of StateMachineServiceSkeleton
class StateMachineServiceSkeleton
{
public:
    explicit StateMachineServiceSkeleton(
        const ara::core::InstanceSpecifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
    };

    virtual ~StateMachineServiceSkeleton(){};

    ara::core::Result<void> OfferService()
    {
        return g_mockStateMachineServiceSkeleton->OfferService();
    }

    void StopOfferService()
    {
        g_mockStateMachineServiceSkeleton->StopOfferService();
    }

    virtual ara::core::Future<OutputRequestState> RequestState(const ara::sm::TransitionRequestType input0)
    {
        return g_mockStateMachineServiceSkeleton->RequestState(input0);
    }
};

}  // namespace skeleton
}  // namespace sm
}  // namespace ara

#endif  // STATEMACHINESERVICE_SKELETON_H_INCLUDED
