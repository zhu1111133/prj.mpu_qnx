/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "KeyAgree.hpp"
#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
KeyAgree::KeyAgree(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   ara::crypto::ipc::CryptoDataType* shmObj,
                   providers::KeyAgree::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
KeyAgree::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::AgreeSeed:
    {
        mShmObj->ErrorCode =
            mSvc->AgreeSeed(mShmObj->RefKeyHandleId, mShmObj->AllowedUsage, mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::SetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::AgreeKeyWithKdf:
    {
        mShmObj->ErrorCode =
            mSvc->AgreeKeyWithKdf(mShmObj->Id_1,
                                  mShmObj->Id_2,
                                  mShmObj->AllowedUsage,
                                  {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                  mShmObj->RefKeyHandleId,
                                  mShmObj->Id_4,
                                  mShmObj->Coid);
        break;
    }
    case ara::crypto::ipc::ReqID::AgreeKey:
    {
        mShmObj->ErrorCode =
            mSvc->AgreeKey(mShmObj->Id_1,
                           mShmObj->AllowedUsage,
                           {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                           mShmObj->RefKeyHandleId,
                           mShmObj->Coid);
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
