#pragma once

#include <gmock/gmock.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EVP_MD_ST {
} EVP_MD;
typedef struct EVP_MD_CTX_ST {
} EVP_MD_CTX;
typedef int ENGINE;

void EVP_MD_CTX_free(EVP_MD_CTX *ctx);
EVP_MD_CTX *EVP_MD_CTX_new(void);
int EVP_MD_size(const EVP_MD *md);
int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type, ENGINE *impl);
int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *d, size_t cnt);
int EVP_DigestFinal_ex(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *s);
const EVP_MD *EVP_sha256(void);
const EVP_MD *EVP_sha512(void);
#ifdef __cplusplus
}
#endif

class BaseOpenSSLMock {
 public:
    ~BaseOpenSSLMock() = default;
    virtual int EVP_MD_size(const EVP_MD *md) = 0;
    virtual int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type,
                                  ENGINE *impl) = 0;
    virtual EVP_MD_CTX *EVP_MD_CTX_new(void) = 0;
    virtual int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *d,
                                 size_t cnt) = 0;
    virtual int EVP_DigestFinal_ex(EVP_MD_CTX *ctx, unsigned char *md,
                                   unsigned int *s) = 0;
};

class OpenSSLMock : public BaseOpenSSLMock {
 public:
    OpenSSLMock() = default;
    ~OpenSSLMock() = default;
    MOCK_METHOD(int, EVP_MD_size, (const EVP_MD *md));
    MOCK_METHOD(int, EVP_DigestInit_ex,
                (EVP_MD_CTX * ctx, const EVP_MD *type, ENGINE *impl));
    MOCK_METHOD(EVP_MD_CTX *, EVP_MD_CTX_new, ());
    MOCK_METHOD(int, EVP_DigestUpdate,
                (EVP_MD_CTX * ctx, const void *d, size_t cnt));
    MOCK_METHOD(int, EVP_DigestFinal_ex,
                (EVP_MD_CTX * ctx, unsigned char *md, unsigned int *s));

    static OpenSSLMock *getInstance() {
        static OpenSSLMock openssl_mock_obj;
        return &openssl_mock_obj;
    }
};

static EVP_MD mock_evp_md;