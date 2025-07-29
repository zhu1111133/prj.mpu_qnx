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
RamCertContainer::RamCertContainer(IMemoryManager& memoryManager,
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
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    if (nullptr == serializedCert.data())
    {
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto id = AllocateElement(serializedCert.size());
    if (!id)
    {
         LOG_ERROR << "Allocate failed";
        return id;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto res = SetValue(*id, serializedCert, certTableRow.mFormatId);
    if (!res)
    {
         LOG_ERROR << "SetValue failed";
        return ara::core::Result<RamCertId>::FromError(res.Error());
    }
    res = SetContentProps(*id, certTableRow.mContentProps);
    if (!res)
    {
         LOG_ERROR << "SetContentProps failed";
        return ara::core::Result<RamCertId>::FromError(res.Error());
    }
    if (certTableRow.mReadOnly)
    {
        res = MarkElementReadOnly(*id);
        if (!res)
        {
             LOG_ERROR << "MarkElementReadOnly failed";
            return ara::core::Result<RamCertId>::FromError(res.Error());
        }
    }

    return *id;
}

ara::core::Result<ara::crypto::ReadOnlyMemRegion>
RamCertContainer::GetCertMaterial(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry in CertificateTable with id: " << ramCertId;
        return ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource); // TODO use cert specific error
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& certificate = iter->second;

    if (!certificate.mReadOnly)
    {
         LOG_ERROR << "Resource is still being written upon. RamCertId: " << ramCertId;
        return ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
            ara::crypto::CryptoErrc::kBusyResource);
    }

    return ara::crypto::ReadOnlyMemRegion{certificate.mCertificate};
}

ara::core::Result<ara::crypto::Serializable::FormatId>
RamCertContainer::GetCertFormat(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry in CertificateTable with id: " << ramCertId;
        return ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& certificate = iter->second;

    return ara::core::Result<ara::crypto::Serializable::FormatId>::FromValue(certificate.mFormatId);
}

ara::core::Result<RamCertId> RamCertContainer::FindCert(const CertQuery& certQuery) const
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto it = std::find_if(mCertificateTable.begin(),
                           mCertificateTable.end(),
                           [&certQuery, this](const auto& e) -> bool {
                               // get der certificate from volatile table
                               
                               // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
                               auto& certData = e.second;

                               if (!certData.mContentProps.mIsSession)
                               {
                                   LOG_INFO << "cert not in volatile storage. discarding";
                                   // cert not in volatile storage. discarding
                                   return false;
                               }
                               if (!certData.mReadOnly)
                               {
                                    LOG_ERROR << "Resource is still being written upon. RamCertId: " <<
                                              e.first;
                                   // there was an error reading the cert. we can only return a bool
                                   return false;
                               }

                               // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
                                   LOG_INFO << "Certificate match found, RamCertId: " << e.first;
                               }
                               return matchResult.Value();
                           });
    if (it == mCertificateTable.end())
    {
        // not found, but not really an error, send expected result
        LOG_INFO << "cert with given parameters not found";
        return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier);
    }
    return ara::core::Result<RamCertId>::FromValue(it->first);
}

ara::core::Result<RamCertId> RamCertContainer::AllocateElement(size_t len)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto newHandle = getNextFreeHandle();

    if (newHandle == 0U)
    {
        return ara::core::Result<RamCertId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    // creating a certificate table entry
    CertificateTableRow row{};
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
    LOG_INFO << "RamCertContainer::DecrementRefCount iter->second.mRefCount : " << row.mRefCount;
    if (nullptr == row.mCertificate.data())
    {
         LOG_ERROR << "Error in Allocating memory for Crypto Object of size: " << len;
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

// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto RamCertContainer::getNextFreeHandle() -> RamCertId
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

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
         LOG_ERROR << "Overflow of ressourceHandle";
        return 0U;
    }
}

