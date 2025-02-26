//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <memory>

#include "KeyStorageProvider.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

#include "KeySlotManager.hpp"

#include "RuntimeKeyContainer.hpp"

#include "util/CryptoLog.hpp"

#include "importfmt_xaap/Decoder.hpp"
#include "importfmt_xaap/Encoder.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace ksp
{
KeyStorageProvider::KeyStorageProvider(IRuntimeKeyContainer::Sptr pruntimeKeyContainer,
                                       IKeySlotManager::Sptr pkeySlotManager,
                                       config::IKeyManagerConfig& config):
    m_runtimeKeyContainer(pruntimeKeyContainer),
    m_keySlotManager(pkeySlotManager),
    m_keyManagerConfig(config)
{
}

KeyStorageProvider::~KeyStorageProvider() = default;

ara::core::Result<void> KeyStorageProvider::LoadAllKeySlots(
    ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto LoadAllRet = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto KeySlotIdVec = m_keyManagerConfig.getAllKeySlotIds(providerHandle);
    
    if (KeySlotIdVec.HasValue())
    {
        
        if (KeySlotIdVec.Value().size() > 0)
        {
            bool bLoadFailure{false};
            for (auto& iter: KeySlotIdVec.Value())
            {
                // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                auto keySlotId = m_keySlotManager->loadKeySlot(iter);
                if (!keySlotId.HasValue())
                {
                    bLoadFailure = true; // Error Occured
                }
            }

            if (bLoadFailure)
            {
                LoadAllRet.EmplaceError(CryptoErrc::kRuntimeFault);
            }
            else
            {
                LoadAllRet.EmplaceValue();
            }
        }
        else
        {
            LoadAllRet.EmplaceError(CryptoErrc::kEmptyContainer);
        }
    }
    else
    {
        LoadAllRet.EmplaceError(CryptoErrc::kRuntimeFault);
    }

    return LoadAllRet;
}

ara::core::Result<KeySlotHandleType>
KeyStorageProvider::LoadKeySlot(const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotHandle = ara::core::Result<KeySlotHandleType>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotId = m_keySlotManager->loadKeySlot(iSpecify, peerUid);
    if (keySlotId.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto version = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlotId.Value());
        if (version.HasValue())
        {
            KeySlotHandleType handle{keySlotId.Value(), version.Value()};
            keySlotHandle.EmplaceValue(handle);
            LOG_INFO << "keySlotHandle = " << keySlotId.Value();
        }
        else
        {
            LOG_ERROR << "Could not get version of keyslot with id: " << keySlotId.Value();
            keySlotHandle.EmplaceError(version.Error());
        }
    }
    else
    {
        LOG_ERROR << "Could not load keyslot with instance specifier: "
                  << iSpecify.ToString().data();
        keySlotHandle.EmplaceError(keySlotId.Error());
    }

    return keySlotHandle;
}

ara::core::Result<IOInterfaceHandleType>
KeyStorageProvider::OpenKeySlot(const KeySlotHandleType& keySlot,
                                bool subscribeForUpdates,
                                bool writeable)
{
    // Will be used with not-yet implemented feature:
    // Feature 17287: [SEC][Crypto][KeyM] Key Storage - Update Observer, Register Observer
    static_cast<void>(subscribeForUpdates);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiHandle = ara::core::Result<IOInterfaceHandleType>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto versionInfo = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
    if (!versionInfo.HasValue())
    {
        LOG_ERROR << "Unreserved Resource: " << keySlot.Id;
        ioiHandle.EmplaceError(versionInfo.Error());
    }
    else if (versionInfo.Value() == keySlot.RuntimeVersion)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto openKeySlot = m_keySlotManager->openKeySlot(keySlot.Id, writeable);
        if (openKeySlot.HasValue())
        {
            IOInterfaceHandleType handle{keySlot.Id, keySlot.RuntimeVersion, writeable, 0};
            ioiHandle.EmplaceValue(handle);
        }
        else
        {
            LOG_ERROR << "Could not open keyslot with id: " << keySlot.Id;
            ioiHandle.EmplaceError(openKeySlot.Error());
        }
    }
    else
    {
        LOG_INFO << "Attempt to open a modified keySlot: " << keySlot.Id;
        ioiHandle.EmplaceError(CryptoErrc::kModifiedResource);
    }

    return ioiHandle;
}

void KeyStorageProvider::ReleaseKeySlotObject(const KeySlotHandleType& keySlot)
{
    m_keySlotManager->decrementRefCount(keySlot.Id);
}

