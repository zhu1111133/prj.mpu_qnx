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

#include "CertSlotManager.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/CryptoLog.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace certstore
{
CertSlotManager::CertSlotManager(IMemoryManager& memManager,
                                 IRamCertContainer& ramContainer,
                                 ICertManagerConfig& certCfg):
    ICertSlotManager{},
    mMemManager(memManager),
    mRamCertContainer(ramContainer),
    mCertManagerConfig(certCfg),
    mMutex{},
    mCertSlotTable{}
{
}

ara::core::Result<CertSlotId> CertSlotManager::loadCertSlot(const CertSlotId certSlotId)
{
    // local variables
    // if not found: the provided cert slot is invalid
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument);
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundCertSlotInTable = mCertSlotTable.find(certSlotId);
    if (foundCertSlotInTable == mCertSlotTable.end())
    {
        // no entry found in cert slot table
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto insertedElement = mCertSlotTable.insert({certSlotId,
                                                      {
                                                          0U,    // Version
                                                          1U,    // RefCount
                                                          0U,    // cachedRHandle
                                                          false, // busy
                                                      }});
        foundCertSlotInTable = insertedElement.first;
    }
    else
    {
        // entry found in cert slot table
        incrementRefCount(foundCertSlotInTable->first);
    }

    // if the slot is not empty, and we dont have a cached copy yet, we create it now
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isCertSlotEmpty = mCertManagerConfig.IsCertSlotEmpty(foundCertSlotInTable->first);
    if (((isCertSlotEmpty.HasValue()) && !(isCertSlotEmpty.Value())) &&
        (foundCertSlotInTable->second.cachedRHandle == 0U))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto cachedCertSlot = loadCertMaterialToRam(certSlotId);
        if (cachedCertSlot.HasValue())
        {
            foundCertSlotInTable->second.cachedRHandle = cachedCertSlot.Value();
        }
    }

    ret.EmplaceValue(certSlotId);
    return ret;
}

ara::core::Result<CertSlotId>
CertSlotManager::loadCertSlot(const ara::core::InstanceSpecifier& instanceSpec)
{
    // local variables
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kLogicFault);
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certSlotId = mCertManagerConfig.GetCertSlotId(instanceSpec);

    if (certSlotId.HasValue())
    {
        return loadCertSlot(certSlotId.Value());
    }
    else
    {
        LOG_ERROR << "Instance specifier not found in config: " << instanceSpec.ToString().data();
        ret.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return ret;
}

ara::core::Result<void> CertSlotManager::incrementRefCount(CertSlotId certSlotId)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        foundEntry->second.refCount += 1U;
    }
    else
    {
        LOG_ERROR << "No entry found for certslot with id: " << certSlotId;
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    return {};
}

ara::core::Result<void> CertSlotManager::decrementRefCount(CertSlotId certSlotId)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        foundEntry->second.refCount -= 1U;
        if (foundEntry->second.refCount == 0U)
        {
            if (foundEntry->second.cachedRHandle != 0U)
            {
                mRamCertContainer.DecrementRefCount(foundEntry->second.cachedRHandle);
            }

            static_cast<void>(mCertSlotTable.erase(foundEntry));
        }
    }
    else
    {
        LOG_ERROR << "No entry found for certslot with id: " << certSlotId;
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }
    return {};
}

ara::core::Result<RamCertId> CertSlotManager::loadCertMaterialToRam(CertSlotId certSlotId) const
{   
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = mCertManagerConfig.GetContentProps(certSlotId);
    if (!contentProps.HasValue())
    {
        LOG_ERROR << "Could not read content props for CertSlotId: \n" << certSlotId;
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ramCertElement = mRamCertContainer.AllocateElement(contentProps.Value().certificateSize);
    if (!ramCertElement.HasValue())
    {
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kLogicFault);
    }

    // create ram container props based on the slot props
    CertMaterialProperties contentPropsVal{};
    contentPropsVal.mCertSlotProps = contentProps.Value();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ramCopyCreationRes =
        mRamCertContainer.PopulateFromCertSlot(ramCertElement.Value(), certSlotId, contentPropsVal);
    if (!ramCopyCreationRes.HasValue())
    {
        mRamCertContainer.DecrementRefCount(ramCertElement.Value());
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kLogicFault);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto markedReadOnly = mRamCertContainer.MarkElementReadOnly(ramCertElement.Value());
    if (!markedReadOnly.HasValue())
    {
        mRamCertContainer.DecrementRefCount(ramCertElement.Value());
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kLogicFault);
    }

    return ramCertElement.Value();
}

// todo: do we need rwAccess for certs?
ara::core::Result<void> CertSlotManager::openCertSlot(CertSlotId certSlotId, bool rwAccess)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto openSuccessful = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    LOG_INFO << "Opening certSlot: " << certSlotId;

    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        if ((rwAccess) && (foundEntry->second.busy))
        {
            openSuccessful.EmplaceError(CryptoErrc::kBusyResource);
            LOG_ERROR << "Trying to RW open a busy certslot: " << certSlotId;
        }
        else
        {
            foundEntry->second.busy = rwAccess;
            openSuccessful.EmplaceValue();
        }
    }
    else
    {
        LOG_ERROR << "No entry for handle: " << certSlotId;
        openSuccessful.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return openSuccessful;
}

void CertSlotManager::closeCertSlot(CertSlotId certSlotId, bool rwHandle)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        if (rwHandle)
        {
            foundEntry->second.busy = false;
        }

        decrementRefCount(certSlotId);
    }
    else
    {
        LOG_ERROR << "No entry for handle: " << certSlotId;
    }
}

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto CertSlotManager::getRuntimeVersionOfCertSlot(CertSlotId certSlotId) const
    -> ara::core::Result<CertSlotVersion>
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // The provided object is incompatible with requested operation or its configuration
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certSlotVersion =
        ara::core::Result<CertSlotVersion>::FromError(CryptoErrc::kIncompatibleObject);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        certSlotVersion.EmplaceValue(foundEntry->second.version);
    }
    else
    {
        LOG_ERROR << "No entry found for certslot with id: " << certSlotId;
        certSlotVersion.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return certSlotVersion;
}

ara::core::Result<void> CertSlotManager::importToCertSlot(CertSlotId certSlotId,
                                                          RamCertId cachedRamCertId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ramContainerPropsRes = mRamCertContainer.GetContentProps(cachedRamCertId);
    if (!ramContainerPropsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(ramContainerPropsRes.Error());
    }

    // ram props are not to be written into storage. get the cert slot props only
    CertSlotContentProps certSlotProps {ramContainerPropsRes.Value().mCertSlotProps};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certMaterialRes = mRamCertContainer.GetCertMaterial(cachedRamCertId);
    if (!certMaterialRes.HasValue())
    {
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    return mCertManagerConfig.Update(certSlotId, certSlotProps, certMaterialRes.Value());
}

ara::core::Result<RamCertId> CertSlotManager::getCertId(CertSlotId certSlotId) const
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        return ara::core::Result<RamCertId>::FromValue(foundEntry->second.cachedRHandle);
    }
    else
    {
        LOG_ERROR << "No entry found for certslot with id: " << certSlotId;
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kUnreservedResource);
    }
}

} // namespace certstore
} // namespace crypto
} // namespace svc
