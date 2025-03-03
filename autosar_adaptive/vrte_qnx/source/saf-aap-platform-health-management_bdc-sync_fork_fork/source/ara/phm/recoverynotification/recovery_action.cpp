//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
/// \copyright (c) 2017-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include "ara/phm/recovery_action.h"

#include <ara/core/core_error_domain.h>

#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"

namespace ara
{
namespace phm
{

/* RULECHECKER_comment(0, 7, check_unique_ptr_construction, "recoveryActionImplPtr uses unique pointer\
   as default move constructor is deleted", true_no_defect) */
RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false) :
    resourcePtr(std::make_unique<ara::core::pmr::thread_safe_memory_resource>(kDefaultMemoryResourceSize)),
    allocator(resourcePtr.get()),
    recoveryActionImplPtr(std::make_unique<RecoveryActionImpl>(this, instance, allocator)),
    isRecoveryHandlerServiceOffered(false)
{
}

/* RULECHECKER_comment(0, 7, check_unique_ptr_construction, "recoveryActionImplPtr uses unique pointer\
   as default move constructor is deleted", true_no_defect) */
RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance,
                               std::size_t memory_resource_size) noexcept(false) :
    resourcePtr(std::make_unique<ara::core::pmr::thread_safe_memory_resource>(memory_resource_size)),
    allocator(resourcePtr.get()),
    recoveryActionImplPtr(std::make_unique<RecoveryActionImpl>(this, instance, allocator)),
    isRecoveryHandlerServiceOffered(false)
{
}

RecoveryAction::RecoveryAction(RecoveryAction&& ra) noexcept(true) :
    resourcePtr(std::move(ra.resourcePtr)),
    allocator(std::move(ra.allocator)),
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
        this->resourcePtr.reset();
        this->isRecoveryHandlerServiceOffered = false;

        this->recoveryActionImplPtr = std::move(ra.recoveryActionImplPtr);
        this->resourcePtr = std::move(ra.resourcePtr);
        this->allocator = std::move(ra.allocator);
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
    ara::core::Result<void> resultOfOffer{};

    if (recoveryActionImplPtr)
    {
        resultOfOffer = recoveryActionImplPtr->offerRecoveryHandlerService();
        if (resultOfOffer.HasValue())
        {
            isRecoveryHandlerServiceOffered = true;
        }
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
    return ara::core::Result<ara::phm::GlobalSupervisionStatus>::FromError(ara::phm::PhmErrc::kServiceNotAvailable);
}

}  // namespace phm
}  // namespace ara
