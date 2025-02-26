#include "KeyDerivFunc.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
KeyDerivFunc::KeyDerivFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           ara::crypto::ipc::CryptoDataType* shmObj,
                           providers::KeyDerivFunc::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
KeyDerivFunc::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::KDFAddSalt:
    {
        mShmObj->ErrorCode =
            mSvc->AddSalt(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::KDFAddSecretSalt:
    {
        mShmObj->ErrorCode = mSvc->AddSecretSalt(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::KDFSetSourceKeyMaterial:
    {
        mShmObj->ErrorCode = mSvc->SetSourceKeyMaterial(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::KDFDerive:
    {
        mShmObj->ErrorCode = mSvc->Derive(mShmObj->KeyHandleId, mShmObj->Guid_1, mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::KDFInit:
    {
        mShmObj->ErrorCode = mSvc->Init(mShmObj->Id_1, mShmObj->KeySz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::KDFConfigIterations:
    {
        mShmObj->ErrorCode = mSvc->ConfigIterations(mShmObj->iterations);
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
