#include "RamCertContainer.hpp"

#include <cstring>

#include "ara/crypto/common/crypto_error_domain.h"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
RamCertContainer::RamCertContainer(keystore::IMemoryManager& memoryManager,
                                   ICertManagerConfig& certCfg,
                                   const ICertLib& certLib):
    IRamCertContainer{},
    mMemManager(memoryManager),
    mCertManagerConfig(certCfg),
    mCertLib(certLib),
    mMutex{},
    mRunningRamCertIdCounter{0U},
    mCertificateTable{}
{
}

ara::core::Result<RamCertId> RamCertContainer::Insert(ara::crypto::ReadOnlyMemRegion serializedCert,
                                                      const CertificateTableRow& certTableRow)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    if (nullptr == serializedCert.data())
    {
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    auto id = AllocateElement(serializedCert.size());
    if (!id)
    {
        CLOG_ERROR("Allocate failed");
        return id;
    }
    auto res = SetValue(*id, serializedCert, certTableRow.mFormatId);
    if (!res)
    {
        CLOG_ERROR("SetValue failed");
        return ara::core::Result<RamCertId>::FromError(res.Error());
    }
    res = SetContentProps(*id, certTableRow.mContentProps);
    if (!res)
    {
        CLOG_ERROR("SetContentProps failed");
        return ara::core::Result<RamCertId>::FromError(res.Error());
    }
    if (certTableRow.mReadOnly)
    {
        res = MarkElementReadOnly(*id);
        if (!res)
        {
            CLOG_ERROR("MarkElementReadOnly failed");
            return ara::core::Result<RamCertId>::FromError(res.Error());
        }
    }

    return *id;
}

ara::core::Result<ara::crypto::ReadOnlyMemRegion>
RamCertContainer::GetCertMaterial(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry in CertificateTable with id: %u", ramCertId);
        return ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource); // TODO use cert specific error
    }
    auto& certificate = iter->second;

    if (!certificate.mReadOnly)
    {
        CLOG_ERROR("Resource is still being written upon. RamCertId: %u", ramCertId);
        return ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    return ara::crypto::ReadOnlyMemRegion{certificate.mCertificate};
}

ara::core::Result<ara::crypto::Serializable::FormatId>
RamCertContainer::GetCertFormat(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry in CertificateTable with id: %u", ramCertId);
        return ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& certificate = iter->second;

    return ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(certificate.mFormatId);
}

ara::core::Result<RamCertId> RamCertContainer::FindCert(const CertQuery& certQuery) const
{
    auto it = std::find_if(mCertificateTable.begin(),
                           mCertificateTable.end(),
                           [&certQuery, this](const auto& e) -> bool {
                               // get der certificate from volatile table
                               std::lock_guard<std::recursive_mutex> lock(mMutex);

                               auto& certData = e.second;

                               if (!certData.mContentProps.mIsSession)
                               {
                                   CLOG_INFO("cert not in volatile storage. discarding");
                                   // cert not in volatile storage. discarding
                                   return false;
                               }
                               if (!certData.mReadOnly)
                               {
                                   CLOG_ERROR("Resource is still being written upon. RamCertId: %u",
                                              e.first);
                                   // there was an error reading the cert. we can only return a bool
                                   return false;
                               }

                               auto matchResult = mCertLib.MatchCertificateAttributes(
                                   ara::crypto::ReadOnlyMemRegion{certData.mCertificate},
                                   certQuery);
                               if (!matchResult.HasValue())
                               {
                                   // there was an error parsing the cert. we can only return a bool
                                   return false;
                               }
                               else
                               {
                                   CLOG_INFO("Certificate match found, RamCertId: %x", e.first);
                               }
                               return matchResult.Value();
                           });
    if (it == mCertificateTable.end())
    {
        // not found, but not really an error, send expected result
        CLOG_INFO("cert with given parameters not found");
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier);
    }
    return ara::core::Result<RamCertId>::FromValue(it->first);
}

