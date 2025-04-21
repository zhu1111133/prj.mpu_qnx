#pragma once

#include <gmock/gmock.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EVP_PKEY_ST {
} EVP_PKEY;
typedef struct EVP_MD_ST {
} EVP_MD;
typedef struct EVP_MD_CTX_ST {
} EVP_MD_CTX;
typedef struct EVP_PKEY_CTX_ST {
} EVP_PKEY_CTX;
typedef struct EVP_CIPHER_ST {
} EVP_CIPHER;
typedef int ENGINE;
typedef void UI_METHOD;

#define EVP_PKEY_CMAC 894
#define RSA_PKCS1_PSS_PADDING 6
#define EVP_PKEY_OP_KEYGEN (1 << 2)
#define EVP_PKEY_CTRL_CIPHER 12
#define EVP_PKEY_CTRL_SET_MAC_KEY 6
extern const char *engine_hsm_id;

void ERR_free_strings();
int EVP_DigestSignInit(EVP_MD_CTX *ctx, EVP_PKEY_CTX **pctx, const EVP_MD *type,
                       ENGINE *e, EVP_PKEY *pkey);
int EVP_DigestSignUpdate(EVP_MD_CTX *ctx, const void *d, size_t cnt);
int EVP_DigestSignFinal(EVP_MD_CTX *ctx, unsigned char *sigret, size_t *siglen);
void EVP_MD_CTX_free(EVP_MD_CTX *ctx);
EVP_MD_CTX *EVP_MD_CTX_new(void);
int EVP_MD_size(const EVP_MD *md);
int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type, ENGINE *impl);
int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *d, size_t cnt);
int EVP_DigestFinal_ex(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *s);


EVP_PKEY_CTX *EVP_PKEY_CTX_new_id(int id, ENGINE *e);
void EVP_cleanup();
void EVP_PKEY_CTX_free(EVP_PKEY_CTX *ctx);
int EVP_PKEY_verify_init(EVP_PKEY_CTX *ctx);
void EVP_PKEY_free(EVP_PKEY *pkey);
int EVP_PKEY_keygen_init(EVP_PKEY_CTX *ctx);
const EVP_CIPHER *EVP_aes_128_cbc(void);
const EVP_MD *EVP_sha256(void);
const EVP_MD *EVP_sha512(void);

int EVP_PKEY_verify(EVP_PKEY_CTX *ctx, const unsigned char *sig, size_t siglen,
                    const unsigned char *tbs, size_t tbslen);
int EVP_PKEY_CTX_set_signature_md(EVP_PKEY_CTX *pkey_ctx, const EVP_MD *md);
int EVP_PKEY_CTX_ctrl(EVP_PKEY_CTX *ctx, int keytype, int optype, int cmd,
                      int p1, void *p2);
int EVP_PKEY_keygen(EVP_PKEY_CTX *ctx, EVP_PKEY **ppkey);
EVP_PKEY_CTX *EVP_PKEY_CTX_new(EVP_PKEY *pkey, ENGINE *e);
int EVP_PKEY_CTX_set_rsa_padding(EVP_PKEY_CTX *ctx, int pad);

ENGINE *ENGINE_by_id(const char *id);
void ERR_load_crypto_strings();
void OpenSSL_add_all_algorithms();
void ERR_print_errors_fp(FILE *fp);
int ENGINE_init(ENGINE *e);
int ENGINE_free(ENGINE *e);
void ENGINE_load_dynamic();
int ENGINE_finish(ENGINE *e);
EVP_PKEY *ENGINE_load_public_key(ENGINE *e, const char *key_id,
                                 UI_METHOD *ui_method, void *callback_data);

#ifdef __cplusplus
}
#endif
class BaseOpenSSLMock {
 public:
    ~BaseOpenSSLMock() = default;
	
