// GENERATED FILE, DO NOT EDIT!

#ifndef CRYPTO_DAEMON_SVC_PROVIDERS_ENTRYPOINT_HPP
#define CRYPTO_DAEMON_SVC_PROVIDERS_ENTRYPOINT_HPP

// clang-format off
{{range .Providers}}
#include "{{.Namespace}}/Factory.hpp"
{{end}}
// clang-format on

namespace svc
{
namespace crypto
{
namespace providers
{

/// Get the svc::crypto::providers::Factory for the given crypto provider ID
/// @param provider ID of the crypto crovider
/// @returns pointer to Factory object or nullptr on error
inline const Factory* GetFactory(ara::crypto::ipc::crypto_providers::CryptoProviderId provider)
{
    // clang-format off
    {{range .Providers}}
    if (provider == ara::crypto::ipc::crypto_providers::{{.Name}})
    {
        // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
        static const {{.Namespace}}::Factory f{};
        return &f;
    }
    {{end}}
    // clang-format on

    return nullptr;
}

} // namespace providers
} // namespace crypto
} // namespace svc

#endif
