#include "cert_verify.h"
#include "../hb_secure_save/hobot_customer_key.h"

#include <stdint.h>
#include <string.h>

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <mbedtls/x509_crt.h>
#include <mbedtls/x509.h>
#include <mbedtls/sha256.h>
#include <hb_secure_save_ta.h>

#define SHA256_SIZE          32U

/* ------------------------------------------------------------------ */
/* TA-to-TA helpers                                                    */
/* ------------------------------------------------------------------ */

/* One-shot call: open + invoke + close in a single helper */
static TEE_Result ta_invoke(const TEE_UUID *uuid, uint32_t cmd,
                             uint32_t pt, TEE_Param params[4])
{
    TEE_TASessionHandle sess = TEE_HANDLE_NULL;
    uint32_t origin = 0;
    TEE_Result res;

    res = TEE_OpenTASession(uuid, TEE_TIMEOUT_INFINITE,
                             0, NULL, &sess, &origin);
    if (res != TEE_SUCCESS)
        return res;

    res = TEE_InvokeTACommand(sess, TEE_TIMEOUT_INFINITE,
                               cmd, pt, params, &origin);
    TEE_CloseTASession(sess);
    return res;
}

/* Multi-step session: reuse one session for several commands */
static TEE_Result ta_open(const TEE_UUID *uuid, TEE_TASessionHandle *sess)
{
    uint32_t origin = 0;
    return TEE_OpenTASession(uuid, TEE_TIMEOUT_INFINITE,
                              0, NULL, sess, &origin);
}

static TEE_Result ta_step(TEE_TASessionHandle sess, uint32_t cmd,
                           uint32_t pt, TEE_Param params[4])
{
    uint32_t origin = 0;
    return TEE_InvokeTACommand(sess, TEE_TIMEOUT_INFINITE,
                                cmd, pt, params, &origin);
}

static void ta_close(TEE_TASessionHandle sess)
{
    if (sess != TEE_HANDLE_NULL)
        TEE_CloseTASession(sess);
}

/* ------------------------------------------------------------------ */
/* read_from_secstor: read an RPMB file via hb_secure_storage TA       */
/* ------------------------------------------------------------------ */
static TEE_Result read_from_secstor(const char *path,
                                     uint8_t *buf, size_t buf_size,
                                     size_t *out_len)
{
    TEE_UUID uuid = TA_SECSTOR_UUID;
    TEE_TASessionHandle sess = TEE_HANDLE_NULL;
    TEE_Param params[4];
    uint32_t pt;
    uint32_t obj_handle = 0;
    TEE_Result res;

    res = ta_open(&uuid, &sess);
    if (res != TEE_SUCCESS) {
        EMSG("OpenTASession secstor failed: 0x%x", res);
        return res;
    }

    /* OPEN */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_VALUE_OUTPUT,
                          TEE_PARAM_TYPE_NONE);
    params[0].value.a = TEE_STORAGE_PRIVATE_RPMB;
    params[0].value.b = TEE_DATA_FLAG_ACCESS_READ;
    params[1].memref.buffer = (void *)path;
    params[1].memref.size   = (uint32_t)strlen(path);

    res = ta_step(sess, TA_SECSTOR_CMD_OPEN, pt, params);
    if (res != TEE_SUCCESS) {
        EMSG("OPEN %s failed: 0x%x", path, res);
        goto out;
    }
    obj_handle = params[2].value.a;

    /* READ */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                          TEE_PARAM_TYPE_MEMREF_OUTPUT,
                          TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE);
    params[0].value.a = obj_handle;
    params[1].memref.buffer = buf;
    params[1].memref.size   = (uint32_t)buf_size;

    res = ta_step(sess, TA_SECSTOR_CMD_READ, pt, params);
    if (res != TEE_SUCCESS) {
        EMSG("READ %s failed: 0x%x", path, res);
    } else {
        *out_len = params[1].memref.size;
        IMSG("READ %s ok, len=%zu", path, *out_len);
    }

    /* CLOSE does not affect the READ result; on failure just log */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                          TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE);
    params[0].value.a = obj_handle;
    (void)ta_step(sess, TA_SECSTOR_CMD_CLOSE, pt, params);

out:
    ta_close(sess);
    return res;
}

