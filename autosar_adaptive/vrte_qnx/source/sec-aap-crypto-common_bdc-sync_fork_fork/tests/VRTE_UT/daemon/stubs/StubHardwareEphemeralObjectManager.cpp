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

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "IpcCommonTypes.hpp"
#include "ara/core/map.h"
#include "ksp/deployment/IRuntimeObject.hpp"
#include "providers/EphemeralKeyStorage.hpp"

#include "MockHardwareEphemeralObjectManager.hpp"
#include "ksp/deployment/HardwareEphemeralObjectManager.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
namespace test
{
MockHardwareEphemeralObjectManager* MockHardwareEphemeralObjectManager::mPtr = nullptr;
}

using HardwareHandle = std::uint32_t;
using RuntimeHandlerSptr = std::shared_ptr<providers::EphemeralKeyStorage>;
using ObjectProps = ksp::IKeyStorageProvider::CryptoObjectContainerProps;

HardwareEphemeralObjectManager& HardwareEphemeralObjectManager::GetInstance()
{
    static HardwareEphemeralObjectManager objectManager;
    return objectManager;
}

HardwareEphemeralObjectManager::HardwareEphemeralObjectManager() = default;
HardwareEphemeralObjectManager::~HardwareEphemeralObjectManager() = default;

ara::core::Result<void>
HardwareEphemeralObjectManager::DecrementReferenceCount(HardwareHandle handle)
{
    return test::MockHardwareEphemeralObjectManager::mPtr->DecrementReferenceCount(handle);
}

ara::core::Result<void>
HardwareEphemeralObjectManager::IncrementReferenceCount(HardwareHandle handle)
{
    return test::MockHardwareEphemeralObjectManager::mPtr->IncrementReferenceCount(handle);
}

ara::core::Result<void> HardwareEphemeralObjectManager::ClearHardwareHandle(HardwareHandle handle)
{
    return test::MockHardwareEphemeralObjectManager::mPtr->ClearHardwareHandle(handle);
}

ara::core::Result<RuntimeHandlerSptr>
HardwareEphemeralObjectManager::GetDataHandler(HardwareHandle handle) const
{
    return test::MockHardwareEphemeralObjectManager::mPtr->GetDataHandler(handle);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HardwareEphemeralObjectManager::GetData(HardwareHandle handle) const
{
    return test::MockHardwareEphemeralObjectManager::mPtr->GetData(handle);
}

ara::core::Result<ObjectProps>
HardwareEphemeralObjectManager::GetDataInfo(HardwareHandle handle) const
{
    return test::MockHardwareEphemeralObjectManager::mPtr->GetDataInfo(handle);
}

ara::core::Result<RuntimeHandlerSptr> HardwareEphemeralObjectManager::GetEphemeralKeyManager(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    return test::MockHardwareEphemeralObjectManager::mPtr->GetEphemeralKeyManager(provider);
}

ara::core::Result<HardwareHandle> HardwareEphemeralObjectManager::InsertRuntimeHardwareData(
    IRuntimeObject::RuntimeData ephemeralData,
    ksp::IKeyStorageProvider::CryptoObjectContainerProps ephemeralDataInfo,
    RuntimeHandlerSptr ephemeralDataHandler)
{
    return test::MockHardwareEphemeralObjectManager::mPtr->InsertRuntimeHardwareData(
        ephemeralData,
        ephemeralDataInfo,
        ephemeralDataHandler);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
