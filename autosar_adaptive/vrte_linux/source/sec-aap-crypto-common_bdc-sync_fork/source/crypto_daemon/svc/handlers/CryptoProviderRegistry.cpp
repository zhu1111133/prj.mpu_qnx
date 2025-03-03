#include "CryptoProviderRegistry.hpp"

#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "config/ConfigFactory.hpp"
#include "entrypoint/CryptoProviderMappingInfoEncoder.hpp"

namespace svc
{
namespace crypto
{
namespace handlers
{
CryptoProviderRegistry::CryptoProviderRegistry(ara::crypto::ipc::CryptoDataType* shmObj):
    Handler{ara::crypto::ipc::crypto_providers::PROVIDER_NOT_DEFINED, shmObj}
{
}

ara::crypto::ipc::IPCReturnCode
CryptoProviderRegistry::handleClientRequest(const ara::crypto::ipc::IPCRequest req)
{
    CLOG_INFO("reqId=%s", ReqID_toString(req.reqId));

    mShmObj->ErrorCode = ara::crypto::CryptoErrc::kNoError;

    ara::crypto::ipc::IPCReturnCode result = ara::crypto::ipc::IPCReturnCode::NO_ERROR;

    if (req.reqId == ara::crypto::ipc::ReqID::GetProviders)
    {
        result = getProviders();
    }
    else
    {
        CLOG_ERROR("Unknown request operation: %s", ReqID_toString(req.reqId));
        result = ara::crypto::ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ;
    }

    return result;
}

ara::crypto::ipc::IPCReturnCode CryptoProviderRegistry::getProviders() const
{
    auto ispecToNameMapping = config::GetInstance().GetCryptoProviderConfigMapping();
    if (!ispecToNameMapping)
    {
        mShmObj->ErrorCode =
            static_cast<decltype(mShmObj->ErrorCode)>(ispecToNameMapping.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    // transform map<ispec, providerName> to map<ispec, providerID>
    ara::core::Map<ara::core::String, ara::crypto::ipc::crypto_providers::CryptoProviderId>
        ispecToIdMapping;
    for (const auto& it: *ispecToNameMapping)
    {
        CLOG_INFO("%s -> %s", it.first.c_str(), it.second.c_str());
        static_cast<void>(ispecToIdMapping.emplace(
            it.first,
            ara::crypto::ipc::crypto_providers::ServiceProviderFromString(it.second)));
    }

    const auto result = ara::crypto::cp_mapping_info::Encode(ispecToIdMapping);

    const ara::core::Span<uint8_t> buf{mShmObj->buffType.inOut_1};
    auto copyRes = ara::crypto::util::safemem::Copy(buf, result, result.size());
    if (!copyRes)
    {
        mShmObj->ErrorCode = static_cast<decltype(mShmObj->ErrorCode)>(copyRes.Error().Value());
        return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
    }

    mShmObj->buffType.inOutSz_1 = result.size();

    return ara::crypto::ipc::IPCReturnCode::NO_ERROR;
}

} // namespace handlers
} // namespace crypto
} // namespace svc
