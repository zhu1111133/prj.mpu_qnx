#include "x509/CertificateHandler.hpp"

#include <cstdint>

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace x509
{
CertificateHandler::CertificateHandler(ipc::Connection& comClient): mComClient(comClient)
{
}

const core::Result<void> CertificateHandler::ReleaseCertInterface(const uint32_t handle) const
{
    CLOG_INFO("ReleaseCertInterface HandleId: %d", handle);

    if (&mComClient == nullptr)
    {
        CLOG_ERROR("Com client not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    auto obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);

    if (!send({ipc::ReqID::X509CloseCertInterface}))
    {
        CLOG_ERROR("Send and Recv Req failed!");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    return {};
}

bool CertificateHandler::send(const ipc::IPCRequest req) const
{
    if (!mComClient.Send(&req, sizeof(req)))
    {
        CLOG_ERROR("Send failed");
        return false;
    }

    ipc::IPCResponse rsp;
    size_t rspSize = sizeof(rsp);
    if (!mComClient.Recv(&rsp, rspSize))
    {
        CLOG_ERROR("recv failed");
        return false;
    }

    if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
    {
        // RULECHECKER_comment(1, 3, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("Return code nok: reqId=%s returnCode= %hu",
                   ipc::ReqID_toString(req.reqId),
                   static_cast<unsigned short>(rsp.returnCode));
        return false;
    }

    return true;
}

} // namespace x509
} // namespace crypto
} // namespace ara
