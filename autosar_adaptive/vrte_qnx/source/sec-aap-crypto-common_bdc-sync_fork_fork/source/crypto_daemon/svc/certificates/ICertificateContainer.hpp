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
#include "certstore/MemoryManagerHeap.hpp"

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

    virtual ~ICertificateContainer() = default;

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
               certstore::CertificateIOIHandleId rootCertId,
               bool skipFlag,
               time_t rootCertCustomTime,
               time_t userCertCustomTime) = 0;
    
    virtual ara::core::Result<void>
    ParseCustomCertExtensions(certstore::CertificateIOIHandleId certId,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid) = 0;
    
    /// @brief Exports the required information in the expected format
    /// @param objId The Id of the requested object
    /// @param formatId The expected format
    /// @param out Output parameter to retrieve the information
    virtual ara::core::Result<std::size_t> 
    ExportPublicly( certstore::CertificateIOIHandleId certId,
                                      ara::crypto::Serializable::FormatId formatId,
                                      const ara::core::Vector<ara::core::Byte>& serialNumber,
                                      const ara::core::String& issuerDn,
                                      ara::crypto::ReadWriteMemRegion out)  = 0;
};
} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* CRYPTO_SERVICE_SVC_CERTIFICATES_ICERTIFICATECONTAINER_HPP_ */
