#include "CertificateContainer.hpp"
#include "ara/crypto/common/serializable.h"
#include "certstore/CertificateIOIHandleIdUtils.hpp"

#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{
/* RULECHECKER_comment(5, 1, check_max_parameters,
"CertificateContainer is only being called once, by a Factory class, during system initialization. \
it is necessary to pass all parameters at once so that immediately upon construction it will be \
in a valid and meaningful state. this is not granted when refactoring into a creational pattern, \
such as a builder.", true) */
CertificateContainer::CertificateContainer(keystore::IMemoryManager& memoryManager,
                                           IRamCertContainer& ramCertContainer,
                                           ICertSlotManager& certSlotManager,
                                           const ICertManagerConfig& config,
                                           const ICertLib& certlib,
                                           const ICertificateIOIHandleIdUtils& ioiUtils):
    ICertificateContainer{},
    mMemoryManager(memoryManager),
    mRamCertContainer(ramCertContainer),
    mCertSlotManager(certSlotManager),
    mCertManagerConfig(config),
    mCertLib(certlib),
    mIOIUtils(ioiUtils)
{
}

CertificateContainer::~CertificateContainer()
{
    CLOG_INFO("Destructor %s", "done");
}

ara::core::Result<void>
CertificateContainer::ParseCertificate(ara::crypto::ReadOnlyMemRegion serializedCert,
                                       ara::crypto::ipc::certificateAttributes& certAttr,
                                       CertificateIOIHandleId& certInterfaceId)
{
    // only needed for pem certificate. empty otherwise
    std::vector<std::uint8_t> convPemCert;
    ara::crypto::ReadOnlyMemRegion derCert;

    if ((serializedCert.data() == nullptr) || (serializedCert.size() == 0U))
    {
        CLOG_ERROR(
            "Invalid argument value or size %s",
            "invalid argument   serializedCert.data() is nullptr or serializedCert.size() is 0 ");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    switch (certAttr.certFormat)
    {
    case ara::crypto::Serializable::kFormatPemEncoded:
    { // PEM needs to be converted to DER before parsing
        auto conversionResult = mCertLib.CertificatePemToDer(serializedCert);

        if (!conversionResult.HasValue())
        {
            CLOG_ERROR("Cannot convert to DER");
            return ara::core::Result<void>::FromError(conversionResult.Error());
        }
        convPemCert = std::move(conversionResult).Value();
        derCert = ara::crypto::ReadOnlyMemRegion{convPemCert};
    }
    break;

    case ara::crypto::Serializable::kFormatDerEncoded:
    {
        // DER can be directly parsed
        derCert = serializedCert;
    }
    break;

    default:
    {
        CLOG_ERROR("unsupported format!");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupportedFormat);
    }
    break;
    }

    auto decodedCert = mCertLib.DecodeCertificate(derCert, certAttr);
    if (!decodedCert.HasValue())
    {
        return ara::core::Result<void>::FromError(decodedCert.Error());
    }

    // create a ram cached copy
    CertMaterialProperties outKeyContentProps;
    outKeyContentProps.mCertSlotProps.certificateType = CertificateType::kX509Certificate;
    outKeyContentProps.mCertSlotProps.isRoot = false;
    outKeyContentProps.mCertSlotProps.certificateSize = derCert.size();
    outKeyContentProps.mIsSession = false;
    outKeyContentProps.mIsCachedCopy = false;

    auto ramCertId = instantiateCert(outKeyContentProps, derCert);
    if (!ramCertId.HasValue())
    {
        CLOG_ERROR("cert instantiation failed: %s", ramCertId.Error().Message().data());
        return ara::core::Result<void>::FromError(ramCertId.Error());
    }

    certInterfaceId = ramCertId.Value();
    return {};
}

ara::core::Result<void>
CertificateContainer::ImportPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       const CertificateIOIHandleId certInterfaceId)
{
    auto importRes = importPersistent(instanceSpecifier, certInterfaceId);
    if (!importRes.HasValue())
    {
        CLOG_ERROR("Cannot import persistent certificate");
        return ara::core::Result<void>::FromError(importRes.Error());
    }

    return {};
}

