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

#include "certificates/certstore/CertSlotManager.hpp"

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
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kInvalidArgument);

    return ret;
}

ara::core::Result<CertSlotId>
CertSlotManager::loadCertSlot(const ara::core::InstanceSpecifier& instanceSpec)
{
    auto ret = ara::core::Result<CertSlotId>::FromError(CryptoErrc::kLogicFault);

    return ret;
}

ara::core::Result<void> CertSlotManager::incrementRefCount(CertSlotId certSlotId)
{
    return {};
}

ara::core::Result<void> CertSlotManager::decrementRefCount(CertSlotId certSlotId)
{
    return {};
}

ara::core::Result<RamCertId> CertSlotManager::loadCertMaterialToRam(CertSlotId certSlotId) const
{
    return ara::core::Result<RamCertId>::FromError(ara::crypto::CryptoErrc::kUsageViolation);
}

ara::core::Result<void> CertSlotManager::openCertSlot(CertSlotId certSlotId, bool rwAccess)
{
    auto openSuccessful = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

    return openSuccessful;
}

void CertSlotManager::closeCertSlot(CertSlotId certSlotId, bool rwHandle)
{
}

auto CertSlotManager::getRuntimeVersionOfCertSlot(CertSlotId certSlotId) const
    -> ara::core::Result<CertSlotVersion>
{
    auto certSlotVersion =
        ara::core::Result<CertSlotVersion>::FromError(CryptoErrc::kIncompatibleObject);

    return certSlotVersion;
}

ara::core::Result<void> CertSlotManager::importToCertSlot(CertSlotId certSlotId,
                                                          RamCertId cachedRamCertId)
{
    return {};
}

ara::core::Result<RamCertId> CertSlotManager::getCertId(CertSlotId certSlotId) const
{
    return ara::core::Result<RamCertId>::FromError(CryptoErrc::kUnreservedResource);
}

} // namespace certstore
} // namespace crypto
} // namespace svc