ara::core::Result<bool> KeyStorageProvider::IsKeySlotEmpty(const KeySlotHandleType& keySlot) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto empty = ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotVersion = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
    if (keySlotVersion.HasValue())
    {
        if (keySlot.RuntimeVersion == keySlotVersion.Value())
        {
            empty = m_keySlotManager->isKeySlotEmpty(keySlot.Id);
        }
        else
        {
            LOG_ERROR << "RuntimeVersionOfKeySlot does not match Lib Object " << keySlot.Id;
            empty.EmplaceError(CryptoErrc::kModifiedResource);
        }
    }
    else
    {
        LOG_ERROR << "Could not get runtimeVersionOfKeySlot " << keySlot.Id;
        empty.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return empty;
}

ara::core::Result<ResourceId>
KeyStorageProvider::InsertCryptoObject(const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                                       const std::uint8_t* keyData,
                                       size_t keyDataSize)
{
    return m_runtimeKeyContainer->Insert(contentProps, keyData, keyDataSize, true);
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetKeySlotContentProps(const KeySlotHandleType& keySlot) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto resourceId = m_keySlotManager->getResourceId(keySlot.Id);
    if (!resourceId.HasValue())
    {
        return ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
            resourceId.Error());
    }

    return m_runtimeKeyContainer->GetContentProps(resourceId.Value());
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
KeyStorageProvider::GetKeySlotPrototypeProps(const KeySlotHandleType& keySlot) const
{
    return m_keyManagerConfig.getPrototypeProps(keySlot.Id);
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
KeyStorageProvider::GetAssociatedProviderHandle(const KeySlotHandleType& keySlot) const
{
    return m_keyManagerConfig.getAssociatedProviderHandle(keySlot.Id);
}

ara::core::Result<void> KeyStorageProvider::ClearKeySlot(const KeySlotHandleType& keySlot)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotVersionRes = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
    if (!keySlotVersionRes.HasValue())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (keySlot.RuntimeVersion != keySlotVersionRes.Value())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
    }

    LOG_INFO << "Clearing KeySlot content from Slot: " << keySlot.Id;
    return m_keySlotManager->Clear(keySlot.Id);
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::SaveCopyToKeySlot(KeySlotHandleType& destKeySlot,
                                      const IOInterfaceHandleType& sourceIoi)
{
    /* check if source is valid */
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(sourceIoi);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find SourceIoi with Id  " << sourceIoi.Id;
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "SourceIoi was modified. Id  " << sourceIoi.Id;
        return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kModifiedResource);
    }

    /* check if target key slot is valid */
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keySlotVersionRes = m_keySlotManager->getRuntimeVersionOfKeySlot(destKeySlot.Id);
    if (!keySlotVersionRes.HasValue())
    {
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
    if (destKeySlot.RuntimeVersion != keySlotVersionRes.Value())
    {
        return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kModifiedResource);
    }

    /* fetch the resource ID in runtime container */
    ResourceId resourceId;
    if (isIoiKeySlot(sourceIoi))
    {
        /* check if source has some data */
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto isKeySlotEmpty = m_keySlotManager->isKeySlotEmpty(sourceIoi.Id);
        if (!isKeySlotEmpty.HasValue())
        {
            // failed to fetch empty status
            return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kResourceFault);
        }
        if (isKeySlotEmpty.Value())
        {
            // ioi is empty
            return ara::core::Result<CryptoObjectHandleType>::FromError(
                CryptoErrc::kEmptyContainer);
        }

        // IOI is key slot
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto id = m_keySlotManager->getResourceId(sourceIoi.Id);
        if (!id)
        {
            return ara::core::Result<CryptoObjectHandleType>::FromError(
                CryptoErrc::kUnreservedResource);
        }
        resourceId = *id;
    }
    else
    {
        // IOI is volatile container
        if (sourceIoi.InstanceHandle == 0U)
        {
            /* check if source has some data */
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto emptyRes =
                m_runtimeKeyContainer->IsElementEmpty(sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE);
            if (!emptyRes)
            {
                // failed to fetch empty status
                return ara::core::Result<CryptoObjectHandleType>::FromError(
                    CryptoErrc::kResourceFault);
            }
            if (*emptyRes)
            {
                // ioi is empty
                return ara::core::Result<CryptoObjectHandleType>::FromError(
                    CryptoErrc::kEmptyContainer);
            }

            // this is the original volatile container
            // duplicate the ram entry, as its not read only
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto resourceIdRes =
                m_runtimeKeyContainer->DuplicateElement(sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE, true);
            if (!resourceIdRes)
            {
                return ara::core::Result<CryptoObjectHandleType>::FromError(resourceIdRes.Error());
            }
            resourceId = (*resourceIdRes);
            sourceIoi.InstanceHandle = (*resourceIdRes);
        }
        else
        {
            // this is an instance (copy) of the volatile container
            resourceId = sourceIoi.InstanceHandle;
        }
    }

    /* open key slot, perform copy and return updated version number to user */
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto openRes = m_keySlotManager->openKeySlot(destKeySlot.Id, true);
    if (!openRes)
    {
        return ara::core::Result<CryptoObjectHandleType>::FromError(openRes.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto copyToSlotResult = m_keySlotManager->copyToKeySlot(destKeySlot.Id, resourceId);
    m_keySlotManager->closeKeySlot(destKeySlot.Id, true);
    if (!copyToSlotResult)
    {
        return ara::core::Result<CryptoObjectHandleType>::FromError(copyToSlotResult.Error());
    }
    destKeySlot.RuntimeVersion++;
    return ara::core::Result<CryptoObjectHandleType>::FromValue(resourceId);
}

void KeyStorageProvider::CloseIOInterface(const IOInterfaceHandleType& sourceIoi)
{
    LOG_INFO << "Deleting ioiHandle: " << sourceIoi.Id;

    if (isIoiKeySlot(sourceIoi))
    {
        m_keySlotManager->closeKeySlot(sourceIoi.Id, sourceIoi.WriteAccess);
    }
    else
    {
        std::uint32_t mappedIoi{sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE};
        m_runtimeKeyContainer->DecrementRefCount(mappedIoi);
        if (sourceIoi.InstanceHandle != 0U)
        {
            m_runtimeKeyContainer->DecrementRefCount(sourceIoi.InstanceHandle);
        }
    }
}

// TODO: Maybe IsIOIntefaceValid shall return an ara::coreResult -> with true or flase or keyslots,
// and true or error for VolContainer (if not found)
ara::core::Result<bool>
KeyStorageProvider::IsIOInterfaceValid(const IOInterfaceHandleType& sourceIoi) const
{
    bool validHandle;

    if (isIoiKeySlot(sourceIoi))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto keySlotVersion = m_keySlotManager->getRuntimeVersionOfKeySlot(sourceIoi.Id);
        if (keySlotVersion.HasValue())
        {
            validHandle = (sourceIoi.RuntimeVersion == keySlotVersion.Value());
        }
        else
        {
            LOG_ERROR << "Attempt to use unknown IOI: " << sourceIoi.Id;
            return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
        }
    }
    else
    {
        std::uint32_t mappedIoi{sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(mappedIoi);
        if (contentProps.HasValue())
        {
            validHandle = true;
        }
        else
        {
            LOG_ERROR << "Attempt to use unknown IOI: " << mappedIoi;
            return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
        }
    }

    return validHandle;
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetIOInterfaceContentProps(const IOInterfaceHandleType& ioiHandle) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(ioiHandle);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find IOI with Id  " << ioiHandle.Id;
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "IOI was modified. Id  " << ioiHandle.Id;
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioiHandle))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto coHandle = m_keySlotManager->getResourceId(ioiHandle.Id);
        if (!coHandle)
        {
            return ara::core::
                Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                    coHandle.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(*coHandle);
        if (!contentProps)
        {
            return ara::core::
                Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                    contentProps.Error());
        }
        return *contentProps;
    }
    else
    {
        std::uint32_t actualId{ioiHandle.Id - MAX_IOI_KEYSLOT_RANGE};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(actualId);
        if (!contentProps)
        {
            return ara::core::
                Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
                    contentProps.Error());
        }
        return *contentProps;
    }
}