ara::core::Result<void>
CertificateContainer::ImportVolatile(const CertificateIOIHandleId certInterfaceId)
{
    auto importRes = importVolatile(certInterfaceId);

    if (!importRes.HasValue())
    {
        CLOG_ERROR("Cannot import volatile certificate");
        return ara::core::Result<void>::FromError(importRes.Error());
    }

    return {};
}

ara::core::Result<void>
CertificateContainer::LoadCertificate(const ara::core::InstanceSpecifier& instanceSpecifier,
                                      ara::crypto::ipc::certificateAttributes& certAttr,
                                      CertificateIOIHandleId& certInterfaceId)
{
    const bool readOnly = false;
    auto slotHandle = loadOpenCertSlot(instanceSpecifier, readOnly);
    if (!slotHandle.HasValue())
    {
        CLOG_ERROR("Cannot load and open cert slot");
        return ara::core::Result<void>::FromError(slotHandle.Error());
    }

    // use ICertManagerConfig to extract data from slot
    auto contentProps = mCertManagerConfig.GetContentProps(slotHandle.Value().Id);
    if (!contentProps.HasValue())
    {
        CLOG_ERROR("Cannot get content props");
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(contentProps.Error());
    }

    if ((contentProps.Value().certificateType != CertificateType::kUndefined) &&
        (contentProps.Value().certificateType != CertificateType::kX509Certificate))
    {
        CLOG_ERROR("Unexpected certificate type");
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupportedFormat);
    }

    auto certMaterialRes = mCertManagerConfig.GetCertMaterial(slotHandle.Value().Id);

    if (!certMaterialRes.HasValue())
    {
        CLOG_ERROR("Cannot getCertMaterial");
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    // decode certificate and copy it into ipc buffer
    auto decodedCert =
        mCertLib.DecodeCertificate(ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()},
                                   certAttr);
    if (!decodedCert.HasValue())
    {
        return ara::core::Result<void>::FromError(decodedCert.Error());
    }

    // for persistent storage, slotId = interfaceId - MSB is 0
    certInterfaceId = slotHandle.Value().Id;

    return {};
}

