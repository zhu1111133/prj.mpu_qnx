#ifndef CRYPTO_SERVICE_SDK_PROVIDERS_GLOBALS_HPP_
#define CRYPTO_SERVICE_SDK_PROVIDERS_GLOBALS_HPP_

#include <atomic>

#include "IpcCommonTypes.hpp"
#include "MutexProtected.hpp"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
class Globals
{
public:
    static Globals& Get();

    ara::crypto::Guid GeneratorUID();

    // get current version and increment it to the next value
    std::uint64_t NextVersion();
    // get current version
    std::uint64_t Version();
    // set current version
    void SetVersion(std::uint64_t version);
    // get providerId related to this implementation and configuration
    std::uint16_t GetMyProviderId();
    // set providerId after loading and verifying correct configuration
    void SetMyProviderId(const std::uint16_t providerId);

private:
    Globals();

    ara::crypto::Guid mGeneratorUid{};
    ara::crypto::MutexProtected<std::uint64_t> mVersion{0UL};
    std::uint16_t myProviderId;
};
} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
