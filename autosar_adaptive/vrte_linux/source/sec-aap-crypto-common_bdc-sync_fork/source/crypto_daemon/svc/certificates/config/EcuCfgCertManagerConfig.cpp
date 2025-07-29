#include "EcuCfgCertManagerConfig.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/InputStream.hpp"
#include "util/OutputStream.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
using namespace svc::crypto::util;

// each member size is taken from
// tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json to make the
// implementation hw/compiler agnostic when more metadata versions are available, this would
// be done depending on the metadata version read in the first position of the file
// tools/GenCertMaterialBin_RB/MetadataV0/vrte_sec_certificate_schema_v0.json

// every structure in bin file is aligned on 16 byte boundary
static const std::streamsize kAlignmentBoundarySize = static_cast<std::streamsize>(16);

// size of StorageHeader members
// when modified, padding and total size have to be adapted
static const std::streamsize kSizeStorageHeaderMetadataVersionNumber =
    static_cast<std::streamsize>(4);
static const std::streamsize kSizeStorageHeaderCertificateEncoding =
    static_cast<std::streamsize>(4);
static const std::streamsize kSizeStorageHeaderExportAllowed = static_cast<std::streamsize>(4);
static const std::streamsize kSizeStorageHeaderPadding = static_cast<std::streamsize>(4);
static const std::streamsize kSizeStorageHeader = static_cast<std::streamsize>(16);

// size of PayloadProperties members.
// when modified, padding and total size have to be adapted
static const std::streamsize kSizePayloadPropertiesCertificateSize =
    static_cast<std::streamsize>(8);
static const std::streamsize kSizePayloadPropertiesCertificateType =
    static_cast<std::streamsize>(4);
static const std::streamsize kSizePayloadPropertiesCertificateIsRoot =
    static_cast<std::streamsize>(4);
static const std::streamsize kSizePayloadPropertiesCertificatePadding =
    static_cast<std::streamsize>(0);
static const std::streamsize kSizePayloadProperties = static_cast<std::streamsize>(16);
// size of Footer
static const std::streamsize kSizePersistentStorageFooter = static_cast<std::streamsize>(16);

// function to calculate the padding after the certificate data
static std::size_t sizePersistentStoragePayloadDataPadding(std::size_t sizePayloadData)
{
    std::size_t alignmentBoundarySize = static_cast<std::size_t>(kAlignmentBoundarySize);
    std::size_t reminder = sizePayloadData % alignmentBoundarySize;

    if (reminder != 0U)
    {
        return (alignmentBoundarySize - reminder);
    }
    else
    {
        return reminder;
    }
}

/* RULECHECKER_comment(3, 1, check_min_instructions,
"check_min_instructions is not a required rule in PWI. Empty constructor should not be  \
considered as a rule violation anyway", false) */
EcuCfgCertManagerConfig::EcuCfgCertManagerConfig(
    const ICertLib& lib,
    const std::shared_ptr<IEcuCfgCertManagerConfigTable>& configTable):
    ICertManagerConfig{},
    mpCertLib(lib),
    mCertSlotConfig(configTable->GetCertSlotConfiguration()),
    mCertstorePathPrefix{}
{
}

ara::core::Result<void> EcuCfgCertManagerConfig::Update(CertSlotId certSlotId,
                                                        CertSlotContentProps contentProps,
                                                        ara::crypto::ReadOnlyMemRegion certificate)
{
    return writeCertFileData(certSlotId, contentProps, certificate);
}

