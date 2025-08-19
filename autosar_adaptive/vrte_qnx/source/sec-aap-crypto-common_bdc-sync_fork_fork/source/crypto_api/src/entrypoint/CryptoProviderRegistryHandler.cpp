/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "CryptoProviderRegistryHandler.hpp"
#include "util/SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{

core::Result<ipc::crypto_providers::CryptoProviderId>
CryptoProviderRegistryHandler::GetProviderId(core::StringView iSpecify) const noexcept
{
    ipc::CryptoDataType* obj{m_ComClient->GetTargetMem()};

    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }

    const core::Span<uint8_t> shmBuf{obj->buffType.inOut_1};
    auto copyRes = ara::crypto::util::safemem::Copy(shmBuf, iSpecify, iSpecify.size());
    if (!copyRes)
    {
        LOG_ERROR << "copy not done";
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(copyRes.Error());
    }
    obj->buffType.inOutSz_1 = iSpecify.size();

    ipc::IPCRequest req{ipc::ReqID::GetProviderId};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<ipc::crypto_providers::CryptoProviderId>::FromError(err);
    }

    const ipc::crypto_providers::CryptoProviderId provider{
        static_cast<ipc::crypto_providers::CryptoProviderId>(obj->u16_1)};

    return provider;
}

} // namespace crypto
} // namespace ara