/* ------------------------------------------------------------------ */
/* keyring_search: look up a key in secure_save; on hit return keyid  */
/* ------------------------------------------------------------------ */
static TEE_Result keyring_search(const char *desc, int64_t *out_keyid)
{
    TEE_UUID uuid = TA_SECSAV_UUID;
    TEE_Param params[4];
    uint32_t pt;
    hb_key_desc key_info;
    TEE_Result res;

    TEE_MemFill(&key_info, 0, sizeof(key_info));
    key_info.magic = HB_KM_HEAD_MAGIC;
    TEE_MemMove(key_info.srv.search_req.key_name, desc, strlen(desc));

    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INOUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE);
    params[0].value.a = HSM_CORE_TYPE_MAIN_A78;
    params[1].memref.buffer = &key_info;
    params[1].memref.size   = (uint32_t)sizeof(key_info);

    res = ta_invoke(&uuid, HOBOT_KM_CMD_SEARCH_KEY, pt, params);
    if (res == TEE_SUCCESS)
        *out_keyid = (int64_t)(int32_t)params[0].value.a;
    return res;
}

/* ------------------------------------------------------------------ */
/* keyring_import_blob: import an existing encrypted blob into        */
/*                      secure_save                                   */
/* ------------------------------------------------------------------ */
static TEE_Result keyring_import_blob(const uint8_t *blob, size_t blob_len,
                                       const char *desc, int64_t *out_keyid)
{
    TEE_UUID uuid = TA_SECSAV_UUID;
    TEE_Param params[4];
    uint32_t pt;
    hb_key_meta_data meta;
    TEE_Result res;

    TEE_MemFill(&meta, 0, sizeof(meta));
    meta.store_mode = 0; /* SECURE_STORAGE_PRIVATE_RPMB */

    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_VALUE_OUTPUT);
    params[0].memref.buffer = (void *)blob;
    params[0].memref.size   = (uint32_t)blob_len;
    params[1].memref.buffer = (void *)desc;
    params[1].memref.size   = (uint32_t)strlen(desc);
    params[2].memref.buffer = &meta;
    params[2].memref.size   = (uint32_t)sizeof(meta);

    res = ta_invoke(&uuid, HOBOT_SECSAVE_CMD_IMPORT_ENC, pt, params);
    if (res == TEE_SUCCESS)
        *out_keyid = (int64_t)(int32_t)params[3].value.a;
    return res;
}

/* ------------------------------------------------------------------ */
/* import_enc_key_from_rpmb: read encryptKeyForCert from RPMB and     */
/*                           import it, returning the keyid           */
/* ------------------------------------------------------------------ */
static TEE_Result import_enc_key_from_rpmb(int64_t *out_keyid)
{
    TEE_Result res;
    uint8_t *blob = NULL;
    size_t blob_len = 0;

    /* Already imported in this boot: return directly */
    res = keyring_search(ENC_KEY_DESC, out_keyid);
    if (res == TEE_SUCCESS) {
        IMSG("key already exists, keyid=%lld", (long long)*out_keyid);
        return TEE_SUCCESS;
    }
    IMSG("key not found, importing...");

    blob = TEE_Malloc(KEY_BUF_SIZE, TEE_MALLOC_FILL_ZERO);
    if (!blob)
        return TEE_ERROR_OUT_OF_MEMORY;

    res = read_from_secstor(ENC_KEY_RPMB_PATH, blob, KEY_BUF_SIZE, &blob_len);
    if (res != TEE_SUCCESS) {
        EMSG("read %s failed: 0x%x", ENC_KEY_RPMB_PATH, res);
        goto out;
    }
    IMSG("encryptKeyForCert blob len: %zu", blob_len);

    res = keyring_import_blob(blob, blob_len, ENC_KEY_DESC, out_keyid);
    if (res != TEE_SUCCESS)
        EMSG("IMPORT_ENC failed: 0x%x", res);
    else
        IMSG("import key success, keyid=%lld", (long long)*out_keyid);

out:
    TEE_Free(blob);
    return res;
}

