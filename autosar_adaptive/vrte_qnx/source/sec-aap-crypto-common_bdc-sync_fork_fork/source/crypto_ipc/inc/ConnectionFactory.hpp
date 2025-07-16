/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTIONFACTORY_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTIONFACTORY_HPP_

#include "Connection.hpp"
#include "ara/crypto/common/base_id_types.h"

namespace ara
{
namespace crypto
{
namespace ipc
{

/// Create a connection client that sets up the client socket and shared memory
/// @param ctxId context identifier
/// @param provider crypto provider identifier
/// @param algId algorithm identifier
/// @param timeout communication timeout(milliseconds)
core::Result<Connection::Uptr> Connect(CtxID ctxId,
                                       crypto_providers::CryptoProviderId provider,
                                       CryptoAlgId algId = kAlgIdUndefined,
                                       uint32_t timeout = kDefaultTimeout);

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTIONFACTORY_HPP_ */
