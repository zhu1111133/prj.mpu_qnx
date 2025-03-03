/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "StreamCipher.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace handlers
{
StreamCipher::StreamCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                           ara::crypto::ipc::CryptoDataType* shmObj,
                           providers::StreamCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
StreamCipher::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode =
        static_cast<decltype(mShmObj->ErrorCode)>(ara::crypto::CryptoErrc::kNoError);
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::Seek:
    {
        mShmObj->ErrorCode = mSvc->Seek(mShmObj->i64_1, mShmObj->flag_1);
        break;
    }
    case ara::crypto::ipc::ReqID::ProcessBlocks:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode =
            mSvc->ProcessBlocks({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2});
        break;
    }

    case ara::crypto::ipc::ReqID::Finish:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        mShmObj->ErrorCode =
            mSvc->FinishBlock({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                              {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2});
        break;
    }
    case ara::crypto::ipc::ReqID::SetKey:
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto transform = static_cast<ara::crypto::CryptoTransform>(mShmObj->offset);
        mShmObj->ErrorCode = mSvc->SetKey(mShmObj->KeyHandleId, transform);
        break;
    }
    case ara::crypto::ipc::ReqID::Start:
    {
        mShmObj->ErrorCode =
            mSvc->Start({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1});
        break;
    }
    case ara::crypto::ipc::ReqID::StartWithSeed:
    {
        mShmObj->ErrorCode = mSvc->Start(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::ProcessSingleShot:
    {
        ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv{};
        if (mShmObj->flag_1)
        {
            iv = ara::core::Optional<ara::crypto::ReadOnlyMemRegion>(
                ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_2.data(),
                                               mShmObj->buffType.inOutSz_2});
        }
        mShmObj->ErrorCode =
            mSvc->ProcessSingleShot({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                                    iv);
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
