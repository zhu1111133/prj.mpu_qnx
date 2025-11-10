/**
 * @file hb_secure_save_ta.h
 *
 * @NO{S21E05C03}
 * @ASIL{B}
 */

#ifndef __HB_KM_CORE_H__
#define __HB_KM_CORE_H__
#if 1
//#include <stdbool.h>
//#include <trace.h>
//#include <util.h>
#endif

#include <string.h>
#include <malloc.h>

#include <stdlib.h>
#include <inttypes.h>
#include <tee_api.h>
#include <tee_api_types.h>
#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>
#include <utee_syscalls.h>
#include <utee_defines.h>

#include "mbedtls/pk.h"
#include "mbedtls/base64.h"
#include "mbedtls/asn1.h"
#include "mbedtls/pem.h"
#include "mbedtls/cipher.h"
#include "mbedtls/rsa.h"
#include "mbedtls/ecp.h"
#include "mbedtls/ecdsa.h"
#include <mbedtls/bignum.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

#ifndef MAX
#define MAX(A, B) ((A) > (B) ? (A) : (B))
#endif

#ifndef MIN
#define MIN(A, B) ((A) < (B) ? (A) : (B))
#endif

// #ifndef ROUNDUP
// #define ROUNDUP(x, y)   ((((x) + (y) - 1u) / (y)) * (y))
// #endif
/**
 * @def HB_KDF_HASH_CMD_LEN
 * kdf param cmd length
 */ 
#define HB_KDF_HASH_CMD_LEN     8
/**
 * @def HB_KDF_HASH_NAME_LEN
 * kdf param name length
 */ 
#define HB_KDF_HASH_NAME_LEN    16
/**
 * @def HB_KDF_MAX_PASSWD_LEN
 * kdf param passwd length
 */ 
#define HB_KDF_MAX_PASSWD_LEN   32
/**
 * @def HB_KDF_MAX_SALT_LEN
 * kdf param salt length
 */ 
#define HB_KDF_MAX_SALT_LEN     32
/**
 * @def HB_MAX_PATH_LEN
 * max key name length
 */ 
#define HB_MAX_PATH_LEN         128u

#define CONFIG_RSA_4096

#if defined(CONFIG_RSA_8192)
#define HSM_KEY_ELT_SIZE_MAX 128u
#define HSM_KM_RSA_MAX_BIT   8192u
#elif defined(CONFIG_RSA_4096)
#define HSM_KEY_ELT_SIZE_MAX 64u
#define HSM_KM_RSA_MAX_BIT   4096u
#elif defined(CONFIG_RSA_3072)
#define HSM_KEY_ELT_SIZE_MAX 48u
#define HSM_KM_RSA_MAX_BIT   3072u
#else
#define HSM_KEY_ELT_SIZE_MAX 32u
#define HSM_KM_RSA_MAX_BIT   2048u
#endif

#define HSM_RSA_PUB_N_SIZEW_MAX     (HSM_KEY_ELT_SIZE_MAX * 2u)  /**< N element size in word of RSA */
#define HSM_RSA_PUB_E_SIZEW_MAX     8u                          /**< E element size in word of RSA */
#define HSM_RSA_PRIV_P_SIZEW_MAX    HSM_KEY_ELT_SIZE_MAX        /**< P element size in word of RSA */
#define HSM_RSA_PRIV_Q_SIZEW_MAX    HSM_KEY_ELT_SIZE_MAX        /**< Q element size in word of RSA */
#define HSM_RSA_PRIV_DP_SIZEW_MAX   HSM_KEY_ELT_SIZE_MAX        /**< DP element size in word of RSA */
#define HSM_RSA_PRIV_DQ_SIZEW_MAX   HSM_KEY_ELT_SIZE_MAX        /**< DQ element size in word of RSA */
#define HSM_RSA_PRIV_QINV_SIZEW_MAX HSM_KEY_ELT_SIZE_MAX        /**< QINV element size in word of RSA */

/**
* @def HSM_RSA_KEY_SIZEW_MAX
* MAX size in word of RSA
*/
#define HSM_RSA_KEY_SIZEW_MAX \
    (2u * HSM_RSA_PUB_N_SIZEW_MAX + HSM_RSA_PUB_E_SIZEW_MAX + HSM_RSA_PRIV_P_SIZEW_MAX * 5u)


