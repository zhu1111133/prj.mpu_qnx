/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "Verifier.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
Verifier::Verifier(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   ara::crypto::ipc::CryptoDataType* shmObj,
                   svc::crypto::providers::Verifier::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
Verifier::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err {ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::Verify:
    {
        ara::crypto::ReadOnlyMemRegion value{mShmObj->buffType.inOut_1.data(),
                                             mShmObj->buffType.inOutSz_1};
        ara::crypto::ReadOnlyMemRegion signature{mShmObj->buffType.inOut_2.data(),
                                                 mShmObj->buffType.inOutSz_2};
        mShmObj->ErrorCode = mSvc->Verify(value, signature, {}, mShmObj->flag_1);
    }
    break;
    case ara::crypto::ipc::ReqID::VerifyPreHashedWithHashCtxAndSigObj:
    {
        mShmObj->ErrorCode =
            mSvc->VerifyPrehashed(mShmObj->Id_1, mShmObj->KeyHandleId, {}, mShmObj->flag_1);
    }
    break;
    case ara::crypto::ipc::ReqID::VerifyPreHashedWithHashValAndSigObj:
    {
        ara::crypto::ReadOnlyMemRegion hashValue{mShmObj->buffType.inOut_1.data(),
                                                 mShmObj->buffType.inOutSz_1};
        mShmObj->ErrorCode = mSvc->VerifyPrehashed(mShmObj->algId,
                                                   hashValue,
                                                   mShmObj->KeyHandleId,
                                                   {},
                                                   mShmObj->flag_1);
    }
    break;
    case ara::crypto::ipc::ReqID::VerifyPreHashedWithHashCtxAndSigVal:
    {
        ara::crypto::ReadOnlyMemRegion signature{mShmObj->buffType.inOut_1.data(),
                                                 mShmObj->buffType.inOutSz_1};
        mShmObj->ErrorCode = mSvc->VerifyPrehashed(mShmObj->Id_1, signature, {}, mShmObj->flag_1);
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
