//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_key_manager.h
 *
 * @NO{S06E02C01}
 * @ASIL{B}
 */

#ifndef __HB_KEY_MANAGER_H__
#define __HB_KEY_MANAGER_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include "tee_client_api.h"
#include <hb_secure_save_ta.h>
#include "hb_st_key_manager.h"
/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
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
/**
 * @def HB_KM_HEAD_MAGIC
 * request of optee magic
 */
#define HB_KM_HEAD_MAGIC        0x6b646174

#if 0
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

#define HB_KM_KEY_TYPE_GENERIC_SECRET             0xA0000000 
#define HB_KM_KEY_TYPE_ED448_PUBLIC_KEY           0xA0000048
#define HB_KM_KEY_TYPE_ED448_KEYPAIR              0xA1000048
#define HB_KM_KEY_TYPE_X448_PUBLIC_KEY            0xA0000049
#define HB_KM_KEY_TYPE_X448_KEYPAIR               0xA1000049
#define HB_KM_KEY_TYPE_FDE_DERIVE_KEY             0xA00000EE

#endif

#define HB_KM_HASH_ALG_SHA1                            0x50000002
#define HB_KM_HASH_ALG_SHA224                          0x50000003
#define HB_KM_HASH_ALG_SHA256                          0x50000004
#define HB_KM_HASH_ALG_SHA384                          0x50000005
#define HB_KM_HASH_ALG_SHA512                          0x50000006
#define HB_KM_HASH_ALG_SHA3_224                        0x50000008
#define	HB_KM_HASH_ALG_SHA3_256                        0x50000009
#define	HB_KM_HASH_ALG_SHA3_384                        0x5000000A
#define	HB_KM_HASH_ALG_SHA3_512                        0x5000000B

#define CONFIG_RSA_4096

#if defined(CONFIG_RSA_8192)
#define HSM_KEY_ELT_SIZE_MAX 128
#define HSM_KM_RSA_MAX_BIT   8192
#elif defined(CONFIG_RSA_4096)
#define HSM_KEY_ELT_SIZE_MAX 64
#define HSM_KM_RSA_MAX_BIT   4096
#elif defined(CONFIG_RSA_3072)
#define HSM_KEY_ELT_SIZE_MAX 48
#define HSM_KM_RSA_MAX_BIT   3072
#else
#define HSM_KEY_ELT_SIZE_MAX 32
#define HSM_KM_RSA_MAX_BIT   2048
#endif

#define HSM_RSA_PUB_N_SIZEW_MAX     (HSM_KEY_ELT_SIZE_MAX * 2)  /**< N element size in word of RSA */
#define HSM_RSA_PUB_E_SIZEW_MAX     8                           /**< E element size in word of RSA */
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
    (2 * HSM_RSA_PUB_N_SIZEW_MAX + HSM_RSA_PUB_E_SIZEW_MAX + HSM_RSA_PRIV_P_SIZEW_MAX * 5)


#define HSM_ECC_PARAM_SIZEW_MAX  17   /**< Param size in word of ECC */
#define HSM_ECC_KEY_SIZEW_MAX   (HSM_ECC_PARAM_SIZEW_MAX * 3) /**< Param size in word of ECC */
#define HSM_ECC_KEY_SIZEB_MAX   (HSM_ECC_KEY_SIZEW_MAX<<2) /**< Param size in word of ECC */
#define HSM_KM_ECC_MAX_BIT      (HSM_ECC_KEY_SIZEW_MAX<<5)

#define HSM_ECC_PUB_SIZEB_MAX  (136) /**< Size of ECC public key.132(x+y):4byte align 68;x/y element 4byte align :68*2;*/
#define HSM_ECC_PRI_SIZEB_MAX  (68)  /**<Size of ECC private key. 66: 4byte align 68;*/

#define HSM_SM2_PUB_SIZEB       65                             /**< Size in byte of public SM2 key */
#define HSM_SM2_PUB_SIZEW  		((HSM_SM2_PUB_SIZEB+3) / 4)    /**< Size in word of public SM2 key */
#define HSM_SM2_PRI_SIZEB       32                             /**< Size in byte of private SM2 key */
#define HSM_SM2_PRI_SIZEW       (HSM_SM2_PRI_SIZEB / 4)        /**< Size in word of private SM2 key */