#define HSM_ECC_PARAM_SIZEW_MAX  17u   /**< Param size in word of ECC */
#define HSM_ECC_KEY_SIZEW_MAX   (HSM_ECC_PARAM_SIZEW_MAX * 3u) /**< Param size in word of ECC */
#define HSM_ECC_KEY_SIZEB_MAX   (HSM_ECC_KEY_SIZEW_MAX<<2) /**< Param size in word of ECC */
#define HSM_KM_ECC_MAX_BIT      (HSM_ECC_KEY_SIZEW_MAX<<5)

#define HSM_ECC_PUB_SIZEB_MAX  (136) /**< Size of ECC public key.132(x+y):4byte align 68;x/y element 4byte align :68*2;*/
#define HSM_ECC_PRI_SIZEB_MAX  (68)  /**<Size of ECC private key. 66: 4byte align 68;*/

#define HSM_SM2_PUB_SIZEB       65u                            /**< Size in byte of public SM2 key */
#define HSM_SM2_PUB_SIZEW  	((HSM_SM2_PUB_SIZEB+3u) / 4u)  /**< Size in word of public SM2 key */
#define HSM_SM2_PRI_SIZEB       32u                            /**< Size in byte of private SM2 key */
#define HSM_SM2_PRI_SIZEW       (HSM_SM2_PRI_SIZEB / 4u)       /**< Size in word of private SM2 key */

#define HSM_SM9_PUB_MENC_SIZEB          64u                     /**< Size in byte of public enc master SM9 key */
#define HSM_SM9_PUB_MENC_SIZEW   (HSM_SM9_PUB_MENC_SIZEB / 4u)  /**< Size in word of public enc master SM9 key */
#define HSM_SM9_PRI_MENC_SIZEB          32u                     /**< Size in byte of private enc master SM9 key */
#define HSM_SM9_PRI_MENC_SIZEW   (HSM_SM9_PRI_MENC_SIZEB / 4u)  /**< Size in word of private enc master SM9 key */
#define HSM_SM9_PUB_MSIGN_SIZEB         128u                    /**< Size in byte of public sign master SM9 key */
#define HSM_SM9_PUB_MSIGN_SIZEW  (HSM_SM9_PUB_MSIGN_SIZEB / 4u) /**< Size in word of public sign master SM9 key */
#define HSM_SM9_PRI_MSIGN_SIZEB         32u                     /**< Size in byte of private sign master SM9 key */
#define HSM_SM9_PRI_MSIGN_SIZEW  (HSM_SM9_PRI_MSIGN_SIZEB / 4u) /**< Size in word of private sign master SM9 key */
#define HSM_SM9_PUB_MEXC_SIZEB          64u                     /**< Size in byte of public exchange master SM9 key */
#define HSM_SM9_PUB_MEXC_SIZEW   (HSM_SM9_PUB_MEXC_SIZEB / 4u)  /**< Size in word of public exchange master SM9 key */
#define HSM_SM9_PRI_MEXC_SIZEB          32u                     /**< Size in byte of private exchange master SM9 key */
#define HSM_SM9_PRI_MEXC_SIZEW   (HSM_SM9_PRI_MEXC_SIZEB / 4u)  /**< Size in word of private exchange master SM9 key */
#define HSM_SM9_PUB_TEXC_SIZEB          64u                     /**< Size in byte of public exchange tmp SM9 key */
#define HSM_SM9_PUB_TEXC_SIZEW   (HSM_SM9_PUB_TEXC_SIZEB / 4u)  /**< Size in word of public exchange tmp SM9 key */
#define HSM_SM9_PRI_TEXC_SIZEB          32u                     /**< Size in byte of private exchange tmp SM9 key */
#define HSM_SM9_PRI_TEXC_SIZEW   (HSM_SM9_PRI_TEXC_SIZEB / 4u)  /**< Size in word of private exchange tmp SM9 key */

#define HSM_SM9_TEXC_IDB_MAXB     (2048)

