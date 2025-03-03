//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKRECOVERYACTIONIMPL_HPP_INCLUDED
#define MOCKRECOVERYACTIONIMPL_HPP_INCLUDED

#include "MockFunctionGroup.hpp"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "gmock/gmock.h"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"

namespace ara
{
namespace phm
{

/// @brief Flag to set in case RecoveryAction class destructor is called
bool isRecoveryActionDestructorVirtual{false};
/// @brief Test wrapper class for ara::phm::RecoveryAction, to provide a dummy implementation of the
/// RecoveryHandler method
class RecoveryActionTestWrapper : public RecoveryAction
{
public:
    explicit RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance) :
        ara::phm::RecoveryAction(instance)
    {
        isRecoveryActionDestructorVirtual = false;
    }

    RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) :
        ara::phm::RecoveryAction(instance, memory_resource_size)
    {
        isRecoveryActionDestructorVirtual = false;
    }

    ~RecoveryActionTestWrapper()
    {
        isRecoveryActionDestructorVirtual = true;
    }

    RecoveryActionTestWrapper(const RecoveryActionTestWrapper&) = delete;
    RecoveryActionTestWrapper(RecoveryActionTestWrapper&&) noexcept = default;
    RecoveryActionTestWrapper& operator=(const RecoveryActionTestWrapper&) & = delete;
    RecoveryActionTestWrapper& operator=(RecoveryActionTestWrapper&&) & noexcept = default;

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override
    {
        static_cast<void>(executionError);
        static_cast<void>(supervision);
    }
};

class MockRecoveryActionImpl : public RecoveryActionImpl
{
public:
    MockRecoveryActionImpl(RecoveryAction* f_recoveryActionInstance_p, const ara::core::InstanceSpecifier& f_instance_r,
                           const ara::core::pmr::polymorphic_allocator<bool>& f_allocator_r) noexcept(false) :
        RecoveryActionImpl(f_recoveryActionInstance_p, f_instance_r, f_allocator_r)

    {
    }

    ~MockRecoveryActionImpl() noexcept(true) override = default;

    MOCK_METHOD1(RecoveryHandlerWrapper,
                 ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>(
                     const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo));

    MOCK_METHOD0(offerRecoveryHandlerService, ara::core::Result<void>(void));

    MOCK_METHOD0(stopOfferRecoveryHandlerService, void(void));

    MOCK_METHOD1(updateRecoveryActionInstance, void(RecoveryAction* f_newRecoveryActionInstance_p));
};

ara::core::StringView s_mockServiceInstanceSpecifierPath(
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortAction");

ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value()};

RecoveryActionTestWrapper* s_mockRecoveryActionInstance_p{
    new RecoveryActionTestWrapper(s_mockServiceInstanceSpecifier)};

ara::core::pmr::polymorphic_allocator<bool> s_allocator;

MockRecoveryActionImpl* s_mockRecoveryActionImpl_p{
    new MockRecoveryActionImpl(s_mockRecoveryActionInstance_p, s_mockServiceInstanceSpecifier, s_allocator)};

bool s_RecoveryActionImplConstructorThrows{false};

RecoveryActionImpl::RecoveryActionImpl(
    RecoveryAction* f_recoveryActionInstance_p, const ara::core::InstanceSpecifier& f_instance_r,
    const ara::core::pmr::polymorphic_allocator<bool>& f_allocator_r) noexcept(false) :
    xaap::vrte::saf::recovery::supervision::skeleton::RecoveryActionSkeleton(f_instance_r),
    recoveryActionInstance_p(f_recoveryActionInstance_p),
    allocatorImpl(f_allocator_r)
{
    static_cast<void>(f_recoveryActionInstance_p);
    static_cast<void>(f_instance_r);
    static_cast<void>(f_allocator_r);

    if (s_RecoveryActionImplConstructorThrows)
    {
        throw std::runtime_error("");
    }
}

ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryActionImpl::RecoveryHandlerWrapper(
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo) noexcept(false)
{
    return s_mockRecoveryActionImpl_p->RecoveryHandlerWrapper(f_supervisionErrorInfo);
}

ara::core::Result<void> RecoveryActionImpl::offerRecoveryHandlerService() noexcept(true)
{
    return s_mockRecoveryActionImpl_p->offerRecoveryHandlerService();
}

void RecoveryActionImpl::stopOfferRecoveryHandlerService() noexcept(true)
{
    s_mockRecoveryActionImpl_p->stopOfferRecoveryHandlerService();
}

void RecoveryActionImpl::updateRecoveryActionInstance(RecoveryAction* f_newRecoveryActionInstance_p) noexcept(true)
{
    s_mockRecoveryActionImpl_p->updateRecoveryActionInstance(f_newRecoveryActionInstance_p);
}

}  // namespace phm
}  // namespace ara

#endif
