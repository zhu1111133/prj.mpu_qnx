#ifndef CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_HELPERS_HPP_
#define CRYPTO_SERVICE_SVC_PROVIDERS_WOLFSSL_UTIL_HELPERS_HPP_

// keep this as first include
#include <wolfssl/options.h>

#include "CryptoLog.hpp"

#include <wolfssl/wolfcrypt/error-crypt.h>

#include <functional>

#define LOG_WC_ERROR(whichFunc, rc) \
    LOG_ERROR << whichFunc << "() returned:" << rc << "=" << wc_GetErrorString(rc)

#endif
