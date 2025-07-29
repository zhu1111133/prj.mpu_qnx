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

#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certstore/RamCertContainer.hpp"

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
    return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
}

ara::core::Result<ara::crypto::ReadOnlyMemRegion>
RamCertContainer::GetCertMaterial(RamCertId ramCertId) const
{
    return ara::core::Result<ara::crypto::ReadOnlyMemRegion>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource); // TODO use cert specific error
}

ara::core::Result<ara::crypto::Serializable::FormatId>
RamCertContainer::GetCertFormat(RamCertId ramCertId) const
{
    return ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<RamCertId> RamCertContainer::FindCert(const CertQuery& certQuery) const
{
    return false;
}

ara::core::Result<RamCertId> RamCertContainer::AllocateElement(size_t len)
{
    return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
}

auto RamCertContainer::getNextFreeHandle() -> RamCertId
{
    return 0;
}

ara::core::Result<void> RamCertContainer::SetValue(RamCertId ramCertId,
                                                   ara::crypto::ReadOnlyMemRegion serializedCert,
                                                   ara::crypto::Serializable::FormatId formatId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> RamCertContainer::PopulateFromCertSlot(RamCertId ramCertId,
                                                               CertSlotId certSlotId,
                                                               CertMaterialProperties& propsToBeSet)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> RamCertContainer::SetContentProps(RamCertId ramCertId,
                                                          const CertMaterialProperties props)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> RamCertContainer::MarkElementReadOnly(RamCertId ramCertId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);

    return ara::core::Result<void>::FromValue();
}

ara::core::Result<bool> RamCertContainer::IsElementReadOnly(RamCertId ramCertId) const
{
    auto IsReadOnlyRet = ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    return IsReadOnlyRet;
}
ara::core::Result<void> RamCertContainer::IncrementRefCount(RamCertId ramCertId)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> RamCertContainer::DecrementRefCountAll()
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<void> RamCertContainer::DecrementRefCount(RamCertId ramCertId)
{
    return DecrementRefCountIterator(ramCertId, nullptr);
}

ara::core::Result<void> RamCertContainer::DecrementRefCountIterator(
    RamCertId ramCertId,
    std::map<RamCertId, CertificateTableRow>::iterator* returnedIter)
{
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
}

ara::core::Result<bool> RamCertContainer::IsElementEmpty(RamCertId ramCertId) const
{
    auto IsEmptyElementRet =
        ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    return IsEmptyElementRet;
}

ara::core::Result<CertMaterialProperties>
RamCertContainer::GetContentProps(RamCertId ramCertId) const
{
    return ara::core::Result<CertMaterialProperties>::FromError(
        ara::crypto::CryptoErrc::kUnreservedResource);
}
} // namespace certstore
} // namespace crypto
} // namespace svc
