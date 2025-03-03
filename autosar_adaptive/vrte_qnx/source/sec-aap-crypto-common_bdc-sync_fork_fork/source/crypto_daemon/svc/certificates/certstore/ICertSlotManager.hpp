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

#ifndef SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_ICERTSLOTMANAGER
#define SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_ICERTSLOTMANAGER

#include <map>
#include <memory>
#include <mutex>

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "certificates/certstore/IRamCertContainer.hpp"
#include "certificates/config/CertConfigFactory.hpp"
#include "IMemoryManager.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class ICertSlotManager
{
public:
    ICertSlotManager() = default;
    virtual ~ICertSlotManager() = default;

    ICertSlotManager(ICertSlotManager&&) = delete;
    ICertSlotManager(const ICertSlotManager&) = delete;

    ICertSlotManager& operator=(const ICertSlotManager&) = delete;
    ICertSlotManager& operator=(ICertSlotManager&&) = delete;

    using CertSlotVersion = std::uint32_t;

    virtual ara::core::Result<CertSlotId> loadCertSlot(const CertSlotId certSlotId) = 0;

    virtual ara::core::Result<CertSlotId>
    loadCertSlot(const ara::core::InstanceSpecifier& instanceSpec) = 0;

    virtual ara::core::Result<void> openCertSlot(CertSlotId certSlotId, bool rwAccess) = 0;
    virtual void closeCertSlot(CertSlotId certSlotId, bool rwHandle) = 0;

    virtual ara::core::Result<void> incrementRefCount(CertSlotId certSlotId) = 0;
    virtual ara::core::Result<void> decrementRefCount(CertSlotId certSlotId) = 0;

    // 1. look into cert slot table for certSlotId
    // 2. if present, check if a cachedRHandle is valid
    // 3. if cachedRHandle present, increment ref count on resource table
    // 4. if not, loadCertMaterialToRam()

    virtual ara::core::Result<CertSlotVersion>
    getRuntimeVersionOfCertSlot(CertSlotId certSlotId) const = 0;
    virtual ara::core::Result<RamCertId> getCertId(CertSlotId certSlotId) const = 0;
    virtual ara::core::Result<void> importToCertSlot(CertSlotId certSlotId,
                                                     RamCertId cachedRamCertId) = 0;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_ICERTSLOTMANAGER */
