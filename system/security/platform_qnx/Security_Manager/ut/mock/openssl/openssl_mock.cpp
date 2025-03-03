#include "openssl/openssl_mock.h"

void EVP_MD_CTX_free(EVP_MD_CTX *ctx) { ; }
const EVP_MD *EVP_sha256(void) { return &mock_evp_md; }
const EVP_MD *EVP_sha512(void) { return &mock_evp_md; }
// Mock functions
EVP_MD_CTX *EVP_MD_CTX_new(void) {
    return OpenSSLMock::getInstance()->EVP_MD_CTX_new();
}

int EVP_MD_size(const EVP_MD *md) { return 32; }

int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type, ENGINE *impl) {
    return OpenSSLMock::getInstance()->EVP_DigestInit_ex(ctx, type, impl);
}

int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *d, size_t cnt) {
    return OpenSSLMock::getInstance()->EVP_DigestUpdate(ctx, d, cnt);
}

int EVP_DigestFinal_ex(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *s) {
    return OpenSSLMock::getInstance()->EVP_DigestFinal_ex(ctx, md, s);
}