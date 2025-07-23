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

#ifndef COMMON_CERTSLOTMANAGER_HPP
#define COMMON_CERTSLOTMANAGER_HPP

#include <map>
#include <memory>
#include <mutex>

#include "ICertSlotManager.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "certificates/certlib/ICertLib.hpp"
#include "certificates/certstore/IRamCertContainer.hpp"
#include "certificates/config/CertConfigFactory.hpp"
#include "certificates/config/ICertManagerConfig.hpp"
#include "IMemoryManager.hpp"
namespace svc
{
namespace crypto
{
namespace certstore
{
class CertSlotManager : public ICertSlotManager
{
public:
    using CertSlotVersion = std::uint32_t;

    CertSlotManager(IMemoryManager& memManager,
                    IRamCertContainer& ramContainer,
                    ICertManagerConfig& certCfg);

    ara::core::Result<CertSlotId> loadCertSlot(const CertSlotId certSlotId) override;

    ara::core::Result<CertSlotId>
    loadCertSlot(const ara::core::InstanceSpecifier& instanceSpec) override;

    ara::core::Result<void> openCertSlot(CertSlotId certSlotId, bool rwAccess) override;
    void closeCertSlot(CertSlotId certSlotId, bool rwHandle) override;

    ara::core::Result<void> incrementRefCount(CertSlotId certSlotId) override;
    ara::core::Result<void> decrementRefCount(CertSlotId certSlotId) override;

    // 1. look into cert slot table for certSlotId
    // 2. if present, check if a cachedRHandle is valid
    // 3. if cachedRHandle present, increment ref count on resource table
    // 4. if not, loadCertMaterialToRam()

    ara::core::Result<CertSlotVersion>
    getRuntimeVersionOfCertSlot(CertSlotId certSlotId) const override;
    ara::core::Result<RamCertId> getCertId(CertSlotId certSlotId) const override;

    ara::core::Result<void> importToCertSlot(CertSlotId certSlotId,
                                             RamCertId cachedRamCertId) override;

private:
    ara::core::Result<RamCertId> loadCertMaterialToRam(CertSlotId certSlotId) const;

    using CertSlotTableRefCount = std::uint32_t;
    using CertSlotTableCachedRHandle = CertSlotId;

    struct CertSlotTableDynamicContent;

    // TODO: Proper integration (references or pointer or whatever with dependency injection)
    IMemoryManager& mMemManager;
    certstore::IRamCertContainer& mRamCertContainer;
    ICertManagerConfig& mCertManagerConfig;
    mutable std::recursive_mutex mMutex;
    std::map<CertSlotId, CertSlotTableDynamicContent> mCertSlotTable;
};

struct CertSlotManager::CertSlotTableDynamicContent
{
    CertSlotVersion version{0U};
    CertSlotTableRefCount refCount{0U};
    CertSlotTableCachedRHandle cachedRHandle{0U};
    bool busy{false};
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
