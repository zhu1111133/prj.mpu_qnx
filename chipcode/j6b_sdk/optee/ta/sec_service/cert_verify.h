#ifndef CERT_VERIFY_TA_H_
#define CERT_VERIFY_TA_H_

#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

/* This TA's UUID */
#define CERT_VERIFY_TA_UUID \
    { \
        0xc1c05f12, 0xce10, 0x441b, { \
            0x98, 0xea, 0xd1, 0x23, 0x24, 0x37, 0x74, 0xc7 \
        } \
    }

/* Command IDs */
#define CMD_VERIFY_CERT_CHAIN_RPMB  0x02

/* hb_secure_storage TA */
#define TA_SECSTOR_UUID \
    { 0x7e53c7a0, 0xd449, 0x423e, \
        { 0x8d, 0xce, 0x7c, 0xb7, 0x94, 0x23, 0x6d, 0xdd } }
#define TA_SECSTOR_CMD_OPEN     0x1
#define TA_SECSTOR_CMD_CLOSE    0x2
#define TA_SECSTOR_CMD_READ     0x3

/* hb_secure_save TA */
#define TA_SECSAV_UUID \
    { 0xdcc75b9c, 0x4af2, 0x4067, \
        { 0xad, 0x6f, 0xb6, 0x57, 0x7b, 0xe8, 0x24, 0xae } }
#define HOBOT_SECSAVE_CMD_IMPORT_ENC  0x03

/* skcipher TA */
#define TA_SKCIPHER_UUID \
    { 0xe5cbaf39, 0xf1a3, 0x4761, \
        { 0xac, 0x0f, 0x02, 0xa3, 0xf1, 0xcd, 0x33, 0x04 } }
#define TA_SKCIPHER_CMD_INIT    0
#define TA_SKCIPHER_CMD_UPDATE  1
#define TA_SKCIPHER_CMD_FINAL   2

/* On QNX, the injection-side hb_st_file_encrypt maps cipher=1 to
 * algo=0 (AES-ECB) and zero-pads the tail to a full 16-byte block;
 * ECB does not use an IV.
 * See the cipher->algo branch in
 * hbre/secure_storage/.../hb_st_api_qnx.c::hb_st_file_encrypt. */
#define TA_ALGO_AES_ECB         0U
#define EN_MODE_DECRYPT         1U

/* Paths and key descriptions */
#define ROOT_CERT_RPMB_PATH  "/storage/secure/RB_SEC_STORAGE_4"
#define ENC_KEY_RPMB_PATH    "/storage/secure/encryptKeyForCert"
#define ENC_KEY_DESC         "cert_verify_enc_key"

/* Buffer sizes: the encryptKeyForCert blob is ~176B in practice, so
 * 1 KiB is more than enough; the root cert blob is ~2.1 KiB, so 8 KiB
 * leaves plenty of headroom. */
#define KEY_BUF_SIZE         1024U
#define CERT_BUF_SIZE        (8U * 1024U)

TEE_Result verify_cert_chain_from_rpmb(const uint8_t *chain_buf,
                                        size_t chain_len,
                                        uint32_t *out_flags);

#endif /* CERT_VERIFY_TA_H_ */