/* ------------------------------------------------------------------ */
/* skcipher_decrypt: in-place AES-ECB decryption via skcipher TA      */
/* ------------------------------------------------------------------ */
static TEE_Result skcipher_decrypt(int64_t keyid,
                                    uint8_t *buf, size_t buf_len,
                                    size_t *out_len)
{
    TEE_UUID uuid = TA_SKCIPHER_UUID;
    TEE_TASessionHandle sess = TEE_HANDLE_NULL;
    TEE_Param params[4];
    uint32_t pt;
    /* ECB does not use an IV, but INIT's param_types still requires a
     * memref for slot 2; pass a zero placeholder which the underlying
     * mbedTLS AES-ECB code will ignore */
    static const uint8_t iv_placeholder[16] = { 0 };
    TEE_Result res;

    res = ta_open(&uuid, &sess);
    if (res != TEE_SUCCESS) {
        EMSG("OpenTASession skcipher failed: 0x%x", res);
        return res;
    }

    /* INIT -- must use AES-ECB: on QNX the injection-side
     * hb_st_file_encrypt maps cipher=1 to algo=0 (AES-ECB). Using CBC
     * here would produce garbage and the subsequent meta->keydata_len
     * read would hit a random large value, triggering "plain too short". */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_NONE);
    params[0].value.a = TA_ALGO_AES_ECB;
    params[0].value.b = EN_MODE_DECRYPT;
    /* The skcipher driver requires the key length to equal
     * HSM_KEY_ID_LENGTH (= sizeof(int64_t) = 8) and dereferences it as
     * an int64_t*; even a 1-byte short will be rejected with
     * "bad key1 data, hsm only support key id". */
    params[1].memref.buffer = &keyid;
    params[1].memref.size   = (uint32_t)sizeof(keyid);
    params[2].memref.buffer = (void *)iv_placeholder;
    params[2].memref.size   = sizeof(iv_placeholder);

    res = ta_step(sess, TA_SKCIPHER_CMD_INIT, pt, params);
    if (res != TEE_SUCCESS) {
        EMSG("skcipher INIT failed: 0x%x", res);
        goto out;
    }

    /* UPDATE: decrypt in place */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_MEMREF_INPUT,
                          TEE_PARAM_TYPE_MEMREF_OUTPUT,
                          TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE);
    params[0].memref.buffer = buf;
    params[0].memref.size   = buf_len;
    params[1].memref.buffer = buf;
    params[1].memref.size   = buf_len;

    res = ta_step(sess, TA_SKCIPHER_CMD_UPDATE, pt, params);
    if (res != TEE_SUCCESS) {
        EMSG("skcipher UPDATE failed: 0x%x", res);
        goto out;
    }
    *out_len = params[1].memref.size;

    /* FINAL: only used to release the cipher context */
    TEE_MemFill(params, 0, sizeof(params));
    pt = TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE,
                          TEE_PARAM_TYPE_NONE, TEE_PARAM_TYPE_NONE);
    (void)ta_step(sess, TA_SKCIPHER_CMD_FINAL, pt, params);

out:
    ta_close(sess);
    return res;
}

/* ------------------------------------------------------------------ */
/* loaded_cert_t: bundle of the loaded root cert; hides the           */
/*                hb_key_meta_data layout from callers                */
/* ------------------------------------------------------------------ */
typedef struct {
    uint8_t       *raw_buf;   /* free with loaded_cert_free() */
    const uint8_t *cert;      /* points inside raw_buf to the cert start */
    size_t         cert_len;
} loaded_cert_t;

static void loaded_cert_free(loaded_cert_t *c)
{
    if (c && c->raw_buf) {
        TEE_Free(c->raw_buf);
        c->raw_buf = NULL;
        c->cert    = NULL;
        c->cert_len = 0;
    }
}

