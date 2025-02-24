/**
 * @file hb_key_manager.h
 *
 * @NO{S06E02C01}
 * @ASIL{B}
 */

#ifndef __HB_KEY_CORE_H__
#define __HB_KEY_CORE_H__
#include <sys/un.h>
#include <pthread.h>
#include <fcntl.h>
#include <stdint.h>
#include <unistd.h>
#include <signal.h>
#include <malloc.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include "hb_key_manager.h"
/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
#define HB_KEY_SUCCESS         0
#define HB_KEY_ERR             0xff

#ifndef MAX
#define MAX(A, B) ((A) > (B) ? (A) : (B))
#endif

#ifndef MIN
#define MIN(A, B) ((A) < (B) ? (A) : (B))
#endif

#ifndef ROUNDUP
#define ROUNDUP(x, a)   (((x) + ((a) - 1)) & (~((a) - 1)))
#endif

/**
 * @def HB_KM_KEY_TYPE_AES
 * key type AES
 */
#define HB_KM_KEY_TYPE_AES			0xA0000010
/**
 * @def HB_KM_KEY_TYPE_DES
 * key type DES
 */
#define HB_KM_KEY_TYPE_DES			0xA0000011
/**
 * @def HB_KM_KEY_TYPE_DES3
 * key type DES3
 */
#define HB_KM_KEY_TYPE_DES3			0xA0000013
/**
 * @def HB_KM_KEY_TYPE_SM4
 * key type SM4
 */
#define HB_KM_KEY_TYPE_SM4          0xA0000014
/**
 * @def HB_KM_KEY_TYPE_HMAC_SHA1
 * key type HMAC_SHA1
 */
#define HB_KM_KEY_TYPE_HMAC_SHA1	0xA0000002
/**
 * @def HB_KM_KEY_TYPE_HMAC_SHA256
 * key type HMAC_SHA256
 */
#define HB_KM_KEY_TYPE_HMAC_SHA256	0xA0000004
/**
 * @def HB_KM_KEY_TYPE_HMAC_SHA512
 * key type HMAC_SHA512
 */
#define HB_KM_KEY_TYPE_HMAC_SHA512	0xA0000006
/**
 * @def HB_KM_KEY_TYPE_RSA_PUBKEY
 * key type RSA public
 */
#define HB_KM_KEY_TYPE_RSA_PUBKEY	0xA0000030
/**
 * @def HB_KM_KEY_TYPE_RSA_KEYPAIR
 * key type RSA
 */
#define HB_KM_KEY_TYPE_RSA_KEYPAIR	0xA1000030
/**
 * @def HB_KM_KEY_TYPE_ECDSA_PUBKEY
 * key type ECDSA public
 */
#define HB_KM_KEY_TYPE_ECDSA_PUBKEY	0xA0000041
/**
 * @def HB_KM_KEY_TYPE_ECDSA_KEYPAIR
 * key type ECDSA
 */
#define HB_KM_KEY_TYPE_ECDSA_KEYPAIR	          0xA1000041
#define HB_KM_KEY_TYPE_ECDH_PUBLIC_KEY            0xA0000042
#define HB_KM_KEY_TYPE_ECDH_KEYPAIR               0xA1000042
/**
 * @def HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY
 * key type ED25519 public
 */
#define HB_KM_KEY_TYPE_ED25519_PUBLIC_KEY    0xA0000043
/**
 * @def HB_KM_KEY_TYPE_ED25519_KEYPAIR
 * key type ED25519
 */
#define HB_KM_KEY_TYPE_ED25519_KEYPAIR       0xA1000043
/**
 * @def HB_KM_KEY_TYPE_X25519_PUBLIC_KEY
 * key type X25519 public
 */
#define HB_KM_KEY_TYPE_X25519_PUBLIC_KEY  0xA0000044
/**
 * @def HB_KM_KEY_TYPE_X25519_KEYPAIR
 * key type X25519 public
 */
#define HB_KM_KEY_TYPE_X25519_KEYPAIR             0xA1000044
#define HB_KM_KEY_TYPE_SM2_DSA_PUBLIC_KEY         0xA0000045
#define HB_KM_KEY_TYPE_SM2_DSA_KEYPAIR            0xA1000045
#define HB_KM_KEY_TYPE_SM2_KEP_PUBLIC_KEY         0xA0000046
#define HB_KM_KEY_TYPE_SM2_KEP_KEYPAIR            0xA1000046
#define HB_KM_KEY_TYPE_SM2_PKE_PUBLIC_KEY         0xA0000047
#define HB_KM_KEY_TYPE_SM2_PKE_KEYPAIR            0xA1000047

