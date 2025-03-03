#include "CryptoHandlerCommon.hpp"

#include "SafeMemFunctions.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/crypto_error_domain.h"

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
CryptoHandlerCommon::CryptoHandlerCommon(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerIf(),
    m_ComClient{std::move(conn)},
    mObj{m_ComClient->GetTargetMem()}
{
}

ara::core::Result<void> CryptoHandlerCommon::setKey(ipc::ReqID reqId, std::uint32_t keyId) const
{
    mObj->KeyHandleId = keyId;

    ipc::IPCRequest req{reqId};
    auto res = send(req);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(res);
    }

    return {};
}

ara::core::Result<void>
CryptoHandlerCommon::setKey(ipc::ReqID reqId, std::uint32_t keyId, CryptoTransform transform) const
{
    mObj->KeyHandleId = keyId;
    mObj->offset = static_cast<decltype(mObj->offset)>(transform);

    ipc::IPCRequest req{reqId};
    auto res = send(req);
    if (res != ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(res);
    }

    return {};
}

ara::core::Result<void> CryptoHandlerCommon::setSeed(ipc::ReqID reqId, std::uint32_t seedId) const
{
    return setKey(reqId, seedId);
}

core::Result<bool> CryptoHandlerCommon::digestCompare(const ipc::ReqID iReqID,
                                                      ReadOnlyMemRegion expected)
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    auto copyRes = util::safemem::Copy(shmBuf, expected, expected.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy input to shm");
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = expected.size();

    ipc::IPCRequest req{iReqID};
    auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<bool>::FromError(err);
    }

    return mObj->flag_1;
}

ara::core::ErrorCode CryptoHandlerCommon::send(const ipc::IPCRequest req) const
{
    if (!m_ComClient->Send(&req, sizeof(req)))
    {
        CLOG_ERROR("send failed");
        return CryptoErrc::kRuntimeFault;
    }

    ipc::IPCResponse rsp{};
    size_t rspSize = sizeof(rsp);
    if (!m_ComClient->Recv(&rsp, rspSize))
    {
        CLOG_ERROR("recv failed");
        return CryptoErrc::kRuntimeFault;
    }

    if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
    {
        // RULECHECKER_comment(2, 3, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 3, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("retcode nok: reqId=%s, returnCode=%hu",
                   ReqID_toString(req.reqId),
                   static_cast<uint16_t>(rsp.returnCode));
        return CryptoErrc::kRuntimeFault;
    }

    if (mObj->ErrorCode != CryptoErrc::kNoError)
    {
        return mObj->ErrorCode;
    }

    return CryptoErrc::kNoError;
}

} // namespace cryp
} // namespace crypto
} // namespace ara
