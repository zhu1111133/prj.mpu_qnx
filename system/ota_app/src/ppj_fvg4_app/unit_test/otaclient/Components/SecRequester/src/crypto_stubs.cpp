#include "security_stub/crypto_types.hpp"
#include <cstring>

// ── Controllable globals ────────────────────────────────────────────────
int64_t  g_stub_key_init_ret       = 0;
int64_t  g_stub_key_store_ret      = 0;
int64_t  g_stub_key_import_ret     = 1;
int64_t  g_stub_root_key_id_ret    = 1;
TEEC_Result g_stub_skcipher_init_ret  = TEEC_SUCCESS;
TEEC_Result g_stub_skcipher_update_ret = TEEC_SUCCESS;
TEEC_Result g_stub_skcipher_final_ret  = TEEC_SUCCESS;
TEEC_Result g_stub_akcipher_init_ret   = TEEC_SUCCESS;
TEEC_Result g_stub_akcipher_verify_ret = TEEC_SUCCESS;

bool g_stub_evp_ctx_new_ok        = true;
int  g_stub_evp_digest_init_ret   = 1;
int  g_stub_evp_digest_update_ret = 1;
int  g_stub_evp_digest_final_ret  = 1;
unsigned int g_stub_evp_digest_final_hashlen = 32;

bool g_stub_ossl_param_bld_ok      = true;
bool g_stub_ossl_param_bld_push_ok = true;
bool g_stub_ossl_param_to_param_ok = true;
bool g_stub_pkey_ctx_new_ok        = true;
int  g_stub_pkey_fromdata_init_ret = 1;
int  g_stub_pkey_fromdata_ret      = 1;
bool g_stub_pkey_check_ctx_ok      = true;
int  g_stub_pkey_public_check_ret  = 1;
bool g_stub_bio_new_ok             = true;
int  g_stub_pem_write_bio_ret      = 1;
long g_stub_bio_mem_len            = 10;

// Dummy singleton objects used as non-null opaque pointers
static struct evp_md_ctx_st   s_md_ctx;
static struct evp_md_st       s_md;
static struct evp_pkey_st     s_pkey;
static struct evp_pkey_ctx_st s_pkey_ctx;
static struct bio_st          s_bio;
static struct bio_method_st   s_bio_method;
static struct ossl_param_bld_st  s_param_bld;
static struct ossl_param_st      s_param;

static char s_bio_pem_data[] = "-----STUB PEM-----";

// ── HSM key management stubs ────────────────────────────────────────────
int64_t hb_st_key_init(void*, void*) { return g_stub_key_init_ret; }
void    hb_st_key_deinit() {}
int64_t hb_st_key_store(const char*, hb_key_meta_data*) { return g_stub_key_store_ret; }
int64_t hb_st_keydesc_import(const char*, hb_key_meta_data*, const char*) { return g_stub_key_import_ret; }
int64_t hb_st_key_import(const char*, hb_key_meta_data*) { return g_stub_key_import_ret; }
void    hb_st_key_invalidate(int64_t) {}
void    hb_st_key_delete(const char*, hb_key_meta_data*) {}
int64_t hb_st_get_keyid_by_usage(uint32_t, uint32_t) { return g_stub_root_key_id_ret; }

// ── HSM symmetric cipher stubs ─────────────────────────────────────────
TEEC_Result hb_skcipher_init(struct hb_crypto_st*, hb_skcipher_config*) {
    return g_stub_skcipher_init_ret;
}

TEEC_Result hb_skcipher_update(struct hb_crypto_st*, const uint8_t* in, size_t inlen,
                               uint8_t* out, size_t* outlen) {
    if (g_stub_skcipher_update_ret != TEEC_SUCCESS) {
        return g_stub_skcipher_update_ret;
    }
    if (out && outlen && in) {
        size_t copy_len = (inlen < *outlen) ? inlen : *outlen;
        memcpy(out, in, copy_len);
        *outlen = copy_len;
    }
    return TEEC_SUCCESS;
}

TEEC_Result hb_skcipher_final(struct hb_crypto_st*, const uint8_t*, size_t,
                              uint8_t*, size_t* outlen) {
    if (outlen) { *outlen = 0; }
    return g_stub_skcipher_final_ret;
}

void hb_skcipher_destroy(struct hb_crypto_st*) {}

// ── HSM asymmetric cipher stubs ────────────────────────────────────────
TEEC_Result hb_akcipher_init(struct hb_crypto_st*, hb_akcipher_config*) {
    return g_stub_akcipher_init_ret;
}