#define HSM_P160_BIT       160u               /**< Size in bit of NIST-P-160 curve key */
#define HSM_P160_SIZEW (HSM_P160_BIT / 32u)   /**< Size in word of NIST-P-160 curve key*/
#define HSM_P192_BIT       192u               /**< Size in bit of NIST-P-192 curve key */
#define HSM_P192_SIZEW (HSM_P192_BIT / 32u)   /**< Size in word of NIST-P-192 curve key*/
#define HSM_P224_BIT       224u               /**< Size in bit of NIST-P-224  curve key */
#define HSM_P224_SIZEW (HSM_P224_BIT / 32u)   /**< Size in word of NIST-P-224 curve key*/
#define HSM_P256_BIT       256u               /**< Size in bit of NIST-P-256 curve key */
#define HSM_P256_SIZEW (HSM_P256_BIT / 32u)   /**< Size in word of NIST-P-256 curve key*/
#define HSM_P384_BIT       384u               /**< Size in bit of NIST-P-384  curve key */
#define HSM_P384_SIZEW (HSM_P384_BIT / 32u)   /**< Size in word of NIST-P-384 curve key*/
#define HSM_P521_BIT        521u              /**< Size in bit of NIST-P-521 curve key */
#define HSM_P521_SIZEW (544u / 32u)   /**< Size in word of NIST-P-521 curve key*/
#define HSM_BRAINPOOLP160R1_BIT       160u    /**< Size in word of brainpoolP160r1 curve key*/
#define HSM_BRAINPOOLP160R1_SIZEW (HSM_BRAINPOOLP160R1_BIT / 32)  // 5 words of 32-bits
#define HSM_BRAINPOOLP224R1_BIT       224u    /**< Size in word of brainpoolP224r1 curve key*/
#define HSM_BRAINPOOLP224R1_SIZEW (HSM_BRAINPOOLP224R1_BIT / 32)  // 7 words of 32-bits
#define HSM_BRAINPOOLP256R1_BIT       256u    /**< Size in word of brainpoolP256r1 curve key*/
#define HSM_BRAINPOOLP256R1_SIZEW (HSM_BRAINPOOLP256R1_BIT / 32)  // 8 words of 32-bits
#define HSM_BRAINPOOLP192R1_BIT       192u    /**< Size in word of brainpoolP192r1 curve key*/
#define HSM_BRAINPOOLP192R1_SIZEW (HSM_BRAINPOOLP192R1_BIT / 32)  // 6 words of 32-bits
#define HSM_BRAINPOOLP384R1_BIT       384u    /**< Size in word of brainpoolP384r1 curve key*/
#define HSM_BRAINPOOLP384R1_SIZEW (HSM_BRAINPOOLP384R1_BIT / 32)  // 12 words of 32-bits
#define HSM_BRAINPOOLP512R1_BIT       512u    /**< Size in word of brainpoolP512r1 curve key*/
#define HSM_BRAINPOOLP512R1_SIZEW (HSM_BRAINPOOLP512R1_BIT / 32)  // 16 words of 32-bits

#define HSM_ED25519_KEY_SIZEB          32u                   /**< Size in bytes of ed25519 key*/
#define HSM_ED25519_KEY_SIZEW          8u
#define HSM_ED25519_PRIV_KEY_SIZEB   HSM_ED25519_KEY_SIZEB  /**< Size in bytes of ed25519 private key*/
#define HSM_ED25519_PRIV_KEY_SIZEW   HSM_ED25519_KEY_SIZEW
#define HSM_ED25519_PUB_KEY_SIZEB    HSM_ED25519_KEY_SIZEB  /**< Size in bytes of ed25519 public key*/
#define HSM_ED25519_PUB_KEY_SIZEW    HSM_ED25519_KEY_SIZEW
#define HSM_ED25519_SIGN_BYTE_LEN    64u                     /**< Size in bytes of ed25519 sign*/
#define HSM_ED25519_SIGN_WORD_LEN    16u

