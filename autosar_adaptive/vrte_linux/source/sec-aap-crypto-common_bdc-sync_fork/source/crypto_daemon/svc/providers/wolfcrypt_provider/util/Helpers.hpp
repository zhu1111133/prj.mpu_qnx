#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_HELPERS_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_HELPERS_HPP_

// keep this as first include
#include <wolfssl/options.h>

#include "CryptoLog.hpp"

#include <wolfssl/wolfcrypt/error-crypt.h>

#include <functional>

#define LOG_WC_ERROR(whichFunc, rc) \
    CLOG_ERROR("%s() returned: %d = %s", whichFunc, rc, wc_GetErrorString(rc))

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
template<typename T>
class DeferCleanup final
{
public:
    DeferCleanup(const std::function<void(T)>& f, T arg): f_{f}, arg_{arg}
    {
    }

    DeferCleanup(const DeferCleanup&) = default;
    DeferCleanup& operator=(const DeferCleanup&) = default;
    DeferCleanup(DeferCleanup&&) = default;
    DeferCleanup& operator=(DeferCleanup&&) = default;

    ~DeferCleanup()
    {
        f_(arg_);
    }

private:
    std::function<void(T)> f_{};
    T arg_{};
};

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc

#endif
