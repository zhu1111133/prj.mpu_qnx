#include "certificates/certstore/CertSlotManager.hpp"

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
