/*
 * ConnectionFactory.hpp
 *
 *  Created on: Feb 9, 2021
 *      Author: silvi
 */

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
/**
 * Create a connection client that setup the client socket and shared memory
 */
Connection::Uptr
Connect(CtxID ctxId, crypto_providers::CryptoProviderId provider, CryptoAlgId algId = kAlgIdUndefined);

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_CONNECTIONFACTORY_HPP_ */
