#pragma once

#include <gmock/gmock.h>
#include "hb_st_key_manager.h"
#include "crc32.h"
#include "hsm_crypto_interface.h"
#include "sha256.h"

struct kcapi_handle {};
typedef int64_t key_serial_t;

class BaseHRMock {
 public:
    ~BaseHRMock() = default;

    virtual uint32_t hb_lifecycle_read(uint32_t *state) = 0;
    virtual uint32_t hb_lifecycle_write(const uint32_t state) = 0;
    virtual uint32_t hb_lifecycle_auth_write(const uint32_t state,
                                             uint8_t *nouce,
                                             uint32_t nouce_size, uint8_t *iv,
                                             uint32_t iv_size, uint8_t *gmac,
                                             uint32_t gmac_size) = 0;
    virtual uint32_t hb_autosense_read(const uint32_t bank,
                                       uint32_t *value) = 0;
    virtual uint32_t hb_autosense_debug_write(const uint32_t bank,
                                              const uint32_t value) = 0;
    virtual uint32_t hb_efuse_write(const uint32_t bank,
                                    const uint32_t value) = 0;
    virtual int hb_get_hwrng(void *buf, size_t len) = 0;
    virtual int kcapi_md_init(struct kcapi_handle **handle,
                              const char *ciphername, uint32_t flags) = 0;
    virtual ssize_t kcapi_md_update(struct kcapi_handle *handle,
                                    const uint8_t *buffer, size_t len) = 0;
    virtual ssize_t kcapi_md_final(struct kcapi_handle *handle, uint8_t *buffer,
                                   size_t len) = 0;
    virtual int64_t hb_st_key_init(const char *main_prefix,
                                   const char *backup_prefix) = 0;
    virtual int64_t hb_st_key_search(key_serial_t ringid, const char *type,
                                     const char *description,
                                     key_serial_t destringid) = 0;
    virtual int64_t hb_st_key_deinit() = 0;
    virtual int64_t hb_st_keydesc_import(const char *key_name,
                                         hb_key_meta_data *key_data,
                                         const char *description) = 0;
    virtual int64_t hb_st_key_store(const char *key_name,
                                    hb_key_meta_data *key_data) = 0;
    virtual ulong crc32(ulong crc, unsigned char *p, size_t len) = 0;
    virtual uint32_t hb_efuse_get_lock_status(const uint32_t bank,
                                              uint32_t *status) = 0;
    virtual uint32_t hb_efuse_lock(const uint32_t bank) = 0;
    virtual int64_t hb_st_key_info_read(const char *key_name,
                                        hb_key_meta_data *key_data) = 0;
    virtual TEEC_Result hb_akcipher_init(
        struct hb_crypto_st *context,
        const hb_akcipher_config *akcipher_config) = 0;
    virtual TEEC_Result hb_akcipher_verify(
        struct hb_crypto_st *context, struct hb_akcipher_params *akcipher_param,
        const uint8_t *data, size_t data_len, const uint8_t *sig,
        size_t sig_len) = 0;
    virtual TEEC_Result hb_md_init(struct hb_crypto_st *context,
                                   const hb_md_config *md_config) = 0;
    virtual TEEC_Result hb_md_update(struct hb_crypto_st *context,
                                     const uint8_t *message,
                                     size_t msg_len) = 0;
    virtual TEEC_Result hb_md_final(struct hb_crypto_st *context,
                                    const uint8_t *message, size_t msg_len,
                                    uint8_t *digest, size_t *digest_len) = 0;
    virtual int armce_sha256_init(armce_sha256_context *ctx) = 0;
    virtual int armce_sha256_starts(armce_sha256_context *ctx, int is224) = 0;
    virtual int armce_sha256_update(armce_sha256_context *ctx,
                                    const unsigned char *input,
                                    size_t ilen) = 0;
    virtual int armce_sha256_final(armce_sha256_context *ctx,
                                   unsigned char output[32]) = 0;
    virtual int armce_sha256_free(armce_sha256_context *ctx) = 0;
    virtual int armce_sha256_clone(armce_sha256_context *dst,
                                   const armce_sha256_context *src) = 0;
};

class HorizonMock : public BaseHRMock {
 public:
    HorizonMock() = default;
    ~HorizonMock() = default;