TEEC_Result hb_akcipher_verify(struct hb_crypto_st*, hb_akcipher_params*,
                               const uint8_t*, size_t,
                               const uint8_t*, size_t) {
    return g_stub_akcipher_verify_ret;
}

void hb_akcipher_destroy(struct hb_crypto_st*) {}

// ── OpenSSL EVP digest stubs ────────────────────────────────────────────
EVP_MD_CTX* EVP_MD_CTX_new() {
    return g_stub_evp_ctx_new_ok ? &s_md_ctx : nullptr;
}

void EVP_MD_CTX_free(EVP_MD_CTX*) {}

int EVP_DigestInit_ex(EVP_MD_CTX*, const EVP_MD*, void*) {
    return g_stub_evp_digest_init_ret;
}

int EVP_DigestUpdate(EVP_MD_CTX*, const void*, size_t) {
    return g_stub_evp_digest_update_ret;
}

int EVP_DigestFinal_ex(EVP_MD_CTX*, unsigned char* md, unsigned int* s) {
    if (g_stub_evp_digest_final_ret == 1 && md && s) {
        memset(md, 0xAB, g_stub_evp_digest_final_hashlen);
        *s = g_stub_evp_digest_final_hashlen;
    }
    return g_stub_evp_digest_final_ret;
}

const EVP_MD* EVP_sha256() { return &s_md; }
int EVP_MD_size(const EVP_MD*) { return 32; }

// ── OpenSSL OSSL_PARAM_BLD stubs ────────────────────────────────────────
OSSL_PARAM_BLD* OSSL_PARAM_BLD_new() {
    return g_stub_ossl_param_bld_ok ? &s_param_bld : nullptr;
}

int OSSL_PARAM_BLD_push_utf8_string(OSSL_PARAM_BLD*, const char*, const char*, size_t) {
    return g_stub_ossl_param_bld_push_ok ? 1 : 0;
}

int OSSL_PARAM_BLD_push_octet_string(OSSL_PARAM_BLD*, const char*, const void*, size_t) {
    return g_stub_ossl_param_bld_push_ok ? 1 : 0;
}

OSSL_PARAM* OSSL_PARAM_BLD_to_param(OSSL_PARAM_BLD*) {
    return g_stub_ossl_param_to_param_ok ? &s_param : nullptr;
}

void OSSL_PARAM_BLD_free(OSSL_PARAM_BLD*) {}
void OSSL_PARAM_free(OSSL_PARAM*) {}

// ── OpenSSL EVP_PKEY stubs ──────────────────────────────────────────────
EVP_PKEY_CTX* EVP_PKEY_CTX_new_from_name(void*, const char*, const char*) {
    return g_stub_pkey_ctx_new_ok ? &s_pkey_ctx : nullptr;
}

int EVP_PKEY_fromdata_init(EVP_PKEY_CTX*) {
    return g_stub_pkey_fromdata_init_ret;
}

int EVP_PKEY_fromdata(EVP_PKEY_CTX*, EVP_PKEY** ppkey, int, OSSL_PARAM*) {
    if (g_stub_pkey_fromdata_ret > 0 && ppkey) {
        *ppkey = &s_pkey;
    }
    return g_stub_pkey_fromdata_ret;
}

EVP_PKEY_CTX* EVP_PKEY_CTX_new(EVP_PKEY*, void*) {
    return g_stub_pkey_check_ctx_ok ? &s_pkey_ctx : nullptr;
}

int EVP_PKEY_public_check(EVP_PKEY_CTX*) {
    return g_stub_pkey_public_check_ret;
}

void EVP_PKEY_CTX_free(EVP_PKEY_CTX*) {}
void EVP_PKEY_free(EVP_PKEY*) {}

// ── OpenSSL BIO stubs ───────────────────────────────────────────────────
const BIO_METHOD* BIO_s_mem() { return &s_bio_method; }

BIO* BIO_new(const BIO_METHOD*) {
    return g_stub_bio_new_ok ? &s_bio : nullptr;
}

int BIO_free(BIO*) { return 1; }

int PEM_write_bio_PUBKEY(BIO*, EVP_PKEY*) {
    return g_stub_pem_write_bio_ret;
}

long BIO_get_mem_data_fn(BIO*, char** pp) {
    if (pp) { *pp = s_bio_pem_data; }
    return g_stub_bio_mem_len;
}
