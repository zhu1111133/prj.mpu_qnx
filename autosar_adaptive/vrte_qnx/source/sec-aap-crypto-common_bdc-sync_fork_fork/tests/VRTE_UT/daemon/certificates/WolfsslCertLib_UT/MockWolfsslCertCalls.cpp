#include "MockWolfsslCertcalls.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
MockWolfsslCertCalls::MockWolfsslCertCalls()
{
    mPtr = this;
    // ON_CALL(*this, wc_GetErrorString).WillByDefault(Return("defaultError"));
}

MockWolfsslCertCalls::~MockWolfsslCertCalls()
{
    mPtr = nullptr;
}
MockWolfsslCertCalls* MockWolfsslCertCalls::mPtr = nullptr;

extern "C"
{
    WOLFSSL_CERT_MANAGER* wolfSSL_CertManagerNew()
    {
        return MockWolfsslCertCalls::mPtr->wolfSSL_CertManagerNew();
    }

    void wolfSSL_CertManagerFree(WOLFSSL_CERT_MANAGER* x)
    {
        return MockWolfsslCertCalls::mPtr->wolfSSL_CertManagerFree(x);
    }

    int wolfSSL_CertManagerLoadCABuffer(WOLFSSL_CERT_MANAGER* x,
                                        const unsigned char* in,
                                        long sz,
                                        int format)
    {
        return MockWolfsslCertCalls::mPtr->wolfSSL_CertManagerLoadCABuffer(x, in, sz, format);
    }

    int wolfSSL_CertManagerVerifyBuffer(WOLFSSL_CERT_MANAGER* cm,
                                        const unsigned char* buff,
                                        long sz,
                                        int format)
    {
        return MockWolfsslCertCalls::mPtr->wolfSSL_CertManagerVerifyBuffer(cm, buff, sz, format);
    }

    int ParseCert(DecodedCert* x, int type, int verify, void* cm)
    {
        return MockWolfsslCertCalls::mPtr->ParseCert(x, type, verify, cm);
    }

    void FreeDecodedCert(DecodedCert* x)
    {
        return MockWolfsslCertCalls::mPtr->FreeDecodedCert(x);
    }

    void InitDecodedCert(DecodedCert* x, const byte* y, word32 z, void* a)
    {
        return MockWolfsslCertCalls::mPtr->InitDecodedCert(x, y, z, a);
    }

    int wc_CertPemToDer(const unsigned char* x, int y, unsigned char* z, int a, int b)
    {
        return MockWolfsslCertCalls::mPtr->wc_CertPemToDer(x, y, z, a, b);
    }

    int wc_DerToPem(const byte* x, word32 y, byte* z, word32 a, int b)
    {
        return MockWolfsslCertCalls::mPtr->wc_DerToPem(x, y, z, a, b);
    }


    int wc_GetDateInfo(const byte* certDate,
                       int certDateSz,
                       const byte** date,
                       byte* format,
                       int* length)
    {
        return MockWolfsslCertCalls::mPtr->wc_GetDateInfo(certDate,
                                                          certDateSz,
                                                          date,
                                                          format,
                                                          length);
    }

    int wc_GetDateAsCalendarTime(const byte* date, int length, byte format, struct tm* time)
    {
        return MockWolfsslCertCalls::mPtr->wc_GetDateAsCalendarTime(date, length, format, time);
    }

    int wc_SetUnknownExtCallback(DecodedCert* cert, wc_UnknownExtCallback cb)
    {
        return MockWolfsslCertCalls::mPtr->wc_SetUnknownExtCallback(cert, cb);
    }

    int wc_SetTimeCb(wc_time_cb f)
    {
        return MockWolfsslCertCalls::mPtr->wc_SetTimeCb(f);
    }

    void wolfSSL_CertManagerSetVerify(WOLFSSL_CERT_MANAGER* cm, VerifyCallback vc)
    {
         return MockWolfsslCertCalls::mPtr->wolfSSL_CertManagerSetVerify(cm, vc);
    }
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
