/*
 * ConnectionFactory.cpp
 *
 *  Created on: Feb 9, 2021
 *      Author: silvi
 */

#include "ConnectionFactory.hpp"

#ifdef USE_ARACOM
    #include "ara_com/ConnectionClientAraCom.hpp"
#else
    #ifdef QNX
        #include "uds_shm/qnx/ConnectionClient.hpp"
        #include "uds_shm/qnx/SyscallerImpl.hpp"
    #else
        #include "uds_shm/linux/ConnectionClient.hpp"
        #include "uds_shm/linux/SyscallerImpl.hpp"
    #endif
#endif

namespace ara
{
namespace crypto
{
namespace ipc
{

Connection::Uptr
Connect(CtxID ctxId,
        crypto_providers::CryptoProviderId provider = crypto_providers::PROVIDER_NOT_DEFINED,
        CryptoAlgId algId)
{
    // until we finalise factory logic
#ifdef USE_ARACOM
    auto c = std::make_unique<ConnectionClientAraCom>(ctxId, provider);
#else
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static udsshm::SyscallerImpl sys;
    auto c = std::make_unique<udsshm::ConnectionClient>(sys, ctxId, provider, algId);
#endif
    if (!c->Init())
    {
        return nullptr;
    }
    if (c->GetTargetMem() == nullptr)
    {
        return nullptr;
    }
    return Connection::Uptr{std::move(c)};
}

} // namespace ipc
} // namespace crypto
} // namespace ara
