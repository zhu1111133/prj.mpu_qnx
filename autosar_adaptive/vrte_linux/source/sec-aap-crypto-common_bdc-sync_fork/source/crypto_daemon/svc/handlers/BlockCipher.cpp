#include "BlockCipher.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{

BlockCipher::BlockCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         ara::crypto::ipc::CryptoDataType* shmObj,
                         providers::BlockCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
BlockCipher::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::AesEcbKeyEncrypt:
    case ara::crypto::ipc::ReqID::AesEcbKeyDecrypt:
    {
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId, transform);
        break;
    }
    case ara::crypto::ipc::ReqID::AesEcbEncrypt:
    case ara::crypto::ipc::ReqID::AesEcbDecrypt:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode = mSvc->ProcessBlocks(mShmObj->buffType.inOut_1.data(),
                                                 mShmObj->buffType.inOutSz_1,
                                                 mShmObj->buffType.inOut_2.data(),
                                                 mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::AesEcbEncryptBlock:
    case ara::crypto::ipc::ReqID::AesEcbDecryptBlock:
    {
        mShmObj->ErrorCode =
            mSvc->ProcessBlock(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOut_2.data());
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
