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
/// @file      tests/VRTE_UT/mocks/ara/sm/triggerout_osmstate_skeleton.h
/// @brief     Mock implementation of TriggerOut_OsmStateSkeleton
///            Service interface
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGEROUT_OSMSTATE_SKELETON_H_INCLUDED
#define TRIGGEROUT_OSMSTATE_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/com/types.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_osmstatetype.h"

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
using Notifier = ara::com::testing::Mock_ISkeletonField<ara::sm::OsmStateType>;
}  // namespace fields

class TriggerOut_OsmStateSkeleton
{
public:
    explicit TriggerOut_OsmStateSkeleton(
        const ara::com::InstanceIdentifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        ara::core::Result<void> result;

        EXPECT_CALL(Notifier, Update(_))
            .Times(1)
            .WillOnce(Return(notifierReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                          static_cast<ara::core::optional_errc>(1U), 0))
                                                    : ara::core::Result<void>::FromValue()));
        EXPECT_CALL(Notifier, RegisterGetHandler(_))
            .Times(1)
            .WillOnce(testing::DoAll(testing::SaveArg<0>(&m_registeredGetHandler),
                                     Return(notifierReturn.isError
                                                ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                      static_cast<ara::core::optional_errc>(1U), 0))
                                                : ara::core::Result<void>::FromValue())));
        EXPECT_CALL(*this, OfferService)
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              static_cast<ara::core::optional_errc>(1U), 0))
                                                        : ara::core::Result<void>::FromValue()));
    };

    ~TriggerOut_OsmStateSkeleton()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::Notifier                                          Notifier;
    std::function<ara::core::Future<ara::sm::OsmStateType>()> m_registeredGetHandler;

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
}  // namespace skeleton
}  // namespace sm
}  // namespace ara

#endif  // TRIGGEROUT_OSMSTATE_SKELETON_H_INCLUDED
