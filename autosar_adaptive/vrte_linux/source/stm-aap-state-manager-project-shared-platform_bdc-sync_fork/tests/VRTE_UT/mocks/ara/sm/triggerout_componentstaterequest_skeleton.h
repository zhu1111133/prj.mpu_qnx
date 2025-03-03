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
/// @file      tests/VRTE_UT/mocks/ara/sm/triggerout_componentstaterequest_skeleton.h
/// @brief     Mock implementation of TriggerOut_ComponentStateRequest
///            Service interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGEROUT_COMPONENTSTATEREQUEST_SKELETON_H_INCLUDED
#define TRIGGEROUT_COMPONENTSTATEREQUEST_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/mocktypes.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_componentstaterequesttype.h"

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
using ComponentStateRequest = ara::com::testing::Mock_ISkeletonField<ara::sm::ComponentStateRequestType>;
}  // namespace fields

class TriggerOut_ComponentStateRequestSkeleton
{
public:
    explicit TriggerOut_ComponentStateRequestSkeleton(
        const ara::com::InstanceIdentifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        EXPECT_CALL(ComponentStateRequest, Update(_))
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              static_cast<ara::core::optional_errc>(1U), 0))
                                                        : ara::core::Result<void>::FromValue()));
        EXPECT_CALL(ComponentStateRequest, RegisterGetHandler(_))
            .Times(1)
            .WillOnce(Return(registerGetHandlerReturn.isError
                                 ? ara::core::Result<void>::FromError(
                                       ara::core::MakeErrorCode(static_cast<ara::core::optional_errc>(1U), 0))
                                 : ara::core::Result<void>::FromValue()));
        EXPECT_CALL(*this, OfferService)
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              static_cast<ara::core::optional_errc>(1U), 0))
                                                        : ara::core::Result<void>::FromValue()));
    };

    ~TriggerOut_ComponentStateRequestSkeleton()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::ComponentStateRequest ComponentStateRequest;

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

#endif  // TRIGGEROUT_COMPONENTSTATEREQUEST_SKELETON_H_INCLUDED