/* ------------------------------------------------------------------ */
/* load_and_decrypt_cert: read the cert blob, decrypt, verify SHA256  */
/*   blob layout: | hb_key_meta_data | keydata | sha256(meta+keydata) |*/
/* ------------------------------------------------------------------ */
static TEE_Result load_and_decrypt_cert(int64_t keyid, loaded_cert_t *out)
{
    TEE_Result res;
    uint8_t *buf = NULL;
    size_t enc_len = 0;
    size_t plain_len = 0;
    size_t data_len;
    hb_key_meta_data *meta;
    uint8_t digest[SHA256_SIZE];
    int rc;

    buf = TEE_Malloc(CERT_BUF_SIZE, TEE_MALLOC_FILL_ZERO);
    if (!buf)
        return TEE_ERROR_OUT_OF_MEMORY;

    res = read_from_secstor(ROOT_CERT_RPMB_PATH, buf, CERT_BUF_SIZE, &enc_len);
    if (res != TEE_SUCCESS) {
        EMSG("read cert failed: 0x%x", res);
        goto err;
    }

    res = skcipher_decrypt(keyid, buf, enc_len, &plain_len);
    if (res != TEE_SUCCESS) {
        EMSG("skcipher decrypt failed: 0x%x", res);
        goto err;
    }

    if (plain_len < sizeof(hb_key_meta_data) + SHA256_SIZE) {
        EMSG("plain too short: %zu", plain_len);
        res = TEE_ERROR_BAD_FORMAT;
        goto err;
    }

    meta = (hb_key_meta_data *)(void *)buf;

    /* Guard against a bogus keydata_len causing integer overflow or
     * out-of-bounds access in the SHA256/payload step below */
    if (meta->keydata_len == 0 ||
        meta->keydata_len > plain_len - sizeof(hb_key_meta_data) - SHA256_SIZE) {
        EMSG("bad keydata_len: %u (plain=%zu)",
             meta->keydata_len, plain_len);
        res = TEE_ERROR_BAD_FORMAT;
        goto err;
    }
    data_len = sizeof(hb_key_meta_data) + meta->keydata_len;

    rc = mbedtls_sha256_ret(buf, data_len, digest, 0);
    if (rc != 0) {
        EMSG("sha256 failed: -0x%04x", (unsigned)-rc);
        res = TEE_ERROR_GENERIC;
        goto err;
    }

    if (TEE_MemCompare(digest, buf + data_len, SHA256_SIZE) != 0) {
        EMSG("SHA256 mismatch!");
        res = TEE_ERROR_MAC_INVALID;
        goto err;
    }
    IMSG("SHA256 verify OK, cert_len=%u", meta->keydata_len);

    out->raw_buf  = buf;
    out->cert     = meta->payload;
    out->cert_len = meta->keydata_len;
    return TEE_SUCCESS;

err:
    TEE_Free(buf);
    return res;
}

/* ------------------------------------------------------------------ */
/* x509_parse_anyfmt:                                                  */
/*   mbedtls_x509_crt_parse() requires PEM input to be NUL-terminated  */
/*   and buflen must include that NUL byte (see mbedTLS docs).         */
/*   The PEM text injected into RPMB is raw bytes with no terminator,  */
/*   so a direct parse fails with -0x2180                              */
/*   (MBEDTLS_ERR_X509_INVALID_FORMAT).                                */
/*   Try once as-is (works for DER, and for PEM that already carries a */
/*   NUL); if that fails and the input looks like PEM, copy it into a  */
/*   temp buffer with an appended '\0' and retry.                      */
/* ------------------------------------------------------------------ */
static int x509_parse_anyfmt(mbedtls_x509_crt *out,
                              const uint8_t *buf, size_t len)
{
    int ret;
    uint8_t *tmp;

    if (!buf || len == 0)
        return MBEDTLS_ERR_X509_BAD_INPUT_DATA;

    ret = mbedtls_x509_crt_parse(out, buf, len);
    if (ret == 0)
        return 0;

    if (buf[0] != '-')
        return ret;

    tmp = TEE_Malloc(len + 1, TEE_MALLOC_FILL_ZERO);
    if (!tmp)
        return MBEDTLS_ERR_X509_ALLOC_FAILED;
    TEE_MemMove(tmp, buf, len);
    tmp[len] = '\0';

    ret = mbedtls_x509_crt_parse(out, tmp, len + 1);
    TEE_Free(tmp);
    return ret;
}

