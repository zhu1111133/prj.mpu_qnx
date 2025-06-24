//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef ARA_PHM_MOCKRECOVERYACTION_HPP_INCLUDED
#define ARA_PHM_MOCKRECOVERYACTION_HPP_INCLUDED

#include "ara/phm/phm_error_domain.h"
#include "ara/phm/recovery_action.h"
#include "gmock/gmock.h"

namespace ara
{
namespace phm
{

/// @brief Stub for ara::phm::RecoveryActionImpl
class RecoveryActionImpl
{
public:
    RecoveryActionImpl() = default;

    ~RecoveryActionImpl() = default;
};

/// @brief Google Mock of ara::phm::RecoveryAction class
class MockRecoveryAction : public RecoveryAction
{
public:
    explicit MockRecoveryAction(const ara::core::InstanceSpecifier& instance) : RecoveryAction(instance){};

    MockRecoveryAction(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) :
        RecoveryAction(instance, memory_resource_size){};

    ~MockRecoveryAction() noexcept override = default;

    MockRecoveryAction(MockRecoveryAction&&) noexcept = default;

    MockRecoveryAction(const MockRecoveryAction&) = delete;

    MockRecoveryAction& operator=(const MockRecoveryAction&) = delete;

    MockRecoveryAction& operator=(MockRecoveryAction&&) noexcept = default;

    MOCK_METHOD2(RecoveryHandler,
                 void(const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision));

    MOCK_METHOD2(RecoveryHandlerAsync,
                 PmrFuture<bool>(const ara::exec::ExecutionErrorEvent& executionError, TypeOfSupervision supervision));

    MOCK_METHOD0(Offer, ara::core::Result<void>(void));

    MOCK_METHOD0(StopOffer, void(void));

    MOCK_CONST_METHOD0(GetGlobalSupervisionStatus, ara::core::Result<GlobalSupervisionStatus>(void));
};

/// @brief Pointer for MockRecoveryAction class, which can be set enable EXPECT_CALLs
static std::weak_ptr<MockRecoveryAction> s_mockRecoveryActionPtr;

/// @brief  Check if mock weak_ptr is set
/// @param [in] f_ptr   mock weak_ptr
/// @return             true if set otherwise false
bool isRecoveryActionMockNullptr(std::weak_ptr<MockRecoveryAction> f_ptr)
{
    return (f_ptr.lock() == nullptr);
}

RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false)
{
    static_cast<void>(instance);
}

RecoveryAction::RecoveryAction(const ara::core::InstanceSpecifier& instance,
                               std::size_t memory_resource_size) noexcept(false)
{
    static_cast<void>(instance);
    static_cast<void>(memory_resource_size);
}

RecoveryAction::RecoveryAction(RecoveryAction&& ra) noexcept :
    recoveryActionImplPtr(std::move(ra.recoveryActionImplPtr)),
    isRecoveryHandlerServiceOffered(ra.isRecoveryHandlerServiceOffered)
{
}

RecoveryAction& RecoveryAction::operator=(RecoveryAction&& ra) noexcept
{
    static_cast<void>(ra);
    return *this;
}

RecoveryAction::~RecoveryAction() noexcept
{
}

ara::core::Result<void> RecoveryAction::Offer() noexcept(true)
{
    if (isRecoveryActionMockNullptr(s_mockRecoveryActionPtr))
    {
        ara::core::Result<void> result;
        return result;
    }
    else
    {
        return s_mockRecoveryActionPtr.lock()->Offer();
    }
}

void RecoveryAction::StopOffer() noexcept(true)
{
    if (!isRecoveryActionMockNullptr(s_mockRecoveryActionPtr))
    {
        s_mockRecoveryActionPtr.lock()->StopOffer();
    }
}

ara::core::Result<GlobalSupervisionStatus> RecoveryAction::GetGlobalSupervisionStatus(void) const noexcept(true)
{
    if (isRecoveryActionMockNullptr(s_mockRecoveryActionPtr))
    {
        return ara::core::Result<ara::phm::GlobalSupervisionStatus>::FromError(ara::phm::PhmErrc::kServiceNotAvailable);
    }
    else
    {
        return s_mockRecoveryActionPtr.lock()->GetGlobalSupervisionStatus();
    }
}

void RecoveryAction::initRecoveryAction() noexcept(false)
{
}

}  // namespace phm
}  // namespace ara

#endif
