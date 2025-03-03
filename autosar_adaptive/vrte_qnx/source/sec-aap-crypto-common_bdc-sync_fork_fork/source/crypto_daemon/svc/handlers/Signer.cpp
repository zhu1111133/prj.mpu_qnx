/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "Signer.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
Signer::Signer(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
               ara::crypto::ipc::CryptoDataType* shmObj,
               providers::Signer::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode Signer::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::SignPreHashedWithHashCtx:
    {
        mShmObj->ErrorCode = mSvc->SignPreHashed(mShmObj->Id_1, mShmObj->Coid, mShmObj->KeySz_1);
    }
    break;
    case ara::crypto::ipc::ReqID::SignPreHashedWithHashValue:
    {
        mShmObj->ErrorCode = mSvc->SignPreHashedWithValue(
            {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
            mShmObj->Coid,
            mShmObj->KeySz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::Sign:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode =
            mSvc->Sign({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                       mShmObj->buffType.inOut_2.data(),
                       mShmObj->buffType.inOutSz_2);
    }
    break;
    case ara::crypto::ipc::ReqID::SetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
    }
    break;
    default:
    {
        LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
        err = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
        break;
    }
    }

    return err;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
