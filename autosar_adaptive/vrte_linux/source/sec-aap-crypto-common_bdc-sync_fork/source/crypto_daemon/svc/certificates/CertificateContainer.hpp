#ifndef CRYPTO_SERVICE_SVC_CERTIFICATES_CERTIFICATECONTAINER_HPP_
#define CRYPTO_SERVICE_SVC_CERTIFICATES_CERTIFICATECONTAINER_HPP_

// must be first if any wolfssl datatype is used
#include <mutex>
#include <vector>

#include "ICertificateContainer.hpp"
#include "IpcCommonTypes.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "certificates/certstore/ICertSlotManager.hpp"
#include "certlib/ICertLib.hpp"
#include "certstore/CertSlotManager.hpp"
#include "certstore/CertificateIOIHandleIdUtils.hpp"
#include "certstore/IRamCertContainer.hpp"
#include "certstore/RamCertContainer.hpp"
#include "guid.hpp"
#include "ksp/MemoryManagerHeap.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

struct CertSlotHandleType
{
    CertSlotId Id{std::numeric_limits<uint32_t>::max()};
    uint32_t RuntimeVersion{std::numeric_limits<uint32_t>::max()};

    /// @brief This attribute controls the possibility to access the content of the
    /// CryptoCertificateSlot by Find() interfaces of the X509 Provider
    bool isPrivate{false};

    /// @brief This attribute defines whether the application has write-access to the
    /// CryptoCertificate (True) or only read-access (False).
    bool mWriteAccess{false};
};

class CertificateContainer : public ICertificateContainer
{
public:
    CertificateContainer() = delete;
    CertificateContainer(keystore::IMemoryManager& memoryManager,
                         IRamCertContainer& ramCertContainer,
                         ICertSlotManager& certSlotManager,
                         const ICertManagerConfig& config,
                         const ICertLib& certlib,
                         const ICertificateIOIHandleIdUtils& ioiUtils);
    CertificateContainer(keystore::IMemoryManager& memoryManager,
                         IRamCertContainer& ramCertContainer,
                         ICertSlotManager& certSlotManager,
                         const ICertManagerConfig& config,
                         const ICertLib& certlib,
                         ICertificateIOIHandleIdUtils&& ioiUtils) = delete;

    CertificateContainer(const CertificateContainer&) = delete;
    CertificateContainer(CertificateContainer&&);

    CertificateContainer& operator=(const CertificateContainer&) = delete;
    CertificateContainer& operator=(CertificateContainer&&);

    // bool init();

    ~CertificateContainer() override;

    // This method is to extract the certificate attributes i.e. subject DN, issuer DN,
    //..serial no, version, validity period(Before Date ,after Date, authKeyID and SubjectKeyID)
    // certificate[in] :  span to certificate data array or vector
    // certAttr[out] :  pointer to structure which holds the extracted attributes
    // errorCode[out] :  holds the error code if any
    //  TODO :  all other parameters to be finalized.
    ara::core::Result<void> ParseCertificate(ara::crypto::ReadOnlyMemRegion serializedCert,
                                             ara::crypto::ipc::certificateAttributes& certAttr,
                                             CertificateIOIHandleId& certInterfaceId) override;

    ara::core::Result<void> ImportPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                             const CertificateIOIHandleId certInterfaceId) override;

    ara::core::Result<void> ImportVolatile(const CertificateIOIHandleId certInterfaceId) override;

    ara::core::Result<void> LoadCertificate(const ara::core::InstanceSpecifier& instanceSpecifier,
                                            ara::crypto::ipc::certificateAttributes& certAttr,
                                            CertificateIOIHandleId& certInterfaceId) override;

    ara::core::Result<void> FindCertBySn(ara::crypto::ipc::certificateAttributes& certAttr,
                                         CertificateIOIHandleId& certInterfaceId) override;

    ara::core::Result<void> CleanupVolatileStorage() override;

    ara::core::Result<bool> Remove(CertificateIOIHandleId certInterfaceHandle,
                                   bool& certificateFound) override;

    ara::core::Result<void> ReleaseCertSlot(const CertSlotId certSlotHandle) override;

    ara::core::Result<void> ReleaseCertVolatile(const RamCertId ramCertId) override;

    ara::core::Result<ara::crypto::x509::Certificate::Status>
    VerifyCert(certstore::CertificateIOIHandleId certId,
               certstore::CertificateIOIHandleId rootCertId) override;

private:
    ara::core::Result<
        std::tuple<ara::crypto::ReadOnlyMemRegion, ara::crypto::Serializable::FormatId>>
    getContentAndFormat(certstore::CertificateIOIHandleId certId,
                        std::vector<uint8_t>& persistentCertAllocation) const;

    ara::core::Result<CertSlotHandleType>
    loadOpenCertSlot(const ara::core::InstanceSpecifier& instanceSpecifier, bool rw);

    ara::core::Result<void> importVolatile(const CertificateIOIHandleId certInterfaceId);

    ara::core::Result<void> importPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                             CertificateIOIHandleId certInterfaceId);

    ara::core::Result<void>
    loadCertificateVolatile(ara::crypto::ipc::certificateAttributes& certAttr,
                            const CertificateIOIHandleId certInterfaceId);

    ara::core::Result<bool> removePersistent(CertSlotId certSlotId);

    ara::core::Result<CertificateIOIHandleId>
    instantiateCert(const CertMaterialProperties contentProps,
                    ara::crypto::ReadOnlyMemRegion serializedCert);

    static ara::core::String getStringFromBytes(ara::crypto::ReadOnlyMemRegion bytes);

    // it is fine to keep just a reference because the pointers are owned by the factory, same as
    // the CertificateContainer itself. The container will not leave beyond the destruction of the
    // shared_ptrs
    keystore::IMemoryManager& mMemoryManager;
    IRamCertContainer& mRamCertContainer;
    ICertSlotManager& mCertSlotManager;
    const ICertManagerConfig& mCertManagerConfig;
    const ICertLib& mCertLib;
    const ICertificateIOIHandleIdUtils& mIOIUtils;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CRYPTO_SERVICE_SVC_CERTIFICATES_CERTIFICATECONTAINER_HPP_ */
