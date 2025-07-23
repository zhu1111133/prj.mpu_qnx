#ifndef DAEMON_MOCKS_MOCKWOLFSSLCERTCALLS_HPP
#define DAEMON_MOCKS_MOCKWOLFSSLCERTCALLS_HPP

// keep this the first include
#include <wolfssl/options.h>

#include <gmock/gmock.h>

#include <wolfssl/ssl.h>
#include <wolfssl/wolfcrypt/rsa.h>
#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/asn.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockWolfsslCertCalls
{
public:
    static MockWolfsslCertCalls* mPtr;

    MockWolfsslCertCalls();
    virtual ~MockWolfsslCertCalls();

    MOCK_METHOD(WOLFSSL_CERT_MANAGER*, wolfSSL_CertManagerNew, ());
    MOCK_METHOD(void, wolfSSL_CertManagerFree, (WOLFSSL_CERT_MANAGER*));
    MOCK_METHOD(int, wolfSSL_CertManagerLoadCABuffer, (WOLFSSL_CERT_MANAGER*,
                                  const unsigned char* in, long sz, int format));
    MOCK_METHOD(int, wolfSSL_CertManagerVerifyBuffer, (WOLFSSL_CERT_MANAGER* cm,
                                const unsigned char* buff, long sz, int format));
    MOCK_METHOD(int, wc_CertPemToDer, (const unsigned char*, int,
                                    unsigned char*, int, int));
    MOCK_METHOD(int, wc_DerToPem, (const byte*, word32,
                                   byte*, word32, int));
    MOCK_METHOD(void, InitDecodedCert, (DecodedCert*, const byte*, word32, void*));
    MOCK_METHOD(void, FreeDecodedCert, (DecodedCert*));
    MOCK_METHOD(int, ParseCert, (DecodedCert*, int type, int verify, void* cm));
    MOCK_METHOD(int, wc_GetDateInfo, (const byte* certDate, int certDateSz, const byte** date, byte* format, int* length));
    MOCK_METHOD(int, wc_GetDateAsCalendarTime, (const byte* date, int length,byte format, struct tm* time));
    MOCK_METHOD(int, wc_SetUnknownExtCallback, (DecodedCert* cert, wc_UnknownExtCallback cb));
    MOCK_METHOD(int, wc_SetTimeCb, (wc_time_cb f));
    MOCK_METHOD(void, wolfSSL_CertManagerSetVerify, (WOLFSSL_CERT_MANAGER* cm, VerifyCallback vc));

};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
