/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "AuthCipher.hpp"
#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
AuthCipher::AuthCipher(ara::crypto::ipc::crypto_providers::CryptoProviderId serviceProvider,
                       ara::crypto::ipc::CryptoDataType* shmObj,
                       providers::AuthCipher::Uptr&& svc):
    Handler{serviceProvider, shmObj},
    mSvc{std::move(svc)}
{
}

ara::crypto::ipc::IPCReturnCode
AuthCipher::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
    case ara::crypto::ipc::ReqID::Compare:
    {
        mShmObj->ErrorCode =
            mSvc->CompareTag({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                             mShmObj->KeySz_1,
                             mShmObj->flag_1);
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
    case ara::crypto::ipc::ReqID::Encrypt:
    {
        mShmObj->ErrorCode =
            mSvc->Encrypt({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                          {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOut_2.size()});
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        break;
    }
    case ara::crypto::ipc::ReqID::Decrypt:
    {
        std::vector<std::uint8_t> authTag{};
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic - PWI #62176
#if 0
        authTag.assign(mShmObj->buffType.inOut_2.data(),
                       mShmObj->buffType.inOut_2.data() + mShmObj->buffType.inOutSz_2);
#else
        //SEM: Changed to insert() to avoid compiler warning w.r.t. argument 1 is null for ::__builtin_memmove
        authTag.insert(authTag.end(),
                       mShmObj->buffType.inOut_2.data(),
                       mShmObj->buffType.inOut_2.data() + mShmObj->buffType.inOutSz_2);
#endif
        // clang-format on

        mShmObj->ErrorCode =
            mSvc->Decrypt({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                          authTag,
                          {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOut_2.size()});
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOutSz_1;
        break;
    }
    case ara::crypto::ipc::ReqID::Update:
    {
        mShmObj->ErrorCode = mSvc->UpdateAssociatedData(
            {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1});
        break;
    }
    case ara::crypto::ipc::ReqID::UpdateWithRestrictedObj:
    {
        mShmObj->ErrorCode = mSvc->UpdateAssociatedData(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::GetDigest:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode =
            mSvc->GetDigest(mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::ProcessSingleShotDec:
    {
        mShmObj->ErrorCode = mSvc->SingleShotDecrypt(
            {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2},
            {mShmObj->buffType.inOut_3.data(), mShmObj->buffType.inOutSz_3},
            {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
            {mShmObj->buffType.inOut_4.data(), mShmObj->buffType.inOutSz_4});
        break;
    }
    case ara::crypto::ipc::ReqID::ProcessSingleShotEnc:
    {
        mShmObj->ErrorCode = mSvc->SingleShotEncrypt(
            {mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2},
            {mShmObj->buffType.inOut_3.data(), mShmObj->buffType.inOutSz_3},
            {mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
            {mShmObj->buffType.inOut_4.data(), mShmObj->buffType.inOutSz_4});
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