ara::core::Result<void>
CertificateContainer::loadCertificateVolatile(ara::crypto::ipc::certificateAttributes& certAttr,
                                              const CertificateIOIHandleId certInterfaceId)
{
    // volatile handle, remove MSB
    RamCertId ramCertId = mIOIUtils.CertificateHandleResetMSB(certInterfaceId);

    // get der certificate from volatile container
    auto certMaterialRes = mRamCertContainer.GetCertMaterial(ramCertId);

    if (!certMaterialRes.HasValue())
    {
        CLOG_ERROR("Cannot getCertMaterial");
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    // decode certificate and copy it into ipc buffer
    auto decodedCert = mCertLib.DecodeCertificate(certMaterialRes.Value(), certAttr);
    if (!decodedCert.HasValue())
    {
        return ara::core::Result<void>::FromError(decodedCert.Error());
    }

    // increment ref count
    auto incrementResult = mRamCertContainer.IncrementRefCount(ramCertId);
    if (!incrementResult.HasValue())
    {
        return ara::core::Result<void>::FromError(incrementResult.Error());
    }

    return {};
}
ara::core::Result<void>
CertificateContainer::FindCertBySn(ara::crypto::ipc::certificateAttributes& certAttr,
                                   CertificateIOIHandleId& certInterfaceId)
{
    if ((certAttr.issuerDnSize == 0U) || (certAttr.issuerDnSize >= ara::crypto::ipc::kMaxNameSize))
    {
        CLOG_ERROR("FindCertBySn requires that DN is initialized");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleArguments);
    }

    if ((certAttr.serialNumberSize == 0U) ||
        (certAttr.serialNumberSize >= ara::crypto::ipc::kMaxSerialSize))
    {
        CLOG_ERROR("FindCertBySn requires that SN is initialized");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleArguments);
    }

    auto issuerDn = getStringFromBytes(
        ara::crypto::ReadOnlyMemRegion{certAttr.issuerDn.data(), certAttr.issuerDnSize});

    ara::core::Vector<ara::core::Byte> serialNumber{certAttr.serialNumber.data(),
                                                    certAttr.serialNumber.data() +
                                                        certAttr.serialNumberSize};

    // try first in volatile
    auto findVolatileRes = mRamCertContainer.FindCert(
        CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).GetQuery());
    if (!findVolatileRes.HasValue())
    {
        // probably not an error, but kUnknownIdentifier
        CLOG_INFO("certificate not found in volatile memory");

        // try then in persistent
        auto findPersistentRes = mCertManagerConfig.FindCert(
            CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).GetQuery());
        if (!findPersistentRes.HasValue())
        {
            // probably not an error, but kUnknownIdentifier
            CLOG_INFO("certificate not found");
            return ara::core::Result<void>::FromError(findPersistentRes.Error());
        }

        // found in persistent => load certificate and send it to client
        auto instSpecifierResult =
            mCertManagerConfig.GetInstanceSpecifier(findPersistentRes.Value());
        if (!instSpecifierResult.HasValue())
        {
            CLOG_ERROR("InstanceSpecifier not found");
            return ara::core::Result<void>::FromError(instSpecifierResult.Error());
        }

        auto loadRes = LoadCertificate(instSpecifierResult.Value(), certAttr, certInterfaceId);

        if (!loadRes.HasValue())
        {
            CLOG_ERROR("Cannot load certificate from persistent");
            return ara::core::Result<void>::FromError(loadRes.Error());
        }

        return {};
    }

    // found in volatile => increment reference and sent it to client

    auto loadRes = loadCertificateVolatile(certAttr, certInterfaceId);

    if (!loadRes.HasValue())
    {
        CLOG_ERROR("Cannot load certificate from volatile");
        return ara::core::Result<void>::FromError(loadRes.Error());
    }
    return {};
}

ara::core::Result<std::tuple<ara::crypto::ReadOnlyMemRegion, ara::crypto::Serializable::FormatId>>
CertificateContainer::getContentAndFormat(certstore::CertificateIOIHandleId certId,
                                          std::vector<uint8_t>& persistentCertAllocation) const
{
    ara::crypto::ReadOnlyMemRegion content;
    ara::crypto::Serializable::FormatId format;

    if (mIOIUtils.CertificateHandleIsVolatile(certId))
    {
        auto ret = mRamCertContainer.GetCertMaterial(mIOIUtils.CertificateHandleResetMSB(certId));
        if (!ret)
        {
            CLOG_ERROR("Could not read certificate: %d", certId);
            return ara::core::Result<
                std::tuple<ara::crypto::ReadOnlyMemRegion,
                           ara::crypto::Serializable::FormatId>>::FromError(ret.Error());
        }

        // error check not required, as already done at CertificateHandleIsVolatile
        format = *(mRamCertContainer.GetCertFormat(mIOIUtils.CertificateHandleResetMSB(certId)));
        content = (*ret);
    }
    else
    {
        auto ret = mCertManagerConfig.GetCertMaterial(certId);
        if (!ret)
        {
            CLOG_ERROR("Could not read certificate: %d", certId);
            return ara::core::Result<
                std::tuple<ara::crypto::ReadOnlyMemRegion,
                           ara::crypto::Serializable::FormatId>>::FromError(ret.Error());
        }

        persistentCertAllocation.assign(ret.Value().begin(), ret.Value().end());

        auto fmt = mCertManagerConfig.GetCertFormat(certId);
        if (!fmt)
        {
            CLOG_ERROR("Could not read certificate format: %d", certId);
            return ara::core::Result<
                std::tuple<ara::crypto::ReadOnlyMemRegion,
                           ara::crypto::Serializable::FormatId>>::FromError(fmt.Error());
        }

        format = *fmt;
        content = ara::crypto::ReadOnlyMemRegion{persistentCertAllocation};
    }
    return ara::core::Result<std::tuple<ara::crypto::ReadOnlyMemRegion,
                                        ara::crypto::Serializable::FormatId>>::FromValue({content,
                                                                                          format});
}

