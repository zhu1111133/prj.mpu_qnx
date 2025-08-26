//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "HardwareEphemeralObjectManager.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "providers/CryptoProviderRegistryFactory.hpp"
#include "providers/Entrypoint.hpp"
#include "providers/Factory.hpp"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
using namespace ara::crypto;

std::recursive_mutex HardwareEphemeralObjectManager::mGlobalCounterMutex{};
std::uint32_t HardwareEphemeralObjectManager::m_gHandleIdCounter{1U};

HardwareEphemeralObjectManager::HardwareEphemeralObjectManager() = default;

HardwareEphemeralObjectManager& HardwareEphemeralObjectManager::GetInstance()
{
    static HardwareEphemeralObjectManager objectManager{};
    return objectManager;
}

HardwareEphemeralObjectManager::~HardwareEphemeralObjectManager()
{
    LOG_INFO << "Hardware RT Memory Manager Freeing " << mEphemeralObjectCollection.size()
             << "handles";

    while (mEphemeralObjectCollection.begin() != mEphemeralObjectCollection.end())
    {
        ClearHardwareHandle(mEphemeralObjectCollection.begin()->first);
    }
    LOG_INFO << "Hardware RT Memory Manager Destroyed";
}

ara::core::Result<void> HardwareEphemeralObjectManager::ClearHardwareHandle(HardwareHandle handle)
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    ksp::IKeyStorageProvider::CryptoObject slotData{};
    slotData.Props.ContainerProps = foundHandle->second.props;
    slotData.Data = foundHandle->second.data;
    if (foundHandle->second.handler != nullptr)
    {
        foundHandle->second.handler->Clear(slotData);
    }

    mEphemeralObjectCollection.erase(foundHandle);
    LOG_INFO << "One Element Cleared. Num of elements still remaining: "
             << mEphemeralObjectCollection.size();
    return {};
}

ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>
HardwareEphemeralObjectManager::GetEphemeralKeyManager(
    ara::crypto::ipc::crypto_providers::CryptoProviderId provider) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto* factory = providers::CryptoProviderRegistryFactory::GetInstance().GetFactory(provider);
    if (factory == nullptr)
    {
        LOG_ERROR << "No provider factory found for provider :  "
                  << static_cast<unsigned int>(provider);
        return ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
            ara::crypto::CryptoErrc::kLogicFault);
    }

    HardwareEphemeralObjectManager::RuntimeHandlerSptr keyManager{factory->CreateEphemeralKeyStorage()};
    if (keyManager == nullptr)
    {
        LOG_ERROR << "No Ephemeral key Manager available found for the HW provider :  "
                  << static_cast<unsigned int>(provider);
        return ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromError(
            ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    return ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>::FromValue(
        keyManager);
}

ara::core::Result<void>
HardwareEphemeralObjectManager::DecrementReferenceCount(HardwareHandle handle)
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (foundHandle->second.referenceCount > 0U)
    {
        foundHandle->second.referenceCount -= 1U;
    }

    if (foundHandle->second.referenceCount == 0U)
    {
        ClearHardwareHandle(handle);
    }

    LOG_INFO << "DecrementRefCount called. Num of elements still remaining: "
             << mEphemeralObjectCollection.size();
    return {};
}

ara::core::Result<void>
HardwareEphemeralObjectManager::IncrementReferenceCount(HardwareHandle handle)
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    foundHandle->second.referenceCount += 1U;
    return {};
}

ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>
HardwareEphemeralObjectManager::InsertRuntimeHardwareData(
    IRuntimeObject::RuntimeData ephemeralData,
    ksp::IKeyStorageProvider::CryptoObjectContainerProps ephemeralDataInfo,
    RuntimeHandlerSptr ephemeralDataHandler)
{
    std::lock_guard<std::recursive_mutex> glock{mGlobalCounterMutex};

    HardwareHandle newHandle{0U};
    uint8_t max_attempt{0U};
    do
    {
        m_gHandleIdCounter = (m_gHandleIdCounter == 0U) ? 1U : m_gHandleIdCounter;
        newHandle = m_gHandleIdCounter;
        m_gHandleIdCounter++;

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto foundHandle = mEphemeralObjectCollection.find(newHandle);
        if (foundHandle == mEphemeralObjectCollection.end())
            break;

        max_attempt++;
        newHandle = 0U;

    } while (max_attempt < 5U); // Attempts to get a free handle upto 5 times

    if (newHandle == 0U)
    {
        return ara::core::Result<HardwareEphemeralObjectManager::HardwareHandle>::FromError(
            ara::crypto::CryptoErrc::kUnexpectedValue);
    }

    RuntimeHardwareData dataObject{1U, ephemeralData, ephemeralDataInfo, ephemeralDataHandler};
    mEphemeralObjectCollection.emplace(newHandle, dataObject);

    return newHandle;
}

ara::core::Result<HardwareEphemeralObjectManager::RuntimeHandlerSptr>
HardwareEphemeralObjectManager::GetDataHandler(HardwareHandle handle) const
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<RuntimeHandlerSptr>::FromError(
            ara::crypto::CryptoErrc::kEmptyContainer);
    }

    if (foundHandle->second.handler == nullptr)
    {
        LOG_ERROR << "Invalid handler for the handle: " << handle;
        return ara::core::Result<RuntimeHandlerSptr>::FromError(
            ara::crypto::CryptoErrc::kUnexpectedValue);
    }

    return ara::core::Result<RuntimeHandlerSptr>::FromValue(foundHandle->second.handler);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>
HardwareEphemeralObjectManager::GetData(HardwareHandle handle) const
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            ara::crypto::CryptoErrc::kEmptyContainer);
    }

    return ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialDataType>::FromValue(
        foundHandle->second.data);
}

ara::core::Result<HardwareEphemeralObjectManager::ObjectProps>
HardwareEphemeralObjectManager::GetDataInfo(HardwareHandle handle) const
{
    std::lock_guard<std::recursive_mutex> lock{mGlobalCounterMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundHandle = mEphemeralObjectCollection.find(handle);
    if (foundHandle == mEphemeralObjectCollection.end())
    {
        LOG_ERROR << "No entry in handle map for: " << handle;
        return ara::core::Result<ObjectProps>::FromError(ara::crypto::CryptoErrc::kEmptyContainer);
    }

    return ara::core::Result<ObjectProps>::FromValue(foundHandle->second.props);
}

} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