    MOCK_METHOD(uint32_t, hb_lifecycle_read, (uint32_t * state));
    MOCK_METHOD(uint32_t, hb_lifecycle_write, (const uint32_t state));
    MOCK_METHOD(uint32_t, hb_lifecycle_auth_write,
                (const uint32_t state, uint8_t *nouce, uint32_t nouce_size,
                 uint8_t *iv, uint32_t iv_size, uint8_t *gmac,
                 uint32_t gmac_size));
    MOCK_METHOD(uint32_t, hb_autosense_read,
                (const uint32_t bank, uint32_t *value));
    MOCK_METHOD(uint32_t, hb_autosense_debug_write,
                (const uint32_t bank, const uint32_t value));
    MOCK_METHOD(uint32_t, hb_efuse_write,
                (const uint32_t bank, const uint32_t value));
    MOCK_METHOD(int, hb_get_hwrng, (void *buf, size_t len));
    MOCK_METHOD(int, kcapi_md_init,
                (struct kcapi_handle * *handle, const char *ciphername,
                 uint32_t flags));
    MOCK_METHOD(ssize_t, kcapi_md_update,
                (struct kcapi_handle * handle, const uint8_t *buffer,
                 size_t len));
    MOCK_METHOD(ssize_t, kcapi_md_final,
                (struct kcapi_handle * handle, uint8_t *buffer, size_t len));
    MOCK_METHOD(int64_t, hb_st_key_init,
                (const char *main_prefix, const char *backup_prefix));
    MOCK_METHOD(int64_t, hb_st_key_search,
                (key_serial_t ringid, const char *type, const char *description,
                 key_serial_t destringid));
    MOCK_METHOD(int64_t, hb_st_key_deinit, ());
    MOCK_METHOD(int64_t, hb_st_keydesc_import,
                (const char *key_name, hb_key_meta_data *key_data,
                 const char *description));
    MOCK_METHOD(int64_t, hb_st_key_store,
                (const char *key_name, hb_key_meta_data *key_data));
    MOCK_METHOD(ulong, crc32, (ulong crc, unsigned char *p, size_t len));
    MOCK_METHOD(uint32_t, hb_efuse_get_lock_status,
                (const uint32_t bank, uint32_t *status));
    MOCK_METHOD(uint32_t, hb_efuse_lock, (const uint32_t bank));
    MOCK_METHOD(int64_t, hb_st_key_info_read,
                (const char *key_name, hb_key_meta_data *key_data));

    MOCK_METHOD(TEEC_Result, hb_akcipher_init,
                (struct hb_crypto_st * context,
                 const hb_akcipher_config *akcipher_config));

    MOCK_METHOD(TEEC_Result, hb_akcipher_verify,
                (struct hb_crypto_st * context,
                 struct hb_akcipher_params *akcipher_param, const uint8_t *data,
                 size_t data_len, const uint8_t *sig, size_t sig_len));

    MOCK_METHOD(TEEC_Result, hb_md_init,
                (struct hb_crypto_st * context, const hb_md_config *md_config));

    MOCK_METHOD(TEEC_Result, hb_md_update,
                (struct hb_crypto_st * context, const uint8_t *message,
                 size_t msg_len));

    MOCK_METHOD(TEEC_Result, hb_md_final,
                (struct hb_crypto_st * context, const uint8_t *message,
                 size_t msg_len, uint8_t *digest, size_t *digest_len));
    MOCK_METHOD(int, armce_sha256_init, (armce_sha256_context * ctx));
    MOCK_METHOD(int, armce_sha256_starts,
                (armce_sha256_context * ctx, int is224));
    MOCK_METHOD(int, armce_sha256_update,
                (armce_sha256_context * ctx, const unsigned char *input,
                 size_t ilen));
    MOCK_METHOD(int, armce_sha256_final,
                (armce_sha256_context * ctx, unsigned char output[32]));
    MOCK_METHOD(int, armce_sha256_free, (armce_sha256_context * ctx));
    MOCK_METHOD(int, armce_sha256_clone,
                (armce_sha256_context * dst, const armce_sha256_context *src));

    static HorizonMock *getInstance() {
        static HorizonMock hr_mock_obj;
        return &hr_mock_obj;
    }
};
