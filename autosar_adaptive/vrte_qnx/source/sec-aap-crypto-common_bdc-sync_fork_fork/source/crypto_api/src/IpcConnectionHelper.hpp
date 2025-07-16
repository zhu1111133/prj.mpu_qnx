/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_IPCCONNECTIONHELPER_HPP
#define CRYPTO_API_INC_IPCCONNECTIONHELPER_HPP

#include "Connection.hpp"

namespace ara
{
namespace crypto
{

/// Create a ipc::Connection
/// @param ctxId context identifier
/// @param provider crypto provider identifier
/// @param algId algorithm identifier
/// @param timeout communication timeout(milliseconds)
core::Result<ipc::Connection::Uptr> NewIpcConnection(
    ipc::CtxID ctxId,
    ipc::crypto_providers::CryptoProviderId provider = ipc::crypto_providers::PROVIDER_NOT_DEFINED,
    CryptoAlgId algId = kAlgIdUndefined,
    uint32_t timeout = ipc::kDefaultTimeout);

} // namespace crypto
} // namespace ara

#endif
