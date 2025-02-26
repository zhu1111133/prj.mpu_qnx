#include "KeyEncapsulator.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
KeyEncapsulator::KeyEncapsulator(
    ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
    ara::crypto::ipc::CryptoDataType* shmObj,
    providers::KeyEncapsulator::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
KeyEncapsulator::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::KeyEncapsulateSetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyEncapsulateWrapMaterial:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode = mSvc->Encapsulate(mShmObj->KeySz_1,
                                               mShmObj->Id_1,
                                               mShmObj->buffType.inOut_2.data(),
                                               mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyEncapsulateAddKeyingData:
    {
        mShmObj->ErrorCode = mSvc->AddKeyingData(mShmObj->KeyHandleId);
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