#define HSM_SM9_PUB_MENC_SIZEB          64                     /**< Size in byte of public enc master SM9 key */
#define HSM_SM9_PUB_MENC_SIZEW   (HSM_SM9_PUB_MENC_SIZEB / 4)  /**< Size in word of public enc master SM9 key */
#define HSM_SM9_PRI_MENC_SIZEB          32                     /**< Size in byte of private enc master SM9 key */
#define HSM_SM9_PRI_MENC_SIZEW   (HSM_SM9_PRI_MENC_SIZEB / 4)  /**< Size in word of private enc master SM9 key */
#define HSM_SM9_PUB_MSIGN_SIZEB         128                    /**< Size in byte of public sign master SM9 key */
#define HSM_SM9_PUB_MSIGN_SIZEW  (HSM_SM9_PUB_MSIGN_SIZEB / 4) /**< Size in word of public sign master SM9 key */
#define HSM_SM9_PRI_MSIGN_SIZEB         32                     /**< Size in byte of private sign master SM9 key */
#define HSM_SM9_PRI_MSIGN_SIZEW  (HSM_SM9_PRI_MSIGN_SIZEB / 4) /**< Size in word of private sign master SM9 key */
#define HSM_SM9_PUB_MEXC_SIZEB          64                     /**< Size in byte of public exchange master SM9 key */
#define HSM_SM9_PUB_MEXC_SIZEW   (HSM_SM9_PUB_MEXC_SIZEB / 4)  /**< Size in word of public exchange master SM9 key */
#define HSM_SM9_PRI_MEXC_SIZEB          32                     /**< Size in byte of private exchange master SM9 key */
#define HSM_SM9_PRI_MEXC_SIZEW   (HSM_SM9_PRI_MEXC_SIZEB / 4)  /**< Size in word of private exchange master SM9 key */
#define HSM_SM9_PUB_TEXC_SIZEB          64                     /**< Size in byte of public exchange tmp SM9 key */
#define HSM_SM9_PUB_TEXC_SIZEW   (HSM_SM9_PUB_TEXC_SIZEB / 4)  /**< Size in word of public exchange tmp SM9 key */
#define HSM_SM9_PRI_TEXC_SIZEB          32                     /**< Size in byte of private exchange tmp SM9 key */
#define HSM_SM9_PRI_TEXC_SIZEW   (HSM_SM9_PRI_TEXC_SIZEB / 4)  /**< Size in word of private exchange tmp SM9 key */

#define HSM_SM9_TEXC_IDB_MAXB     (2048)

