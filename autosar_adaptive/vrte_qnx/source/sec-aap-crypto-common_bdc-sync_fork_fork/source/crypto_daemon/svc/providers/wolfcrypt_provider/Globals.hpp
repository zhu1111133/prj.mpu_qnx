/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_GLOBALS_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_GLOBALS_HPP_

#include "IpcCommonTypes.hpp"
#include "MutexProtected.hpp"
#include "guid.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
class Globals
{
public:
    static Globals& Get();

    ara::crypto::CryptoObjectUid NextCOUID();

    ara::crypto::Guid GeneratorUID() const;

    // get current version and increment it to the next value
    std::uint64_t NextVersion();

    // get current version
    std::uint64_t Version() const;

    // set current version
    void SetVersion(std::uint64_t version);

private:
    Globals();

    ara::crypto::Guid mGeneratorUid{};

    ara::crypto::MutexProtected<std::uint64_t> mVersion{0UL};
};
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
