#ifndef CRYPTO_TYPES_HPP_STUB
#define CRYPTO_TYPES_HPP_STUB

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <chrono>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

#define Log_Debug(logger) if (false) std::cerr
#define Log_Info(logger)  if (false) std::cerr
#define Log_Error(logger) if (false) std::cerr
#define Log_Warn(logger)  if (false) std::cerr

// ── TEEC / HSM constants ────────────────────────────────────────────────
typedef uint32_t TEEC_Result;

#define TEEC_SUCCESS        0x00000000U
#define TEEC_ERROR_BUSY     0xFFFF000DU
#define HBST_OK             0

#define TEE_TYPE_AES                0xA0000010U
#define TEE_TYPE_ECDSA_PUBLIC_KEY   0xA0000041U
#define TA_ALGO_AES_CTR             0x10000610U
#define TA_ALGO_ECDSA_P256          0x70003041U
#define EN_MODE_DECRYPT             1U
#define EN_MODE_VERIFY              2U

// ── HSM structs ─────────────────────────────────────────────────────────
struct hb_key_meta_data {
    uint32_t version;
    uint32_t key_src;
    uint32_t export_type;
    uint32_t key_st_type;
    uint32_t key_type;
    uint32_t keysize;
    uint32_t keydata_len;
    uint32_t digest_len;
    uint32_t store_mode;
    uint8_t payload[];
};

struct hb_crypto_st {
    int dummy;
};

struct hb_skcipher_config {
    uint32_t algo;
    uint32_t mode;
    uint8_t* key;
    uint32_t keylen;
    const uint8_t* iv;
    uint32_t ivlen;
};

struct hb_akcipher_config {
    uint8_t* key;
    uint32_t keylen;
    uint32_t mode;
    uint32_t algo;
};

struct hb_akcipher_params {
    uint32_t algo;
};

// ── HSM key management functions ────────────────────────────────────────
int64_t hb_st_key_init(void* a, void* b);
void    hb_st_key_deinit();
int64_t hb_st_key_store(const char* path, hb_key_meta_data* meta);
int64_t hb_st_keydesc_import(const char* path, hb_key_meta_data* meta, const char* name);
int64_t hb_st_key_import(const char* path, hb_key_meta_data* meta);
void    hb_st_key_invalidate(int64_t key_id);
void    hb_st_key_delete(const char* path, hb_key_meta_data* meta);
int64_t hb_st_get_keyid_by_usage(uint32_t key_flag, uint32_t key_usage);

// ── HSM symmetric cipher functions ─────────────────────────────────────
TEEC_Result hb_skcipher_init(struct hb_crypto_st* ctx, hb_skcipher_config* cfg);
TEEC_Result hb_skcipher_update(struct hb_crypto_st* ctx, const uint8_t* in, size_t inlen,
                               uint8_t* out, size_t* outlen);
TEEC_Result hb_skcipher_final(struct hb_crypto_st* ctx, const uint8_t* in, size_t inlen,
                              uint8_t* out, size_t* outlen);
void        hb_skcipher_destroy(struct hb_crypto_st* ctx);

// ── HSM asymmetric cipher functions ────────────────────────────────────
TEEC_Result hb_akcipher_init(struct hb_crypto_st* ctx, hb_akcipher_config* cfg);
TEEC_Result hb_akcipher_verify(struct hb_crypto_st* ctx, hb_akcipher_params* param,
                               const uint8_t* tbs, size_t tbslen,
                               const uint8_t* sig, size_t siglen);
void        hb_akcipher_destroy(struct hb_crypto_st* ctx);

// ── OpenSSL stub types (defined so they can be instantiated) ────────────
struct evp_md_ctx_st   { int dummy; };
struct evp_md_st       { int dummy; };
struct evp_pkey_st     { int dummy; };
struct evp_pkey_ctx_st { int dummy; };
struct bio_st          { int dummy; };
struct bio_method_st   { int dummy; };
struct ossl_param_bld_st  { int dummy; };
struct ossl_param_st      { int dummy; };

typedef struct evp_md_ctx_st   EVP_MD_CTX;
typedef struct evp_md_st       EVP_MD;
typedef struct evp_pkey_st     EVP_PKEY;
typedef struct evp_pkey_ctx_st EVP_PKEY_CTX;
typedef struct bio_st          BIO;
typedef struct bio_method_st   BIO_METHOD;
typedef struct ossl_param_bld_st  OSSL_PARAM_BLD;
typedef struct ossl_param_st      OSSL_PARAM;

