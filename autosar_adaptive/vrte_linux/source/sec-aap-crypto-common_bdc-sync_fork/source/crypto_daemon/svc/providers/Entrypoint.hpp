// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_DAEMON_SVC_PROVIDERS_ENTRYPOINT_HPP
#define CRYPTO_DAEMON_SVC_PROVIDERS_ENTRYPOINT_HPP

// clang-format off

#include "wolfcrypt_provider/Factory.hpp"

#include "dummy_lcp/Factory.hpp"

#include "dummy_cp/Factory.hpp"

// clang-format on

namespace svc
{
namespace crypto
{
namespace providers
{

inline const Factory* GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider)
{
    // clang-format off
    
    if (provider == ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        // clang-format on
        static const wolfcrypt_provider::Factory f;
        return &f;
    }
    
    if (provider == ara::crypto::ipc::crypto_providers::DUMMY_LCP)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        // clang-format on
        static const dummy_lcp::Factory f;
        return &f;
    }
    
    if (provider == ara::crypto::ipc::crypto_providers::DUMMY_CP)
    {
        // clang-format off
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        // clang-format on
        static const dummy_cp::Factory f;
        return &f;
    }
    
    // clang-format on

    return nullptr;
}

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