#define HSM_P160_BIT       160               /**< Size in bit of NIST-P-160 curve key */
#define HSM_P160_SIZEW (HSM_P160_BIT / 32)   /**< Size in word of NIST-P-160 curve key*/
#define HSM_P192_BIT       192               /**< Size in bit of NIST-P-192 curve key */
#define HSM_P192_SIZEW (HSM_P192_BIT / 32)   /**< Size in word of NIST-P-192 curve key*/
#define HSM_P224_BIT       224               /**< Size in bit of NIST-P-224  curve key */
#define HSM_P224_SIZEW (HSM_P224_BIT / 32)   /**< Size in word of NIST-P-224 curve key*/
#define HSM_P256_BIT       256               /**< Size in bit of NIST-P-256 curve key */
#define HSM_P256_SIZEW (HSM_P256_BIT / 32)   /**< Size in word of NIST-P-256 curve key*/
#define HSM_P384_BIT       384               /**< Size in bit of NIST-P-384  curve key */
#define HSM_P384_SIZEW (HSM_P384_BIT / 32)   /**< Size in word of NIST-P-384 curve key*/
#define HSM_P521_BIT        521              /**< Size in bit of NIST-P-521 curve key */
#define HSM_P521_SIZEW (544 / 32)   /**< Size in word of NIST-P-521 curve key*/
#define HSM_BRAINPOOLP160R1_BIT       160    /**< Size in word of brainpoolP160r1 curve key*/
#define HSM_BRAINPOOLP160R1_SIZEW (HSM_BRAINPOOLP160R1_BIT / 32)  // 5 words of 32-bits
#define HSM_BRAINPOOLP224R1_BIT       224    /**< Size in word of brainpoolP224r1 curve key*/
#define HSM_BRAINPOOLP224R1_SIZEW (HSM_BRAINPOOLP224R1_BIT / 32)  // 7 words of 32-bits
#define HSM_BRAINPOOLP256R1_BIT       256    /**< Size in word of brainpoolP256r1 curve key*/
#define HSM_BRAINPOOLP256R1_SIZEW (HSM_BRAINPOOLP256R1_BIT / 32)  // 8 words of 32-bits
#define HSM_BRAINPOOLP192R1_BIT       192    /**< Size in word of brainpoolP192r1 curve key*/
#define HSM_BRAINPOOLP192R1_SIZEW (HSM_BRAINPOOLP192R1_BIT / 32)  // 6 words of 32-bits
#define HSM_BRAINPOOLP384R1_BIT       384    /**< Size in word of brainpoolP384r1 curve key*/
#define HSM_BRAINPOOLP384R1_SIZEW (HSM_BRAINPOOLP384R1_BIT / 32)  // 12 words of 32-bits
#define HSM_BRAINPOOLP512R1_BIT       512    /**< Size in word of brainpoolP512r1 curve key*/
#define HSM_BRAINPOOLP512R1_SIZEW (HSM_BRAINPOOLP512R1_BIT / 32)  // 16 words of 32-bits

#define HSM_ED25519_KEY_SIZEB          32                   /**< Size in bytes of ed25519 key*/
#define HSM_ED25519_KEY_SIZEW          8
#define HSM_ED25519_PRIV_KEY_SIZEB   HSM_ED25519_KEY_SIZEB  /**< Size in bytes of ed25519 private key*/
#define HSM_ED25519_PRIV_KEY_SIZEW   HSM_ED25519_KEY_SIZEW
#define HSM_ED25519_PUB_KEY_SIZEB    HSM_ED25519_KEY_SIZEB  /**< Size in bytes of ed25519 public key*/
#define HSM_ED25519_PUB_KEY_SIZEW    HSM_ED25519_KEY_SIZEW
#define HSM_ED25519_SIGN_BYTE_LEN    64                     /**< Size in bytes of ed25519 sign*/
#define HSM_ED25519_SIGN_WORD_LEN    16

#define X448_PARAM_KEY_BYTE_LEN   56
#define X448_PARAM_KEY_WORD_LEN   14
#define X448_PRIVATE_KEY_BYTE_LEN X448_PARAM_KEY_BYTE_LEN
#define X448_PRIVATE_KEY_WORD_LEN X448_PARAM_KEY_WORD_LEN
#define X448_PUBLIC_KEY_BYTE_LEN  X448_PARAM_KEY_BYTE_LEN
#define X448_PUBLIC_KEY_WORD_LEN  X448_PARAM_KEY_WORD_LEN
#define ED448_PARAM_KEY_BYTE_LEN   57
#define ED448_PARAM_KEY_WORD_LEN   15
#define ED448_PRIVATE_KEY_BYTE_LEN ED448_PARAM_KEY_BYTE_LEN
#define ED448_PRIVATE_KEY_WORD_LEN ED448_PARAM_KEY_WORD_LEN
#define ED448_PUBLIC_KEY_BYTE_LEN  ED448_PARAM_KEY_BYTE_LEN
#define ED448_PUBLIC_KEY_WORD_LEN  ED448_PARAM_KEY_WORD_LEN
#define ED448_SIGNATURE_BYTE_LEN   114
#define ED448_SIGNATURE_WORD_LEN   29

#define HSM_KEY_SIZEW_MAX MAX(HSM_RSA_KEY_SIZEW_MAX, HSM_ECC_KEY_SIZEW_MAX)           /**< MAX size in word of asym key */