#define X448_PARAM_KEY_BYTE_LEN   56u
#define X448_PARAM_KEY_WORD_LEN   14u
#define X448_PRIVATE_KEY_BYTE_LEN X448_PARAM_KEY_BYTE_LEN
#define X448_PRIVATE_KEY_WORD_LEN X448_PARAM_KEY_WORD_LEN
#define X448_PUBLIC_KEY_BYTE_LEN  X448_PARAM_KEY_BYTE_LEN
#define X448_PUBLIC_KEY_WORD_LEN  X448_PARAM_KEY_WORD_LEN
#define ED448_PARAM_KEY_BYTE_LEN   57u
#define ED448_PARAM_KEY_WORD_LEN   15u
#define ED448_PRIVATE_KEY_BYTE_LEN ED448_PARAM_KEY_BYTE_LEN
#define ED448_PRIVATE_KEY_WORD_LEN ED448_PARAM_KEY_WORD_LEN
#define ED448_PUBLIC_KEY_BYTE_LEN  ED448_PARAM_KEY_BYTE_LEN
#define ED448_PUBLIC_KEY_WORD_LEN  ED448_PARAM_KEY_WORD_LEN
#define ED448_SIGNATURE_BYTE_LEN   114u
#define ED448_SIGNATURE_WORD_LEN   29u

#define HSM_KEY_SIZEW_MAX (MAX(HSM_RSA_KEY_SIZEW_MAX, HSM_ECC_KEY_SIZEW_MAX))           /**< MAX size in word of asym key */

#define HSM_KEY_SIZE_MAX (HSM_KEY_SIZEW_MAX * 4u)

#define HSM_RSA_PUB_N_OFFSET     0                                                    /**< N element offset of stored RSA key */
#define HSM_RSA_PUB_E_OFFSET     (HSM_RSA_PUB_N_OFFSET + HSM_RSA_PUB_N_SIZEW_MAX)     /**< E element offset of stored RSA key */
#define HSM_RSA_PRIV_P_OFFSET    (HSM_RSA_PUB_E_OFFSET + HSM_RSA_PUB_E_SIZEW_MAX)     /**< P element offset of stored RSA key */
#define HSM_RSA_PRIV_Q_OFFSET    (HSM_RSA_PRIV_P_OFFSET + HSM_RSA_PRIV_P_SIZEW_MAX)   /**< Q element offset of stored RSA key */
#define HSM_RSA_PRIV_DP_OFFSET   (HSM_RSA_PRIV_Q_OFFSET + HSM_RSA_PRIV_Q_SIZEW_MAX)   /**< DP element offset of stored RSA key */
#define HSM_RSA_PRIV_DQ_OFFSET   (HSM_RSA_PRIV_DP_OFFSET + HSM_RSA_PRIV_DP_SIZEW_MAX) /**< DQ element offset of stored RSA key */
#define HSM_RSA_PRIV_QINV_OFFSET (HSM_RSA_PRIV_DQ_OFFSET + HSM_RSA_PRIV_DQ_SIZEW_MAX) /**< QINV element offset of stored RSA key */

#define HSM_ECC_PUB_OFFSET        0                                                   /**< Public key offset of stored ECC key */
#define HSM_ECC_PRI_OFFSET       (HSM_ECC_PUB_OFFSET+HSM_ECC_PRI_SIZEB_MAX)           /**< Private key offset of stored ECC key */

#define HSM_KM_SYM_MAX_BYTES    64u   /**< MAX size in bytes of asym key,1024bits */
#define HSM_KM_SYM_MAX_WORD     16u   /**< MAX size in word of asym key,1024bits */
#define HSM_KM_SYM_MAX_BIT      512u  /**< MAX size in bit of asym key,1024bits */

#define HSM_KM_SYM_PORT_MAXB  (ROUNDUP((HSM_KM_SYM_MAX_WORD+8)<<2,16))   /**< MAX size in bytes of import Sym key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_RSA_PORT_MAXB  (ROUNDUP((HSM_RSA_KEY_SIZEW_MAX+8)<<2,16)) /**< MAX size in bytes of import Rsa key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_ECC_PORT_MAXB  (ROUNDUP((HSM_ECC_KEY_SIZEW_MAX+8)<<2,16)) /**< MAX size in bytes of import Ecc key, key material+SHA256 digest;must be align 16 */

#define HSM_RSA_CRT_ELM_N      0u
#define HSM_RSA_CRT_ELM_E      1u
#define HSM_RSA_CRT_ELM_P      2u
#define HSM_RSA_CRT_ELM_Q      3u
#define HSM_RSA_CRT_ELM_DP     4u
#define HSM_RSA_CRT_ELM_DQ     5u
#define HSM_RSA_CRT_ELM_QP     6u
#define HSM_RSA_CRT_ELM_D      7u
#define HSM_RSA_CRT_ELM_NUM    8u

