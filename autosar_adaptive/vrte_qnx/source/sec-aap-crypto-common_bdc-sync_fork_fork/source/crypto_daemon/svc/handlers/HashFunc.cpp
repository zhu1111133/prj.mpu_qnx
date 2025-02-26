/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    ara::crypto::ipc::IPCReturnCode err{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    switch (req.reqId)
    {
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
    case ara::crypto::ipc::ReqID::Update:
    {
        mShmObj->ErrorCode =
            mSvc->Update({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1});
        break;
    }
    case ara::crypto::ipc::ReqID::UpdateWithRestrictedObj:
    {
        mShmObj->ErrorCode = mSvc->Update(mShmObj->KeyHandleId);
        break;
    }
    case ara::crypto::ipc::ReqID::Finish:
    {
        mShmObj->ErrorCode = mSvc->Finish();
        break;
    }
    case ara::crypto::ipc::ReqID::GetDigest:
    {
        mShmObj->buffType.inOutSz_2 = mShmObj->buffType.inOut_2.size();
        mShmObj->ErrorCode =
            mSvc->GetDigest(mShmObj->buffType.inOut_2.data(), mShmObj->buffType.inOutSz_2);
        break;
    }
    case ara::crypto::ipc::ReqID::Compare:
    {
        mShmObj->ErrorCode =
            mSvc->Compare({mShmObj->buffType.inOut_1.data(), mShmObj->buffType.inOutSz_1},
                          mShmObj->KeySz_1,
                          mShmObj->flag_1);
        break;
    }
    case ara::crypto::ipc::ReqID::ProcessSingleShot:
    {
        const auto dataIn = ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_1.data(),
                                                           mShmObj->buffType.inOutSz_1};
        const auto truncationLength = mShmObj->KeySz_1;
        const auto dataOut = ara::crypto::ReadWriteMemRegion{mShmObj->buffType.inOut_3};

        ara::core::Optional<ara::crypto::ReadOnlyMemRegion> iv{};
        if (mShmObj->flag_1)
        {
            iv = ara::crypto::ReadOnlyMemRegion{mShmObj->buffType.inOut_2.data(),
                                                mShmObj->buffType.inOutSz_2};
        }

        auto result = mSvc->Hash(dataIn, truncationLength, dataOut, iv);
        if (!result)
        {
            mShmObj->ErrorCode = static_cast<ara::crypto::CryptoErrc>(result.Error().Value());
            break;
        }

        mShmObj->buffType.inOutSz_3 = *result;
    }
    break;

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