ara::core::Result<RamCertId> RamCertContainer::AllocateElement(size_t len)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto newHandle = getNextFreeHandle();

    if (newHandle == 0U)
    {
        return ara::core::Result<RamCertId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    // creating a certificate table entry
    CertificateTableRow row;
    row.mRefCount = 1U;
    row.mReadOnly = false;
    row.mContentProps = {};

    // allocating buffer for data
    /* RULECHECKER_comment(4, 1, check_cast_pointer_void,
    "Fine in this case because mem manager only allocates POD. to avoid the cast, IMemoryManager \
    should be refactored. But IMemoryManager has many to several crypto components", true) */
    row.mCertificate =
        ara::crypto::ReadWriteMemRegion{static_cast<uint8_t*>(mMemManager.allocateMemory(len)),
                                        len};
    CLOG_INFO("RamCertContainer::DecrementRefCount iter->second.mRefCount %d:", row.mRefCount);
    if (nullptr == row.mCertificate.data())
    {
        CLOG_ERROR("Error in Allocating memory for Crypto Object of size: %zu", len);
        row.mCertificate = ara::crypto::ReadWriteMemRegion{};
        return ara::core::Result<RamCertId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    static_cast<void>(
        memset(static_cast<void*>(row.mCertificate.data()), 0, row.mCertificate.size()));
    static_cast<void>(
        mCertificateTable.insert(std::pair<RamCertId, CertificateTableRow>(newHandle, row)));

    return ara::core::Result<RamCertId>::FromValue(newHandle);
}

auto RamCertContainer::getNextFreeHandle() -> RamCertId
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    if (mRunningRamCertIdCounter < MAX_ALLOWED_CERTID)
    {
        mRunningRamCertIdCounter += 1U;
        return mRunningRamCertIdCounter;
    }
    else
    {
        // TODO: This theoretically can happen.
        // In that case we need to find an free one. And that will cost time.
        // How realistic is it that this will overflow (uint32_t) / 2?
        CLOG_ERROR("Overflow of ressourceHandle");
        return 0U;
    }
}

