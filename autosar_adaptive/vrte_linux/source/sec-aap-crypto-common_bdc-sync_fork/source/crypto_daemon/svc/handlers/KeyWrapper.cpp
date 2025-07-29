#include "KeyWrapper.hpp"

#include "CryptoLog.hpp"
#include "crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
KeyWrapper::KeyWrapper(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                       ara::crypto::ipc::CryptoDataType* shmObj,
                       providers::KeyWrapper::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
KeyWrapper::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::KeyWrapAes:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode = mSvc->WrapKeyMaterial(mShmObj->KeyHandleId,
                                                   mShmObj->buffType.inOut_2.data(),
                                                   mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyUnwrapAesSeed:
    {
        mShmObj->ErrorCode = mSvc->UnwrapSeed(mShmObj->buffType.inOut_1.data(),
                                              mShmObj->buffType.inOutSz_1,
                                              mShmObj->Id_1,
                                              mShmObj->offset,
                                              mShmObj->KeyHandleId,
                                              mShmObj->Guid_1,
                                              mShmObj->KeySz_1,
                                              mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyUnwrapAes:
    {
        mShmObj->ErrorCode = mSvc->UnwrapKey(mShmObj->buffType.inOut_1.data(),
                                             mShmObj->buffType.inOutSz_1,
                                             mShmObj->Id_1,
                                             mShmObj->offset,
                                             mShmObj->KeyHandleId,
                                             mShmObj->RefKeyHandleId,
                                             mShmObj->Guid_1,
                                             mShmObj->KeySz_1,
                                             mShmObj->KeySz_2,
                                             mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::KeyWrapSetKey:
    {
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId);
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
