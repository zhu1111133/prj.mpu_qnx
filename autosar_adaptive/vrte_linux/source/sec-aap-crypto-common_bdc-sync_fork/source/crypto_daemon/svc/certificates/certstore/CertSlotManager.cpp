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
CertSlotManager::CertSlotManager(keystore::IMemoryManager& memManager,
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
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument);
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto foundCertSlotInTable = mCertSlotTable.find(certSlotId);
    if (foundCertSlotInTable == mCertSlotTable.end())
    {
        // no entry found in cert slot table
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
    auto isCertSlotEmpty = mCertManagerConfig.IsCertSlotEmpty(foundCertSlotInTable->first);
    if (((isCertSlotEmpty.HasValue()) && !(isCertSlotEmpty.Value())) &&
        (foundCertSlotInTable->second.cachedRHandle == 0U))
    {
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
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kLogicFault);
    auto certSlotId = mCertManagerConfig.GetCertSlotId(instanceSpec);

    if (certSlotId.HasValue())
    {
        return loadCertSlot(certSlotId.Value());
    }
    else
    {
        CLOG_ERROR("Instance specifier not found in config: %s", instanceSpec.ToString().data());
        ret.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return ret;
}

ara::core::Result<void> CertSlotManager::incrementRefCount(CertSlotId certSlotId)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        foundEntry->second.refCount += 1U;
    }
    else
    {
        CLOG_ERROR("No entry found for certslot with id: %u", certSlotId);
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    return {};
}

ara::core::Result<void> CertSlotManager::decrementRefCount(CertSlotId certSlotId)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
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
        CLOG_ERROR("No entry found for certslot with id: %u", certSlotId);
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }
    return {};
}

ara::core::Result<RamCertId> CertSlotManager::loadCertMaterialToRam(CertSlotId certSlotId) const
{
    auto contentProps = mCertManagerConfig.GetContentProps(certSlotId);
    if (!contentProps.HasValue())
    {
        CLOG_ERROR("Could not read content props for CertSlotId: %d\n", certSlotId);
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    auto ramCertElement = mRamCertContainer.AllocateElement(contentProps.Value().certificateSize);
    if (!ramCertElement.HasValue())
    {
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kLogicFault);
    }

    // create ram container props based on the slot props
    CertMaterialProperties contentPropsVal;
    contentPropsVal.mCertSlotProps = contentProps.Value();

    auto ramCopyCreationRes =
        mRamCertContainer.PopulateFromCertSlot(ramCertElement.Value(), certSlotId, contentPropsVal);
    if (!ramCopyCreationRes.HasValue())
    {
        mRamCertContainer.DecrementRefCount(ramCertElement.Value());
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kLogicFault);
    }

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
    auto openSuccessful = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    CLOG_INFO("Opening certSlot: %u", certSlotId);

    std::lock_guard<std::recursive_mutex> lock(mMutex);
    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        if ((rwAccess) && (foundEntry->second.busy))
        {
            openSuccessful.EmplaceError(CryptoErrc::kBusyResource);
            CLOG_ERROR("Trying to RW open a busy certslot: %u", certSlotId);
        }
        else
        {
            foundEntry->second.busy = rwAccess;
            openSuccessful.EmplaceValue();
        }
    }
    else
    {
        CLOG_ERROR("No entry for handle: %u", certSlotId);
        openSuccessful.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return openSuccessful;
}

void CertSlotManager::closeCertSlot(CertSlotId certSlotId, bool rwHandle)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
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
        CLOG_ERROR("No entry for handle: %u", certSlotId);
    }
}

auto CertSlotManager::getRuntimeVersionOfCertSlot(CertSlotId certSlotId) const
    -> ara::core::Result<CertSlotVersion>
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    // The provided object is incompatible with requested operation or its configuration
    auto certSlotVersion =
        ara::core::Result<CertSlotVersion>::FromError(CryptoErrc::kIncompatibleObject);

    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        certSlotVersion.EmplaceValue(foundEntry->second.version);
    }
    else
    {
        CLOG_ERROR("No entry found for certslot with id: %u", certSlotId);
        certSlotVersion.EmplaceError(CryptoErrc::kUnreservedResource);
    }

    return certSlotVersion;
}

ara::core::Result<void> CertSlotManager::importToCertSlot(CertSlotId certSlotId,
                                                          RamCertId cachedRamCertId)
{
    auto ramContainerPropsRes = mRamCertContainer.GetContentProps(cachedRamCertId);
    if (!ramContainerPropsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(ramContainerPropsRes.Error());
    }

    // ram props are not to be written into storage. get the cert slot props only
    CertSlotContentProps certSlotProps = ramContainerPropsRes.Value().mCertSlotProps;

    auto certMaterialRes = mRamCertContainer.GetCertMaterial(cachedRamCertId);
    if (!certMaterialRes.HasValue())
    {
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    return mCertManagerConfig.Update(certSlotId, certSlotProps, certMaterialRes.Value());
}

ara::core::Result<RamCertId> CertSlotManager::getCertId(CertSlotId certSlotId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto foundEntry = mCertSlotTable.find(certSlotId);
    if (foundEntry != mCertSlotTable.end())
    {
        return ara::core::Result<RamCertId>::FromValue(foundEntry->second.cachedRHandle);
    }
    else
    {
        CLOG_ERROR("No entry found for certslot with id: %u", certSlotId);
        return ara::core::Result<RamCertId>::FromError(CryptoErrc::kUnreservedResource);
    }
}

} // namespace certstore
} // namespace crypto
} // namespace svc
