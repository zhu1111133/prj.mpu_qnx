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
CertificateContainer::CertificateContainer(IMemoryManager& memoryManager,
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

CertificateContainer::~CertificateContainer() = default;

ara::core::Result<void>
CertificateContainer::ParseCertificate(ara::crypto::ReadOnlyMemRegion serializedCert,
                                       ara::crypto::ipc::certificateAttributes& certAttr,
                                       CertificateIOIHandleId& certInterfaceId)
{
    // only needed for pem certificate. empty otherwise
    // coverity[autosar_cpp14_m3_4_1_violation] For easy code flow - only needed for pem certificate
    std::vector<std::uint8_t> convPemCert{};
    ara::crypto::ReadOnlyMemRegion derCert{};

    if ((serializedCert.data() == nullptr) || (serializedCert.size() == 0U))
    {
        LOG_ERROR <<
            "Invalid argument value or size " << 
            "invalid argument   serializedCert.data() is nullptr or serializedCert.size() is 0 ";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    switch (certAttr.certFormat)
    {
    case ara::crypto::Serializable::kFormatPemEncoded:
    { // PEM needs to be converted to DER before parsing
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto conversionResult = mCertLib.CertificatePemToDer(serializedCert);

        if (!conversionResult.HasValue())
        {
            LOG_ERROR <<"Cannot convert to DER";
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
        LOG_ERROR <<"unsupported format!";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnknownIdentifier);
    }
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto decodedCert = mCertLib.DecodeCertificate(derCert, certAttr);
    if (!decodedCert.HasValue())
    {
        return ara::core::Result<void>::FromError(decodedCert.Error());
    }

    // create a ram cached copy
    CertMaterialProperties outKeyContentProps{};
    outKeyContentProps.mCertSlotProps.certificateType = CertificateType::kX509Certificate;
    outKeyContentProps.mCertSlotProps.isRoot = false;
    outKeyContentProps.mCertSlotProps.certificateSize = derCert.size();
    outKeyContentProps.mIsSession = false;
    outKeyContentProps.mIsCachedCopy = false;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ramCertId = instantiateCert(outKeyContentProps, derCert);
    if (!ramCertId.HasValue())
    {
        LOG_ERROR <<"cert instantiation failed: " << ramCertId.Error().Message().data();
        return ara::core::Result<void>::FromError(ramCertId.Error());
    }

    certInterfaceId = ramCertId.Value();
    return {};
}

ara::core::Result<void>
CertificateContainer::ImportPersistent(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       const CertificateIOIHandleId certInterfaceId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importRes = importPersistent(instanceSpecifier, certInterfaceId);
    if (!importRes.HasValue())
    {
        LOG_ERROR <<"Cannot import persistent certificate";
        return ara::core::Result<void>::FromError(importRes.Error());
    }

    return {};
}

ara::core::Result<void>
CertificateContainer::ImportVolatile(const CertificateIOIHandleId certInterfaceId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importRes = importVolatile(certInterfaceId);

    if (!importRes.HasValue())
    {
        LOG_ERROR <<"Cannot import volatile certificate";
        return ara::core::Result<void>::FromError(importRes.Error());
    }

    return {};
}

ara::core::Result<void>
CertificateContainer::LoadCertificate(const ara::core::InstanceSpecifier& instanceSpecifier,
                                      ara::crypto::ipc::certificateAttributes& certAttr,
                                      CertificateIOIHandleId& certInterfaceId)
{
    const bool readOnly{false};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto slotHandle = loadOpenCertSlot(instanceSpecifier, readOnly);
    if (!slotHandle.HasValue())
    {
        LOG_ERROR <<"Cannot load and open cert slot";
        return ara::core::Result<void>::FromError(slotHandle.Error());
    }

    // use ICertManagerConfig to extract data from slot
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = mCertManagerConfig.GetContentProps(slotHandle.Value().Id);
    if (!contentProps.HasValue())
    {
        LOG_ERROR <<"Cannot get content props";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(contentProps.Error());
    }

    if ((contentProps.Value().certificateType != CertificateType::kUndefined) &&
        (contentProps.Value().certificateType != CertificateType::kX509Certificate))
    {
        LOG_ERROR <<"Unexpected certificate type";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupportedFormat);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certMaterialRes = mCertManagerConfig.GetCertMaterial(slotHandle.Value().Id);

    if (!certMaterialRes.HasValue())
    {
        LOG_ERROR <<"Cannot getCertMaterial";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    // decode certificate and copy it into ipc buffer
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    RamCertId ramCertId{mIOIUtils.CertificateHandleResetMSB(certInterfaceId)};

    // get der certificate from volatile container
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certMaterialRes = mRamCertContainer.GetCertMaterial(ramCertId);

    if (!certMaterialRes.HasValue())
    {
        LOG_ERROR <<"Cannot getCertMaterial";
        return ara::core::Result<void>::FromError(certMaterialRes.Error());
    }

    // decode certificate and copy it into ipc buffer
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto decodedCert = mCertLib.DecodeCertificate(certMaterialRes.Value(), certAttr);
    if (!decodedCert.HasValue())
    {
        return ara::core::Result<void>::FromError(decodedCert.Error());
    }

    // increment ref count
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
        LOG_ERROR <<"FindCertBySn requires that DN is initialized";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleArguments);
    }

    if ((certAttr.serialNumberSize == 0U) ||
        (certAttr.serialNumberSize >= ara::crypto::ipc::kMaxSerialSize))
    {
        LOG_ERROR <<"FindCertBySn requires that SN is initialized";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleArguments);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto issuerDn = getStringFromBytes(
        ara::crypto::ReadOnlyMemRegion{certAttr.issuerDn.data(), certAttr.issuerDnSize});

    ara::core::Vector<ara::core::Byte> serialNumber{certAttr.serialNumber.begin(),
                                                    certAttr.serialNumber.end()};

    // try first in volatile
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto findVolatileRes = mRamCertContainer.FindCert(
        CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).GetQuery());
    if (!findVolatileRes.HasValue())
    {
        // probably not an error, but kUnknownIdentifier
        LOG_INFO << "certificate not found in volatile memory";

        // try then in persistent
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto findPersistentRes = mCertManagerConfig.FindCert(
            CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).GetQuery());
        if (!findPersistentRes.HasValue())
        {
            // probably not an error, but kUnknownIdentifier
            LOG_INFO << "certificate not found";
            return ara::core::Result<void>::FromError(findPersistentRes.Error());
        }

        // found in persistent => load certificate and send it to client
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto instSpecifierResult =
            mCertManagerConfig.GetInstanceSpecifier(findPersistentRes.Value());
        if (!instSpecifierResult.HasValue())
        {
            LOG_ERROR <<"InstanceSpecifier not found";
            return ara::core::Result<void>::FromError(instSpecifierResult.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto loadRes = LoadCertificate(instSpecifierResult.Value(), certAttr, certInterfaceId);

        if (!loadRes.HasValue())
        {
            LOG_ERROR <<"Cannot load certificate from persistent";
            return ara::core::Result<void>::FromError(loadRes.Error());
        }

        return {};
    }

    // found in volatile => increment reference and sent it to client
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto loadRes = loadCertificateVolatile(certAttr, certInterfaceId);

    if (!loadRes.HasValue())
    {
        LOG_ERROR <<"Cannot load certificate from volatile";
        return ara::core::Result<void>::FromError(loadRes.Error());
    }
    return {};
}

ara::core::Result<std::tuple<ara::crypto::ReadOnlyMemRegion, ara::crypto::Serializable::FormatId>>
CertificateContainer::getContentAndFormat(certstore::CertificateIOIHandleId certId,
                                          std::vector<uint8_t>& persistentCertAllocation) const
{
    ara::crypto::ReadOnlyMemRegion content{};
    ara::crypto::Serializable::FormatId format;

    if (mIOIUtils.CertificateHandleIsVolatile(certId))
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ret = mRamCertContainer.GetCertMaterial(mIOIUtils.CertificateHandleResetMSB(certId));
        if (!ret)
        {
            LOG_ERROR <<"Could not read certificate: " << certId;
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
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto ret = mCertManagerConfig.GetCertMaterial(certId);
        if (!ret)
        {
            LOG_ERROR <<"Could not read certificate: " << certId;
            return ara::core::Result<
                std::tuple<ara::crypto::ReadOnlyMemRegion,
                           ara::crypto::Serializable::FormatId>>::FromError(ret.Error());
        }

        persistentCertAllocation.assign(ret.Value().begin(), ret.Value().end());
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto fmt = mCertManagerConfig.GetCertFormat(certId);
        if (!fmt)
        {
            LOG_ERROR <<"Could not read certificate format: " << certId;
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
                                 certstore::CertificateIOIHandleId rootCertId,
                                 bool skipFlag,
                                 time_t rootCertCustomTime,
                                 time_t userCertCustomTime)
{
    ara::crypto::Serializable::FormatId certFormat;
    ara::crypto::Serializable::FormatId rootCertFormat;

    ara::crypto::ReadOnlyMemRegion certSpan{};
    ara::crypto::ReadOnlyMemRegion rootCertSpan{};

    // only needed if certs are in persistent storage
    std::vector<uint8_t> certPersistent{};
    std::vector<uint8_t> rootCertPersistent{};

    // get the material for given certificate
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
        LOG_ERROR <<"Certificate format mismatch:" << certFormat << "vs" <<  rootCertFormat;
        return ara::core::Result<ara::crypto::x509::Certificate::Status>::FromError(
            ara::crypto::CryptoErrc::kUnsupportedFormat);
    }

    return mCertLib.VerifyCert(certSpan, rootCertSpan,skipFlag,rootCertCustomTime,userCertCustomTime);
}

ara::core::Result<void> CertificateContainer::CleanupVolatileStorage()
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
        RamCertId ramCertId{mIOIUtils.CertificateHandleResetMSB(certInterfaceHandle)};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto getProps = mRamCertContainer.GetContentProps(ramCertId);
        if (!getProps.HasValue())
        {
            LOG_ERROR <<"Cannot get content props";
            return ara::core::Result<bool>::FromError(getProps.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto contentProps = getProps.Value();

        contentProps.mIsSession = false;
        contentProps.mIsCachedCopy = false;
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto setProps = mRamCertContainer.SetContentProps(ramCertId, contentProps);
        if (!setProps.HasValue())
        {
            LOG_ERROR <<"Cannot set content props";
            return ara::core::Result<bool>::FromError(setProps.Error());
        }
        ReleaseCertVolatile(ramCertId);

        // TODO: ReleaseCertVolatile is void. we dont know wether the certificate was really found
        certificateFound = true;
    }
    else
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto removeRes = removePersistent(certInterfaceHandle);

        if (!removeRes.HasValue())
        {
            LOG_ERROR <<"removePersistent failed";
            return ara::core::Result<bool>::FromError(removeRes.Error());
        }
        certificateFound = removeRes.Value();
    }

    return certificateFound;
}

ara::core::Result<bool> CertificateContainer::removePersistent(CertSlotId certSlotId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto instSpecifierResult = mCertManagerConfig.GetInstanceSpecifier(certSlotId);
    if (!instSpecifierResult.HasValue())
    {
        LOG_ERROR <<"InstanceSpecifier not found";
        return ara::core::Result<bool>::FromError(instSpecifierResult.Error());
    }

    // create a ram cached copy of an empty certificate, to overwrite the existing one
    // coverity[autosar_cpp14_a8_5_2_violation] Narrowing conversion
    std::vector<uint8_t> rawCert(MAX_CERT_SIZE, 0x00);

    CertMaterialProperties outKeyContentProps{};
    outKeyContentProps.mCertSlotProps.certificateType = CertificateType::kX509Certificate;
    outKeyContentProps.mCertSlotProps.isRoot = false;
    outKeyContentProps.mCertSlotProps.certificateSize = rawCert.size();
    outKeyContentProps.mIsSession = false;
    outKeyContentProps.mIsCachedCopy = false;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ramCertIdResult =
        instantiateCert(outKeyContentProps, ara::crypto::ReadOnlyMemRegion{rawCert});

    if (!ramCertIdResult.HasValue())
    {
        LOG_ERROR <<"cert instantiation failed: %s", ramCertIdResult.Error().Message().data();
        return ara::core::Result<bool>::FromError(ramCertIdResult.Error());
    }

    // persist empty ram certificate into cert slot
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto importResult = importPersistent(instSpecifierResult.Value(), ramCertIdResult.Value());

    if (!importResult.HasValue())
    {
        LOG_ERROR <<"ImportPersistent failed";
        return ara::core::Result<bool>::FromError(importResult.Error());
    }

    // release ram copy
    // volatile handle, remove MSB
    RamCertId ramCertId{mIOIUtils.CertificateHandleResetMSB(ramCertIdResult.Value())};

    ReleaseCertVolatile(ramCertId);

    return true;
}

ara::core::Result<CertSlotHandleType>
CertificateContainer::loadOpenCertSlot(const ara::core::InstanceSpecifier& instanceSpecifier,
                                       bool rw)
{
    // does slot exist?
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certSlotResult = mCertSlotManager.loadCertSlot(instanceSpecifier);

    if (!certSlotResult.HasValue())
    {
        LOG_ERROR <<"CertSlot not found";
        return ara::core::Result<CertSlotHandleType>::FromError(certSlotResult.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto version = mCertSlotManager.getRuntimeVersionOfCertSlot(certSlotResult.Value());
    if (!version.HasValue())
    {
        LOG_ERROR <<"CertSlot version not found";
        ReleaseCertSlot(certSlotResult.Value());
        return ara::core::Result<CertSlotHandleType>::FromError(version.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] Narrowing braced initalization.
    CertSlotHandleType slotHandle = {certSlotResult.Value(), version.Value(), false, true};

    // open slot for read access
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto openCertSlot = mCertSlotManager.openCertSlot(slotHandle.Id, rw);
    if (!openCertSlot.HasValue())
    {
        LOG_ERROR <<"CertSlot cannot be opened";
        ReleaseCertSlot(certSlotResult.Value());
        return ara::core::Result<CertSlotHandleType>::FromError(openCertSlot.Error());
    }

    return slotHandle;
}

ara::core::Result<void> CertificateContainer::ReleaseCertSlot(const CertSlotId certSlotHandle)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto res = mCertSlotManager.decrementRefCount(certSlotHandle);
    if (!res.HasValue())
    {
        LOG_ERROR <<"decrementRefCount failed";
        return ara::core::Result<void>::FromError(res.Error());
    }
    return {};
}

ara::core::Result<void> CertificateContainer::ReleaseCertVolatile(const RamCertId ramCertId)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto res = mRamCertContainer.DecrementRefCount(ramCertId);

    if (!res.HasValue())
    {
        LOG_ERROR <<"DecrementRefCount failed";
        return ara::core::Result<void>::FromError(res.Error());
    }
    return {};
}

ara::core::Result<void>
CertificateContainer::importVolatile(const CertificateIOIHandleId certInterfaceId)
{
    LOG_INFO << "ImportVolatile";

    // get the existing ram cached copy

    // check if volatile
    if (!mIOIUtils.CertificateHandleIsVolatile(certInterfaceId))
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kResourceFault);
    }

    RamCertId certId{mIOIUtils.CertificateHandleResetMSB(certInterfaceId)};

    // set property mIsSession
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getProps = mRamCertContainer.GetContentProps(certId);
    if (!getProps.HasValue())
    {
        LOG_ERROR <<"Cannot get content props";
        return ara::core::Result<void>::FromError(getProps.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = getProps.Value();

    contentProps.mIsSession = true;
    contentProps.mIsCachedCopy = false;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto setProps = mRamCertContainer.SetContentProps(certId, contentProps);
    if (!setProps.HasValue())
    {
        LOG_ERROR <<"Cannot set content props";
        return ara::core::Result<void>::FromError(setProps.Error());
    }

    // add a reference to ram cached copy
    // reference will be released only when volatile storage is cleaned up
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    LOG_INFO << "ImportPersistent";
    const bool readAndWrite{true};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto slotHandle = loadOpenCertSlot(instanceSpecifier, readAndWrite);

    if (!slotHandle.HasValue())
    {
        LOG_ERROR <<"Cannot load and open cert slot";
        return ara::core::Result<void>::FromError(slotHandle.Error());
    }

    // get the existing certInterfaceId and insert data into slot using ICertManagerConfig

    // check if volatile
    if (!mIOIUtils.CertificateHandleIsVolatile(certInterfaceId))
    {
        LOG_ERROR <<"Cannot persist if handle is volatile";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kAccessViolation);
    }

    RamCertId certId{mIOIUtils.CertificateHandleResetMSB(certInterfaceId)};

    // set property mIsCachedCopy
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto getProps = mRamCertContainer.GetContentProps(certId);
    if (!getProps.HasValue())
    {
        LOG_ERROR <<"Cannot get content props";
        return ara::core::Result<void>::FromError(getProps.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = getProps.Value();

    contentProps.mIsSession = false;
    contentProps.mIsCachedCopy = true;
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto setProps = mRamCertContainer.SetContentProps(certId, contentProps);
    if (!setProps.HasValue())
    {
        LOG_ERROR <<"Cannot set content props";
        return ara::core::Result<void>::FromError(setProps.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    IRamCertContainer::CertificateTableRow certificateRow{};
    static_cast<void>(certificateRow.SetContentProps(contentProps).SetReadOnly(true));
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certId = mRamCertContainer.Insert(serializedCert, certificateRow);
    if (!certId.HasValue())
    {
        return ara::core::Result<CertificateIOIHandleId>::FromError(certId.Error());
    }

    // indicate that the handle points to a volatile certificate
    CertificateIOIHandleId interfaceHandle{mIOIUtils.CertificateHandleSetMSB(certId.Value())};
    return (interfaceHandle);
}

ara::core::String CertificateContainer::getStringFromBytes(ara::crypto::ReadOnlyMemRegion bytes)
{
    ara::core::String str{bytes.begin(), bytes.end()};
    return str;
}

//Export certificate from Persistent
ara::core::Result<std::size_t>
CertificateContainer::ExportPublicly( certstore::CertificateIOIHandleId certInterfaceId,
                                      ara::crypto::Serializable::FormatId formatId,
                                      const ara::core::Vector<ara::core::Byte>& serialNumber,
                                      const ara::core::String& issuerDn,
                                      ara::crypto::ReadWriteMemRegion out)
{
    size_t certSize{};
    const bool readOnly{false};

    //Find the certificate using serial number and issue DN
    auto findPersistentRes = mCertManagerConfig.FindCert(
            CertQuery::Create().SetIssuerDn(issuerDn).SetSerialNumber(serialNumber).GetQuery());

    if (!findPersistentRes.HasValue())
    {
        // probably not an error, but kUnknownIdentifier
        LOG_ERROR << "certificate not found";
        return ara::core::Result<size_t>::FromError(findPersistentRes.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto instanceSpecifier =
            mCertManagerConfig.GetInstanceSpecifier(findPersistentRes.Value());
    if (!instanceSpecifier.HasValue())
    {
        LOG_ERROR <<"InstanceSpecifier not found";
        return ara::core::Result<size_t>::FromError(instanceSpecifier.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto slotHandle = loadOpenCertSlot(instanceSpecifier.Value(), readOnly);
    if (!slotHandle.HasValue())
    {
        LOG_ERROR <<"Cannot load and open cert slot";
        return ara::core::Result<size_t>::FromError(slotHandle.Error());
    }

    // use ICertManagerConfig to extract data from slot
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentProps = mCertManagerConfig.GetContentProps(slotHandle.Value().Id);
    if (!contentProps.HasValue())
    {
        LOG_ERROR <<"Cannot get content props";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<size_t>::FromError(contentProps.Error());
    }

    if ((contentProps.Value().certificateType != CertificateType::kUndefined) &&
        (contentProps.Value().certificateType != CertificateType::kX509Certificate))
    {
        LOG_ERROR <<"Unexpected certificate type";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<size_t>::FromError(ara::crypto::CryptoErrc::kUnsupportedFormat);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto fmt = mCertManagerConfig.GetCertFormat(slotHandle.Value().Id);
    if (!fmt)
    {
        LOG_ERROR <<"Could not read certificate format: " << certInterfaceId;
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<size_t>::FromError(fmt.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certMaterialRes = mCertManagerConfig.GetCertMaterial(slotHandle.Value().Id);
    if (!certMaterialRes.HasValue())
    {
        LOG_ERROR <<"Cannot getCertMaterial";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<size_t>::FromError(certMaterialRes.Error());
    }

    // Convert the certificate to PEM, if request format is PEM and stored format is DER
    if((fmt == ara::crypto::Serializable::kFormatDerEncoded) && (formatId == ara::crypto::Serializable::kFormatPemEncoded))
    {
        LOG_INFO <<"PEM conversion";
        auto conversionResult = mCertLib.CertificateDerToPem(ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()});
        if (!conversionResult.HasValue())
        {
            ReleaseCertSlot(slotHandle.Value().Id);
            return ara::core::Result<size_t>::FromError(conversionResult.Error());
        }
        std::copy(std::begin(conversionResult.Value()), std::end(conversionResult.Value()), out.data());
        certSize = conversionResult.Value().size();
    }
    // if request format is DER and stored format also DER then copy the Data without conversion
    else if ( (fmt == ara::crypto::Serializable::kFormatDerEncoded) && (formatId == ara::crypto::Serializable::kFormatDerEncoded))
    {
        LOG_INFO <<"DER conversion";
        std::copy(std::begin(ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()}), std::end(ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()}), out.data());
        certSize = ara::crypto::ReadOnlyMemRegion{certMaterialRes.Value()}.size();
    }
    else
    {
        LOG_ERROR <<"kUnsupportedFormat";
        ReleaseCertSlot(slotHandle.Value().Id);
        return ara::core::Result<size_t>::FromError(ara::crypto::CryptoErrc::kUnsupportedFormat);
    }
    certInterfaceId = slotHandle.Value().Id;
    ReleaseCertSlot(slotHandle.Value().Id);

    return certSize;
}

ara::core::Result<void>
CertificateContainer::ParseCustomCertExtensions(certstore::CertificateIOIHandleId certId,
                                                ara::crypto::ipc::BuffInOut_t& buffExtensionOid)
{
    std::vector<uint8_t> certPersistent{};
    //ara::crypto::Serializable::FormatId certFormat;

    ara::crypto::ReadOnlyMemRegion derCert{};

    // get the material for given certificate
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentRes = getContentAndFormat(certId, certPersistent);
    if (!contentRes.HasValue())
    {
        return ara::core::Result<void>::FromError(contentRes.Error());
    }
    derCert = std::get<ara::crypto::ReadOnlyMemRegion>(contentRes.Value());
    //certFormat = std::get<ara::crypto::Serializable::FormatId>(contentRes.Value());

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto parseextension = mCertLib.ParseCustomCertExtensions(derCert, buffExtensionOid);
    if (!parseextension.HasValue())
    {
        return ara::core::Result<void>::FromError(parseextension.Error());
    }

    return {};
}

} // namespace certstore
} // namespace crypto
} // namespace svc