ara::core::Result<void> KeyStorageProvider::SetIOInterfaceData(IOInterfaceHandleType& ioi,
                                                               const CryptoObject& cryptoObject)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(ioi);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find IOI with Id  " << ioi.Id;
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "IOI was modified. Id  " << ioi.Id;
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioi))
    {
        /* allocate a new runtime container for the input data */
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto resourceId = m_runtimeKeyContainer->Insert(cryptoObject.Props,
                                                        cryptoObject.Data.data(),
                                                        cryptoObject.Data.size(),
                                                        true);
        if (!resourceId)
        {
            LOG_ERROR << "Could not import into IOI with id: " << ioi.Id;
            return ara::core::Result<void>::FromError(resourceId.Error());
        }

        // put the data from the new container into the target key slot
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto res = m_keySlotManager->saveToKeySlot(ioi.Id, *resourceId);

        // during import KSM increments the refcount. Thus we can decrement it here
        // to indicate, we do not make use of it here anymore
        m_runtimeKeyContainer->DecrementRefCount(*resourceId);

        if (!res)
        {
            return res;
        }
    }
    else
    {
        std::uint32_t actualId{ioi.Id - MAX_IOI_KEYSLOT_RANGE};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ret = m_runtimeKeyContainer->SetKeyObjectData(
            actualId,
            cryptoObject.Props,
            cryptoObject.Data.data(), cryptoObject.Data.size());
        if (!ret.HasValue())
        {
            LOG_ERROR << "Could not set content properties and data for IOI with id: " << ioi.Id << "\n";
            return ret;
        }

        ioi.InstanceHandle = 0U;
    }
    ++ioi.RuntimeVersion;

    return {};
}