ara::core::Result<ara::crypto::x509::Certificate::Status>
CertificateContainer::VerifyCert(certstore::CertificateIOIHandleId certId,
                                 certstore::CertificateIOIHandleId rootCertId)
{
    ara::crypto::Serializable::FormatId certFormat;
    ara::crypto::Serializable::FormatId rootCertFormat;

    ara::crypto::ReadOnlyMemRegion certSpan;
    ara::crypto::ReadOnlyMemRegion rootCertSpan;

    // only needed if certs are in persistent storage
    std::vector<uint8_t> certPersistent;
    std::vector<uint8_t> rootCertPersistent;

    // get the material for given certificate
    auto contentRes = getContentAndFormat(certId, certPersistent);
    if (!contentRes.HasValue())
    {
        return ara::core::Result<ara::crypto::x509::Certificate::Status>::FromError(
            contentRes.Error());
    }

    certSpan = std::get<ara::crypto::ReadOnlyMemRegion>(contentRes.Value());
    certFormat = std::get<ara::crypto::Serializable::FormatId>(contentRes.Value());

    // get the material for root certificate
    contentRes = getContentAndFormat(rootCertId, rootCertPersistent);
    if (!contentRes.HasValue())
    {
        return ara::core::Result<ara::crypto::x509::Certificate::Status>::FromError(
            contentRes.Error());
    }

    rootCertSpan = std::get<ara::crypto::ReadOnlyMemRegion>(contentRes.Value());
    rootCertFormat = std::get<ara::crypto::Serializable::FormatId>(contentRes.Value());

    // keeping things simple for now. If its required to support multiple mixed-up formats, verify
    // signature shall change.
    if (certFormat != rootCertFormat)
    {
        CLOG_ERROR("Certificate format mismatch: %d vs %d", certFormat, rootCertFormat);
        return ara::core::Result<ara::crypto::x509::Certificate::Status>::FromError(
            ara::crypto::CryptoErrc::kUnsupportedFormat);
    }

    return mCertLib.VerifyCert(certSpan, rootCertSpan);
}

ara::core::Result<void> CertificateContainer::CleanupVolatileStorage()
{
    auto res = mRamCertContainer.DecrementRefCountAll();
    if (!res.HasValue())
    {
        return ara::core::Result<void>::FromError(res.Error());
    }
    return {};
}

ara::core::Result<bool> CertificateContainer::Remove(CertificateIOIHandleId certInterfaceHandle,
                                                     bool& certificateFound)
{
    if (mIOIUtils.CertificateHandleIsVolatile(certInterfaceHandle))
    {
        // volatile handle, remove MSB
        RamCertId ramCertId = mIOIUtils.CertificateHandleResetMSB(certInterfaceHandle);

        auto getProps = mRamCertContainer.GetContentProps(ramCertId);
        if (!getProps.HasValue())
        {
            CLOG_ERROR("Cannot get content props");
            return ara::core::Result<bool>::FromError(getProps.Error());
        }

        auto contentProps = getProps.Value();

        contentProps.mIsSession = false;
        contentProps.mIsCachedCopy = false;

        auto setProps = mRamCertContainer.SetContentProps(ramCertId, contentProps);
        if (!setProps.HasValue())
        {
            CLOG_ERROR("Cannot set content props");
            return ara::core::Result<bool>::FromError(setProps.Error());
        }
        ReleaseCertVolatile(ramCertId);

        // TODO: ReleaseCertVolatile is void. we dont know wether the certificate was really found
        certificateFound = true;
    }
    else
    {
        auto removeRes = removePersistent(certInterfaceHandle);

        if (!removeRes.HasValue())
        {
            CLOG_ERROR("removePersistent failed");
            return ara::core::Result<bool>::FromError(removeRes.Error());
        }
        certificateFound = removeRes.Value();
    }

    return certificateFound;
}

