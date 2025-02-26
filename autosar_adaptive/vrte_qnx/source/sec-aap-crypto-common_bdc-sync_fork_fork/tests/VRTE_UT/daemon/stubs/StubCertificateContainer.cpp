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

#include "MockCertificateIOIHandleIdUtils.hpp"
#include "certificates/CertificateContainer.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
CertificateContainer::CertificateContainer(IMemoryManager& mMemoryManager,
                                           IRamCertContainer& pRamCertContainer,
                                           ICertSlotManager& pCertSlotManager,
                                           const ICertManagerConfig& config,
                                           const ICertLib& certlib,
                                           const ICertificateIOIHandleIdUtils& ioiUtils):
    mMemoryManager(mMemoryManager),
    mRamCertContainer(pRamCertContainer),
    mCertSlotManager(pCertSlotManager),
    mCertManagerConfig(config),
    mCertLib(certlib),
    mIOIUtils(ioiUtils)
{
}

CertificateContainer::~CertificateContainer()
{
}

ara::core::Result<void>
CertificateContainer::ParseCertificate(ara::crypto::ReadOnlyMemRegion serializedCert,
                                       ara::crypto::ipc::certificateAttributes& certAttr,
                                       CertificateIOIHandleId& certInterfaceId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::ImportPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       const CertificateIOIHandleId certInterfaceId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::ImportVolatile(const CertificateIOIHandleId certInterfaceId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::LoadCertificate(const ara::core::InstanceSpecifier& instanceSpecifier,
                                      ara::crypto::ipc::certificateAttributes& certAttr,
                                      CertificateIOIHandleId& certInterfaceId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::loadCertificateVolatile(ara::crypto::ipc::certificateAttributes& certAttr,
                                              const CertificateIOIHandleId certInterfaceId)
{
    return {};
}
ara::core::Result<void>
CertificateContainer::FindCertBySn(ara::crypto::ipc::certificateAttributes& certAttr,
                                   CertificateIOIHandleId& certInterfaceId)
{
    return {};
}

ara::core::Result<ara::crypto::x509::Certificate::Status>
CertificateContainer::VerifyCert(certstore::CertificateIOIHandleId certId,
                                 certstore::CertificateIOIHandleId rootCertId,
                                 bool skipFlag,
                                 time_t rootCertCustomTime,
                                 time_t userCertCustomTime)
{
    return ara::crypto::x509::Certificate::Status::kUnknown;
}

ara::core::Result<void>
CertificateContainer::ParseCustomCertExtensions(certstore::CertificateIOIHandleId certId,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid)
{
    return {};
}

ara::core::Result<void> CertificateContainer::CleanupVolatileStorage()
{
    return {};
}

ara::core::Result<bool> CertificateContainer::Remove(CertificateIOIHandleId certInterfaceHandle,
                                                     bool& certificateFound)
{
    return false;
}

ara::core::Result<bool> CertificateContainer::removePersistent(CertSlotId certSlotId)
{
    return false;
}

ara::core::Result<CertSlotHandleType>
CertificateContainer::loadOpenCertSlot(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       bool rw)
{
    return CertSlotHandleType{};
}

ara::core::Result<void> CertificateContainer::ReleaseCertSlot(const CertSlotId certSlotHandle)
{
    return {};
}

ara::core::Result<void> CertificateContainer::ReleaseCertVolatile(const RamCertId ramCertId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::importVolatile(const CertificateIOIHandleId certInterfaceId)
{
    return {};
}

ara::core::Result<void>
CertificateContainer::importPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       CertificateIOIHandleId certInterfaceId)
{
    return {};
}

ara::core::Result<CertificateIOIHandleId>
CertificateContainer::instantiateCert(const CertMaterialProperties contentProps,
                                      ara::crypto::ReadOnlyMemRegion serializedCert)
{
    return CertificateIOIHandleId{};
}

ara::core::Result<std::size_t>
CertificateContainer::ExportPublicly( certstore::CertificateIOIHandleId certId,
                                      ara::crypto::Serializable::FormatId formatId,
                                      const ara::core::Vector<ara::core::Byte>& serialNumber,
                                      const ara::core::String& issuerDn,
                                      ara::crypto::ReadWriteMemRegion out)
{
    return 0;
}
} // namespace certstore
} // namespace crypto
} // namespace svc
