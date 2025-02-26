#ifndef ECUCFGCERTMANAGERCONFIG_HPP
#define ECUCFGCERTMANAGERCONFIG_HPP

#include "EcuCfgCertManagerConfigTable.hpp"
#include "ICertManagerConfig.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
class EcuCfgCertManagerConfig : public ICertManagerConfig
{
public:
    EcuCfgCertManagerConfig(const ICertLib& lib,
                            const std::shared_ptr<IEcuCfgCertManagerConfigTable>& configTable =
                                std::make_shared<EcuCfgCertManagerConfigTable>());

    ara::core::Result<void> Update(CertSlotId certSlotId,
                                   CertSlotContentProps contentProps,
                                   ara::crypto::ReadOnlyMemRegion certificate) override;

    ara::core::Result<CertSlotId>
    GetCertSlotId(const ara::core::InstanceSpecifier& instanceSpec) const override;

    ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
    GetAssociatedProviderHandle(CertSlotId certSlotId) const override;

    ara::core::Result<bool> IsCertSlotEmpty(CertSlotId certSlotId) const override;

    ara::core::Result<CertSlotPrototypeProps>
    GetPrototypeProps(CertSlotId certSlotId) const override;

    ara::core::Result<ara::crypto::Serializable::FormatId>
    GetCertFormat(CertSlotId certSlotId) const override;

    ara::core::Result<CertSlotContentProps> GetContentProps(CertSlotId certSlotId) const override;

    ara::core::Result<std::vector<std::uint8_t>>
    GetCertMaterial(CertSlotId certSlotId) const override;

    ara::core::Result<ara::core::InstanceSpecifier>
    GetInstanceSpecifier(CertSlotId certSlotId) const override;

    ara::core::Result<CertSlotId> FindCert(const CertQuery& certQuery) const override;

    ara::core::Result<void> SetCertstorePrefixPath(const std::string& certstorePathPrefix) override;

private:
    struct PersistentStorageHeader
    {
        uint32_t metadataVersionNumber{0x00U};
        ara::crypto::Serializable::FormatId certificateEncoding{
            ara::crypto::Serializable::kFormatDefault};
        uint32_t exportAllowed{0x00U};
    };

    struct PersistentStoragePayloadData
    {
        void* payloadData{nullptr};
    };

    struct PersistentStorageFooter
    {
        std::array<uint8_t, 16> cmac{{0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U,
                                      0x00U}};
    };

    static const decltype(PersistentStorageHeader::metadataVersionNumber) kMetaDataVersion = 0U;

    // this is an addon function to the interface.
    // Based on implementation, some configuration may not have storage header.
    ara::core::Result<PersistentStorageHeader> getStorageHeader(CertSlotId certSlotId) const;
    static ara::core::Result<size_t> getFileSize(const std::string& filePath);
    static size_t getRequiredFileSize(size_t payloadSize);
    static bool doesFileExist(const std::string& filePath);
    static ara::core::Result<bool> isFileEmpty(const std::string& filePath);
    ara::core::Result<const IEcuCfgCertManagerConfigTable::CertDeployment*>
    getDeployment(CertSlotId certSlotId) const;
    ara::core::Result<const std::string> getFilePath(CertSlotId certSlotId) const;
    ara::core::Result<std::tuple<CertSlotContentProps,
                                 std::vector<std::uint8_t>,
                                 PersistentStorageHeader,
                                 PersistentStorageFooter>>
    readCertFileData(CertSlotId certSlotId) const;
    ara::core::Result<void> writeCertFileData(CertSlotId certSlotId,
                                              CertSlotContentProps contentProps,
                                              ara::crypto::ReadOnlyMemRegion certificate) const;

    const ICertLib& mpCertLib;
    ara::core::Map<CertSlotId, IEcuCfgCertManagerConfigTable::CertSlotConfiguration>
        mCertSlotConfig;
    std::string mCertstorePathPrefix;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // ECUCFGCERTMANAGERCONFIG_HPP
