/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "KeyDecapsulator.hpp"
#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{

KeyDecapsulator::KeyDecapsulator(
    ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
    ara::crypto::ipc::CryptoDataType* shmObj,
    providers::KeyDecapsulator::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
KeyDecapsulator::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::SetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::KEMDecapsulateKey:
    {
        mShmObj->ErrorCode =
            mSvc->DecapsulateKey({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                 mShmObj->Id_1,
                                 mShmObj->Id_2,
                                 mShmObj->Id_4,
                                 mShmObj->AllowedUsage,
                                 mShmObj->KeyHandleId,
                                 mShmObj->KeySz_1,
                                 mShmObj->Coid.mCouid);
        break;
    }
    case ara::crypto::ipc::ReqID::KEMDecapsulateSeed:
    {
        mShmObj->ErrorCode =
            mSvc->DecapsulateSeed({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                  mShmObj->KeyHandleId,
                                  mShmObj->KeySz_1,
                                  mShmObj->Coid.mCouid);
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