/* ------------------------------------------------------------------ */
/* do_verify: X.509 cert-chain verification via mbedTLS               */
/* ------------------------------------------------------------------ */
static TEE_Result do_verify(const uint8_t *chain_buf, size_t chain_len,
                             const uint8_t *root_buf,  size_t root_len,
                             uint32_t *out_flags)
{
    mbedtls_x509_crt chain;
    mbedtls_x509_crt trusted;
    TEE_Result res = TEE_ERROR_SECURITY;
    uint32_t flags = 0;
    int ret;

    mbedtls_x509_crt_init(&chain);
    mbedtls_x509_crt_init(&trusted);

    ret = x509_parse_anyfmt(&trusted, root_buf, root_len);
    if (ret != 0) {
        EMSG("parse root cert failed: -0x%04x", (unsigned)-ret);
        goto cleanup;
    }

    ret = x509_parse_anyfmt(&chain, chain_buf, chain_len);
    if (ret != 0) {
        EMSG("parse chain cert failed: -0x%04x", (unsigned)-ret);
        goto cleanup;
    }

    ret = mbedtls_x509_crt_verify(&chain, &trusted,
                                    NULL, NULL, &flags, NULL, NULL);
    if (ret != 0) {
        EMSG("verify failed: -0x%04x flags: 0x%08x",
             (unsigned)-ret, flags);
    } else {
        IMSG("cert chain verify SUCCESS");
        res = TEE_SUCCESS;
    }
    *out_flags = flags;

cleanup:
    mbedtls_x509_crt_free(&chain);
    mbedtls_x509_crt_free(&trusted);
    return res;
}

/* ------------------------------------------------------------------ */
/* verify_cert_chain_from_rpmb: public entry for the verify command   */
/* ------------------------------------------------------------------ */
TEE_Result verify_cert_chain_from_rpmb(const uint8_t *chain_buf,
                                        size_t chain_len,
                                        uint32_t *out_flags)
{
    TEE_Result res;
    int64_t keyid = 0;
    loaded_cert_t root = { 0 };

    if (!chain_buf || chain_len == 0 || !out_flags)
        return TEE_ERROR_BAD_PARAMETERS;

    res = import_enc_key_from_rpmb(&keyid);
    if (res != TEE_SUCCESS) {
        EMSG("import_enc_key_from_rpmb failed: 0x%x", res);
        return res;
    }

    res = load_and_decrypt_cert(keyid, &root);
    if (res != TEE_SUCCESS) {
        EMSG("load_and_decrypt_cert failed: 0x%x", res);
        return res;
    }

    res = do_verify(chain_buf, chain_len,
                    root.cert, root.cert_len,
                    out_flags);
    loaded_cert_free(&root);
    return res;
}

/* ================================================================== */
/* TA entry points                                                     */
/* ================================================================== */
TEE_Result TA_CreateEntryPoint(void)    { return TEE_SUCCESS; }
void TA_DestroyEntryPoint(void)         {}

TEE_Result TA_OpenSessionEntryPoint(uint32_t __unused param_types,
                                    TEE_Param __unused params[4],
                                    void __unused **session)
{
    return TEE_SUCCESS;
}

void TA_CloseSessionEntryPoint(void __unused *session) {}

TEE_Result TA_InvokeCommandEntryPoint(void __unused *session,
                                      uint32_t command_id,
                                      uint32_t param_types,
                                      TEE_Param params[4])
{
    TEE_Result res = TEE_ERROR_GENERIC;
    uint32_t flags = 0;

    IMSG("cmd=0x%x", command_id);

    switch (command_id) {
    case CMD_VERIFY_CERT_CHAIN_RPMB: {
        const uint32_t exp_pt = TEE_PARAM_TYPES(
            TEE_PARAM_TYPE_MEMREF_INPUT,
            TEE_PARAM_TYPE_VALUE_OUTPUT,
            TEE_PARAM_TYPE_NONE,
            TEE_PARAM_TYPE_NONE);
        if (param_types != exp_pt) {
            EMSG("bad param_types 0x%x", param_types);
            return TEE_ERROR_BAD_PARAMETERS;
        }
        res = verify_cert_chain_from_rpmb(
            (const uint8_t *)params[0].memref.buffer,
            params[0].memref.size,
            &flags);
        params[1].value.a = (res == TEE_SUCCESS) ? 0 : 1;
        params[1].value.b = flags;
        break;
    }
    default:
        EMSG("unknown cmd 0x%x", command_id);
        res = TEE_ERROR_NOT_SUPPORTED;
        break;
    }
    return res;
}
