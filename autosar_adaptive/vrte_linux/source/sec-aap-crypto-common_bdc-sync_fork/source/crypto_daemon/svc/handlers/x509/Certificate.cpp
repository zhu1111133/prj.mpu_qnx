
#include "Certificate.hpp"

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

/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, \ 
"IPCRequest is a struct which might change in future development", true) */
IPCReturnCode Certificate::handleClientRequest(const IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));
    IPCReturnCode returnCode{IPCReturnCode::ERROR_CODE_MAX};
    switch (req.reqId)
    {
    case ReqID::X509CloseCertInterface:
    {
        returnCode = closeCertInterface();
    }
    break;

    // added this case because sca does not allow switch case with just one case, but it is
    // convenient to have the switch clause for future development
    case ReqID::INVALID_REQ_ID:
    default:
    {
        {
            CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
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
    certstore::CertificateIOIHandleId interfaceId = mShmObj->KeyHandleId;

    if (mIOIUtils.CertificateHandleIsVolatile(interfaceId))
    {
        RamCertId ramCertId = mIOIUtils.CertificateHandleResetMSB(interfaceId);

        mCertContainerRef.ReleaseCertVolatile(ramCertId);
    }
    else
    {
        certstore::CertSlotId certSlotId = interfaceId;

        mCertContainerRef.ReleaseCertSlot(certSlotId);
    }

    return IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
