//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/sm/triggerout_statemachine_skeleton.h
/// @brief     Mock implementation of TriggerOut_StateMachine service interface
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef TRIGGEROUT_STATE_MACHINE_SKELETON_H_INCLUDED
#define TRIGGEROUT_STATE_MACHINE_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/mock_types.hpp"
#include "ara/core/result.h"
#include "ara/sm/impl_type_statemachinestatetype.h"

using ::testing::_;
using ::testing::Return;

namespace ara
{
namespace sm
{
namespace skeleton
{
namespace fields
{
using Notifier = ara::com::testing::mock_ISkeletonField<ara::sm::StateMachineStateType>;
}  // namespace fields

class TriggerOut_StateMachineSkeleton
{
public:
    explicit TriggerOut_StateMachineSkeleton(
        const ara::core::InstanceSpecifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);

        EXPECT_CALL(Notifier, Update(_))
            .WillRepeatedly(Return(offerServiceReturn.isError
                                       ? ara::core::Result<void>::FromError(
                                             ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))
                                       : ara::core::Result<void>::FromValue()));

        EXPECT_CALL(Notifier, RegisterGetHandler(_))
            .Times(1)
            .WillOnce(Return(registerGetHandlerReturn.isError
                                 ? ara::core::Result<void>::FromError(
                                       ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))
                                 : ara::core::Result<void>::FromValue()));

        EXPECT_CALL(*this, OfferService)
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              ara::core::CoreErrc::kInvalidArgument, 0))
                                                        : ara::core::Result<void>::FromValue()));

        EXPECT_CALL(*this, StopOfferService).Times(1);
    };

    virtual ~TriggerOut_StateMachineSkeleton()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::Notifier Notifier;

    static struct OfferServiceReturn
    {
        void clearError()
        {
            isError = false;
        }

        void setError()
        {
            isError = true;
        }

        bool isError{false};
    } offerServiceReturn;

    static struct RegisterGetHandlerReturn
    {
        void clearError()
        {
            isError = false;
        }

        void setError()
        {
            isError = true;
        }

        bool isError{false};
    } registerGetHandlerReturn;

    static struct UpdateReturn
    {
        void clearError()
        {
            isError = false;
        }

        void setError()
        {
            isError = true;
        }

        bool isError{false};
    } updateReturn;
};

}  // namespace skeleton
}  // namespace sm
}  // namespace ara

#endif  // TRIGGEROUT_STATE_MACHINE_SKELETON_H_INCLUDED
