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

#ifndef SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_RAMCERTCONTAINER
#define SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_RAMCERTCONTAINER

#include <limits>
#include <map>
#include <memory>
#include <mutex>

#include "IRamCertContainer.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certlib/ICertLib.hpp"
#include "certificates/config/ICertManagerConfig.hpp"
#include "IMemoryManager.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
// coverity[autosar_cpp14_m3_4_1_violation] Because of better readability and maintenance.
constexpr RamCertId MAX_ALLOWED_CERTID {0x7F'FF'FF'FFU};
// coverity[autosar_cpp14_m3_4_1_violation] Because of better readability and maintenance.
constexpr size_t MAX_CERT_SIZE {3072U};

class RamCertContainer : public IRamCertContainer
{
public:
    // Constructors and destructors
    RamCertContainer(IMemoryManager& memoryManager,
                     ICertManagerConfig& certCfg,
                     const ICertLib& certLib);

    // Insert existing elements
    ara::core::Result<RamCertId> Insert(ara::crypto::ReadOnlyMemRegion serializedCert,
                                        const CertificateTableRow& certTableRow) override;

    // Find cert material (Only RO elements) ..
    ara::core::Result<ara::crypto::ReadOnlyMemRegion>
    GetCertMaterial(RamCertId ramCertId) const override;
    ara::core::Result<ara::crypto::Serializable::FormatId>
    GetCertFormat(RamCertId ramCertId) const override;

    ara::core::Result<RamCertId> FindCert(const CertQuery& certQuery) const override;

    /// @brief: add a new row in ram table
    ara::core::Result<RamCertId> AllocateElement(size_t len = 0U) override;

    // Modify elements (Only RW elements) ..
    ara::core::Result<void> SetValue(RamCertId ramCertId,
                                     ara::crypto::ReadOnlyMemRegion serializedCert,
                                     ara::crypto::Serializable::FormatId formatId) override;

    ara::core::Result<void> PopulateFromCertSlot(RamCertId ramCertId,
                                                 CertSlotId certSlotId,
                                                 CertMaterialProperties& propsToBeSet) override;

    ara::core::Result<void> SetContentProps(RamCertId ramCertId,
                                            const CertMaterialProperties props) override;

    // RW / RO state handling ..
    ara::core::Result<void> MarkElementReadOnly(RamCertId ramCertId) override;
    ara::core::Result<bool> IsElementReadOnly(RamCertId ramCertId) const override;

    // Management operations ..
    ara::core::Result<void> DecrementRefCountAll() override;
    ara::core::Result<void> IncrementRefCount(RamCertId ramCertId) override;
    ara::core::Result<void> DecrementRefCount(RamCertId ramCertId) override;

    // New ..
    ara::core::Result<bool> IsElementEmpty(RamCertId ramCertId) const override;
    ara::core::Result<CertMaterialProperties> GetContentProps(RamCertId ramCertId) const override;

private:
    RamCertId getNextFreeHandle();

    ara::core::Result<void>
    DecrementRefCountIterator(RamCertId ramCertId,
                              std::map<RamCertId, CertificateTableRow>::iterator* returnedIter);

    IMemoryManager& mMemManager;
    ICertManagerConfig& mCertManagerConfig;
    const ICertLib& mCertLib;
    mutable std::recursive_mutex mMutex;
    RamCertId mRunningRamCertIdCounter;
    std::map<RamCertId, CertificateTableRow> mCertificateTable;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* SOURCE_CRYPTO_DAEMON_COMMON_SVC_CERTIFICATES_CERTSTORE_RAMCERTCONTAINER */
