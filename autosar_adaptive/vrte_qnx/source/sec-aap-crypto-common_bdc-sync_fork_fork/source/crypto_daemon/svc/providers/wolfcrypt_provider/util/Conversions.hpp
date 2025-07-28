#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_CONVERSIONS_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_CONVERSIONS_HPP_

// For WolfSSL headers keep <option.h> as first include
#include <wolfssl/options.h>

#include <cstddef>
#include <cstdint>

#include "wolfssl/wolfcrypt/hash.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
namespace util
{

wc_HashType GetHashType(std::uint64_t algId);
int GetMaskGeneration(std::uint64_t algId);

} // namespace util
} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