ara::core::Result<CertSlotId>
EcuCfgCertManagerConfig::GetCertSlotId(const ara::core::InstanceSpecifier& instanceSpec) const
{
    // avoid Implicit non void lambda return type AUTOSAR.5.1.6A
    auto foundCertSlot =
        find_if(mCertSlotConfig.cbegin(),
                mCertSlotConfig.cend(),
                [&instanceSpec](const auto& element) -> bool {
                    return (element.second.mCertSlotInstanceSpecifier == instanceSpec);
                });

    if (foundCertSlot != mCertSlotConfig.end())
    {
        return ara::core::Result<CertSlotId>::FromValue(foundCertSlot->first);
    }
    else
    {
        return ara::core::Result<CertSlotId>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
EcuCfgCertManagerConfig::GetAssociatedProviderHandle(CertSlotId certSlotId) const
{
    auto foundCertSlotConfig = mCertSlotConfig.find(certSlotId);
    if (foundCertSlotConfig != mCertSlotConfig.end())
    {
        return ara::core::Result<IEcuCfgCertManagerConfigTable::CryptoProviderHandle>::FromValue(
            foundCertSlotConfig->second.mAssociatedCryptoProvider);
    }
    else
    {
        CLOG_ERROR("Error: Could not find certslot for providerhandle: %u ",
                   static_cast<int>(certSlotId));
        return ara::core::Result<IEcuCfgCertManagerConfigTable::CryptoProviderHandle>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<bool> EcuCfgCertManagerConfig::IsCertSlotEmpty(CertSlotId certSlotId) const
{
    auto filePathRes = getFilePath(certSlotId);
    if (!filePathRes.HasValue())
    {
        CLOG_ERROR("Error getting deployed file for cert slot: %u ", certSlotId);
        return ara::core::Result<bool>::FromError(filePathRes.Error());
    }

    auto fileEmptyRes = isFileEmpty(filePathRes.Value());
    if (!fileEmptyRes.HasValue())
    {
        CLOG_ERROR("Error: file empty: %s ", filePathRes.Value().c_str());
        return ara::core::Result<bool>::FromError(fileEmptyRes.Error());
    }

    return fileEmptyRes.Value();
}

ara::core::Result<CertSlotPrototypeProps>
EcuCfgCertManagerConfig::GetPrototypeProps(CertSlotId certSlotId) const
{
    auto foundCertSlotConfig = mCertSlotConfig.find(certSlotId);

    if (foundCertSlotConfig != mCertSlotConfig.end())
    {
        return ara::core::Result<CertSlotPrototypeProps>::FromValue(
            foundCertSlotConfig->second.mPrototypeProps);
    }
    else
    {
        CLOG_ERROR("CertSlotId not found for id %u", certSlotId);
        return ara::core::Result<CertSlotPrototypeProps>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<CertSlotId> EcuCfgCertManagerConfig::FindCert(const CertQuery& certQuery) const
{
    auto it = std::find_if(mCertSlotConfig.begin(),
                           mCertSlotConfig.end(),
                           // Rule A5-1-6 Return type of a non-void return type lambda expression
                           // should be explicitly specified
                           [&certQuery, this](const auto& e) -> bool {
                               // get der certificate from slot
                               auto contentPropsRes = GetContentProps(e.first);
                               if (!contentPropsRes.HasValue())
                               {
                                   // there was an error getting the content props. we can only
                                   // return a bool here
                                   CLOG_ERROR("error getting the content props cert slot %d",
                                              static_cast<uint32_t>(e.first));
                                   return false;
                               }

                               auto certMaterialRes = GetCertMaterial(e.first);
                               if (!certMaterialRes.HasValue())
                               {
                                   // there was an error getting the cert content. we can only
                                   // return a bool here
                                   CLOG_ERROR("error getting the cert content cert slot %d",
                                              static_cast<uint32_t>(e.first));
                                   return false;
                               }

                               auto matchResult = mpCertLib.MatchCertificateAttributes(
                                   ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()},
                                   certQuery);
                               if (!matchResult.HasValue())
                               {
                                   // there was an error parsing the cert. we can only return a bool
                                   // here
                                   CLOG_ERROR("error parsing the cert cert slot %d",
                                              static_cast<uint32_t>(e.first));
                                   return false;
                               }

                               if (matchResult.Value())
                               {
                                   CLOG_INFO("Certificate match found, certslot: %s",
                                             e.second.mCertSlotInstanceSpecifier.ToString().data());
                               }
                               return matchResult.Value();
                           });
    if (it == mCertSlotConfig.end())
    {
        // not found, but not really an error, send expected result
        CLOG_INFO("cert with given parameters not found");
        return ara::core::Result<CertSlotId>::FromError(
            ara::crypto::CryptoErrc::kUnknownIdentifier);
    }
    return ara::core::Result<CertSlotId>::FromValue(it->first);
}

ara::core::Result<const IEcuCfgCertManagerConfigTable::CertDeployment*>
EcuCfgCertManagerConfig::getDeployment(CertSlotId certSlotId) const
{
    auto foundCertSlotConfig = mCertSlotConfig.find(certSlotId);

    if (foundCertSlotConfig != mCertSlotConfig.end())
    {
        return ara::core::Result<const IEcuCfgCertManagerConfigTable::CertDeployment*>::FromValue(
            &foundCertSlotConfig->second.mDeployment);
    }
    else
    {
        CLOG_ERROR("cannot find mDeployment for slot id");
        return ara::core::Result<const IEcuCfgCertManagerConfigTable::CertDeployment*>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }
}

ara::core::Result<CertSlotContentProps>
EcuCfgCertManagerConfig::GetContentProps(CertSlotId certSlotId) const
{
    auto result = readCertFileData(certSlotId);

    if (!result.HasValue())
    {
        CLOG_ERROR("error processing certificate file");
        return ara::core::Result<CertSlotContentProps>::FromError(result.Error());
    }

    // With compilers that support NRVO, contentProps is allocated in the return-value slot, and
    // does not get copied upon return
    return std::get<CertSlotContentProps>(result.Value());
}

ara::core::Result<std::vector<std::uint8_t>>
EcuCfgCertManagerConfig::GetCertMaterial(CertSlotId certSlotId) const
{
    auto result = readCertFileData(certSlotId);

    if (!result.HasValue())
    {
        CLOG_ERROR("error processing certificate file");
        return ara::core::Result<std::vector<std::uint8_t>>::FromError(result.Error());
    }

    // With compilers that support NRVO, contentProps is allocated in the return-value slot, and
    // does not get copied upon return
    return std::get<std::vector<std::uint8_t>>(result.Value());
}

ara::core::Result<ara::crypto::Serializable::FormatId>
EcuCfgCertManagerConfig::GetCertFormat(CertSlotId certSlotId) const
{
    auto storageHeader = getStorageHeader(certSlotId);
    if (!storageHeader)
    {
        return ara::core::Result<ara::crypto::Serializable::FormatId>::FromError(
            storageHeader.Error());
    }

    return {(*storageHeader).certificateEncoding};
}

ara::core::Result<void>
EcuCfgCertManagerConfig::SetCertstorePrefixPath(const std::string& certstorePathPrefix)
{
    mCertstorePathPrefix = certstorePathPrefix;
    if (!mCertstorePathPrefix.empty())
    {
        if (mCertstorePathPrefix.back() != '/')
        {
            mCertstorePathPrefix.push_back('/');
        }
    }
    return {};
}

auto EcuCfgCertManagerConfig::getStorageHeader(CertSlotId certSlotId) const
    -> ara::core::Result<PersistentStorageHeader>
{
    auto result = readCertFileData(certSlotId);

    if (!result.HasValue())
    {
        CLOG_ERROR("error processing certificate file");
        return ara::core::Result<PersistentStorageHeader>::FromError(result.Error());
    }

    // With compilers that support NRVO, contentProps is allocated in the return-value slot, and
    // does not get copied upon return
    return std::get<PersistentStorageHeader>(result.Value());
}

ara::core::Result<size_t> EcuCfgCertManagerConfig::getFileSize(const std::string& filePath)
{
    size_t fileSize = static_cast<size_t>(0);
    InputStream inFile(filePath, InputStream::binary | InputStream::ate);
    if (inFile.bad())
    {
        return ara::core::Result<size_t>::FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    auto endPos = inFile.tellg();
    if (endPos >= 0)
    {
        fileSize = static_cast<size_t>(endPos);
    }
    else
    {
        // tellg returns -1 when fails
        return ara::core::Result<size_t>::FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    return ara::core::Result<size_t>::FromValue(fileSize);
}

size_t EcuCfgCertManagerConfig::getRequiredFileSize(size_t payloadSize)
{
    return (static_cast<size_t>(kSizeStorageHeader) + static_cast<size_t>(kSizePayloadProperties) +
            payloadSize + sizePersistentStoragePayloadDataPadding(payloadSize) +
            static_cast<size_t>(kSizePersistentStorageFooter));
}

bool EcuCfgCertManagerConfig::doesFileExist(const std::string& filePath)
{
    InputStream inFile(filePath, InputStream::binary);
    return inFile.good();
}

ara::core::Result<bool> EcuCfgCertManagerConfig::isFileEmpty(const std::string& filePath)
{
    auto fileSizeRes = getFileSize(filePath);
    if (!fileSizeRes.HasValue())
    {
        return ara::core::Result<bool>::FromError(fileSizeRes.Error());
    }
    auto requiredFileSize = getRequiredFileSize(0U);

    if (fileSizeRes.Value() <= requiredFileSize)
    {
        CLOG_ERROR("CertFile empty (or not large enough): %s", filePath.c_str());
        return true;
    }

    return false;
}

ara::core::Result<const std::string>
EcuCfgCertManagerConfig::getFilePath(CertSlotId certSlotId) const
{
    const auto& mDeployment = getDeployment(certSlotId);

    if (!mDeployment.HasValue())
    {
        CLOG_ERROR("No mDeployment found for certslot with certSlotId :  %u", certSlotId);
        return ara::core::Result<const std::string>::FromError(mDeployment.Error());
    }

    if (mDeployment.Value()->mDeploymentType != "SWCertFile")
    {
        CLOG_ERROR("Unsupported mDeployment found for certslot with certSlotId : %u %s %s",
                   certSlotId,
                   " : ",
                   mDeployment.Value()->mDeploymentType.c_str());
        return ara::core::Result<const std::string>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    std::string filePath;
    if (mCertstorePathPrefix != "")
    {
        filePath = mCertstorePathPrefix + mDeployment.Value()->mDeploymentDetails;
    }
    else
    {
        filePath = mDeployment.Value()->mDeploymentDetails;
    }

    CLOG_INFO("Load from getCertMaterial: %s", filePath.c_str());

    if (!doesFileExist(filePath))
    {
        CLOG_ERROR("CertFile does not exist: %s", filePath.c_str());
        return ara::core::Result<const std::string>::FromError(
            ara::crypto::CryptoErrc::kResourceFault);
    }

    return ara::core::Result<const std::string>::FromValue(filePath);
}

ara::core::Result<std::tuple<CertSlotContentProps,
                             std::vector<std::uint8_t>,
                             EcuCfgCertManagerConfig::PersistentStorageHeader,
                             EcuCfgCertManagerConfig::PersistentStorageFooter>>
EcuCfgCertManagerConfig::readCertFileData(CertSlotId certSlotId) const
{
    auto filePathRes = getFilePath(certSlotId);
    if (!filePathRes.HasValue())
    {
        CLOG_ERROR("Consistency check deployed certificate failed");
        return ara::core::Result<std::tuple<CertSlotContentProps,
                                            std::vector<std::uint8_t>,
                                            EcuCfgCertManagerConfig::PersistentStorageHeader,
                                            EcuCfgCertManagerConfig::PersistentStorageFooter>>::
            FromError(filePathRes.Error());
    }

    auto certPropRet = ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kLogicFault);

    InputStream inFile(filePathRes.Value().c_str(), InputStream::binary);
    if (!inFile || !inFile.good())
    {
        CLOG_ERROR("Error opening cert file: %s ", filePathRes.Value().c_str());
        return ara::core::Result<std::tuple<CertSlotContentProps,
                                            std::vector<std::uint8_t>,
                                            EcuCfgCertManagerConfig::PersistentStorageHeader,
                                            EcuCfgCertManagerConfig::PersistentStorageFooter>>::
            FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    // deserialize PersistentStorageHeader

    // aux buffer to read the padding from bin file
    std::vector<uint8_t> padding(kAlignmentBoundarySize, 0x00);

    PersistentStorageHeader storageHeader;
    static_cast<void>(inFile.read((&storageHeader.metadataVersionNumber),
                                  kSizeStorageHeaderMetadataVersionNumber));
    static_cast<void>(
        inFile.read((&storageHeader.certificateEncoding), kSizeStorageHeaderCertificateEncoding));
    static_cast<void>(inFile.read((&storageHeader.exportAllowed), kSizeStorageHeaderExportAllowed));
    static_cast<void>(inFile.read((padding.data()), kSizeStorageHeaderPadding));

    CLOG_INFO("metadataVersionNumber: %u",
              static_cast<uint32_t>(storageHeader.metadataVersionNumber));
    CLOG_INFO("certificateEncoding: %u", static_cast<uint32_t>(storageHeader.certificateEncoding));
    CLOG_INFO("exportAllowed: %u", static_cast<uint32_t>(storageHeader.exportAllowed));

    // deserialize CertSlotContentProps
    CertSlotContentProps payloadProperties;
    // in the bin file, isRoot is packed into 32 bytes
    uint32_t isRootLong;

    static_cast<void>(
        inFile.read((&payloadProperties.certificateSize), kSizePayloadPropertiesCertificateSize));
    static_cast<void>(
        inFile.read((&payloadProperties.certificateType), kSizePayloadPropertiesCertificateType));
    static_cast<void>(inFile.read((&isRootLong), kSizePayloadPropertiesCertificateIsRoot));
    static_cast<void>(inFile.read((padding.data()), kSizePayloadPropertiesCertificatePadding));

    payloadProperties.isRoot = static_cast<bool>(isRootLong);

    CLOG_INFO("mCertificateSize: %u", static_cast<uint32_t>(payloadProperties.certificateSize));
    CLOG_INFO("mCertificateType: %u", static_cast<uint32_t>(payloadProperties.certificateType));
    CLOG_INFO("mIsRoot: %u", static_cast<uint32_t>(payloadProperties.isRoot));

    // deserialize PersistentStoragePayloadData
    std::vector<uint8_t> payload(payloadProperties.certificateSize, 0x00);
    auto paddingLength = static_cast<size_t>(
        sizePersistentStoragePayloadDataPadding(payloadProperties.certificateSize));

    static_cast<void>(inFile.read((payload.data()), static_cast<std::streamsize>(payload.size())));
    static_cast<void>(inFile.read((padding.data()), static_cast<std::streamsize>(paddingLength)));

    // deserialize PersistentStorageFooter
    PersistentStorageFooter storageFooter;
    static_cast<void>(inFile.read((&storageFooter), kSizePersistentStorageFooter));

    // todo: check cmac

    return ara::core::Result<std::tuple<CertSlotContentProps,
                                        std::vector<std::uint8_t>,
                                        EcuCfgCertManagerConfig::PersistentStorageHeader,
                                        EcuCfgCertManagerConfig::PersistentStorageFooter>>::
        FromValue({payloadProperties,
                   std::vector<std::uint8_t>{payload},
                   PersistentStorageHeader{storageHeader},
                   PersistentStorageFooter{}});
}

ara::core::Result<ara::core::InstanceSpecifier>
EcuCfgCertManagerConfig::GetInstanceSpecifier(CertSlotId certSlotId) const
{
    auto foundCertSlotConfig = mCertSlotConfig.find(certSlotId);
    if (foundCertSlotConfig == mCertSlotConfig.end())
    {
        CLOG_ERROR("instance spec not found for id %u", certSlotId);
        return ara::core::Result<ara::core::InstanceSpecifier>::FromError(
            ara::crypto::CryptoErrc::kUnreservedResource);
    }

    ara::core::InstanceSpecifier instanceSpecifier(
        foundCertSlotConfig->second.mCertSlotInstanceSpecifier);
    CLOG_INFO("Instance specifier: %s",
              foundCertSlotConfig->second.mCertSlotInstanceSpecifier.ToString().data());
    return ara::core::Result<ara::core::InstanceSpecifier>::FromValue(instanceSpecifier);
}

ara::core::Result<void>
EcuCfgCertManagerConfig::writeCertFileData(CertSlotId certSlotId,
                                           CertSlotContentProps contentProps,
                                           ara::crypto::ReadOnlyMemRegion certificate) const
{
    auto filePathRes = getFilePath(certSlotId);
    if (!filePathRes.HasValue())
    {
        CLOG_ERROR("Consistency check deployed certificate failed");
        return ara::core::Result<void>::FromError(filePathRes.Error());
    }

    if ((certificate.data() == nullptr) || (certificate.size() == 0U))
    {
        CLOG_ERROR("InValid arguments certificate.data() or certificate.size()");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    OutputStream outFile(filePathRes.Value().c_str(), OutputStream::binary);
    if (!outFile || !outFile.good())
    {
        CLOG_ERROR("Error creating or opening cert file: %s ", filePathRes.Value().c_str());
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    // aux buffer to write the padding into the bin file
    std::vector<uint8_t> padding(kAlignmentBoundarySize, 0x00);

    // serialize storage header
    PersistentStorageHeader storageHeader;
    storageHeader.metadataVersionNumber = kMetaDataVersion;
    storageHeader.certificateEncoding = ara::crypto::Serializable::kFormatDerEncoded;
    storageHeader.exportAllowed = true; // todo: how does customer set this?

    static_cast<void>(outFile.write((&storageHeader.metadataVersionNumber),
                                    kSizeStorageHeaderMetadataVersionNumber));
    static_cast<void>(
        outFile.write((&storageHeader.certificateEncoding), kSizeStorageHeaderCertificateEncoding));
    static_cast<void>(
        outFile.write((&storageHeader.exportAllowed), kSizeStorageHeaderExportAllowed));
    static_cast<void>(outFile.write((padding.data()), kSizeStorageHeaderPadding));

    // serialize payload properties
    CertSlotContentProps payloadProperties;
    payloadProperties.certificateSize = contentProps.certificateSize;
    payloadProperties.certificateType = contentProps.certificateType;
    payloadProperties.isRoot = contentProps.isRoot;
    // in the bin file, isRoot is packed into 32 bytes
    uint32_t isRootLong = static_cast<uint32_t>(payloadProperties.isRoot);

    static_cast<void>(
        outFile.write((&payloadProperties.certificateSize), kSizePayloadPropertiesCertificateSize));
    static_cast<void>(
        outFile.write((&payloadProperties.certificateType), kSizePayloadPropertiesCertificateType));
    static_cast<void>(outFile.write((&isRootLong), kSizePayloadPropertiesCertificateIsRoot));
    static_cast<void>(outFile.write((padding.data()), kSizePayloadPropertiesCertificatePadding));

    // serialize payload data
    auto paddingLength = static_cast<size_t>(
        sizePersistentStoragePayloadDataPadding(payloadProperties.certificateSize));
    CLOG_INFO("payloadProperties.certificateSize:%zu", payloadProperties.certificateSize);
    CLOG_INFO("paddingLength:%zu", paddingLength);
    static_cast<void>(
        outFile.write(((certificate.data())), static_cast<std::streamsize>(certificate.size())));
    static_cast<void>(outFile.write((padding.data()), static_cast<std::streamsize>(paddingLength)));

    // serialize footer
    // todo: this should be a cmac

    // double braces needed due to AUTOSAR.8.5.2M
    std::array<uint8_t, 16> cmac{{0x00U,
                                  0x11U,
                                  0x22U,
                                  0x33U,
                                  0x44U,
                                  0x55U,
                                  0x66U,
                                  0x77U,
                                  0x88U,
                                  0x99U,
                                  0xAAU,
                                  0xBBU,
                                  0xCCU,
                                  0xDDU,
                                  0xEEU,
                                  0xFFU}};
    static_cast<void>(outFile.write((&cmac), static_cast<std::streamsize>(sizeof(cmac))));

    return {};
}
} // namespace certstore
} // namespace crypto
} // namespace svc