ara::core::Result<void> RamCertContainer::SetValue(RamCertId ramCertId,
                                                   ara::crypto::ReadOnlyMemRegion serializedCert,
                                                   ara::crypto::Serializable::FormatId formatId)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // get entry in certificate table
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry in CertificateTable with id: " << ramCertId << "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& certificate = iter->second;

    // checking if ram buffer was initialized
    if ((certificate.mCertificate.data() == nullptr) || (certificate.mCertificate.size() == 0U))
    {
         LOG_ERROR << "No allocated memory for RamCertId: " << ramCertId <<  "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // checking if ram buffer has the right size
    if (serializedCert.size() != certificate.mCertificate.size())
    {
         LOG_ERROR << "Wrong buffer allocation for RamCertId:" << ramCertId <<  "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // load the crypto object
    static_cast<void>(memcpy(static_cast<void*>(certificate.mCertificate.data()),
                             serializedCert.data(),
                             serializedCert.size()));
    certificate.mFormatId = formatId;

    // return success
    LOG_INFO << "Data is loaded into ram container with RamCertId=" << ramCertId <<  "\n";

    return {};
}

ara::core::Result<void> RamCertContainer::PopulateFromCertSlot(RamCertId ramCertId,
                                                               CertSlotId certSlotId,
                                                               CertMaterialProperties& propsToBeSet)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // get entry in certificate table
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& certificate = iter->second;

    if (certificate.mReadOnly)
    {
         LOG_ERROR << "Resource is readonly with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
    }

    certificate.mContentProps = propsToBeSet;

    if ((certificate.mCertificate.data() == nullptr) || (certificate.mCertificate.size() == 0U))
    {
         LOG_ERROR << "No allocated memory for RamCertId: " << ramCertId <<  "\n";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    // load the crypto object
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto loaded = mCertManagerConfig.GetCertMaterial(certSlotId);
    if (!loaded.HasValue())
    {
         LOG_ERROR << "Failed GetCertMaterial for certSlotId: " << certSlotId <<  "\n";
        mMemManager.freeMemory(static_cast<void*>(certificate.mCertificate.data()));
        certificate.mCertificate = ara::crypto::ReadWriteMemRegion{};
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    if (certificate.mCertificate.size() != loaded.Value().size())
    {
         LOG_ERROR << "Wrong RAM allocation size for RamCertId: " << ramCertId <<  "\n";
        mMemManager.freeMemory(static_cast<void*>(certificate.mCertificate.data()));
        certificate.mCertificate = ara::crypto::ReadWriteMemRegion{};
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    static_cast<void>(
        memcpy(certificate.mCertificate.data(), loaded.Value().data(), loaded.Value().size()));

    // return success
    LOG_INFO << "Contents from KeySlotId=" << certSlotId << "is loaded into ram container with RamCertId=" << 
              ramCertId;

    LOG_INFO << 
        "certificate : " <<
        api::utils::bytes::toHex(static_cast<const std::uint8_t*>(certificate.mCertificate.data()),
                                 static_cast<std::size_t>(16))
            .c_str();

    return {};
}

ara::core::Result<void> RamCertContainer::SetContentProps(RamCertId ramCertId,
                                                          const CertMaterialProperties props)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};
    // get entry in certificate table
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& certificate = iter->second;

    if (!certificate.mReadOnly)
    {
        certificate.mContentProps = props;
    }
    else
    {
        // temp workaround to support DN usecases, real impl needed
        certificate.mContentProps = props;

        //  LOG_ERROR <<  "Resource is readonly with id: %u", ramCertId );
        // return ara::core::Result<void>::FromError( ara::crypto::CryptoErrc::kUsageViolation );
    }

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> RamCertContainer::MarkElementReadOnly(RamCertId ramCertId)
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }

    iter->second.mReadOnly = true;

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RamCertContainer::IsElementReadOnly(RamCertId ramCertId) const
{
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    ara::core::Result<bool> IsReadOnlyRet{ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault)};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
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
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        LOG_INFO << "RamCertContainer::IncrementRefCount iter->second.mRefCount " << iter->second.mRefCount << ":";
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto& mRefCount = iter->second.mRefCount;
        // coverity[autosar_cpp14_a4_7_1_violation] mRefCount never stores a value larger than uint32
        mRefCount = static_cast<uint32_t>(mRefCount + 1U);
        LOG_INFO << "RamCertContainer::IncrementRefCount iter->second.mRefCount" << iter->second.mRefCount << ":";
        return ara::core::Result<void>::FromValue();
    }
}

ara::core::Result<void> RamCertContainer::DecrementRefCountAll()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<void>::FromValue();

    std::map<RamCertId, CertificateTableRow>::iterator iter {mCertificateTable.begin()};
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
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = ara::core::Result<void>::FromValue();

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry in CertificateTable with id: " << ramCertId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto& mRefCount = iter->second.mRefCount;

    LOG_INFO << "RamCertContainer::DecrementRefCount mRefCount: " << mRefCount;
    if (mRefCount > 0U)
    {
        LOG_INFO << "RamCertContainer::DecrementRefCount";
        mRefCount--;
    }
    else
    {
         LOG_ERROR << "Invalid reference to RamCertContainer";
        ret = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);
    }

    LOG_INFO << "RamCertContainer::DecrementRefCount mRefCount: " << mRefCount;
    if (mRefCount == 0U)
    {
        LOG_INFO << "Deleting entry from ram table id: " << ramCertId;
        static_cast<void>(
            memset(iter->second.mCertificate.data(), 0, iter->second.mCertificate.size()));
        mMemManager.freeMemory(iter->second.mCertificate.data());
        // erasing will make the returned iterator invalid, get a new one
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto IsEmptyElementRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        IsEmptyElementRet.EmplaceError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto& certificate = iter->second;
        // checking if cert material is empty
        if ((certificate.mCertificate.data() == nullptr) ||
            (certificate.mCertificate.size() == 0U) ||
            (certificate.mContentProps.mCertSlotProps.certificateSize == 0U))
        {
            LOG_INFO << "Cert Material is empty for RamCertId: " << ramCertId << "\n";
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
    std::lock_guard<std::recursive_mutex> lock{mMutex};

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto iter = mCertificateTable.find(ramCertId);
    if (iter == mCertificateTable.end())
    {
         LOG_ERROR << "Unable to find entry inCertTable with id: " << ramCertId;
        return ara::core::Result<CertMaterialProperties>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    return iter->second.mContentProps;
}
} // namespace certstore
} // namespace crypto
} // namespace svc
