#ifndef CRYPTO_API_INC_IPCCONNECTIONHELPER_HPP
#define CRYPTO_API_INC_IPCCONNECTIONHELPER_HPP

#include "Connection.hpp"

namespace ara
{
namespace crypto
{
ipc::Connection::Uptr NewIpcConnection(
    ipc::CtxID ctxId,
    ipc::crypto_providers::CryptoProviderId provider = ipc::crypto_providers::PROVIDER_NOT_DEFINED,
    CryptoAlgId algId = kAlgIdUndefined);

} // namespace crypto
} // namespace ara

#endif
