//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/sm/triggerin_generic_skeleton.h
/// @brief     Mock implementation of TRiggerIn_Generic Service interface
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef TRIGGERIN_GENERIC_SKELETON_H_INCLUDED
#define TRIGGERIN_GENERIC_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/mocktypes.h"
#include "ara/core/result.h"
#include "bosch/vrte/sm/impl_type_genericstaterequesttype.h"
#include "bosch/vrte/sm/impl_type_requestedcomponentstatetype.h"
#include "bosch/vrte/sm/impl_type_requestedosmstatetype.h"
#include "bosch/vrte/sm/impl_type_requestedsubcomponenttype.h"

using ::testing::_;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace sm
{
namespace skeleton
{
namespace fields
{
using Trigger = ::testing::NiceMock<ara::com::testing::Mock_ISkeletonField<bosch::vrte::sm::GenericStateRequestType>>;

}  // namespace fields

using triggerinGenericSetHandler_t = std::function<ara::core::Future<bosch::vrte::sm::GenericStateRequestType>(
    bosch::vrte::sm::GenericStateRequestType)>;
class TriggerIn_GenericSkeletonMock
{

public:
    explicit TriggerIn_GenericSkeletonMock(
        const ara::com::InstanceIdentifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        ara::core::Result<void> result;

        EXPECT_CALL((*this).Trigger, Update(_))
            .Times(1)
            .WillOnce(Return(notifierReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                          static_cast<ara::core::optional_errc>(1U), 0))
                                                    : ara::core::Result<void>::FromValue()));

        EXPECT_CALL((*this).Trigger, RegisterSetHandler(_))
            .Times(1)
            .WillOnce(::testing::DoAll(
                [this](triggerinGenericSetHandler_t f_handler) { m_triggerinGenericSetHandler = f_handler; },
                Return(notifierReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                    static_cast<ara::core::optional_errc>(1U), 0))
                                              : ara::core::Result<void>::FromValue())));

        // We set expectations for some calls here by default. OfferService() and RegisterGetHandler()
        EXPECT_CALL(*this, OfferService())
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              static_cast<ara::core::optional_errc>(1U), 0))
                                                        : ara::core::Result<void>::FromValue()));
    };

    ~TriggerIn_GenericSkeletonMock()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::Trigger                     Trigger;
    static triggerinGenericSetHandler_t m_triggerinGenericSetHandler;  // pointer to store the registred get handler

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

    static struct NotifierReturn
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
    } notifierReturn;
};
using TriggerIn_GenericSkeleton = ::testing::NiceMock<TriggerIn_GenericSkeletonMock>;
}  // namespace skeleton
}  // namespace sm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGERIN_GENERIC_SKELETON_H_INCLUDED
