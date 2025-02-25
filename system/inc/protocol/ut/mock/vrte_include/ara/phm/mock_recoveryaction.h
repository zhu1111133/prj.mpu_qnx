//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/phm/mock_recoveryaction.h
/// @brief     Mock and stub for PHM Recovery Action
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_RECOVERYACTION_H_INCLUDED
#define MOCK_RECOVERYACTION_H_INCLUDED

#include "ara/phm/recovery_action.h"
#include "gmock/gmock.h"

#include "mock_base.h"

namespace ara
{
namespace phm
{

class RecoveryActionImpl
{
public:
    RecoveryActionImpl()  = default;
    ~RecoveryActionImpl() = default;
};

class MockRecoveryAction
{
public:
    MOCK_CONST_METHOD0(Offer, ara::core::Result<void>());
    MOCK_CONST_METHOD0(StopOffer, void());
    MOCK_CONST_METHOD0(GetGlobalSupervisionStatus, ara::core::Result<GlobalSupervisionStatus>());
};

MockRecoveryAction* mockRecoveryAction = nullptr;

ara::core::Result<void> RecoveryAction::Offer(void)
{
    if (mockRecoveryAction)
    {
        return mockRecoveryAction->Offer();
    }
    return ara::core::Result<void>();
}

void RecoveryAction::StopOffer(void)
{
    if (mockRecoveryAction)
    {
        mockRecoveryAction->StopOffer();
    }
}
ara::core::Result<GlobalSupervisionStatus> RecoveryAction::GetGlobalSupervisionStatus() const
{
    if (mockRecoveryAction)
    {
        return mockRecoveryAction->GetGlobalSupervisionStatus();
    }
    return ara::core::Result<GlobalSupervisionStatus>(GlobalSupervisionStatus());
}

CREATE_MOCK_INSTANCE(MockRecoveryAction, mockRecoveryAction);

}  // namespace phm
}  // namespace ara

#endif  // MOCK_RECOVERYACTION_H_INCLUDED
