#include "DecryptorPrivate.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
DecryptorPrivate::DecryptorPrivate(
    ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
    ara::crypto::ipc::CryptoDataType* shmObj,
    providers::DecryptorPrivate::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
DecryptorPrivate::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::RsaDecryptSetPrivateKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::RsaDecryptor:
    {
        const auto withPadding = mShmObj->flag_1;
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();

        if (withPadding)
        {
            mShmObj->ErrorCode = mSvc->ProcessBlock(mShmObj->buffType.inOut_1.data(),
                                                    mShmObj->buffType.inOutSz_1,
                                                    mShmObj->buffType.inOut_2.data(),
                                                    mShmObj->buffType.inOutSz_2);
        }

        else
        {
            mShmObj->ErrorCode = mSvc->ProcessBlockWithoutPadding(mShmObj->buffType.inOut_1.data(),
                                                                  mShmObj->buffType.inOutSz_1,
                                                                  mShmObj->buffType.inOut_2.data(),
                                                                  mShmObj->buffType.inOutSz_2);
        }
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
