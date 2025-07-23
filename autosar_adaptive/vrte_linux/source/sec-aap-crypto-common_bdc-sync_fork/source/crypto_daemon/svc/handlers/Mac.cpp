#include "Mac.hpp"

#include "AlgId.hpp"
#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
Mac::Mac(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
         ara::crypto::ipc::CryptoDataType* shmObj,
         providers::Mac::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode Mac::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::GmacSetKey:
    {
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        // hardcoded algId for now, should come from API
        const auto algId = ara::crypto::CtxAlgId::GMAC_AES_128;
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId, algId, transform);
        break;
    }
    case ara::crypto::ipc::ReqID::CmacSetKey:
    {
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        const auto algId = ara::crypto::CtxAlgId::CMAC_AES_128;
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId, algId, transform);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacSetIV:
    {
        mShmObj->ErrorCode =
            mSvc->Start(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacSecretSeedSetIV:
    {
        mShmObj->ErrorCode = mSvc->Start(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacUpdate:
    case ara::crypto::ipc::ReqID::CmacUpdate:
    {
        mShmObj->ErrorCode =
            mSvc->Update(mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1);
        break;
    }
    case ara::crypto::ipc::ReqID::CmacUpdateMaterial:
    case ara::crypto::ipc::ReqID::GmacUpdateMaterial:
    {
        mShmObj->ErrorCode = mSvc->Update(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacDigest:
    case ara::crypto::ipc::ReqID::CmacDigest:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode =
            mSvc->GetDigest(mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::CmacFinish:
    {
        mShmObj->ErrorCode = mSvc->Finish(false,
                                          mShmObj->KeyHandleId,
                                          mShmObj->KeySz_1,
                                          mShmObj->Guid_1,
                                          mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacGetSignature:
    case ara::crypto::ipc::ReqID::CmacFinishGetSignature:
    {
        mShmObj->ErrorCode = mSvc->Finish(true,
                                          mShmObj->KeyHandleId,
                                          mShmObj->KeySz_1,
                                          mShmObj->Guid_1,
                                          mShmObj->algId);
        break;
    }
    case ara::crypto::ipc::ReqID::GmacCompare:
    case ara::crypto::ipc::ReqID::CmacCompare:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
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
