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
/// @file      tests/VRTE_UT/mocks/ara/sm/updateallowedservice_skeleton.h
/// @brief     Mock implementation of UpdateAllowedService skeleton
///            Service interface
/// @copyright DENSO Corporation 2018-2023
/// @author    PiNTeam
//
//=============================================================================

#ifndef UPDATEALLOWEDSERVICE_SKELETON_H_INCLUDED
#define UPDATEALLOWEDSERVICE_SKELETON_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.hpp"
#include "ara/com/types.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_updateallowedtype.h"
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
using UpdateAllowed = ::testing::NiceMock<ara::com::testing::mock_ISkeletonField<ara::sm::UpdateAllowedType>>;
} // namespace fields

using UpdateAllowedSetHandler_t = std::function<ara::core::Future<ara::sm::UpdateAllowedType>(ara::sm::UpdateAllowedType)>;

/// @brief Mock implementation of UpdateAllowedServiceSkeleton
class UpdateAllowedServiceSkeletonMock
{
public:
    explicit UpdateAllowedServiceSkeletonMock() = default;
    explicit UpdateAllowedServiceSkeletonMock(
        const ara::core::InstanceSpecifier& /*f_instance*/,
        ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        static_cast<void>(mode);
        ara::core::Result<void> result;
        
        EXPECT_CALL((*this).UpdateAllowed, Update(_))
            .Times(1)
            .WillOnce(Return(updateReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                          ara::core::CoreErrc::kInvalidArgument, 0))
                                                    : ara::core::Result<void>::FromValue()));

        EXPECT_CALL((*this).UpdateAllowed, RegisterSetHandler(_))
            .Times(1)
            .WillOnce(::testing::DoAll(
                [this](UpdateAllowedSetHandler_t f_handler) { m_updateAllowedGenericSetHandler = f_handler; },
                Return(updateReturn.isError ? ara::core::Result<void>::FromError(
                                                    ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))
                                              : ara::core::Result<void>::FromValue())));

        // We set expectations for some calls here by default. OfferService() and RegisterGetHandler()
        EXPECT_CALL(*this, OfferService())
            .Times(1)
            .WillOnce(Return(offerServiceReturn.isError ? ara::core::Result<void>::FromError(ara::core::MakeErrorCode(
                                                              ara::core::CoreErrc::kInvalidArgument, 0))
                                                        : ara::core::Result<void>::FromValue()));
    };

    ~UpdateAllowedServiceSkeletonMock()
    {
        offerServiceReturn.clearError();
    };

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::UpdateAllowed UpdateAllowed;
    static UpdateAllowedSetHandler_t m_updateAllowedGenericSetHandler;  // pointer to store the registred get handler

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

using UpdateAllowedServiceSkeleton = ::testing::NiceMock<UpdateAllowedServiceSkeletonMock>;

}  // namespace skeleton
}  // namespace sm
}  // namespace ara

#endif  // UPDATEALLOWEDSERVICE_SKELETON_H_INCLUDED