ara::core::Result<void>
KeyStorageProvider::SaveCryptoObject(IOInterfaceHandleType& destIoi,
                                     const CryptoObjectHandleType& sourceCryptoObject)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(destIoi);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find IOI with Id  " << destIoi.Id;
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "IOI was modified. Id  " << destIoi.Id;
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(destIoi))
    {
        if (!destIoi.WriteAccess)
        {
            LOG_ERROR << "Attempt to save to IOI, which is not writeable with id: " << destIoi.Id;
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ret = m_keySlotManager->saveToKeySlot(destIoi.Id, sourceCryptoObject);
        if (!ret)
        {
            LOG_ERROR << "Could not import into IOI with id: " << destIoi.Id;
            return ara::core::Result<void>::FromError(ret.Error());
        }
    }
    else
    {
        // get the resource id from iointerface id
        std::uint32_t destResouceId{destIoi.Id & 0x7FFF'FFFFU};

        // RuntimeKeyContainer internally checks for sufficient capcity of dest
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto copyRes = m_runtimeKeyContainer->CopyElement(destResouceId, sourceCryptoObject);
        if (!copyRes.HasValue())
        {
            LOG_ERROR << "Error copying crypto element with id: 0x" << sourceCryptoObject << "\n";
            return ara::core::Result<void>::FromError(copyRes.Error());
        }

        if (0U != destIoi.InstanceHandle)
        {
            m_runtimeKeyContainer->DecrementRefCount(destIoi.InstanceHandle);
        }

        m_runtimeKeyContainer->IncrementRefCount(sourceCryptoObject);
        destIoi.InstanceHandle = sourceCryptoObject;
    }

    destIoi.RuntimeVersion += 1U;

    LOG_INFO << "Save succesfull to IOI with id: " << destIoi.Id;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<IOInterfaceHandleType>
KeyStorageProvider::AllocVolatileContainer(CryptoObjectContainerProps targetContainerType,
                                           std::size_t expsize)
{
    LOG_INFO << "Allocating Volatile Container Fmt:"
             << static_cast<uint32_t>(targetContainerType.Format)
             << ";Dpt:" << static_cast<uint32_t>(targetContainerType.Format) << ";Pdr:,"
             << static_cast<uint32_t>(targetContainerType.DeploymentType)
             << static_cast<uint32_t>(targetContainerType.TargetProvider);

    // allocating an new container through RuntimeKeyContainer
    size_t size{(expsize == 0U ? IRuntimeKeyContainer::MAX_KEY_SIZE : expsize)};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto resourceId = m_runtimeKeyContainer->AllocateElement(targetContainerType, size);
    if (!resourceId.HasValue())
    {
        LOG_ERROR << "Could not allocate volatile container";
        return ara::core::Result<IOInterfaceHandleType>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    // populating return value
    IOInterfaceHandleType ret{};
    ret.RuntimeVersion =
        0U; // setting version as 0 for the first time. It will be updated on import.
    ret.WriteAccess = true; // since its creation time, a follow up import is expected
    ret.Id = 0x80000000 |
             resourceId.Value(); // IOInterfaceId: Setting the MSB for volatile container
    ret.InstanceHandle = 0U;     // CryptoObjectHandleType: What is the purpose of this here?

    return ara::core::Result<IOInterfaceHandleType>::FromValue(ret);
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
                                       CryptoMaterialEncodingFormat objectEncoding,
                                       ara::crypto::Serializable::FormatId formatId) const
{
    if (formatId != ara::crypto::Serializable::kFormatDerEncoded)
    {
        LOG_ERROR << "Unsupported format requested: " << formatId << "\n";
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kUnsupportedFormat);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = m_runtimeKeyContainer->GetContentProps(cryptoObject);
    if (!contentProps)
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            contentProps.Error());
    }
    if (!contentProps.Value().mIsExportable)
    {
        LOG_ERROR << "Attempt to export non-exportable object with id: " << cryptoObject;
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kIncompatibleObject);
    }

    CryptoObject exportedData{};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto exportResult = ara::core::Result<ksp::IKeyStorageProvider::CryptoObject>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource);
    // TODO: make call based on requested format
    if (objectEncoding != CryptoMaterialEncodingFormat::CUSTOM)
    {
        exportResult = m_runtimeKeyContainer->GetPlainTextData(cryptoObject);
    }
    else
    {
        exportResult = m_runtimeKeyContainer->GetExportData(cryptoObject);
    }

    if (!exportResult.HasValue())
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            exportResult.Error());
    }

    exportedData = exportResult.Value();
    
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsValue{exportedData.Props};

    if (contentPropsValue.ContainerProps.Format ==
        ksp::CryptoMaterialEncodingFormat::UNDEFINED)
    {
        LOG_INFO << "Format set for content is undefined. Setting as raw";
        contentPropsValue.ContainerProps.Format = ksp::CryptoMaterialEncodingFormat::RAW;
    }

    // TODO Remove encoding derivation after is adopted
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto fmt = importfmt::Format{
        contentPropsValue,
        static_cast<importfmt::Encoding>(
            static_cast<uint32_t>(contentPropsValue.ContainerProps.Format) - 1U),
        false,
        true,
        exportedData.Data.data(),
        exportedData.Data.size(),
    };

    LOG_INFO << "contentProps: {"
                "mObjectUid: {{"
             << fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs << ","
             << fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs << "},"
             << fmt.contentProps.mObjectUid.mVersionStamp << "},"
             << "mAlgId: " << fmt.contentProps.mAlgId << ","
             << "mObjectSize: " << fmt.contentProps.mObjectSize << ","
             << "mContentAllowedUsage: " << fmt.contentProps.mContentAllowedUsage << ","
             << "CryptoObjectType: " << static_cast<std::uint32_t>(fmt.contentProps.mObjectType)
             << "}";

    ara::core::Vector<ara::core::Byte> encodedBuf{};
    encodedBuf.resize(4096);

    size_t encodingLength{0};
    if (!importfmt::encoder::Encode(
            fmt,
            {reinterpret_cast<uint8_t*>(encodedBuf.data()), encodedBuf.size()},
            encodingLength))
    {
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kRuntimeFault);
    }

    LOG_INFO << "encodingLength= " << encodingLength;

    encodedBuf.resize(encodingLength);

    return encodedBuf;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportFromIOInterface(const IOInterfaceHandleType& ioi,
                                          CryptoMaterialEncodingFormat objectEncoding,
                                          ara::crypto::Serializable::FormatId formatId) const
{
    CryptoObjectHandleType resourceID{0U};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(ioi);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find IOI with Id  " << ioi.Id;
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "IOI was modified. Id  " << ioi.Id;
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioi))
    {
        // keyslot detected
        // get the resource id from iointerface id
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ret = m_keySlotManager->getResourceId(ioi.Id);
        if (ret)
        {
            resourceID = *ret;
        }
    }
    else
    {
        // IOI is volatile container
        if (0U != ioi.InstanceHandle)
        {
            // Get InstanceHandle as read-only instance of the content
            resourceID = ioi.InstanceHandle;
        }
        else
        {
            // Create read-only of the content by duplication
            std::uint32_t resId{ioi.Id & 0x7F'FF'FF'FFU};
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto newInstance = m_runtimeKeyContainer->DuplicateElement(resId, true);
            if (!newInstance.HasValue())
            {
                return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
                    CryptoErrc::kRuntimeFault);
            }
            resourceID = newInstance.Value();
            ioi.InstanceHandle = newInstance.Value();
        }
    }

    if (resourceID == 0U)
    {
        LOG_ERROR << "ResourceID invalid for IOI with id: 0x" << ioi.Id << "\n";
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    }
    return ExportCryptoObject(resourceID, objectEncoding, formatId);
}

