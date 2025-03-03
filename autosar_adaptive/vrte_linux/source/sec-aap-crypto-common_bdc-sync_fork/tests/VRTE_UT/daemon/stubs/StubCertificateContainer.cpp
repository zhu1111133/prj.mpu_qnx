#include "MockCertificateIOIHandleIdUtils.hpp"
#include "certificates/CertificateContainer.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
CertificateContainer::CertificateContainer(keystore::IMemoryManager& mMemoryManager,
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
                                 certstore::CertificateIOIHandleId rootCertId)
{
    return ara::crypto::x509::Certificate::Status::kUnknown;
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

} // namespace certstore
} // namespace crypto
} // namespace svc
