#include "MsgRecovery.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
MsgRecovery::MsgRecovery(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                         ara::crypto::ipc::CryptoDataType* shmObj,
                         providers::MsgRecovery::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
MsgRecovery::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::MsgRecoverySetPublicKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::MsgRecoveryPublic:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode = mSvc->DecodeAndVerify(mShmObj->buffType.inOut_1.data(),
                                                   mShmObj->buffType.inOutSz_1,
                                                   mShmObj->buffType.inOut_2.data(),
                                                   mShmObj->buffType.inOutSz_2);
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
