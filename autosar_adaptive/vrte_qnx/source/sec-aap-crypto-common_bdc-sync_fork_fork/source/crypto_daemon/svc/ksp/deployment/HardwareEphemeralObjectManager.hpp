//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef KSP_DEPLOYMENT_HARDWAREEPHEMERALOBJECTMANAGER_HPP
#define KSP_DEPLOYMENT_HARDWAREEPHEMERALOBJECTMANAGER_HPP

#include "IpcCommonTypes.hpp"
#include "ara/core/map.h"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "providers/EphemeralKeyStorage.hpp"

#include <mutex>

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
class HardwareEphemeralObjectManager
{
public:
    using HardwareHandle = std::uint32_t;
    using RuntimeHandlerSptr = std::shared_ptr<providers::EphemeralKeyStorage>;
    using ObjectProps = ksp::IKeyStorageProvider::CryptoObjectContainerProps;

    static HardwareEphemeralObjectManager& GetInstance();
    virtual ~HardwareEphemeralObjectManager();

    HardwareEphemeralObjectManager(const HardwareEphemeralObjectManager&) = delete;
    HardwareEphemeralObjectManager& operator=(const HardwareEphemeralObjectManager&) = delete;
    HardwareEphemeralObjectManager(HardwareEphemeralObjectManager&&) = delete;
    HardwareEphemeralObjectManager& operator=(HardwareEphemeralObjectManager&&) = delete;

    ara::core::Result<void> DecrementReferenceCount(HardwareHandle handle);
    ara::core::Result<void> IncrementReferenceCount(HardwareHandle handle);
    ara::core::Result<void> ClearHardwareHandle(HardwareHandle handle);

    ara::core::Result<RuntimeHandlerSptr> GetDataHandler(HardwareHandle handle) const;
    ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
    GetData(HardwareHandle handle) const;
    ara::core::Result<ObjectProps> GetDataInfo(HardwareHandle handle) const;
    ara::core::Result<RuntimeHandlerSptr>
    GetEphemeralKeyManager(ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const;

    ara::core::Result<HardwareHandle> InsertRuntimeHardwareData(
        IRuntimeObject::RuntimeData ephemeralData,
        ksp::IKeyStorageProvider::CryptoObjectContainerProps ephemeralDataInfo,
        RuntimeHandlerSptr ephemeralDataHandler);

private:
    HardwareEphemeralObjectManager();

    struct RuntimeHardwareData
    {
        // Reference count for the Hardware handle
        std::uint32_t referenceCount{0};

        // Target Hardware handle
        IRuntimeObject::RuntimeData data;

        // Material props expected for the returned object from container
        ksp::IKeyStorageProvider::CryptoObjectContainerProps props;

        RuntimeHandlerSptr handler;
    };

    ara::core::Map<HardwareHandle, RuntimeHardwareData> mEphemeralObjectCollection;

    static std::recursive_mutex mGlobalCounterMutex;
    static std::uint32_t m_gHandleIdCounter;
};

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc

#endif
