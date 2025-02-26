//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#ifndef MOCKRECOVERYPROXYWRAPPER_HPP_INCLUDED
#define MOCKRECOVERYPROXYWRAPPER_HPP_INCLUDED

#include "bosch/vrte/saf/recovery/RecoveryProxyWrapper.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

class MockRecoveryProxyWrapper
{
public:
    MOCK_METHOD(bool, initProxy, (const ara::core::String&), (noexcept(false)));
    MOCK_METHOD(bool, isProxyAvailable, (), (const, noexcept));
    MOCK_METHOD(ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>,
                recoveryHandlerWrapper, (const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo&), ());
};

static MockRecoveryProxyWrapper* s_mockRecoveryProxyWrapper_p = new MockRecoveryProxyWrapper;

RecoveryProxyWrapper::RecoveryProxyWrapper()
{
}

RecoveryProxyWrapper::~RecoveryProxyWrapper()
{
}

bool RecoveryProxyWrapper::initProxy(const ara::core::String& f_serviceInstanceSpecifierPath_r) noexcept(false)
{
    return s_mockRecoveryProxyWrapper_p->initProxy(f_serviceInstanceSpecifierPath_r);
}

bool RecoveryProxyWrapper::isProxyAvailable() const noexcept
{
    return s_mockRecoveryProxyWrapper_p->isProxyAvailable();
}

ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryProxyWrapper::recoveryHandlerWrapper(
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_errorInfo_r)
{
    return s_mockRecoveryProxyWrapper_p->recoveryHandlerWrapper(f_errorInfo_r);
}

void RecoveryProxyWrapper::updateProxy(
    const ara::com::ServiceHandleContainer<
        xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy::HandleType>&
    /*handleContainer*/,
    ara::com::FindServiceHandle /*comServiceHandle*/)
{
}

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
