#ifndef DAEMON_MOCKS_PROVIDERS_WOLFSSL_HASHFUNC_UT_MOCKWOLFSSLLIB_HPP
#define DAEMON_MOCKS_PROVIDERS_WOLFSSL_HASHFUNC_UT_MOCKWOLFSSLLIB_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/wolfcrypt/hash.h>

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

    MOCK_METHOD(int, wc_HashInit, (wc_HashAlg*, wc_HashType), ());
    MOCK_METHOD(int, wc_HashUpdate, (wc_HashAlg*, wc_HashType, const byte*, word32), ());
    MOCK_METHOD(int, wc_HashGetDigestSize, (wc_HashType), ());
    MOCK_METHOD(int, wc_HashFinal, (wc_HashAlg*, wc_HashType, byte*), ());
    MOCK_METHOD(int, wc_HashFree, (wc_HashAlg*, wc_HashType), ());
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
