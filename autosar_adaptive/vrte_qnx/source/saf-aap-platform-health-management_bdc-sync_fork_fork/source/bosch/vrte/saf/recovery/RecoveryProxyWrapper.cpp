//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#include "bosch/vrte/saf/recovery/RecoveryProxyWrapper.hpp"

#include "bosch/vrte/saf/logging/PhmLogger.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace recovery
{

// Explicit initialization only due to SCA violations
RecoveryProxyWrapper::RecoveryProxyWrapper() :
    findServiceHandle{nullptr}, proxyMutex(), proxyInstancePtr(nullptr), proxyMemory{}
{
}

bool RecoveryProxyWrapper::initProxy(const ara::core::String& f_serviceInstanceSpecifierPath_r) noexcept(false)
{
    /* RULECHECKER_comment(0, 3, check_union_object, "Union is part of ara::com API", true_no_defect) */
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto callback = [this](const auto& handleContainer, auto findServiceHandle) -> void
    { this->updateProxy(handleContainer, findServiceHandle); };

    logging::PhmLogger& logger_r{logging::PhmLogger::getLogger(logging::PhmLogger::EContext::recovery)};
    const auto specifierResult = ara::core::InstanceSpecifier::Create(f_serviceInstanceSpecifierPath_r);
    if (!specifierResult)
    {
        logger_r.LogError() << "RecoveryProxyWrapper: Could not construct InstanceSpecifier"
                            << f_serviceInstanceSpecifierPath_r << ":" << specifierResult.Error().Message();
        return false;
    }
    logger_r.LogDebug() << "RecoveryProxyWrapper: StartFindService" << specifierResult->ToString();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto startFindServiceResult = RecoveryProxy::StartFindService(callback, *specifierResult);
    if (!startFindServiceResult)
    {
        return false;
    }

    findServiceHandle = std::make_unique<ara::com::FindServiceHandle>(*startFindServiceResult);
    return true;
}

RecoveryProxyWrapper::~RecoveryProxyWrapper()
{
    if (findServiceHandle)
    {
        // Need to lock mutex to guarantee that StopFindService will not be called from the callback
        // at the same time (for the same findServiceHandle). SWS_CM_00020 states that the behavior would be
        // undefined then
        std::unique_lock<std::mutex> lock{proxyMutex};
        // Safe to call StopFindService also a second time in case it was called before, see SWS_CM_10382
        RecoveryProxy::StopFindService(*findServiceHandle);
    }

    {
        std::unique_lock<std::mutex> lock{proxyMutex};
        if (proxyInstancePtr != nullptr)
        {
            // Call to delete not possible for placement-new allocated pointer
            proxyInstancePtr->~RecoveryActionProxy();
            proxyInstancePtr = nullptr;
        }
    }
}

bool RecoveryProxyWrapper::isProxyAvailable() const noexcept
{
    std::unique_lock<std::mutex> lock{proxyMutex};
    return (proxyInstancePtr != nullptr);
}

ara::core::Future<xaap::vrte::saf::recovery::supervision::OutputRecoveryHandlerWrapper>
RecoveryProxyWrapper::recoveryHandlerWrapper(
    const xaap::vrte::saf::recovery::supervision::SupervisionErrorInfo& f_errorInfo_r)
{
    std::unique_lock<std::mutex> lock{proxyMutex};
    assert(proxyInstancePtr);
    return proxyInstancePtr->RecoveryHandlerWrapper(f_errorInfo_r);
}

/* RULECHECKER_comment(0, 5, check_union_object, "Union is part of ara::com API", true_no_defect) */
void RecoveryProxyWrapper::updateProxy(
    const ara::com::ServiceHandleContainer<
        xaap::vrte::saf::recovery::supervision::proxy::RecoveryActionProxy::HandleType>& handleContainer,
    ara::com::FindServiceHandle comServiceHandle)
{
    // Might be invoked from a different thread, synchronizing access to proxyPtr which is a shared resource
    // Second the StopFindService must not be invoked from two separate threads at the same time, therefore
    // this is synchronized as well
    std::unique_lock<std::mutex> lock{proxyMutex};
    if ((proxyInstancePtr == nullptr) && (handleContainer.size() == static_cast<std::size_t>(1)))
    {
        // coverity[autosar_cpp14_a18_5_10_violation:FALSE] first byte of Array<unsigned char, sizeof(RecoveryProxy)>
        // coverity[cert_mem54_cpp_violation:FALSE] first byte of Array<unsigned char, sizeof(RecoveryProxy)>
        proxyInstancePtr = new (proxyMemory.data()) RecoveryProxy(handleContainer[0U]);
    }
    else if (proxyInstancePtr != nullptr)
    {
        // According to the AUTOSAR_EXP_ARAComAPI, StopFindService must not be called within the first invocation of
        // the callback. Since the proxy was already set in a previous call, we are sure that this is at least the
        // second invocation of the callback
        RecoveryProxy::StopFindService(comServiceHandle);
    }
    else
    {
        // nothing to do here
    }
}

}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace bosch