	virtual int EVP_MD_size(const EVP_MD *md) = 0;
    virtual int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type,
                                  ENGINE *impl) = 0;

    virtual ENGINE *ENGINE_by_id(const char *id) = 0;
    virtual EVP_MD_CTX *EVP_MD_CTX_new(void) = 0;
    virtual EVP_PKEY_CTX *EVP_PKEY_CTX_new_id(int id, ENGINE *e) = 0;
    virtual int EVP_PKEY_verify_init(EVP_PKEY_CTX *ctx) = 0;
    virtual int ENGINE_init(ENGINE *e) = 0;
    virtual int ENGINE_free(ENGINE *e) = 0;
    virtual int EVP_PKEY_keygen_init(EVP_PKEY_CTX *ctx) = 0;
    virtual int EVP_PKEY_verify(EVP_PKEY_CTX *ctx, const unsigned char *sig,
                                size_t siglen, const unsigned char *tbs,
                                size_t tbslen) = 0;
    virtual int EVP_PKEY_CTX_set_signature_md(EVP_PKEY_CTX *pkey_ctx,
                                              const EVP_MD *md) = 0;
    virtual int EVP_PKEY_CTX_ctrl(EVP_PKEY_CTX *ctx, int keytype, int optype,
                                  int cmd, int p1, void *p2) = 0;
    virtual int EVP_PKEY_keygen(EVP_PKEY_CTX *ctx, EVP_PKEY **ppkey) = 0;
    virtual EVP_PKEY *ENGINE_load_public_key(ENGINE *e, const char *key_id,
                                             UI_METHOD *ui_method,
                                             void *callback_data) = 0;
    virtual EVP_PKEY_CTX *EVP_PKEY_CTX_new(EVP_PKEY *pkey, ENGINE *e) = 0;
    virtual int EVP_PKEY_CTX_set_rsa_padding(EVP_PKEY_CTX *ctx, int pad) = 0;
    virtual int EVP_DigestSignInit(EVP_MD_CTX *ctx, EVP_PKEY_CTX **pctx,
                                   const EVP_MD *type, ENGINE *e,
                                   EVP_PKEY *pkey) = 0;
    virtual int EVP_DigestSignUpdate(EVP_MD_CTX *ctx, const void *d,
                                     size_t cnt) = 0;
    virtual int EVP_DigestSignFinal(EVP_MD_CTX *ctx, unsigned char *sigret,
                                    size_t *siglen) = 0;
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
    MOCK_METHOD(ENGINE *, ENGINE_by_id, (const char *id));
    MOCK_METHOD(EVP_MD_CTX *, EVP_MD_CTX_new, ());
    MOCK_METHOD(int, EVP_DigestUpdate,
                (EVP_MD_CTX * ctx, const void *d, size_t cnt));
    MOCK_METHOD(int, EVP_DigestFinal_ex,
                (EVP_MD_CTX * ctx, unsigned char *md, unsigned int *s));
    MOCK_METHOD(EVP_PKEY_CTX *, EVP_PKEY_CTX_new_id, (int id, ENGINE *e));
    MOCK_METHOD(int, EVP_PKEY_verify_init, (EVP_PKEY_CTX * ctx));
    MOCK_METHOD(int, ENGINE_init, (ENGINE * e));
    MOCK_METHOD(int, ENGINE_free, (ENGINE * e));
    MOCK_METHOD(int, EVP_PKEY_keygen_init, (EVP_PKEY_CTX * ctx));
    MOCK_METHOD(int, EVP_PKEY_verify,
                (EVP_PKEY_CTX * ctx, const unsigned char *sig, size_t siglen,
                 const unsigned char *tbs, size_t tbslen));
    MOCK_METHOD(int, EVP_PKEY_CTX_set_signature_md,
                (EVP_PKEY_CTX * pkey_ctx, const EVP_MD *md));
    MOCK_METHOD(int, EVP_PKEY_CTX_ctrl,
                (EVP_PKEY_CTX * ctx, int keytype, int optype, int cmd, int p1,
                 void *p2));
    MOCK_METHOD(int, EVP_PKEY_keygen, (EVP_PKEY_CTX * ctx, EVP_PKEY **ppkey));
    MOCK_METHOD(EVP_PKEY *, ENGINE_load_public_key,
                (ENGINE * e, const char *key_id, UI_METHOD *ui_method,
                 void *callback_data));
    MOCK_METHOD(EVP_PKEY_CTX *, EVP_PKEY_CTX_new, (EVP_PKEY * pkey, ENGINE *e));
    MOCK_METHOD(int, EVP_PKEY_CTX_set_rsa_padding,
                (EVP_PKEY_CTX * ctx, int pad));
    MOCK_METHOD(int, EVP_DigestSignInit,
                (EVP_MD_CTX * ctx, EVP_PKEY_CTX **pctx, const EVP_MD *type,
                 ENGINE *e, EVP_PKEY *pkey));
    MOCK_METHOD(int, EVP_DigestSignUpdate,
                (EVP_MD_CTX * ctx, const void *d, size_t cnt));
    MOCK_METHOD(int, EVP_DigestSignFinal,
                (EVP_MD_CTX * ctx, unsigned char *sigret, size_t *siglen));

    static OpenSSLMock *getInstance() {
        static OpenSSLMock openssl_mock_obj;
        return &openssl_mock_obj;
    }
};

static EVP_MD mock_evp_md;