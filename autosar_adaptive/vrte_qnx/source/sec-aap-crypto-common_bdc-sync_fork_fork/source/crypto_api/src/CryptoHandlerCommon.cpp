/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
                                                      ReadOnlyMemRegion expected,
                                                      std::size_t offset) const
{
    const core::Span<uint8_t> shmBuf{mObj->buffType.inOut_1};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(shmBuf, expected, expected.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy input to shm";
        return core::Result<bool>::FromError(copyRes.Error());
    }

    mObj->buffType.inOutSz_1 = expected.size();
    mObj->KeySz_1 = offset;

    ipc::IPCRequest req{iReqID};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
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
        LOG_ERROR << "send failed";
        return CryptoErrc::kRuntimeFault;
    }

    ipc::IPCResponse rsp{};
    size_t rspSize{sizeof(rsp)};
    if (!m_ComClient->Recv(&rsp, rspSize))
    {
        LOG_ERROR << "recv failed";
        return CryptoErrc::kRuntimeFault;
    }

    if (rsp.returnCode != ipc::IPCReturnCode::NO_ERROR)
    {
        LOG_ERROR << "retcode nok: reqId =" << ReqID_toString(req.reqId)
                  << ", returnCode =" << static_cast<uint16_t>(rsp.returnCode);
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