#define HSM_ECC_ELM_X          0u
#define HSM_ECC_ELM_Y          1u
#define HSM_ECC_ELM_D          2u
#define HSM_ECC_ELM_NUM        4u

/**
 * @def HB_KEY_ENC_TYPE_DER
 * Key encode type
 */ 
#define HB_KEY_ENC_TYPE_DEF     0 /* Defualt:PEM */
#define HB_KEY_ENC_TYPE_DER     1
#define HB_KEY_ENC_TYPE_PEM     2
#define HB_KEY_ENC_TYPE_RAW     3

typedef int64_t key_serial_t;
#define HB_INVALID_KEY_ID      (-1)
/**
 * @def hsm_key_usage_t
 * The key usage type
 */
typedef uint16_t hsm_key_usage_t;
#define HB_KEY_USAGE_GENERAL           ((hsm_key_usage_t)0) /**< use for keyimage update */
#define HB_KEY_USAGE_KIMAGE_UP         ((hsm_key_usage_t)1) /**< use for keyimage update */
#define HB_KEY_USAGE_SBL_SECBOOT       ((hsm_key_usage_t)2) /**< use for boot sbl */
#define HB_KEY_USAGE_BL31_SECBOOT      ((hsm_key_usage_t)3) /**< use for boot bl31 */
#define HB_KEY_USAGE_OPTEE_SECBOOT     ((hsm_key_usage_t)4) /**< use for boot optee */
#define HB_KEY_USAGE_UBOOT_SECBOOT     ((hsm_key_usage_t)6) /**< use for boot uboot */
#define HB_KEY_USAGE_LOAD_BPU          ((hsm_key_usage_t)7) /**< use for load bpu model */
#define HB_KEY_USAGE_LOAD_TA           ((hsm_key_usage_t)8) /**< NA Reserved for future */
#define HB_KEY_USAGE_IMPORT_KEY        ((hsm_key_usage_t)9) /**< use for import key */

/**
 * @def hsm_key_flag_t
 * The key rights type
 */
typedef uint16_t hsm_key_flag_t;
#define HB_KF_FUNC_ENCRYPT             ((hsm_key_flag_t)1 << 0) /**< The key use for encrypt */
#define HB_KF_FUNC_DECRYPT             ((hsm_key_flag_t)1 << 1) /**< The key use for decrypt */
#define HB_KF_FUNC_SIGN                ((hsm_key_flag_t)1 << 2) /**< The key use for sign */
#define HB_KF_FUNC_VERIFY              ((hsm_key_flag_t)1 << 3) /**< The key use for verify */
#define HB_KF_FUNC_EXCHANGE            ((hsm_key_flag_t)1 << 4) /**< The key use for exchange */
#define HB_KF_FUNC_DERIVE              ((hsm_key_flag_t)1 << 5) /**< The key use for derive */
#define HB_KF_FUNC_AUTHORIZATION       ((hsm_key_flag_t)1 << 6) /**< The key use for authorization */
#define HB_KF_ACCESS_WRITE_PROT        ((hsm_key_flag_t)1 << 7) /**< The key slot can be written */
#define HB_KF_ACCESS_DEBUG_PROT        ((hsm_key_flag_t)1 << 8) /**< NA Reserved for future */
#define HB_KF_ACCESS_EXPORTABLE        ((hsm_key_flag_t)1 << 9) /**< The key slot can be readed */
#define HB_KF_FUNC_MAC                 ((hsm_key_flag_t)1 << 10) /**< The key use for mac */

#define HB_KM_HEAD_MAGIC        0x6b646174

/**
* @def HB_KF_USAGE_MASK
* The Key Usage flags mask
*/
#define HB_KF_USAGE_MASK   \
       (HB_KF_FUNC_ENCRYPT | HB_KF_FUNC_DECRYPT | HB_KF_FUNC_SIGN | HB_KF_FUNC_VERIFY | \
        HB_KF_FUNC_EXCHANGE | HB_KF_FUNC_DERIVE | HB_KF_FUNC_AUTHORIZATION | HB_KF_ACCESS_WRITE_PROT |\
		HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE | HB_KF_FUNC_MAC)

