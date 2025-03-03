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
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::KeyDecapsulateSetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyDecapsulateKey:
    {
        mShmObj->ErrorCode = mSvc->DecapsulateKey(mShmObj->buffType.inOut_1.data(),
                                                  mShmObj->buffType.inOutSz_1,
                                                  mShmObj->Id_1,
                                                  mShmObj->Id_2,
                                                  mShmObj->Id_4,
                                                  mShmObj->AllowedUsage,
                                                  mShmObj->KeyHandleId,
                                                  mShmObj->Guid_1,
                                                  mShmObj->algId,
                                                  mShmObj->KeySz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyDecapsulateSeed:
    {
        mShmObj->ErrorCode = mSvc->DecapsulateSeed(mShmObj->buffType.inOut_1.data(),
                                                   mShmObj->buffType.inOutSz_1,
                                                   mShmObj->KeyHandleId,
                                                   mShmObj->KeySz_1,
                                                   mShmObj->Guid_1,
                                                   mShmObj->algId);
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