ara::core::Result<void> RamCertContainer::SetValue(RamCertId ramCertId,
                                                   ara::crypto::ReadOnlyMemRegion serializedCert,
                                                   ara::crypto::Serializable::FormatId formatId)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    // get entry in certificate table
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry in CertificateTable with id: %d\n", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& certificate = iter->second;

    // checking if ram buffer was initialized
    if ((certificate.mCertificate.data() == nullptr) || (certificate.mCertificate.size() == 0U))
    {
        CLOG_ERROR("No allocated memory for RamCertId: %d\n", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // checking if ram buffer has the right size
    if (serializedCert.size() != certificate.mCertificate.size())
    {
        CLOG_ERROR("Wrong buffer allocation for RamCertId: %d\n", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // load the crypto object
    static_cast<void>(memcpy(static_cast<void*>(certificate.mCertificate.data()),
                             serializedCert.data(),
                             serializedCert.size()));
    certificate.mFormatId = formatId;

    // return success
    CLOG_INFO("Data is loaded into ram container with RamCertId=%d\n", ramCertId);

    return {};
}

ara::core::Result<void> RamCertContainer::PopulateFromCertSlot(RamCertId ramCertId,
                                                               CertSlotId certSlotId,
                                                               CertMaterialProperties& propsToBeSet)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    // get entry in certificate table
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& certificate = iter->second;

    if (certificate.mReadOnly)
    {
        CLOG_ERROR("Resource is readonly with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    certificate.mContentProps = propsToBeSet;

    if ((certificate.mCertificate.data() == nullptr) || (certificate.mCertificate.size() == 0U))
    {
        CLOG_ERROR("No allocated memory for RamCertId: %d\n", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    // load the crypto object
    auto loaded = mCertManagerConfig.GetCertMaterial(certSlotId);
    if (!loaded.HasValue())
    {
        CLOG_ERROR("Failed GetCertMaterial for certSlotId: %d\n", certSlotId);
        mMemManager.freeMemory(static_cast<void*>(certificate.mCertificate.data()));
        certificate.mCertificate = ara::crypto::ReadWriteMemRegion{};
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    if (certificate.mCertificate.size() != loaded.Value().size())
    {
        CLOG_ERROR("Wrong RAM allocation size for RamCertId: %d\n", ramCertId);
        mMemManager.freeMemory(static_cast<void*>(certificate.mCertificate.data()));
        certificate.mCertificate = ara::crypto::ReadWriteMemRegion{};
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    static_cast<void>(
        memcpy(certificate.mCertificate.data(), loaded.Value().data(), loaded.Value().size()));

    // return success
    CLOG_INFO("Contents from KeySlotId=%d is loaded into ram container with RamCertId=%d",
              certSlotId,
              ramCertId);

    CLOG_INFO(
        "certificate : %s",
        api::utils::bytes::toHex(static_cast<const std::uint8_t*>(certificate.mCertificate.data()),
                                 static_cast<std::size_t>(16))
            .c_str());

    return {};
}

ara::core::Result<void> RamCertContainer::SetContentProps(RamCertId ramCertId,
                                                          const CertMaterialProperties props)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);
    // get entry in certificate table
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& certificate = iter->second;

    if (!certificate.mReadOnly)
    {
        certificate.mContentProps = props;
    }
    else
    {
        // temp workaround to support DN usecases, real impl needed
        certificate.mContentProps = props;

        // CLOG_ERROR( "Resource is readonly with id: %u", ramCertId );
        // return ara::core::Result<void>::FromError( ara::crypto::CryptoErrc::kUsageViolation );
    }

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamCertContainer::MarkElementReadOnly(RamCertId ramCertId)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    iter->second.mReadOnly = true;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RamCertContainer::IsElementReadOnly(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto IsReadOnlyRet = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        IsReadOnlyRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        IsReadOnlyRet.EmplaceValue(iter->second.mReadOnly);
    }

    return IsReadOnlyRet;
}
ara::core::Result<void> RamCertContainer::IncrementRefCount(RamCertId ramCertId)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        CLOG_INFO("RamCertContainer::IncrementRefCount iter->second.mRefCount %d:",
                  iter->second.mRefCount);
        auto& mRefCount = iter->second.mRefCount;
        mRefCount = mRefCount + 1U;
        CLOG_INFO("RamCertContainer::IncrementRefCount iter->second.mRefCount %d:",
                  iter->second.mRefCount);
        return ara::core::Result<void>::FromValue();
    }
}

ara::core::Result<void> RamCertContainer::DecrementRefCountAll()
{
    auto ret = ara::core::Result<void>::FromValue();

    std::map<RamCertId, CertificateTableRow>::iterator iter = mCertificateTable.begin();
    while (iter != mCertificateTable.end())
    {
        // pass the iterator, because the function might modify the map
        // DecrementRefCountIterator will take care of updating the iterator accordingly
        ret = DecrementRefCountIterator(iter->first, &iter);
        if (!ret.HasValue())
        {
            return ara::core::Result<void>::FromError(ret.Error());
        }
    }

    return ret;
}

ara::core::Result<void> RamCertContainer::DecrementRefCount(RamCertId ramCertId)
{
    return DecrementRefCountIterator(ramCertId, nullptr);
}

ara::core::Result<void> RamCertContainer::DecrementRefCountIterator(
    RamCertId ramCertId,
    std::map<RamCertId, CertificateTableRow>::iterator* returnedIter)
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto ret = ara::core::Result<void>::FromValue();

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry in CertificateTable with id: %u", ramCertId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    auto& mRefCount = iter->second.mRefCount;

    CLOG_INFO("RamCertContainer::DecrementRefCount mRefCount:%d", mRefCount);
    if (mRefCount > 0U)
    {
        CLOG_INFO("RamCertContainer::DecrementRefCount");
        mRefCount--;
    }
    else
    {
        CLOG_ERROR("Invalid reference to RamCertContainer");
        ret = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    }

    CLOG_INFO("RamCertContainer::DecrementRefCount mRefCount: %d", mRefCount);
    if (mRefCount == 0U)
    {
        CLOG_INFO("Deleting entry from ram table id: %u", ramCertId);
        static_cast<void>(
            memset(iter->second.mCertificate.data(), 0, iter->second.mCertificate.size()));
        mMemManager.freeMemory(iter->second.mCertificate.data());
        // erasing will make the returned iterator invalid, get a new one
        auto itr = mCertificateTable.erase(iter);
        if (returnedIter != nullptr)
        {
            *returnedIter = itr;
        }
    }
    else
    {
        // no change in the map, returned iterator can be incremented
        if (returnedIter != nullptr)
        {
            ++(*returnedIter);
        }
    }

    return ret;
}

ara::core::Result<bool> RamCertContainer::IsElementEmpty(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto IsEmptyElementRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        IsEmptyElementRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        auto& certificate = iter->second;
        // checking if cert material is empty
        if ((certificate.mCertificate.data() == nullptr) ||
            (certificate.mCertificate.size() == 0U) ||
            (certificate.mContentProps.mCertSlotProps.certificateSize == 0U))
        {
            CLOG_INFO("Cert Material is empty for RamCertId: %d\n", ramCertId);
            IsEmptyElementRet.EmplaceValue(true);
        }
        else
        {
            IsEmptyElementRet.EmplaceValue(false);
        }
    }

    return IsEmptyElementRet;
}

ara::core::Result<CertMaterialProperties>
RamCertContainer::GetContentProps(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock(mMutex);

    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
        CLOG_ERROR("Unable to find entry inCertTable with id: %u", ramCertId);
        return ara::core::Result<CertMaterialProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return iter->second.mContentProps;
}
} // namespace certstore
} // namespace crypto
} // namespace svc
