/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "CryptoProviderRegistry.hpp"
#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "config/ConfigFactory.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
CryptoProviderRegistry::CryptoProviderRegistry(ara::crypto::ipc::CryptoDataType* shmObj,
                                               uid_t peerUid):
    Handler{ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED, shmObj},
    mPeerUid{peerUid}
{
}

ara::crypto::ipc::IPCReturnCode
CryptoProviderRegistry::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    ara::crypto::ipc::IPCReturnCode result{ara::crypto::ipc::IPCReturnCode::NO_ERROR};

    if (req.reqId == ara::crypto::ipc::ReqID::GetProviderId)
    {
        size_t iSpecSize{std::min(mShmObj->buffType.inOutSz_1, sizeof(mShmObj->buffType.inOut_1))};

        // clang-format off
        // RULECHECKER_comment(5, 1, check_reinterpret_cast_extended, "This is necessary because data is located in the IPC memory. This is safe, because the structure used in IPC to share data between daemon and library side is CryptoDataType, contains the data which is uint8_t* casted to char*.",  false)
        // clang-format on
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto iSpec = ara::core::InstanceSpecifier(
            ara::core::StringView(reinterpret_cast<const char*>(mShmObj->buffType.inOut_1.data()),
                                  iSpecSize));

        LOG_INFO << "iSpec:" << iSpec.ToString();
        result = getCryptoProviderId(iSpec);
    }
    else
    {
        LOG_ERROR << "Unknown request operation:" << ReqID_toString(req.reqId);
        result = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
    }

    return result;
}
ara::crypto::ipc::IPCReturnCode
CryptoProviderRegistry::getCryptoProviderId(const ara::core::InstanceSpecifier& iSpecify) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto providerId = config::GetInstance().GetCryptoProviderId(iSpecify, mPeerUid);

    if (!providerId)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(providerId.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }
    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;
    mShmObj->u16_1 = providerId.Value();
    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
