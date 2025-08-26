//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
/// \copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#ifndef RECOVERY_PROXY_WRAPPER_HPP_INCLUDED
#define RECOVERY_PROXY_WRAPPER_HPP_INCLUDED

#include <cstdint>
#include <memory>
#include <mutex>

#include "ara/core/array.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/phm/recovery_action.h"
#include "ara/phm/recoverynotification/RecoveryActionImpl.hpp"
#include "xaap/vrte/saf/recovery/supervision/recoveryaction_proxy.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

/// @brief Wrapper class to handle instantiation and usage of the RecoveryAction proxy instance
/// The intention is to separate the more complicated multi-threaded code into a separate class, to
/// avoid dealing with mutexes in the Notification class, where the application logic is implemented.
///
/// The proxyInstancePtr is potentially accessed from an ara::com thread at any time due to the
/// asynchronous StartFindService() method. Similarly, the findServiceHandle must *not* be used to call
/// StopFindService() when the ara::com thread may try the same at the same time. Locking the proxyMutex
/// is required for those cases.
class RecoveryProxyWrapper final
{
public:
    /// @brief Default constructor
    RecoveryProxyWrapper();
    /// @brief Default Move constructor
    RecoveryProxyWrapper(RecoveryProxyWrapper&&) = delete;
    /// @brief Copy constructor for this class is not supported
    RecoveryProxyWrapper(const RecoveryProxyWrapper&) = delete;
    /// @brief Copy assignment for this class is not supported
    RecoveryProxyWrapper& operator=(const RecoveryProxyWrapper&) = delete;
    /// @brief No Move assignment operator
    RecoveryProxyWrapper& operator=(RecoveryProxyWrapper&&) = delete;

    /// @brief Invokes the StartFindService API to start looking for proxy instance
    /// @param[in] f_serviceInstanceSpecifierPath_r The instance specifier for the targeted service instance
    /// @return true if StartFindService was successful, else false
    bool initProxy(const ara::core::String& f_serviceInstanceSpecifierPath_r) noexcept(false);

    /// @brief Stops looking for service instances
    ~RecoveryProxyWrapper();

    /// @brief Check if proxy object is available
    /// @returns true if proxy is available, else false
    bool isProxyAvailable() const noexcept;

    /// @brief Invokes the RecoveryHandlerWrapper method on the proxy object
    /// @param[in] f_errorInfo_r The error information to send
    /// @note It must be ensured by the caller beforehand that isProxyAvailable() is true
    ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper> recoveryHandlerWrapper(
        const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_errorInfo_r);

private:
    /// Alias for proxy type
    using RecoveryProxy = xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy;

    /// @brief Callback to be invoked by StartFindService
    /// @details Since StartFindService was invoked with a specific InstanceId, only at most a single proxy handle is
    /// expected in the handleContainer.
    /// @note This method is potentially invoked from another thread
    /// @param[in] handleContainer The container with found proxy handles
    /// @param[in] comServiceHandle The handle for the StartFindService call
    /* RULECHECKER_comment(0, 4, check_union_object, "Union is part of ara::com API", true_no_defect) */
    void updateProxy(
        const ara::com::ServiceHandleContainer<
            xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy::HandleType>& handleContainer,
        ara::com::FindServiceHandle comServiceHandle);

    /// @brief The handle for stopping the StartFindService call
    /* RULECHECKER_comment(0, 1, check_union_object, "Union is part of ara::com API", true_no_defect) */
    std::unique_ptr<ara::com::FindServiceHandle> findServiceHandle;
    /// @brief Mutex for synchronizing access to the proxyInstancePtr
    mutable std::mutex proxyMutex;
    /// @brief Pointer to the ara::com proxy instance to connect to the relevant RecoveryHandler service
    RecoveryProxy* proxyInstancePtr;
    /// @brief Stack memory to use for allocating the proxyInstancePtr
    /// @details We must not allocate on the heap, because the proxy may be allocated after initialization
    ara::core::Array<unsigned char, sizeof(RecoveryProxy)> proxyMemory;
};

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
