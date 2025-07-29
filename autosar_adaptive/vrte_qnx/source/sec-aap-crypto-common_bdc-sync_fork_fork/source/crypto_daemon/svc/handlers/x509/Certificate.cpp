
#include "Certificate.hpp"

#include "util/BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

#include "certificates/CertificateContainerFactory.hpp"

using namespace ara::crypto::ipc;
using namespace svc::crypto::certstore;

namespace svc
{
namespace crypto
{
namespace handlers
{
Certificate::Certificate(certstore::ICertificateContainer& container,
                         CryptoDataType* shmObj,
                         const certstore::ICertificateIOIHandleIdUtils& ioiUtils):
    Handler{crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mCertContainerRef(container),
    mIOIUtils{ioiUtils}
{
}

IPCReturnCode Certificate::handleClientRequest(const IPCRequest req)
{
    IPCReturnCode returnCode{IPCReturnCode::ERROR_CODE_MAX};
    switch (req.reqId)
    {
    case ReqID::X509CloseCertInterface:
    {
        returnCode = closeCertInterface();
    }
    break;

    case ReqID::ExportPublicly:
    {
        returnCode = exportPublicly();
    }
    break;


    // added this case because sca does not allow switch case with just one case, but it is
    // convenient to have the switch clause for future development
    case ReqID::INVALID_REQ_ID:
    default:
    {
        {
            LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
            returnCode = IPCReturnCode::DAEMON_UNKNOWN_REQ;
        }
        break;
    }
    }
    return returnCode;
}

ara::crypto::ipc::IPCReturnCode Certificate::closeCertInterface()
{
    // determine if handle points to volatile or persistent
    certstore::CertificateIOIHandleId interfaceId {mShmObj->KeyHandleId};

    if (mIOIUtils.CertificateHandleIsVolatile(interfaceId))
    {
        RamCertId ramCertId {mIOIUtils.CertificateHandleResetMSB(interfaceId)};

        mCertContainerRef.ReleaseCertVolatile(ramCertId);
    }
    else
    {
        certstore::CertSlotId certSlotId {interfaceId};

        mCertContainerRef.ReleaseCertSlot(certSlotId);
    }

    return IPCReturnCode::NO_ERROR;
}

ara::core::String Certificate::getStringFromBytes(ara::crypto::ReadOnlyMemRegion bytes)
{
    ara::core::String str{bytes.begin(), bytes.end()};
    return str;
}
ara::crypto::ipc::IPCReturnCode Certificate::exportPublicly() 
{
    const ara::crypto::Serializable::FormatId formatId{mShmObj->Id_3};

    ara::core::Vector<ara::core::Byte> serialNumber{mShmObj->certAttr.serialNumber.data(),
                                                    mShmObj->certAttr.serialNumber.data() +
                                                    mShmObj->certAttr.serialNumberSize};

    auto issuerDn = getStringFromBytes(
        ara::crypto::ReadOnlyMemRegion{mShmObj->certAttr.issuerDn.data(), mShmObj->certAttr.issuerDnSize});

    auto result =  mCertContainerRef.ExportPublicly(mShmObj->KeyHandleId, formatId, serialNumber, issuerDn, mShmObj->buffType.inOut_1);
    if (!result)
    {
        mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(result.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->buffType.inOutSz_1 = *result;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}
} // namespace handlers
} // namespace crypto
} // namespace svc