#define HSM_RSA_PUB_N_OFFSET     0                                                    /**< N element offset of stored RSA key */
#define HSM_RSA_PUB_E_OFFSET     (HSM_RSA_PUB_N_OFFSET + HSM_RSA_PUB_N_SIZEW_MAX)     /**< E element offset of stored RSA key */
#define HSM_RSA_PRIV_P_OFFSET    (HSM_RSA_PUB_E_OFFSET + HSM_RSA_PUB_E_SIZEW_MAX)     /**< P element offset of stored RSA key */
#define HSM_RSA_PRIV_Q_OFFSET    (HSM_RSA_PRIV_P_OFFSET + HSM_RSA_PRIV_P_SIZEW_MAX)   /**< Q element offset of stored RSA key */
#define HSM_RSA_PRIV_DP_OFFSET   (HSM_RSA_PRIV_Q_OFFSET + HSM_RSA_PRIV_Q_SIZEW_MAX)   /**< DP element offset of stored RSA key */
#define HSM_RSA_PRIV_DQ_OFFSET   (HSM_RSA_PRIV_DP_OFFSET + HSM_RSA_PRIV_DP_SIZEW_MAX) /**< DQ element offset of stored RSA key */
#define HSM_RSA_PRIV_QINV_OFFSET (HSM_RSA_PRIV_DQ_OFFSET + HSM_RSA_PRIV_DQ_SIZEW_MAX) /**< QINV element offset of stored RSA key */

#define HSM_ECC_PUB_OFFSET        0                                                   /**< Public key offset of stored ECC key */
#define HSM_ECC_PRI_OFFSET       (HSM_ECC_PUB_OFFSET+HSM_ECC_PRI_SIZEB_MAX)           /**< Private key offset of stored ECC key */

#define HSM_KM_SYM_MAX_BYTES    64   /**< MAX size in bytes of asym key,1024bits */
#define HSM_KM_SYM_MAX_WORD     16   /**< MAX size in word of asym key,1024bits */
#define HSM_KM_SYM_MAX_BIT      512  /**< MAX size in bit of asym key,1024bits */

#define HSM_KM_SYM_PORT_MAXB  (ROUNDUP((HSM_KM_SYM_MAX_WORD+8)<<2,16))   /**< MAX size in bytes of import Sym key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_RSA_PORT_MAXB  (ROUNDUP((HSM_RSA_KEY_SIZEW_MAX+8)<<2,16)) /**< MAX size in bytes of import Rsa key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_ECC_PORT_MAXB  (ROUNDUP((HSM_ECC_KEY_SIZEW_MAX+8)<<2,16)) /**< MAX size in bytes of import Ecc key, key material+SHA256 digest;must be align 16 */

#define HSM_RSA_CRT_ELM_N      0
#define HSM_RSA_CRT_ELM_E      1
#define HSM_RSA_CRT_ELM_P      2
#define HSM_RSA_CRT_ELM_Q      3
#define HSM_RSA_CRT_ELM_DP     4
#define HSM_RSA_CRT_ELM_DQ     5
#define HSM_RSA_CRT_ELM_QP     6
#define HSM_RSA_CRT_ELM_D      7
#define HSM_RSA_CRT_ELM_NUM    8

#define HSM_ECC_ELM_X          0
#define HSM_ECC_ELM_Y          1
#define HSM_ECC_ELM_D          2
#define HSM_ECC_ELM_NUM        4

/**
 * @def HB_KEY_ENC_TYPE_DER
 * Key encode type
 */ 
#define HB_KEY_ENC_TYPE_DEF     0 /* Defualt:PEM */
#define HB_KEY_ENC_TYPE_DER     1
#define HB_KEY_ENC_TYPE_PEM     2
#define HB_KEY_ENC_TYPE_RAW     3

// typedef int64_t key_serial_t;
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
 * @def hsm_key_flag
 * The key rights type
 */
