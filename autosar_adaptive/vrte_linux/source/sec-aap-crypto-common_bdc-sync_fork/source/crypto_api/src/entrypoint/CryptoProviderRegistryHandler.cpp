#include "CryptoProviderRegistryHandler.hpp"

namespace ara
{
namespace crypto
{

CryptoProviderRegistryHandler::CryptoProviderRegistryHandler(ipc::Connection::Uptr&& conn) noexcept:
    CryptoHandlerCommon(std::move(conn))
{
}

core::Result<core::String> CryptoProviderRegistryHandler::GetProviders() const noexcept
{
    ipc::IPCRequest req{ipc::ReqID::GetProviders};
    const auto err = send(req);
    if (err != CryptoErrc::kNoError)
    {
        return core::Result<core::String>::FromError(err);
    }

    core::String result;
    static_cast<void>(
        result.assign(mObj->buffType.inOut_1.data(), mObj->buffType.inOut_1.data() + mObj->buffType.inOutSz_1));

    return result;
}

} // namespace crypto
} // namespace ara
