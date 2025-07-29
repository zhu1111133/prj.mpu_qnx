#include "HashFunc.hpp"

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
HashFunc::HashFunc(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                   ara::crypto::ipc::CryptoDataType* shmObj,
                   providers::HashFunc::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
HashFunc::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::HashInit:
    {
        mShmObj->ErrorCode = mSvc->Start(mShmObj->algId,
                                         mShmObj->buffType.inOut_1.data(),
                                         mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::HashInitWithSeed:
    {
        mShmObj->ErrorCode = mSvc->Start(mShmObj->algId, mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::HashUpdate:
    {
        mShmObj->ErrorCode =
            mSvc->Update(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::HashUpdateWithKey:
    {
        mShmObj->ErrorCode = mSvc->Update(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::HashFinish:
    {
        mShmObj->ErrorCode = mSvc->Finish();
        break;
    }
    case ara::crypto::ipc::ReqID::HashDigest:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode =
            mSvc->GetDigest(&mShmObj->buffType.inOut_2[0U], mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::HashCompare:
    {
        mShmObj->ErrorCode = mSvc->Compare(mShmObj->buffType.inOut_1.data(),
                                           mShmObj->buffType.inOutSz_1,
                                           mShmObj->flag_1);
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