ara::core::Result<bool> CertificateContainer::removePersistent(CertSlotId certSlotId)
{
    auto instSpecifierResult = mCertManagerConfig.GetInstanceSpecifier(certSlotId);
    if (!instSpecifierResult.HasValue())
    {
        CLOG_ERROR("InstanceSpecifier not found");
        return ara::core::Result<bool>::FromError(instSpecifierResult.Error());
    }

    // create a ram cached copy of an empty certificate, to overwrite the existing one
    std::vector<uint8_t> rawCert(MAX_CERT_SIZE, 0x00);

    CertMaterialProperties outKeyContentProps;
    outKeyContentProps.mCertSlotProps.certificateType = CertificateType::kX509Certificate;
    outKeyContentProps.mCertSlotProps.isRoot = false;
    outKeyContentProps.mCertSlotProps.certificateSize = rawCert.size();
    outKeyContentProps.mIsSession = false;
    outKeyContentProps.mIsCachedCopy = false;

    auto ramCertIdResult =
        instantiateCert(outKeyContentProps, ara::crypto::ReadOnlyMemRegion{rawCert});

    if (!ramCertIdResult.HasValue())
    {
        CLOG_ERROR("cert instantiation failed: %s", ramCertIdResult.Error().Message().data());
        return ara::core::Result<bool>::FromError(ramCertIdResult.Error());
    }

    // persist empty ram certificate into cert slot
    auto importResult = importPersistent(instSpecifierResult.Value(), ramCertIdResult.Value());

    if (!importResult.HasValue())
    {
        CLOG_ERROR("ImportPersistent failed");
        return ara::core::Result<bool>::FromError(importResult.Error());
    }

    // release ram copy
    // volatile handle, remove MSB
    RamCertId ramCertId = mIOIUtils.CertificateHandleResetMSB(ramCertIdResult.Value());

    ReleaseCertVolatile(ramCertId);

    return true;
}

ara::core::Result<CertSlotHandleType>
CertificateContainer::loadOpenCertSlot(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       bool rw)
{
    // does slot exist?
    auto certSlotResult = mCertSlotManager.loadCertSlot(instanceSpecifier);

    if (!certSlotResult.HasValue())
    {
        CLOG_ERROR("CertSlot not found");
        return ara::core::Result<CertSlotHandleType>::FromError(certSlotResult.Error());
    }

    auto version = mCertSlotManager.getRuntimeVersionOfCertSlot(certSlotResult.Value());
    if (!version.HasValue())
    {
        CLOG_ERROR("CertSlot version not found");
        ReleaseCertSlot(certSlotResult.Value());
        return ara::core::Result<CertSlotHandleType>::FromError(version.Error());
    }

    CertSlotHandleType slotHandle = {certSlotResult.Value(), version.Value(), false, true};

    // open slot for read access
    auto openCertSlot = mCertSlotManager.openCertSlot(slotHandle.Id, rw);
    if (!openCertSlot.HasValue())
    {
        CLOG_ERROR("CertSlot cannot be opened");
        ReleaseCertSlot(certSlotResult.Value());
        return ara::core::Result<CertSlotHandleType>::FromError(openCertSlot.Error());
    }

    return slotHandle;
}

ara::core::Result<void> CertificateContainer::ReleaseCertSlot(const CertSlotId certSlotHandle)
{
    auto res = mCertSlotManager.decrementRefCount(certSlotHandle);
    if (!res.HasValue())
    {
        CLOG_ERROR("decrementRefCount failed");
        return ara::core::Result<void>::FromError(res.Error());
    }
    return {};
}

ara::core::Result<void> CertificateContainer::ReleaseCertVolatile(const RamCertId ramCertId)
{
    auto res = mRamCertContainer.DecrementRefCount(ramCertId);

    if (!res.HasValue())
    {
        CLOG_ERROR("DecrementRefCount failed");
        return ara::core::Result<void>::FromError(res.Error());
    }
    return {};
}