/**
* @def hsmKeyFlags_t
* The Key Access flags mask
*/
#define HB_KF_ACCESS_MASK  (HB_KF_ACCESS_WRITE_PROT | HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE)
/* KEY PORT FLAGS */
#define HB_KF_PORT_KEYINFO             (1u << 13) /**< KeyInfo Must be in container */
#define HB_KF_PORT_PUBKEY              (1u << 14) /**< KeyInfo Must be in container */

/**
 * @struct hb_key_perm
 * @brief Describe key rights
 * @NO{S06E02C01}
 */
typedef struct {
	uint16_t key_flags; /**< HB_KF_FUNC_ENCRYPT */
	uint16_t key_usage; /**< HB_KEY_USAGE_SBL_SECBOOT */	
	uint32_t reserved;
} hb_key_perm;

typedef struct {
	uint32_t key_magic;
	uint32_t key_type;
	uint32_t key_size;
	uint32_t key_curve;
	uint32_t key_datalen;
	uint8_t  key_data[0];
} hb_key_header;

//#define EXPORT_KEY_MAGIC 0xe477cea9

typedef struct 
{
	uint8_t         *p_kctner;    /**< Address of the key container. p_kctner=KeyMaterial|Digest*/

	uint8_t         *p_key[3];  /**<          INPUT: Pointer to key values.
									*           A asymmetric private key should always be imported together with the public key.
									*           - p_key[0]:align 4 bytes
									*              - RSA public modulus n (big-endian).n=HSM_RSA_PUB_N_SIZEW_MAX
									*              - ECC the x- and y-coordinate of the public key must be passed one after another
									*                    (the byte length of the stored value of the public key must be twice the byte length of the prime p)
									*              - ED25519 point x.
									*           - p_key[1]: HSM_RSA_PUB_E_SIZEW_MAX
									*              - RSA public exponent e (big-endian).
									*				- RSA e=HSM_RSA_PUB_E_SIZEW_MAX
									*              - ECC/ED25519 private scalar (big-endian).
									*           - p_key[2]:
									*              - RSA private exponent d (big-endian).HSM_RSA_PRIV_P_SIZEW_MAX
									*				- RSA p/q/dp/dq/qinv=HSM_RSA_PRIV_P_SIZEW_MAX|HSM_RSA_PRIV_Q_SIZEW_MAX|HSM_RSA_PRIV_DP_SIZEW_MAX|HSM_RSA_PRIV_DQ_SIZEW_MAX|HSM_RSA_PRIV_QINV_OFFSET
									*              - The symmetric key (e.g AES, HMAC).
									*/
	uint16_t         kctner_Len;  /**< The container length. */

	uint16_t         key_len[3]; /**< @brief   INPUT: The length in bytes for the above key values in the same order. <br>
									*                   Note that keyInfo.keyBitLen specifies the key length in bits.*/
	uint16_t         auth_len[2]; /** @brief   INPUT: Byte length(s) of the authentication tag(s).
									*                   @note
									*                   - For MAC and RSA signature,  only authLen[0] is used.
									*                   - Both lengths are used for (R,S) (ECC or ED25519). */

	uint8_t          *p_auth[2]; /** @brief   INPUT: Address(es) to authentication tag.
								*                   @note
								*                   - For MAC and RSA signature,  only pAuth[0] is used.
								*                   - Both pointers are used for (R,S) (ECC or ED25519). */
} hb_key_container;
/**
 * @struct hb_key_gen_req
 * @brief Describe key generate
 * @NO{S06E02C01}
 */
typedef struct
{
	uint32_t         key_type; /**< key type; example:HB_KM_KEY_TYPE_AES */
	uint32_t         key_bit_len; /**< key length in bit */
	uint32_t         key_curve; /* ecc curve */
	char             key_name[HB_MAX_PATH_LEN]; /**< key name */
	hb_key_perm      key_perm; /**< key rigths */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */
    uint32_t         reserved[3]; /**< reserve for future */
} hb_key_gen_req;

/**
 * @struct hb_key_revoke_req
 * @brief Describe key delete
 * @NO{S06E02C01}
 */
typedef struct
{
    key_serial_t  key_id; /**< delete the key */
} hb_key_revoke_req;

/**
 * @struct hb_key_import_req
 * @brief Describe import key material
 * @NO{S06E02C01}
 */
