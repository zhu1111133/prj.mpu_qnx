#include "openssl/openssl_mock.h"

void EVP_MD_CTX_free(EVP_MD_CTX *ctx) { ; }
const EVP_MD *EVP_sha256(void) { return &mock_evp_md; }
const EVP_MD *EVP_sha512(void) { return &mock_evp_md; }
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
const char *engine_hsm_id = "hsm_engine";

void EVP_cleanup() { ; }
void ERR_load_crypto_strings() { ; }
void OpenSSL_add_all_algorithms() { ; }
void EVP_PKEY_CTX_free(EVP_PKEY_CTX *ctx) { ; }
void ERR_print_errors_fp(FILE *fp) { ; }
void ENGINE_load_dynamic() { ; }
int ENGINE_finish(ENGINE *e) { return 1; }

void EVP_PKEY_free(EVP_PKEY *pkey) { ; }
const EVP_CIPHER *EVP_aes_128_cbc(void) { return nullptr; }
void ERR_free_strings() { ; }

// Mock functions
ENGINE *ENGINE_by_id(const char *id) {
    return OpenSSLMock::getInstance()->ENGINE_by_id(id);
}

EVP_PKEY_CTX *EVP_PKEY_CTX_new_id(int id, ENGINE *e) {
    return OpenSSLMock::getInstance()->EVP_PKEY_CTX_new_id(id, e);
}

int EVP_PKEY_verify_init(EVP_PKEY_CTX *ctx) {
    return OpenSSLMock::getInstance()->EVP_PKEY_verify_init(ctx);
}

int ENGINE_init(ENGINE *e) {
    return OpenSSLMock::getInstance()->ENGINE_init(e);
}

int ENGINE_free(ENGINE *e) {
    // return OpenSSLMock::getInstance()->ENGINE_free(e);
    return 1;
}

int EVP_PKEY_keygen_init(EVP_PKEY_CTX *ctx) {
    return OpenSSLMock::getInstance()->EVP_PKEY_keygen_init(ctx);
}

int EVP_PKEY_verify(EVP_PKEY_CTX *ctx, const unsigned char *sig, size_t siglen,
                    const unsigned char *tbs, size_t tbslen) {
    return OpenSSLMock::getInstance()->EVP_PKEY_verify(ctx, sig, siglen, tbs,
                                                       tbslen);
}

int EVP_PKEY_CTX_set_signature_md(EVP_PKEY_CTX *pkey_ctx, const EVP_MD *md) {
    return OpenSSLMock::getInstance()->EVP_PKEY_CTX_set_signature_md(pkey_ctx,
                                                                     md);
}

int EVP_PKEY_CTX_ctrl(EVP_PKEY_CTX *ctx, int keytype, int optype, int cmd,
                      int p1, void *p2) {
    return OpenSSLMock::getInstance()->EVP_PKEY_CTX_ctrl(ctx, keytype, optype,
                                                         cmd, p1, p2);
}
int EVP_PKEY_keygen(EVP_PKEY_CTX *ctx, EVP_PKEY **ppkey) {
    return OpenSSLMock::getInstance()->EVP_PKEY_keygen(ctx, ppkey);
}
EVP_PKEY *ENGINE_load_public_key(ENGINE *e, const char *key_id,
                                 UI_METHOD *ui_method, void *callback_data) {
    return OpenSSLMock::getInstance()->ENGINE_load_public_key(
        e, key_id, ui_method, callback_data);
}
EVP_PKEY_CTX *EVP_PKEY_CTX_new(EVP_PKEY *pkey, ENGINE *e) {
    return OpenSSLMock::getInstance()->EVP_PKEY_CTX_new(pkey, e);
}
int EVP_PKEY_CTX_set_rsa_padding(EVP_PKEY_CTX *ctx, int pad) {
    return OpenSSLMock::getInstance()->EVP_PKEY_CTX_set_rsa_padding(ctx, pad);
}
int EVP_DigestSignInit(EVP_MD_CTX *ctx, EVP_PKEY_CTX **pctx, const EVP_MD *type,
                       ENGINE *e, EVP_PKEY *pkey) {
    return OpenSSLMock::getInstance()->EVP_DigestSignInit(ctx, pctx, type, e,
                                                          pkey);
}
int EVP_DigestSignUpdate(EVP_MD_CTX *ctx, const void *d, size_t cnt) {
    return OpenSSLMock::getInstance()->EVP_DigestSignUpdate(ctx, d, cnt);
}
int EVP_DigestSignFinal(EVP_MD_CTX *ctx, unsigned char *sigret,
                        size_t *siglen) {
    return OpenSSLMock::getInstance()->EVP_DigestSignFinal(ctx, sigret, siglen);
}