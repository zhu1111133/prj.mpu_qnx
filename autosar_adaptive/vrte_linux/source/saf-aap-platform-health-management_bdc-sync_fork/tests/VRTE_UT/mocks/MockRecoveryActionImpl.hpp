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

#ifndef MOCKRECOVERYACTIONIMPL_HPP_INCLUDED
#define MOCKRECOVERYACTIONIMPL_HPP_INCLUDED

#include "MockFunctionGroup.hpp"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"
#include "gmock/gmock.h"

using namespace bosch::vrte::saf;

namespace ara
{
namespace phm
{

/// @brief Test wrapper class for ara::phm::RecoveryAction, to provide a dummy implementation of the
/// RecoveryHandler method
class RecoveryActionTestWrapper : public RecoveryAction
{
public:
    explicit RecoveryActionTestWrapper(const ara::core::InstanceSpecifier& instance) :
        ara::phm::RecoveryAction(instance)
    {
    }

    ~RecoveryActionTestWrapper() override = default;

    RecoveryActionTestWrapper(const RecoveryActionTestWrapper&) = delete;
    RecoveryActionTestWrapper(RecoveryActionTestWrapper&&) noexcept = default;
    RecoveryActionTestWrapper& operator=(const RecoveryActionTestWrapper&) & = delete;
    RecoveryActionTestWrapper& operator=(RecoveryActionTestWrapper&&) & noexcept = default;

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;
};

void RecoveryActionTestWrapper::RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                                ara::phm::TypeOfSupervision supervision)
{
    static_cast<void>(executionError);
    static_cast<void>(supervision);
}

class MockRecoveryActionImpl : public RecoveryActionImpl
{
public:
    MockRecoveryActionImpl(RecoveryAction* f_recoveryActionInstance_p,
                           const ara::core::InstanceSpecifier& f_instance_r) noexcept(true);

    ~MockRecoveryActionImpl() noexcept(true) override = default;

    MOCK_METHOD1(RecoveryHandlerWrapper, ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper>(
                                             const recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo));

    MOCK_CONST_METHOD0(getGlobalSupervisionStatus, ara::phm::GlobalSupervisionStatus(void));

    MOCK_METHOD0(offerRecoveryHandlerService, ara::core::Result<void>(void));

    MOCK_METHOD0(stopOfferRecoveryHandlerService, void(void));

    MOCK_METHOD1(updateRecoveryActionInstance, void(RecoveryAction* f_newRecoveryActionInstance_p));

    MOCK_CONST_METHOD1(createExecutionErrorEvent,
                       std::unique_ptr<ara::exec::ExecutionErrorEvent>(
                           const recovery::supervision::SupervisionErrorInfo& f_supervisionErrorInfo_r));
};

MockRecoveryActionImpl::MockRecoveryActionImpl(RecoveryAction* f_recoveryActionInstance_p,
                                               const ara::core::InstanceSpecifier& f_instance_r) noexcept(true) :
    RecoveryActionImpl(f_recoveryActionInstance_p, f_instance_r)

{
}

ara::core::StringView s_mockServiceInstanceSpecifierPath(
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortAction");

ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier{
    ara::core::InstanceSpecifier::Create(s_mockServiceInstanceSpecifierPath).Value()};

RecoveryActionTestWrapper* s_mockRecoveryActionInstance_p{
    new RecoveryActionTestWrapper(s_mockServiceInstanceSpecifier)};

MockRecoveryActionImpl* s_mockRecoveryActionImpl_p{
    new MockRecoveryActionImpl(s_mockRecoveryActionInstance_p, s_mockServiceInstanceSpecifier)};

RecoveryActionImpl::RecoveryActionImpl(RecoveryAction* f_recoveryActionInstance_p,
                                       const ara::core::InstanceSpecifier& f_instance_r) noexcept(true) :
    recovery::supervision::skeleton::RecoveryActionSkeleton(f_instance_r.ToString()),
    recoveryActionInstance_p(f_recoveryActionInstance_p) 
{
    static_cast<void>(f_recoveryActionInstance_p);
    static_cast<void>(f_instance_r);
}

ara::core::Future<recovery::supervision::OutputRecoveryHandlerWrapper> RecoveryActionImpl::RecoveryHandlerWrapper(
    const recovery::supervision::SupervisionErrorInfo f_supervisionErrorInfo) noexcept(false)
{
    return s_mockRecoveryActionImpl_p->RecoveryHandlerWrapper(f_supervisionErrorInfo);
}

ara::phm::GlobalSupervisionStatus RecoveryActionImpl::getGlobalSupervisionStatus(void) const noexcept(true)
{
    return s_mockRecoveryActionImpl_p->getGlobalSupervisionStatus();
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

std::unique_ptr<ara::exec::ExecutionErrorEvent> RecoveryActionImpl::createExecutionErrorEvent(
    const recovery::supervision::SupervisionErrorInfo& f_supervisionErrorInfo_r)
{
    return s_mockRecoveryActionImpl_p->createExecutionErrorEvent(f_supervisionErrorInfo_r);
}

}  // namespace phm
}  // namespace ara

#endif
