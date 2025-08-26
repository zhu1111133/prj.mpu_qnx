/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "ConnectionFactory.hpp"

#include "MockConnection.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{

core::Result<Connection::Uptr> Connect(CtxID ctxId,
                                       crypto_providers::CryptoProviderId provider,
                                       CryptoAlgId algId,
                                       uint32_t timeout)
{
    if (provider == crypto_providers::PROVIDER_END)
    {
        return core::Result<Connection::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }
    return {std::make_unique<ut::MockConnection>()};
}

} // namespace ipc
} // namespace crypto
} // namespace ara
