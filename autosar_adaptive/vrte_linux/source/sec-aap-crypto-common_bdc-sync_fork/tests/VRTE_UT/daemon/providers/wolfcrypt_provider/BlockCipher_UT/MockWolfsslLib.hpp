#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_BLOCKCIPHER_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_BLOCKCIPHER_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/aes.h>
#include <wolfssl/wolfcrypt/error-crypt.h>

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

    MOCK_METHOD(void, wc_AesEncryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(void, wc_AesDecryptDirect, (Aes * aes, byte* out, const byte* in));
    MOCK_METHOD(int,
                wc_AesSetKeyDirect,
                (Aes * aes, const byte* key, word32 len, const byte* iv, int dir));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
