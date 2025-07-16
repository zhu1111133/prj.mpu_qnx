//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

namespace xaap
{
namespace vrte
{
namespace saf
{
namespace recovery
{
namespace supervision
{
namespace proxy
{

MockRecoveryActionProxy::MockRecoveryActionProxy(const HandleType& f_handle) : RecoveryActionProxy(f_handle)
{
}

bool s_mockNoValueServiceHandleContainer = false;
bool s_mockEmptyServiceHandleContainer = false;

ara::core::StringView s_mockServiceInstancePath{
    "StmPublisherExe/RootSwComp_0/SwCompPrototype_0/"
    "StmAdaptiveApp/PPortActionRedAlert"};
RecoveryActionProxy::HandleType s_mockServiceInstanceIdentifier(s_mockServiceInstancePath);
MockRecoveryActionProxy::HandleType s_mockHandleType(s_mockServiceInstanceIdentifier);
MockRecoveryActionProxy* s_mockRecoveryActionProxy_p{new MockRecoveryActionProxy(s_mockHandleType)};

ara::core::Optional<ara::com::FindServiceHandler<RecoveryActionProxy::HandleType>>
    RecoveryActionProxy::findServiceHandler{};
bool RecoveryActionProxy::isSearchingForServiceInstances{false};

RecoveryActionProxy::RecoveryActionProxy(const HandleType& f_handle)
{
    (void)f_handle;
}

ara::core::Future<OutputRecoveryHandlerWrapper> RecoveryActionProxy::RecoveryHandlerWrapper(
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo f_input)
{
    return s_mockRecoveryActionProxy_p->RecoveryHandlerWrapper(f_input);
}

ara::core::Result<ara::com::FindServiceHandle> RecoveryActionProxy::StartFindService(
    ara::com::FindServiceHandler<RecoveryActionProxy::HandleType> handler, const ara::core::InstanceSpecifier& instance)
{
    findServiceHandler = handler;
    if (s_mockNoValueServiceHandleContainer)
    {
        return ara::core::Result<ara::com::FindServiceHandle>::FromError(ara::core::CoreErrc::kInvalidArgument);
    }
    else
    {
        ara::com::ServiceHandleContainer<RecoveryActionProxy::HandleType> handleContainer;
        if (!s_mockEmptyServiceHandleContainer)
        {
            RecoveryActionProxy::HandleType handle{instance.ToString()};
            handleContainer.push_back(handle);
        }
        isSearchingForServiceInstances = true;
        handler(std::move(handleContainer), ara::com::FindServiceHandle());
        return ara::core::Result<ara::com::FindServiceHandle>::FromValue(ara::com::FindServiceHandle{});
    }
}

void RecoveryActionProxy::StopFindService(ara::com::FindServiceHandle handle)
{
    (void)handle;
    isSearchingForServiceInstances = false;
}

void RecoveryActionProxy::callFindServiceHandle(const ara::core::InstanceSpecifier& instance)
{
    if (findServiceHandler)
    {
        ara::com::ServiceHandleContainer<RecoveryActionProxy::HandleType> handleContainer;
        if (!s_mockEmptyServiceHandleContainer)
        {
            RecoveryActionProxy::HandleType handle{instance.ToString()};
            handleContainer.push_back(handle);
        }
        findServiceHandler->operator()(std::move(handleContainer), ara::com::FindServiceHandle());
    }
}

}  // namespace proxy
}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace xaap
