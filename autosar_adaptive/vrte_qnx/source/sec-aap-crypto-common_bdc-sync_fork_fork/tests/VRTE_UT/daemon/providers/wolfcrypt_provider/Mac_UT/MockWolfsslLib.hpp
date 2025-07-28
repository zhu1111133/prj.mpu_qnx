#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_MAC_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_MAC_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/cmac.h>
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hmac.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockWolfsslLib
{
public:
    static MockWolfsslLib* mPtr;

    MockWolfsslLib();
    virtual ~MockWolfsslLib();

    MOCK_METHOD(const char*, wc_GetErrorString, (int error));

    MOCK_METHOD(int, wc_CmacUpdate, (Cmac * cmac, const byte* in, word32 inSz));
    MOCK_METHOD(int, wc_CmacFinal, (Cmac * cmac, byte* out, word32* outSz));
    MOCK_METHOD(int,
                wc_InitCmac,
                (Cmac * cmac, const byte* key, word32 keySz, int type, void* unused));

    MOCK_METHOD(int,
                wc_GmacUpdate,
                (Gmac * gmac,
                 const byte* iv,
                 word32 ivSz,
                 const byte* authIn,
                 word32 authInSz,
                 byte* authTag,
                 word32 authTagSz));
    MOCK_METHOD(int, wc_GmacSetKey, (Gmac * gmac, const byte* key, word32 len));

    MOCK_METHOD(int, wc_HmacSetKey, (Hmac * hmac, int type, const byte* key, word32 keySz));
    MOCK_METHOD(int, wc_HmacUpdate, (Hmac * hmac, const byte* in, word32 sz));
    MOCK_METHOD(int, wc_HmacFinal, (Hmac * hmac, byte* out));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