// ── OpenSSL constants ───────────────────────────────────────────────────
#define EVP_PKEY_PUBLIC_KEY         0x01
#define OSSL_PKEY_PARAM_GROUP_NAME  "group"
#define OSSL_PKEY_PARAM_PUB_KEY     "pub"

// ── OpenSSL EVP digest functions ────────────────────────────────────────
EVP_MD_CTX*    EVP_MD_CTX_new();
void           EVP_MD_CTX_free(EVP_MD_CTX* ctx);
int            EVP_DigestInit_ex(EVP_MD_CTX* ctx, const EVP_MD* type, void* impl);
int            EVP_DigestUpdate(EVP_MD_CTX* ctx, const void* d, size_t cnt);
int            EVP_DigestFinal_ex(EVP_MD_CTX* ctx, unsigned char* md, unsigned int* s);
const EVP_MD*  EVP_sha256();
int            EVP_MD_size(const EVP_MD* md);

// ── OpenSSL OSSL_PARAM_BLD functions ────────────────────────────────────
OSSL_PARAM_BLD* OSSL_PARAM_BLD_new();
int  OSSL_PARAM_BLD_push_utf8_string(OSSL_PARAM_BLD* bld, const char* key,
                                      const char* buf, size_t bsize);
int  OSSL_PARAM_BLD_push_octet_string(OSSL_PARAM_BLD* bld, const char* key,
                                       const void* buf, size_t bsize);
OSSL_PARAM* OSSL_PARAM_BLD_to_param(OSSL_PARAM_BLD* bld);
void OSSL_PARAM_BLD_free(OSSL_PARAM_BLD* bld);
void OSSL_PARAM_free(OSSL_PARAM* params);

// ── OpenSSL EVP_PKEY functions ──────────────────────────────────────────
EVP_PKEY_CTX* EVP_PKEY_CTX_new_from_name(void* libctx, const char* name, const char* propquery);
int           EVP_PKEY_fromdata_init(EVP_PKEY_CTX* ctx);
int           EVP_PKEY_fromdata(EVP_PKEY_CTX* ctx, EVP_PKEY** ppkey, int selection, OSSL_PARAM* params);
EVP_PKEY_CTX* EVP_PKEY_CTX_new(EVP_PKEY* pkey, void* e);
int           EVP_PKEY_public_check(EVP_PKEY_CTX* ctx);
void          EVP_PKEY_CTX_free(EVP_PKEY_CTX* ctx);
void          EVP_PKEY_free(EVP_PKEY* pkey);

// ── OpenSSL BIO functions ───────────────────────────────────────────────
const BIO_METHOD* BIO_s_mem();
BIO*  BIO_new(const BIO_METHOD* type);
int   BIO_free(BIO* a);
int   PEM_write_bio_PUBKEY(BIO* bp, EVP_PKEY* x);
long  BIO_get_mem_data_fn(BIO* b, char** pp);

#define BIO_get_mem_data(b, pp) BIO_get_mem_data_fn((b), (pp))

// ── Framework types ─────────────────────────────────────────────────────
namespace bosch {
namespace bsw {

using Bool   = bool;
using Char   = char;
using UInt8  = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
using Int32  = std::int32_t;
using String = std::string;
template <typename T>
using Vector = std::vector<T>;
using Thread = std::thread;

namespace swupdate {
namespace log {
class Logger {
public:
    using Ptr = std::shared_ptr<Logger>;
};
}  // namespace log

namespace per {
class Persistence {
public:
    using Ptr = std::shared_ptr<Persistence>;
};
}  // namespace per
}  // namespace swupdate

namespace otaclient {

using swupdate::log::Logger;
using swupdate::per::Persistence;

class DataMgr {
public:
    using Ptr = std::shared_ptr<DataMgr>;
};

struct ComponentParameterRef {
    ComponentParameterRef(Logger::Ptr& log, Persistence::Ptr& per, DataMgr::Ptr& dm)
        : log{log}, persistence{per}, dataMgr{dm} {}
    Logger::Ptr& log;
    Persistence::Ptr& persistence;
    DataMgr::Ptr& dataMgr;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  // CRYPTO_TYPES_HPP_STUB
