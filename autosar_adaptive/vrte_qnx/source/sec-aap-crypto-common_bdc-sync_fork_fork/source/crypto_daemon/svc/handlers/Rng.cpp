/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "Rng.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
Rng::Rng(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
         ara::crypto::ipc::CryptoDataType* shmObj,
         providers::Rng::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode Rng::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::RngInit:
    {
        mShmObj->ErrorCode = mSvc->Init();
        break;
    }
    case ara::crypto::ipc::ReqID::RngGlobalInit:
    {
        mShmObj->ErrorCode = mSvc->IsGlobalInitialized();
        break;
    }
    case ara::crypto::ipc::ReqID::RngGenerate:
    {
        mShmObj->ErrorCode = mSvc->Generate(mShmObj->buffType.inOut_2.data(),
                                            static_cast<std::size_t>(mShmObj->offset));
        mShmObj->buffType.inOutSz_2 = mShmObj->offset;
        break;
    }
    case ara::crypto::ipc::ReqID::RngFree:
    {
        mShmObj->ErrorCode = mSvc->Free();
        break;
    }
    case ara::crypto::ipc::ReqID::RngSeedROM:
    {
        mShmObj->ErrorCode =
            mSvc->Seed({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1});
        break;
    }
    case ara::crypto::ipc::ReqID::RngSeed:
    {
        mShmObj->ErrorCode = mSvc->Seed(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::SetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::RngAddEntropy:
    {
        mShmObj->ErrorCode =
            mSvc->AddEntropy({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1});
        break;
    }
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
