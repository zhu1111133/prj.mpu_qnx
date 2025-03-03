#ifndef CRYPTO_SERVICE_SVC_CERTIFICATES_ICERTIFICATECONTAINER_HPP_
#define CRYPTO_SERVICE_SVC_CERTIFICATES_ICERTIFICATECONTAINER_HPP_

// must be first if any wolfssl datatype is used
#include <mutex>
#include <vector>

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
class ICertificateContainer
{
public:
    ICertificateContainer() = default;

    virtual ~ICertificateContainer(){};

    // This method is to extract the certificate attributes i.e. subject DN, issuer DN,
    //..serial no, version, validity period(Before Date ,after Date, authKeyID and SubjectKeyID)
    // inValue[in] :  certificate data
    // inSize[in] : certificate length
    // certAttr[out] :  pointer to structure which holds the extracted attributes
    // errorCode[out] :  holds the error code if any
    //  TODO :  all other parameters to be finalised.
    virtual ara::core::Result<void>
    ParseCertificate(ara::crypto::ReadOnlyMemRegion serializedCert,
                     ara::crypto::ipc::certificateAttributes& certAttr,
                     CertificateIOIHandleId& certInterfaceId) = 0;

    virtual ara::core::Result<void>
    ImportPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                     const CertificateIOIHandleId certInterfaceId) = 0;

    virtual ara::core::Result<void>
    ImportVolatile(const CertificateIOIHandleId certInterfaceId) = 0;

    virtual ara::core::Result<void>
    LoadCertificate(const ara::core::InstanceSpecifier& instanceSpecifier,
                    ara::crypto::ipc::certificateAttributes& certAttr,
                    CertificateIOIHandleId& certInterfaceId) = 0;

    virtual ara::core::Result<void> FindCertBySn(ara::crypto::ipc::certificateAttributes& certAttr,
                                                 CertificateIOIHandleId& certInterfaceId) = 0;

    virtual ara::core::Result<void> CleanupVolatileStorage() = 0;

    virtual ara::core::Result<bool> Remove(CertificateIOIHandleId certInterfaceHandle,
                                           bool& certificateFound) = 0;

    virtual ara::core::Result<void> ReleaseCertSlot(const CertSlotId certSlotHandle) = 0;

    virtual ara::core::Result<void> ReleaseCertVolatile(const RamCertId ramCertId) = 0;
    virtual ara::core::Result<ara::crypto::x509::Certificate::Status>
    VerifyCert(certstore::CertificateIOIHandleId certId,
               certstore::CertificateIOIHandleId rootCertId) = 0;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CRYPTO_SERVICE_SVC_CERTIFICATES_ICERTIFICATECONTAINER_HPP_ */
