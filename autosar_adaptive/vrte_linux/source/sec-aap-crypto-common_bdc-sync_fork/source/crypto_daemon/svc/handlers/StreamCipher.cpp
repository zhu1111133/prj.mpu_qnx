#include "StreamCipher.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
StreamCipher::StreamCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           ara::crypto::ipc::CryptoDataType* shmObj,
                           providers::StreamCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
StreamCipher::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode =
        static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kNoError);
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::AesCtrSeek:
    {
        mShmObj->ErrorCode = mSvc->CtrSeek(mShmObj->i64_1, mShmObj->flag_1);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCtrEncrypt:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode = mSvc->CtrEncrypt(mShmObj->buffType.inOut_1.data(),
                                              mShmObj->buffType.inOutSz_1,
                                              mShmObj->buffType.inOut_2.data(),
                                              mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCtrDecrypt:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode = mSvc->CtrDecrypt(mShmObj->buffType.inOut_1.data(),
                                              mShmObj->buffType.inOutSz_1,
                                              mShmObj->buffType.inOut_2.data(),
                                              mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCbcEncrypt:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode = mSvc->CbcEncrypt(mShmObj->buffType.inOut_1.data(),
                                              mShmObj->buffType.inOutSz_1,
                                              mShmObj->buffType.inOut_2.data(),
                                              mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCbcDecrypt:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode = mSvc->CbcDecrypt(mShmObj->buffType.inOut_1.data(),
                                              mShmObj->buffType.inOutSz_1,
                                              mShmObj->buffType.inOut_2.data(),
                                              mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCbcKeyEncrypt:
    case ara::crypto::ipc::ReqID::AesCbcKeyDecrypt:
    {
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        mShmObj->ErrorCode = mSvc->CbcSetKey(mShmObj->KeyHandleId, transform);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCbcSetIV:
    {
        mShmObj->ErrorCode =
            mSvc->CbcSetIV(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCbcSetSeedIV:
    {
        mShmObj->ErrorCode = mSvc->CbcSetIV(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCtrSetIV:
    {
        mShmObj->ErrorCode =
            mSvc->CtrSetIV(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCtrSetSeedIV:
    {
        mShmObj->ErrorCode = mSvc->CtrSetIV(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::AesCtrKeyEncrypt:
    case ara::crypto::ipc::ReqID::AesCtrKeyDecrypt:
    {
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        mShmObj->ErrorCode = mSvc->CtrSetKey(mShmObj->KeyHandleId, transform);
        break;
    }
    default:
    {
        CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
        err = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }

    return err;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
