/*
 * ListenerFactory.hpp
 *
 *  Created on: Feb 10, 2021
 *      Author: silvi
 */

#ifndef AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENERFACTORY_HPP_
#define AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENERFACTORY_HPP_

#include "Listener.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
/**
 *  Setup shared memory, creates server socket and start to listen to incoming requests from clients
 */
Listener::Uptr Listen(ListenerType type = ListenerType::E_UDS_SHM);

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif /* AUBIST_CRYPTOAPI_LIBS_SRC_CRYPTO_IPC_INC_LISTENERFACTORY_HPP_ */
