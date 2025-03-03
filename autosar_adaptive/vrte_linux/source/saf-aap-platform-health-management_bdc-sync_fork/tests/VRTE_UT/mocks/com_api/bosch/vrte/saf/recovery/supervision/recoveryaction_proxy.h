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

#ifndef RECOVERYACTION_PROXY_H_INCLUDED
#define RECOVERYACTION_PROXY_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>

#include "bosch/vrte/saf/recovery/supervision/recoveryaction_common.h"
#include "gmock/gmock.h"

namespace ara
{
namespace com
{

template <typename HandleType>
using ServiceHandleContainer = ara::core::Vector<HandleType>;

class FindServiceHandle
{
};

template <typename HandleType>
using FindServiceHandler = std::function<void(ServiceHandleContainer<HandleType>, FindServiceHandle)>;

}  // namespace com
}  // namespace ara

namespace bosch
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

class RecoveryActionProxy
{
public:
    using HandleType = ara::core::String;

    explicit RecoveryActionProxy(const HandleType& f_handle);

    // Generated RecoveryActionProxy header does not provide move constructor hence it also deleted in the mock class
    RecoveryActionProxy(RecoveryActionProxy&&) = delete;

    static ara::core::Result<ara::com::FindServiceHandle> StartFindService(
        ara::com::FindServiceHandler<RecoveryActionProxy::HandleType> handler, ara::com::InstanceIdentifier instance);

    static void StopFindService(ara::com::FindServiceHandle handle);

    // Mock Simplification
    // Types of the RecoveryHandlerWrapper are already resolved (output and arguments),
    // which is not the case in the original RecoveryActionProxy.
    // If output or argument types are changed, the mock simplification needs to be changed accordingly.
    ara::core::Future<OutputRecoveryHandlerWrapper> RecoveryHandlerWrapper(
        const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo f_input);

    ~RecoveryActionProxy() = default;

    // Mock-specific
    // Invoke the FindServiceHandler directly in tests
    static void callFindServiceHandle(ara::com::InstanceIdentifier instance = ara::com::InstanceIdentifier("test"));

    // Mock-specific
    // Used to check if StopFindService was invoked in tests
    static bool isSearchingForServiceInstances;

private:
    // Mock-specific
    // Store the FindServiceHandler so we can call it explicitly in tests
    static ara::core::Optional<ara::com::FindServiceHandler<RecoveryActionProxy::HandleType>> findServiceHandler;
};

class MockRecoveryActionProxy : public RecoveryActionProxy
{
public:
    using HandleType = ara::core::String;

    explicit MockRecoveryActionProxy(const RecoveryActionProxy::HandleType& f_handle);

    virtual ~MockRecoveryActionProxy() = default;

    MOCK_METHOD1(RecoveryHandlerWrapper,
                 ara::core::Future<OutputRecoveryHandlerWrapper>(
                     const bosch::vrte::saf::recovery::supervision::SupervisionErrorInfo f_input));
};

extern bool s_mockNoValueServiceHandleContainer;
extern bool s_mockEmptyServiceHandleContainer;

extern RecoveryActionProxy::HandleType s_mockServiceInstanceIdentifier;
extern ara::core::InstanceSpecifier s_mockServiceInstanceSpecifier;
extern MockRecoveryActionProxy* s_mockRecoveryActionProxy_p;

}  // namespace proxy
}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