#define HB_KM_KEY_TYPE_SM9_DSA_PUBLIC_KEY         0xA000004a
#define HB_KM_KEY_TYPE_SM9_DSA_KEYPAIR            0xA100004a
#define HB_KM_KEY_TYPE_SM9_KEP_PUBLIC_KEY         0xA000004b
#define HB_KM_KEY_TYPE_SM9_KEP_KEYPAIR            0xA100004b
#define HB_KM_KEY_TYPE_SM9_PKE_PUBLIC_KEY         0xA000004c
#define HB_KM_KEY_TYPE_SM9_PKE_KEYPAIR            0xA100004c
#define HB_KM_KEY_TYPE_SM9_TEM_KEP_PUBLIC_KEY     0xA000004d
#define HB_KM_KEY_TYPE_SM9_TEM_KEP_KEYPAIR        0xA100004d

#define HB_KM_KEY_TYPE_GENERIC_SECRET             0xA0000000
#define HB_KM_KEY_TYPE_ED448_PUBLIC_KEY           0xA0000048
#define HB_KM_KEY_TYPE_ED448_KEYPAIR              0xA1000048
#define HB_KM_KEY_TYPE_X448_PUBLIC_KEY            0xA0000049
#define HB_KM_KEY_TYPE_X448_KEYPAIR               0xA1000049
#define HB_KM_KEY_TYPE_FDE_DERIVE_KEY             0xA00000EE

typedef struct
{
    uint32_t *n;  //!< Public modulus @f$n@f$.
    uint32_t *e;  //!< Public exponent @f$e@f$.
    uint32_t *d;  //!< Private exponent @f$d@f$.
    uint32_t *p;
    uint32_t *q;
    uint32_t *dp;
    uint32_t *dq;
    uint32_t *qinv;
    uint32_t size_n_in_words;  //!< Size of modulus @f$n@f$ in 32-bits words.
    uint32_t size_e_in_words;  //!< Size of public exponent @f$e@f$ in 32-bits words.
} hb_key_rsa_t;

typedef struct
{
    uint8_t *d;  //!< Public modulus @f$n@f$.
    uint8_t *x;  //!< Public modulus @f$n@f$.    
    uint8_t *y;  //!< Public exponent @f$e@f
    uint32_t size_priv_bytes;  //!< Size of modulus @f$n@f$ in 32-bits words.
    uint32_t size_pub_bytes;  //!< Size of public exponent @f$e@f$ in 32-bits words.
} hb_key_ec_t;

typedef struct
{
    uint8_t *priv;  //!< Public modulus @f$n@f$.
    uint8_t *pub;  //!< Public exponent @f$e@f$.
    uint32_t size_priv_bytes;  //!< Size of modulus @f$n@f$ in 32-bits words.
    uint32_t size_pub_bytes;  //!< Size of public exponent @f$e@f$ in 32-bits words.
} hb_key_ed_t;

TEEC_Result hb_km_key_revoke(key_serial_t key_id);
TEEC_Result hb_km_key_getinfo(key_serial_t key_id);
TEEC_Result hb_km_key_read_data(key_serial_t key_id, uint32_t key_format, uint8_t *out_buf, uint32_t *out_len,uint32_t is_pub);
key_serial_t hb_km_key_import_plain(uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, uint8_t *key_data,hb_key_perm *perm,
							 char *key_name, uint32_t key_format);
TEEC_Result hb_km_key_update_plain(uint32_t key_id, uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, uint8_t *key_data, uint32_t key_format);
key_serial_t hb_km_key_add_skcipher(uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, hb_key_perm *perm,
							 char *key_name, uint32_t key_format);
key_serial_t hb_km_key_add_akcipher(uint32_t key_type, uint32_t key_bit_len,
							 uint32_t key_curve, hb_key_perm *perm,
							 char *key_name, uint32_t key_format);
TEEC_Result hb_km_key_derive_fde(uint32_t iter_times);
TEEC_Result hb_km_key_derive_keyid(uint32_t kdf_type, key_serial_t key_id, uint32_t iter_times);
key_serial_t hb_km_key_searchkey(char *key_name);

void hb_km_dump_addr(char *s, unsigned char *p, int n);
void hb_km_dump_key_head(uint8_t *out_buf);
void hb_km_dump_key_info(uint8_t *out_buf);
#endif /* __HB_KEY_CORE_H__ */