typedef uint16_t hsm_key_flag;
#define HB_KF_FUNC_ENCRYPT             ((hsm_key_flag)1 << 0) /**< The key use for encrypt */
#define HB_KF_FUNC_DECRYPT             ((hsm_key_flag)1 << 1) /**< The key use for decrypt */
#define HB_KF_FUNC_SIGN                ((hsm_key_flag)1 << 2) /**< The key use for sign */
#define HB_KF_FUNC_VERIFY              ((hsm_key_flag)1 << 3) /**< The key use for verify */
#define HB_KF_FUNC_EXCHANGE            ((hsm_key_flag)1 << 4) /**< The key use for exchange */
#define HB_KF_FUNC_DERIVE              ((hsm_key_flag)1 << 5) /**< The key use for derive */
#define HB_KF_FUNC_AUTHORIZATION       ((hsm_key_flag)1 << 6) /**< The key use for authorization */
#define HB_KF_ACCESS_WRITE_PROT        ((hsm_key_flag)1 << 7) /**< The key slot can be written */
#define HB_KF_ACCESS_DEBUG_PROT        ((hsm_key_flag)1 << 8) /**< NA Reserved for future */
#define HB_KF_ACCESS_EXPORTABLE        ((hsm_key_flag)1 << 9) /**< The key slot can be readed */

/**
* @def HB_KF_USAGE_MASK
* The Key Usage flags mask
*/
#define HB_KF_USAGE_MASK   \
       (HB_KF_FUNC_ENCRYPT | HB_KF_FUNC_DECRYPT | HB_KF_FUNC_SIGN | HB_KF_FUNC_VERIFY | \
        HB_KF_FUNC_EXCHANGE | HB_KF_FUNC_DERIVE | HB_KF_FUNC_AUTHORIZATION | HB_KF_ACCESS_WRITE_PROT |\
		HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE)

/**
* @def hsmKeyFlags_t
* The Key Access flags mask
*/
#define HB_KF_ACCESS_MASK  (HB_KF_ACCESS_WRITE_PROT | HB_KF_ACCESS_DEBUG_PROT | HB_KF_ACCESS_EXPORTABLE)
/* KEY PORT FLAGS */
#define HB_KF_PORT_KEYINFO             (1u << 13) /**< KeyInfo Must be in container */
#define HB_KF_PORT_PUBKEY              (1u << 14) /**< KeyInfo Must be in container */
#define HB_KDF_ALGO_PBKDF2HMAC          (6)  /**< This key derivation algorithm */
#define HB_KDF_ALGO_ANS_X963            (8)
#define HB_KDF_ALGO_PBKDF2_FDE          (0xA00000EE)
#define HB_KDF_FDE_KEY_LEN              (32)
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/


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
	uint32_t	 masterkeyid;
	uint8_t*	 id_addr;
	uint32_t	 id_len;
	uint32_t         reserved[2]; /**< reserve for future */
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
	uint32_t         key_import_flag; /**< NA:flags of key import;HB_KF_PORT_PUBKEY */
    uint32_t         reserved;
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
										*   - hsmKeyInfo_t
										*   - The symmetric key (e.g AES, HMAC):(align 4 bytes)
										*   - RSA public (big-endian):n(align 4 bytes)|e(align 4 bytes)
										* 	- RSA private(big-endian):n(align 4 bytes)|e(align 4 bytes)|p(align 4 bytes)|q(align 4 bytes)|dp(align 4 bytes)|dq(align 4 bytes)|qinv(align 4 bytes)
										*   - ECC public: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes)
										*	- ECC private: x-coordinate(align 4 bytes) | y-coordinate(align 4 bytes) | priv(align 4 bytes)
										*   - EDDSA public:public(align 4 bytes) .
										*   - EDDSA private:public(align 4 bytes) | private(align 4 bytes) .
										*/
    uint32_t         key_data_len; /**< length of export data */
	uint32_t         key_export_flag; /**< NA;HB_KF_PORT_PUBKEY */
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
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint8_t   passwd[HB_KDF_MAX_PASSWD_LEN];  /**< passwd */
	uint8_t   salt[HB_KDF_MAX_SALT_LEN];  /**< salt value */
	uint8_t   fde_data[HB_KDF_FDE_KEY_LEN];  /**< salt value */
	uint32_t  interation;  /**< interation:default:2 */
	uint32_t  key_len; /* default:HB_KDF_FDE_KEY_LEN 32bytes*/
} hb_pbkdf2_fde_scheme;

