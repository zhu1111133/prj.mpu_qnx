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
/// @file      tests/VRTE_UT/mocks/ara/sm/mock/mock_ctriggerinout.h
/// @brief     Mock implementation of TriggerInOut Service interface
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_CTRIGGERINOUT_H_INCLUDED
#define MOCK_CTRIGGERINOUT_H_INCLUDED

#include "ara/core/promise.h"

#include "ara/com/Mock_ISkeletonField.hpp"
#include "ara/com/mock_instanceidentifier.h"
#include "ara/core/result.h"
#include "ara/sm/impl_type_functiongroupstateresulttype.h"
#include "ara/sm/impl_type_functiongroupstatetype.h"

namespace ara
{
namespace sm
{
namespace mock
{
namespace skeleton
{
namespace fields
{
using Trigger  = ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateType>;
using Notifier = ara::com::testing::Mock_ISkeletonField<ara::sm::FunctionGroupStateResultType>;

}  // namespace fields

class CMockTriggerInOut
{

public:
    explicit CMockTriggerInOut(const ara::com::InstanceIdentifier& /*f_instance*/){};

    ~CMockTriggerInOut(){};

    //! empty methods functionalities are not tested
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    MOCK_METHOD0(StopOfferService, void());

    fields::Trigger  Trigger;
    fields::Notifier Notifier;
};
}  // namespace skeleton
}  // namespace mock

}  // namespace sm

}  // namespace ara

#endif  // MOCK_CTRIGGERINOUT_H_INCLUDED
