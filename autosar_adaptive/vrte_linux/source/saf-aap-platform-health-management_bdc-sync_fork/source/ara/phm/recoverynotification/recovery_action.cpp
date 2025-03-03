//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "ara/phm/recovery_action.h"

#include <ara/core/core_error_domain.h>

#include <utility>

#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"

namespace ara
{
namespace phm
{

/* RULECHECKER_comment(0, 7, check_unique_ptr_construction, "recoveryActionImplPtr uses unique pointer\
   as default move constructor is deleted", true_no_defect) */
RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false):
    recoveryActionImplPtr(std::make_unique<RecoveryActionImpl>(this, instance)), isRecoveryHandlerServiceOffered(false)
{
}

RecoveryAction::RecoveryAction(RecoveryAction&& ra) noexcept(true) :
    recoveryActionImplPtr(std::move(ra.recoveryActionImplPtr)),
    isRecoveryHandlerServiceOffered(ra.isRecoveryHandlerServiceOffered)
{
    this->recoveryActionImplPtr->updateRecoveryActionInstance(this);
    ra.isRecoveryHandlerServiceOffered = false;
}

RecoveryAction& RecoveryAction::operator=(RecoveryAction&& ra) noexcept(true)
{
    if (this != &ra)
    {
        this->recoveryActionImplPtr.reset();
        this->isRecoveryHandlerServiceOffered = false;

        this->recoveryActionImplPtr = std::move(ra.recoveryActionImplPtr);
        this->isRecoveryHandlerServiceOffered = ra.isRecoveryHandlerServiceOffered;
        this->recoveryActionImplPtr->updateRecoveryActionInstance(this);
        ra.isRecoveryHandlerServiceOffered = false;
    }

    return *this;
}

RecoveryAction::~RecoveryAction() noexcept(true)
{
    StopOffer();
}

ara::core::Result<void> RecoveryAction::Offer() noexcept(true)
{
    ara::core::Result<void> resultOfOffer;

    if (recoveryActionImplPtr)
    {
        resultOfOffer = recoveryActionImplPtr->offerRecoveryHandlerService();
        isRecoveryHandlerServiceOffered = true;
    }
    else
    {
        resultOfOffer.EmplaceError(ara::phm::PhmErrc::kOfferFailed);
    }

    return resultOfOffer;
}

void RecoveryAction::StopOffer() noexcept(true)
{
    if (isRecoveryHandlerServiceOffered)
    {
        recoveryActionImplPtr->stopOfferRecoveryHandlerService();
        isRecoveryHandlerServiceOffered = false;
    }
}

ara::core::Result<GlobalSupervisionStatus> RecoveryAction::GetGlobalSupervisionStatus() const noexcept(true)
{
    ara::core::Result<ara::phm::GlobalSupervisionStatus> resultOfGetGlobalSupervisionStatus(
        ara::phm::GlobalSupervisionStatus::kOK);

    if (recoveryActionImplPtr)
    {
        resultOfGetGlobalSupervisionStatus = static_cast<ara::core::Result<ara::phm::GlobalSupervisionStatus>>(
            recoveryActionImplPtr->getGlobalSupervisionStatus());
    }
    else
    {
        resultOfGetGlobalSupervisionStatus.EmplaceError(ara::phm::PhmErrc::kServiceNotAvailable);
    }

    return resultOfGetGlobalSupervisionStatus;
}

}  // namespace phm
}  // namespace ara
