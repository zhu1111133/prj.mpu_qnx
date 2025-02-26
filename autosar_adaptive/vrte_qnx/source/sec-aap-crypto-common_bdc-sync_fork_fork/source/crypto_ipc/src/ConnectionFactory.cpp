/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "uds_shm/AclImpl.hpp"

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

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
core::Result<Connection::Uptr>
Connect(CtxID ctxId,
        crypto_providers::CryptoProviderId provider = crypto_providers::PROVIDER_NOT_DEFINED,
        CryptoAlgId algId,
        uint32_t timeout)
{
    // until we finalise factory logic
#ifdef USE_ARACOM
    auto c = std::make_unique<ConnectionClientAraCom>(ctxId, provider);
#else
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static udsshm::SyscallerImpl sys{};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static udsshm::AclImpl acl{};

    auto c = std::make_unique<udsshm::ConnectionClient>(sys, acl, ctxId, provider, algId, timeout);
    if (!c)
    {
        // coverity[autosar_cpp14_m0_1_2_violation] can be null
        // coverity[autosar_cpp14_m0_1_9_violation] can be null
        return core::Result<Connection::Uptr>::FromError(CryptoErrc::kBusyResource);
    }
#endif

    const auto initRes = c->Init();
    if (!initRes)
    {
        return core::Result<Connection::Uptr>::FromError(initRes.Error());
    }
    if (c->GetTargetMem() == nullptr)
    {
        LOG_ERROR << "SHM is null";
        return core::Result<Connection::Uptr>::FromError(CryptoErrc::kResourceFault);
    }
    return Connection::Uptr{std::move(c)};
}

} // namespace ipc
} // namespace crypto
} // namespace ara