ara::core::Result<void> KeyStorageProvider::ImportToIOInterface(
    IOInterfaceHandleType& destIoi,
    ara::crypto::ReadOnlyMemRegion serialized,
    ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle,
    ara::crypto::CryptoObjectType expectedType,
    bool isExportable)
{
    std::uint32_t ioiID{destIoi.Id};

    importfmt::Decoder decoder{serialized.data(), serialized.size()};
    importfmt::Format importObject{};
    if (!decoder.Decode(importObject))
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnexpectedValue);
    }
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = importObject.contentProps.mObjectUid;
    contentProps.mAlgId = importObject.contentProps.mAlgId;
    contentProps.mObjectSize = importObject.contentProps.mObjectSize;
    contentProps.mContentAllowedUsage = importObject.contentProps.mContentAllowedUsage;
    contentProps.mObjectType = importObject.contentProps.mObjectType;
    contentProps.mIsSession = importObject.isSession;
    // Set the mIsExportable flag (used in keys) and mContentAllowedUsage flag(used in crypt)
    // based on input for Secured Object and always to true for PublicObject
    contentProps.mIsExportable = isExportable;
    // mContentAllowedUsage need to be set as below once kAllowExport is added in TPS Manifest.
    // #WI41531 Flag also need to be added in slot prototype props, parser code & related key
    // metadata (isExportable)? contentProps.mContentAllowedUsage |= ara::crypto::kAllowExport :
    //                contentProps.mContentAllowedUsage &= ~(ara::crypto::kAllowExport);

    contentProps.PayLoadSize = importObject.payloadSize;

    if (expectedType != ara::crypto::CryptoObjectType::kUndefined &&
        expectedType != importObject.contentProps.mObjectType)
    {
        LOG_ERROR << "Imported object does not match expectedType";
        return ara::core::Result<void>::FromError(CryptoErrc::kBadObjectType);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiProps = getContainerProps(destIoi);
    if (!ioiProps.HasValue())
    {
        LOG_ERROR << "Could not obtain destination ioi type";
        return ara::core::Result<void>::FromError(ioiProps.Error());
    }
    // Allowing import with contentprops matching the destination container type
    contentProps.ContainerProps = ioiProps.Value();
    // TODO correct the encoding format according to the CryptoMaterialEncodingFormat
    contentProps.ContainerProps.Format = static_cast<ksp::CryptoMaterialEncodingFormat>(
        static_cast<uint32_t>(importObject.encoding) + 1U);
    contentProps.ContainerProps.TargetProvider = providerHandle;

    LOG_INFO << "Import info:- Format = "
             << static_cast<uint32_t>(contentProps.ContainerProps.Format) << ", Deployment Type = "
             << static_cast<uint32_t>(contentProps.ContainerProps.DeploymentType)
             << ", TargetProvider ="
             << static_cast<uint32_t>(contentProps.ContainerProps.TargetProvider)
             << " , Size =" << importObject.payloadSize;

    LOG_INFO << "Importing object of size: " << contentProps.mObjectSize;

    if (isIoiKeySlot(destIoi))
    {
        // keyslot detected
        if (contentProps.mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
        {
            ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps> protoProps{
                m_keyManagerConfig.getPrototypeProps(destIoi.Id)};
            if (!protoProps)
            {
                LOG_ERROR << "Could not fetch prototype properties for IOI with id: " << destIoi.Id;
                return ara::core::Result<void>::FromError(protoProps.Error());
            }
            if ((*protoProps).mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
            {
                LOG_ERROR << "Prototype properties shall not have mContentAllowedUsage set to "
                             "kAllowPrototypedOnly. IOI with id: "
                          << destIoi.Id;
                return ara::core::Result<void>::FromError(
                    ara::crypto::CryptoErrc::kContentRestrictions);
            }
            contentProps.mContentAllowedUsage = (*protoProps).mContentAllowedUsage;
        }

        /* allocate a new ram container for the input data */
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto resourceId = m_runtimeKeyContainer->Insert(contentProps,
                                                        importObject.payload,
                                                        importObject.payloadSize,
                                                        true);
        if (!resourceId)
        {
            LOG_ERROR << "Could not import into IOI with id: " << destIoi.Id;
            return ara::core::Result<void>::FromError(resourceId.Error());
        }

        if (contentProps.ContainerProps.Format == ksp::CryptoMaterialEncodingFormat::CUSTOM)
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto ret = m_keySlotManager->importToKeySlot(destIoi.Id, *resourceId);
            if (!ret)
            {
                m_runtimeKeyContainer->DecrementRefCount(*resourceId);
                LOG_ERROR << "Could not import into IOI with id: " << destIoi.Id;
                return ara::core::Result<void>::FromError(ret.Error());
            }
        }
        else
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto ret = m_keySlotManager->saveToKeySlot(destIoi.Id, *resourceId);
            if (!ret)
            {
                m_runtimeKeyContainer->DecrementRefCount(*resourceId);
                LOG_ERROR << "Could not save into IOI with id: " << destIoi.Id;
                return ara::core::Result<void>::FromError(ret.Error());
            }
        }

        // KeySlotManager Increases RefCount during importToKeySlot
        // here we need to release our ownership by decrementing it
        m_runtimeKeyContainer->DecrementRefCount(*resourceId);
    }
    else
    {
        // IOI is volatile container

        // get the resource id from iointerface id
        std::uint32_t resourceID{ioiID & 0x7FFF'FFFFU};

        // check if target container will fit the current object
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto capacity = m_runtimeKeyContainer->GetPayloadCapacity(resourceID);
        if (!capacity.HasValue())
        {
            LOG_ERROR << "Could not get payload capacity for ResourceID: 0x" << resourceID << "\n";
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
        }
        if (capacity.Value() < importObject.payloadSize)
        {
            LOG_ERROR << "Insufficient capacity in IOI id: 0x" << ioiID
                      << "to store " << importObject.payloadSize << "\n";
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientCapacity);
        }

        // check for validity of content props
        if (contentProps.mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
        {
            LOG_ERROR << "In content props, mContentAllowedUsage shall not be set to "
                         "kAllowPrototypedOnly "
                         "while importing to volatile container. IOI id: "
                      << ioiID << "\n";
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kContentRestrictions);
        }
        

        if (contentProps.ContainerProps.Format != ksp::CryptoMaterialEncodingFormat::CUSTOM)
        {
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto ret = m_runtimeKeyContainer->SetKeyObjectData(resourceID,
                                                               contentProps,
                                                               importObject.payload,
                                                               importObject.payloadSize);
        
            if (!ret.HasValue())
            {
                LOG_ERROR << "Could not import into IOI with id:" << ioiID << "\n";
                return ara::core::Result<void>::FromError(ret.Error());
            }
        }
        else
        {
            CryptoObject importDataPackage{};
            importDataPackage.Props = contentProps;
            importDataPackage.Data.assign(importObject.payload,
                                          // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic
                                          importObject.payload + importObject.payloadSize);
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto ret = m_runtimeKeyContainer->ImportData(resourceID, importDataPackage);
            if (!ret.HasValue())
            {
                LOG_ERROR << "Could not import into IOI with id: 0x" << ioiID << "\n";
                return ara::core::Result<void>::FromError(ret.Error());
            }
        }

        if (0U != destIoi.InstanceHandle)
        {
            m_runtimeKeyContainer->DecrementRefCount(destIoi.InstanceHandle);
            destIoi.InstanceHandle = 0U;
        }
    }

    destIoi.RuntimeVersion += 1U;

    LOG_INFO << "Import successfull into IOI with id: " << ioiID;
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::LoadFromIOInterface(const IOInterfaceHandleType& ioi,
                                        ara::crypto::CryptoObjectType expectedType)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

    LOG_INFO << "Loading crypto material from ioiId: " << ioi.Id;

    if (isIoiKeySlot(ioi))
    {
        keyHandle = loadCryptoMaterialFromKeySlot(ioi, expectedType);
    }
    else
    {
        keyHandle = loadCryptoMaterialFromContainer(ioi, expectedType);
    }

    return keyHandle;
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto KeyStorageProvider::loadCryptoMaterialFromKeySlot(const IOInterfaceHandleType& ioiHandle,
                                                       ara::crypto::CryptoObjectType expectedType)
    -> ara::core::Result<CryptoObjectHandleType>
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto versionofKeySlot = m_keySlotManager->getRuntimeVersionOfKeySlot(ioiHandle.Id);
    if (versionofKeySlot.HasValue())
    {
        if (ioiHandle.RuntimeVersion == versionofKeySlot)
        {
            keyHandle = m_keySlotManager->loadKey(ioiHandle.Id, expectedType);
        }
        else
        {
            LOG_INFO << "Attempt to load from a modified ioiHandle: " << ioiHandle.Id;
            keyHandle.EmplaceError(CryptoErrc::kModifiedResource);
        }
    }
    else
    {
        LOG_INFO << "Attempt to load from a modified ioiHandle: " << ioiHandle.Id;
        keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return keyHandle;
}

bool KeyStorageProvider::isIoiKeySlot(const IOInterfaceHandleType& ioiHandle) const
{
    if (ioiHandle.Id < MAX_IOI_KEYSLOT_RANGE)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto KeyStorageProvider::loadCryptoMaterialFromContainer(const IOInterfaceHandleType& ioiHandle,
                                                         ara::crypto::CryptoObjectType expectedType)
    -> ara::core::Result<CryptoObjectHandleType>
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

    if (ioiHandle.InstanceHandle != 0U)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(ioiHandle.InstanceHandle);
        if (contentProps.HasValue())
        {
            if (contentProps.Value().mObjectSize > 0U)
            {
                if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
                    expectedType == contentProps.Value().mObjectType)
                {
                    m_runtimeKeyContainer->IncrementRefCount(ioiHandle.InstanceHandle);
                    keyHandle.EmplaceValue(ioiHandle.InstanceHandle);
                }
                else
                {
                    LOG_ERROR << "Attempt to load an object with an unexpected type";
                    keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
                }
            }
            else
            {
                LOG_ERROR << "Attempt to load from a empty volContainer: " << ioiHandle.Id;
                keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
            }
        }
        else
        {
            LOG_ERROR << "Could not get contentProps of KeySlot with IOI Id: " << ioiHandle.Id;
            keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
        }
    }
    else
    {
        std::uint32_t mappedIoi{ioiHandle.Id - MAX_IOI_KEYSLOT_RANGE};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(mappedIoi);
        if (contentProps.HasValue())
        {
            if (contentProps.Value().mObjectSize > 0U)
            {
                LOG_INFO << "Loading Crypto Object of size: " << contentProps.Value().mObjectSize;
                if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
                    expectedType == contentProps.Value().mObjectType)
                {
                    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                    auto newInstanceHandle =
                        m_runtimeKeyContainer->DuplicateElement(mappedIoi, true);
                    if (newInstanceHandle.HasValue())
                    {
                        m_runtimeKeyContainer->IncrementRefCount(newInstanceHandle.Value());
                        ioiHandle.InstanceHandle = newInstanceHandle.Value();
                        keyHandle.EmplaceValue(newInstanceHandle.Value());
                    }
                    else
                    {
                        LOG_ERROR << "Could not reserve memory to instantiate object of vol "
                                     "container with "
                                     "IOI Id: "
                                  << mappedIoi << newInstanceHandle.Error().Message().data();
                        keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
                    }
                }
                else
                {
                    LOG_ERROR << "Attempt to load an object with an unexpected type";
                    keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
                }
            }
            else
            {
                LOG_ERROR << "Attempt to load from a empty volContainer: " << mappedIoi;
                keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
            }
        }
        else
        {
            LOG_ERROR << "Could not get contentProps of KeySlot with IOI Id: " << mappedIoi;
            keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
        }
    }

    return keyHandle;
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetCryptoObjectContentProps(ResourceId resourceId) const
{
    LOG_INFO << "Retrieving content props for ResourceId: " << resourceId;
    return m_runtimeKeyContainer->GetContentProps(resourceId);
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
KeyStorageProvider::GetCryptoObjectData(ResourceId resourceId) const
{
    return m_runtimeKeyContainer->GetData(resourceId);
}

ara::core::Result<void> KeyStorageProvider::IncrementRefCountCryptoObject(ResourceId resourceId)
{
    return m_runtimeKeyContainer->IncrementRefCount(resourceId);
}

ara::core::Result<void> KeyStorageProvider::DecrementRefCountCryptoObject(ResourceId resourceId)
{
    return m_runtimeKeyContainer->DecrementRefCount(resourceId);
}

ara::core::Result<ResourceId> KeyStorageProvider::FindPublicKey(ResourceId privKeyResourceId) const
{
    return m_runtimeKeyContainer->FindPublicKey(privKeyResourceId);
}

ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>
KeyStorageProvider::getContainerProps(const IOInterfaceHandleType& ioiHandle) const
{
    /* check if target is valid */
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ioiValidRes = IsIOInterfaceValid(ioiHandle);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "Could not find IOI with Id: " << ioiHandle.Id;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
            FromError(ioiValidRes.Error());
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "IOI was modified. Id :" << ioiHandle.Id;
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
            FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioiHandle))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto coHandle = m_keySlotManager->getResourceId(ioiHandle.Id);
        if (!coHandle)
        {
            return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
                FromError(coHandle.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = m_runtimeKeyContainer->GetContentProps(*coHandle);
        if (!contentProps)
        {
            ksp::IKeyStorageProvider::CryptoObjectContainerProps materialInfo{{}};
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            const auto& deployment = m_keyManagerConfig.getKeyDeployment(ioiHandle.Id);
            if (!deployment)
            {
                return ara::core::
                    Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                        deployment.Error());
            }
            // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
            auto associatedProvider = m_keyManagerConfig.getAssociatedProviderHandle(ioiHandle.Id);
            if (!associatedProvider)
            {
                return ara::core::
                    Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromError(
                        associatedProvider.Error());
            }

            materialInfo.DeploymentType = deployment.Value().first;
            materialInfo.TargetProvider = associatedProvider.Value();
            return ara::core::Result<
                ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(materialInfo);
        }
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
            FromValue(contentProps.Value().ContainerProps);
    }
    std::uint32_t actualId{ioiHandle.Id - MAX_IOI_KEYSLOT_RANGE};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = m_runtimeKeyContainer->GetContentProps(actualId);
    if (!contentProps)
    {
        return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::
            FromError(contentProps.Error());
    }
    return ara::core::Result<ksp::IKeyStorageProvider::CryptoObjectContainerProps>::FromValue(
        contentProps.Value().ContainerProps);
}

} // namespace ksp
} // namespace crypto
} // namespace svc