typedef struct
{
	uint32_t         key_type; /**< key type; example:HB_KM_KEY_TYPE_AES */
	uint32_t         key_bit_len; /**< key length in bit */
	uint32_t         key_curve; /* ecc curve */
	char             key_name[HB_MAX_PATH_LEN];	/**< key name;allow to be "\0" */
	hb_key_perm      key_perm; /**< key rigths */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */
	uint8_t*         key_data_addr;    /**< INPUT: Pointer to key values.
										* - key_data_addr:align 4 bytes
										*   - The symmetric key (e.g AES, HMAC):(align 4 bytes)
										*   - RSA public (big-endian):n(align 4 bytes)|e(align 4 bytes)
										* 	- RSA private(big-endian):n(align 4 bytes)|e(align 4 bytes)|p(align 4 bytes)|q(align 4 bytes)|dp(align 4 bytes)|dq(align 4 bytes)|qinv(align 4 bytes)
										*   - ECC public: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes)
										*	- ECC private: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes) | priv(align 4 bytes)
										*   - EDDSA public:public(align 4 bytes) .
										*   - EDDSA private:public(align 4 bytes) | private(align 4 bytes) .
										*/
    uint32_t         key_data_len; /**< length of import data */
    uint8_t*         key_digest_addr;  /**< NA:addr of key digest */
    uint32_t         key_digest_len;  /**< NA:length of key digest */
	uint32_t         key_import_flag; /**< NA:flags of key import */
	uint8_t		key_workspace;
    uint8_t         reserved[3];
} hb_key_import_req;

/**
 * @struct hb_key_export_req
 * @brief Describe import key material
 * @NO{S06E02C01}
 */
typedef struct
{
 	key_serial_t	 key_id;
	uint32_t 		 key_type; /**<out key type */
	uint32_t 		 key_bit_len; /**<out key length in bit */
	uint32_t   		 key_curve; /**<out ecc curve type */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */

    uint8_t*         key_data_addr;  /**< INPUT: Pointer to key values.
										* - key_data_addr:align 4 bytes
										*   - The symmetric key (e.g AES, HMAC):(align 4 bytes)
										*   - RSA public (big-endian):n(align 4 bytes)|e(align 4 bytes)
										* 	- RSA private(big-endian):n(align 4 bytes)|e(align 4 bytes)|p(align 4 bytes)|q(align 4 bytes)|dp(align 4 bytes)|dq(align 4 bytes)|qinv(align 4 bytes)
										*   - ECC public: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes)
										*	- ECC private: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes) | priv(align 4 bytes)
										*   - EDDSA public:public(align 4 bytes) .
										*   - EDDSA private:public(align 4 bytes) | private(align 4 bytes) .
										*/
    uint32_t         key_data_len; /**< length of export data */
	uint32_t         key_export_flag; /**< NA */
} hb_key_export_req;

/**
 * @struct hb_key_update_req
 * @brief Describe import key material
 * @NO{S06E02C01}
 */
typedef struct
{
	key_serial_t     key_id; /**< update the key */
	uint32_t         key_type;  /**< NA */
	uint32_t         key_bit_len;  /**< NA */
	uint32_t         key_curve;	/* NA;ecc curve */
	uint32_t         key_format; /* HB_KEY_ENC_TYPE_DEF default pem */
    uint8_t*         key_data_addr;  /**< src addr of key material for updating */
    uint32_t         key_data_len; /**< length of updating data */
    uint32_t         reserved; /**< reserve for future*/
} hb_key_update_req;

/**
 * @struct hb_key_search_req
 * @brief Describe search a key by key name
 * @NO{S06E02C01}
 */
typedef struct
{
	key_serial_t     key_id_target; /**< the result of search */
	char             key_name[HB_MAX_PATH_LEN]; /**< search the key name */
    uint32_t         reserved;
} hb_key_search_req;

/**
 * @struct hb_key_derive_req
 * @brief Describe derive fde key
 * @NO{S06E02C01}
 */
typedef struct
{
	uint8_t   passwd[HB_KDF_MAX_PASSWD_LEN];  /**< passwd */
	uint8_t   salt[HB_KDF_MAX_SALT_LEN];  /**< salt value */
	uint8_t   fde_data[HB_KDF_MAX_SALT_LEN];  /**< salt value */
	uint32_t  interation;  /**< interation:default:2 */
	uint32_t  key_len; /* default:HB_KDF_FDE_KEY_LEN 32bytes*/
} hb_pbkdf2_fde_scheme;