ara::core::Result<void>
CertificateContainer::importVolatile(const CertificateIOIHandleId certInterfaceId)
{
    CLOG_INFO("ImportVolatile");

    // get the existing ram cached copy

    // check if volatile
    if (!mIOIUtils.CertificateHandleIsVolatile(certInterfaceId))
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    RamCertId certId = mIOIUtils.CertificateHandleResetMSB(certInterfaceId);

    // set property mIsSession
    auto getProps = mRamCertContainer.GetContentProps(certId);
    if (!getProps.HasValue())
    {
        CLOG_ERROR("Cannot get content props");
        return ara::core::Result<void>::FromError(getProps.Error());
    }

    auto contentProps = getProps.Value();

    contentProps.mIsSession = true;
    contentProps.mIsCachedCopy = false;

    auto setProps = mRamCertContainer.SetContentProps(certId, contentProps);
    if (!setProps.HasValue())
    {
        CLOG_ERROR("Cannot set content props");
        return ara::core::Result<void>::FromError(setProps.Error());
    }

    // add a reference to ram cached copy
    // reference will be released only when volatile storage is cleaned up

    auto incrementResult = mRamCertContainer.IncrementRefCount(certId);
    if (!incrementResult.HasValue())
    {
        return ara::core::Result<void>::FromError(incrementResult.Error());
    }

    return {};
}

ara::core::Result<void>
CertificateContainer::importPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       CertificateIOIHandleId certInterfaceId)
{
    CLOG_INFO("ImportPersistent");
    const bool readAndWrite = true;
    auto slotHandle = loadOpenCertSlot(instanceSpecifier, readAndWrite);

    if (!slotHandle.HasValue())
    {
        CLOG_ERROR("Cannot load and open cert slot");
        return ara::core::Result<void>::FromError(slotHandle.Error());
    }

    // get the existing certInterfaceId and insert data into slot using ICertManagerConfig

    // check if volatile
    if (!mIOIUtils.CertificateHandleIsVolatile(certInterfaceId))
    {
        CLOG_ERROR("Cannot persist if handle is volatile");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kAccessViolation);
    }

    RamCertId certId = mIOIUtils.CertificateHandleResetMSB(certInterfaceId);

    // set property mIsCachedCopy
    auto getProps = mRamCertContainer.GetContentProps(certId);
    if (!getProps.HasValue())
    {
        CLOG_ERROR("Cannot get content props");
        return ara::core::Result<void>::FromError(getProps.Error());
    }

    auto contentProps = getProps.Value();

    contentProps.mIsSession = false;
    contentProps.mIsCachedCopy = true;

    auto setProps = mRamCertContainer.SetContentProps(certId, contentProps);
    if (!setProps.HasValue())
    {
        CLOG_ERROR("Cannot set content props");
        return ara::core::Result<void>::FromError(setProps.Error());
    }

    auto importResult = mCertSlotManager.importToCertSlot(slotHandle.Value().Id, certId);

    if (!importResult.HasValue())
    {
        return ara::core::Result<void>::FromError(importResult.Error());
    }

    mCertSlotManager.closeCertSlot(slotHandle.Value().Id, readAndWrite);

    return {};
}

ara::core::Result<CertificateIOIHandleId>
CertificateContainer::instantiateCert(const CertMaterialProperties contentProps,
                                      ara::crypto::ReadOnlyMemRegion serializedCert)
{
    IRamCertContainer::CertificateTableRow certificateRow;
    static_cast<void>(certificateRow.SetContentProps(contentProps).SetReadOnly(true));
    auto certId = mRamCertContainer.Insert(serializedCert, certificateRow);
    if (!certId.HasValue())
    {
        return ara::core::Result<CertificateIOIHandleId>::FromError(certId.Error());
    }

    // indicate that the handle points to a volatile certificate
    CertificateIOIHandleId interfaceHandle = mIOIUtils.CertificateHandleSetMSB(certId.Value());
    return (interfaceHandle);
}

ara::core::String CertificateContainer::getStringFromBytes(ara::crypto::ReadOnlyMemRegion bytes)
{
    ara::core::String str(bytes.begin(), bytes.end());
    return str;
}

} // namespace certstore
} // namespace crypto
} // namespace svc