typedef struct
{
    key_serial_t      	 src_key_id;   /**< The source key slot id used for the operation (shared secret) */
    uint32_t             hash_algo;   /**< INPUT: The hash algorithm for HMAC. */
	uint16_t             dst_key_type; 
	uint16_t	         dst_key_bytes;   /**< Output:<= 64bytes:sym slot size*/
	uint32_t	         dst_key_id;      /**< Output */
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
    key_serial_t         src_key_id;    /**< The source key slot id used for the operation (shared secret) */
	uint32_t			 hash_algo;    /**< INPUT: The hash algorithm for HMAC. */
	uint16_t             dst_key_type[2];
	uint16_t             dst_key_bytes[2];
	uint32_t             dst_key_id[2];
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
 	//uint32_t             reserved;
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
 *************************** Global Variable  ************************
 *********************************************************************/

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
/**
 * @NO{S06E02C01I}
 * @brief generate a key
 *
 * @param[in] payload: key description for generating,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval > 0: success,key id.
 * @retval < 0: fail to generate
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t hb_km_key_add(void *payload,size_t plen);

/**
 * @NO{S06E02C01I}
 * @brief delete a key
 *
 * @param[in] payload: key description for deleting,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_key_invalidate(void *payload,size_t plen);
/**
 * @NO{S06E02C01I}
 * @brief delete all key
 *
 * @param[in] payload: key description for deleting,hb_key_desc type.
 * @param[in] plen: payload length
 *
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_clear_all_key(void *payload, size_t plen);
/**
 * @NO{S06E02C01I}
 * @brief get info of a key
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * @param[out] payload->srv.export_req.key_data_addr:key material addr
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_get_key_info(void *payload, size_t plen);
/**
 * @NO{S06E02C01I}
 * @brief read material of a key
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * @param[out] payload->srv.export_req.key_data_addr:key material addr
 * @retval = 0: success
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result hb_km_key_read(hb_key_desc *payload,size_t plen);
/**
 * @NO{S06E02C01I}
 * @brief import key data to tee
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * 
 * @retval > 0: key id
 * @retval < 0: fail
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t  hb_km_key_import(void *payload,size_t plen);

key_serial_t hb_km_key_search(void *payload, size_t plen);

/**
 * @NO{S06E02C01I}
 * @brief update a key material.
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * 
 * @retval = 0: success
 * @retval < 0: fail
 * 
 * @callgraph
 * @callergraph
 * @design
 */
TEEC_Result  hb_km_key_update(void *payload,size_t plen);

/**
 * @NO{S06E02C01I}
 * @brief derive a key.
 *
 * @param[in] payload: key description for read,hb_key_desc type.
 * @param[in] plen: payload length
 * @param[in] data_addr: derive need seed addr
 * @param[in] data_len: derive need seed length
 * 
 * @retval > 0: key id
 * @retval < 0: fail
 * 
 * @callgraph
 * @callergraph
 * @design
 */
key_serial_t hb_km_key_derive(void *payload, size_t plen, void *data_addr, size_t data_len);

key_serial_t hb_km_get_keyid_by_usage(uint32_t key_flag, uint32_t key_usage);

// /**
//  * @NO{S06E02C01I}
//  * @brief Initialize a context connecting us to the TEE.
//  *
//  * @retval = 0: success
//  * @retval < 0: fail
//  *
//  * @callgraph
//  * @callergraph
//  * @design
//  */
// uint32_t hb_km_init(void);
// /**
//  * @NO{S06E02C01I}
//  * @brief Initialize a context connecting us to the TEE.
//  *
//  * @callgraph
//  * @callergraph
//  * @design
//  */
// TEEC_Result hb_km_deinit(void);

#ifdef __cplusplus
}
#endif
#endif /* __HB_KEY_MANAGER_H__ */