typedef struct
{
    key_serial_t      	 src_keyId;   /**< The source key slot id used for the operation (shared secret) */
    uint32_t             hash_algo;   /**< INPUT: The hash algorithm for HMAC. */
    uint32_t             iterations; /**< INPUT: The number of Iterations to be performed. */
    uint32_t             salt_length; /**< INPUT: Length of the salt. It must be < 8192 bytes. */
    uint8_t              *salt_addr;   /**< INPUT: A salt; 16 bytes or longer (randomly generated) */
} hb_pbkdf2_scheme;
/**
 * @struct hsm_kdf_common_params
 * @brief Describe the srvice use to deriving a cryptographic key .
 * @NO{S06E11C01}
 */
typedef struct
{
    key_serial_t         src_keyId;    /**< The source key slot id used for the operation (shared secret) */
	uint32_t			 hash_algo;    /**< INPUT: The hash algorithm for HMAC. */
    uint32_t             info_length;  /**< @brief INPUT: Length of the pInfo. It must be <= 256 bytes. */
    uint8_t              *info_addr;    /**< @brief INPUT: The Info. */
} hb_kdf_common_params;

typedef hb_kdf_common_params hb_ansx963_scheme;
/**
 * @struct Hsm_DeriveKeyReqType
 * @brief Describe the srvice used to derives one or more secret keys from a secret value.
 * The key material can be derived only in #HSM_KEY_TYPE_SHARED_SECRET slots (specified as srcKeyID),
 * which can not be exported outside HSM. 
 * @NO{S06E11C01}
 */
typedef struct
{
    //key_serial_t         target_key_id;;   /**< Input params for deriving a key;(The key material length to be derived must be >= 16 bytes and <= slot size)*/
 	uint32_t             kdf_type;   /**< Input key derivation algorithm:HB_KDF_ALGO_PBKDF2HMAC*/
 	uint32_t             reserved;
    union
    {
        hb_pbkdf2_scheme   pbkdf_scheme; /**< Input dkf scheme */
		hb_pbkdf2_fde_scheme fde_schme;
		hb_ansx963_scheme  x963_scheme; /**< Input dkf scheme */
    } Sch;
} hb_key_derive_req;

/* NA :reserve for future*/
typedef struct
{
	key_serial_t     key_id;
	hb_key_perm      key_perm;
} hb_key_perm_req;

/**
 * @struct hb_key_info_req
 * @brief Describe the srvice used to get a key info.
 * @NO{S06E11C01}
 */
typedef struct
{
	key_serial_t key_id; /**< key id from hsm */
	uint32_t key_type; /**< key type */
	uint32_t key_bit_len; /**< key length in bit */
	uint32_t key_curve;
	uint32_t reserved;
} hb_key_info_req;

/**
 * @struct hb_key_desc
 * @brief Describe key manager
 * @NO{S06E02C01}
 */
typedef struct {
	uint32_t magic; /**< magic naumber. HB_KM_HEAD_MAGIC. */
	uint32_t version; /**< NA */
	union 
	{
		hb_key_gen_req                 gen_req;    /**< generate a key request. */
		hb_key_revoke_req              revoke_req; /**< revoke a key request. */
		hb_key_import_req       	   import_req; /**< import a key request. */
		hb_key_export_req        	   export_req; /**< export a key request. */
		hb_key_update_req        	   update_req; /**< update a key request. */
		hb_key_search_req        	   search_req; /**< search a key request. */	 
		hb_key_derive_req       	   derive_req; /**< derive a key request. */
		hb_key_info_req                info_req;   /**< get key properties. */
	} srv;
} hb_key_desc;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#if 0
TEE_Result hb_km_parse_key(uint8_t **p_data, mbedtls_pk_context *pk_ctx, char *buffer,uint32_t bufsize, uint32_t key_type);
#endif
TEE_Result hb_km_encode_key(hb_key_export_req *export_req, uint8_t *in_buf, uint32_t in_len, uint8_t *out_buf, uint32_t *out_len);
TEE_Result hb_km_decode_key(hb_key_import_req *import_req, uint8_t **out_buf, uint32_t *out_len);
#endif /* __HB_KM_CORE_H__ */
