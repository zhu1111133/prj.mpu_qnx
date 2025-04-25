/*======================================================================================================================
 *  COPYRIGHT NOTICE
 *
 *  Copyright (C) 2023-2025 Horizon Robotics, Inc.
 *
 *  All rights reserved.
 *
 *  This program contains proprietary information belonging to Horizon Robotics. Passing on and copying of this
 *  document, use and communication of its contents is not permitted without prior written authorization.
========================================================================================================================
 *  Project              : J6
 *  Platform             : CORTEXR
 *  Peripheral           : Crypto
 *  Dependencies         : MCU
 *
 *  SW Version           :
 *  Build Version        :
 *  Author               :
 *  Vendor               : Horizon Robotics
 *
 *  Autosar Version      : 4.4.0
 *  Autosar Revision     : ASR_REL_4_4_REV_0000
 *  Autosar Conf.Variant :
======================================================================================================================*/
/**
 * @file hsm_km_interface.h
 * @NO{S06E11C01}
 * @ASIL{B}
 */

#ifndef _HSM_KM_INTERFACE_H_
#define _HSM_KM_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include "hsm_common_interface.h"

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/
#ifndef MAX
#define MAX(A, B)       ((A) > (B) ? (A) : (B))
#endif

#ifndef MIN
#define MIN(A, B)       ((A) < (B) ? (A) : (B))
#endif

#define BYTE_ALIGN(x,a)	(((x) + ((a) - 1u)) & (~((a) - 1u)))

#define HSM_KM_INFO_MAGIC           (0x5f9431a8U)
#define HSM_KM_INFO_CONTAINER       (0u)
#define HSM_KM_INFO_SIZE            (sizeof(Hsm_KeyInfoType)) //44

#define HSM_KM_CMD_GEN_KEY        	(0x01U) /**< request command to generate key */
#define HSM_KM_CMD_EXPORT_KEY     	(0x02U) /**< request command to export key */
#define HSM_KM_CMD_IMPORT_KEY     	(0x03U) /**< request command to import key */
#define HSM_KM_CMD_UPDATE_KEY     	(0x04U) /**< request command to update key */
#define HSM_KM_CMD_DELETE_KEY     	(0x05U) /**< request command to delete key */
#define HSM_KM_CMD_EXPORT_PUBKEY  	(0x06U) /**< request command to export public key */
#define HSM_KM_CMD_DERIVE_KEY     	(0x07U) /**< request command to derive key Only support HSM_IPC_REQTYPE_SYNC*/
#define HSM_KM_CMD_GEN_KEK        	(0x08U) /**< request command to generate kek */
#define HSM_KM_CMD_CP_DERIVE_KEY    (0x09U) /**< request command to copy key material */
#define HSM_KM_CMD_GET_KEY_INFO     (0x0aU) /**< request command to get key info */
#define HSM_KM_CMD_GET_KEY_ID       (0x0bU) /**< request command to get key info */
/**
 * NA Reserve for future
 */
typedef uint8_t Hsm_KeyType;
#define HSM_KEY_TYPE_NONE           ((Hsm_KeyType)0U)  /**< no key type */
#define HSM_KEY_TYPE_ECC_PAIR       ((Hsm_KeyType)1U)  /**< ECC key pair */
#define HSM_KEY_TYPE_ECC_PUB        ((Hsm_KeyType)2U)  /**< ECC public key */
#define HSM_KEY_TYPE_ECIES_PAIR     ((Hsm_KeyType)3U)  /**< ECIES key pair */
#define HSM_KEY_TYPE_ECIES_PUB      ((Hsm_KeyType)4U)  /**< ECIES public key */
#define HSM_KEY_TYPE_RSA_PAIR       ((Hsm_KeyType)6U)  /**< RSA key pair */
#define HSM_KEY_TYPE_RSA_PUB        ((Hsm_KeyType)7U)  /**< RSA public key */
#define HSM_KEY_TYPE_RSA_PUB_EXT    ((Hsm_KeyType)8U)  /* NA */
#define HSM_KEY_TYPE_SM2_PAIR       ((Hsm_KeyType)9U)  /**< SM2 key pair */
#define HSM_KEY_TYPE_SM2_PUB        ((Hsm_KeyType)10U) /**< SM2 key pair */

#define HSM_KEY_TYPE_SM9_MSIGN_PAIR ((Hsm_KeyType)14U) /**< SM9 sign master key pair  */
#define HSM_KEY_TYPE_SM9_MENC_PAIR  ((Hsm_KeyType)15U) /**< SM9 enc master key pair  */
#define HSM_KEY_TYPE_SM9_MEXC_PAIR  ((Hsm_KeyType)16U) /**< SM9 exchange master key pair  */
#define HSM_KEY_TYPE_SM9_TEXC_PAIR  ((Hsm_KeyType)17U) /**< SM9 exchange tmp key pair  */
#define HSM_KEY_TYPE_SM9_MSIGN_PUB  ((Hsm_KeyType)18U) /**< SM9 sign master public key */
#define HSM_KEY_TYPE_SM9_MENC_PUB   ((Hsm_KeyType)19U) /**< SM9 enc master public key */
#define HSM_KEY_TYPE_SM9_MEXC_PUB   ((Hsm_KeyType)20U) /**< SM9 exchange master public key */
#define HSM_KEY_TYPE_SM9_TEXC_PUB   ((Hsm_KeyType)21U) /**< SM9 exchange tmp key */

#define HSM_KEY_TYPE_ED448_PAIR     ((Hsm_KeyType)26U) /**< ED25519 key pair */
#define HSM_KEY_TYPE_ED448_PUB      ((Hsm_KeyType)27U) /**< ED25519 public key */
#define HSM_KEY_TYPE_X448_PAIR      ((Hsm_KeyType)28U) /**< X25519 key pair */
#define HSM_KEY_TYPE_X448_PUB       ((Hsm_KeyType)29U) /**< X25519 key pair */
#define HSM_KEY_TYPE_ED25519_PAIR   ((Hsm_KeyType)30U) /**< ED25519 key pair */
#define HSM_KEY_TYPE_ED25519_PUB    ((Hsm_KeyType)31U) /**< ED25519 public key */
#define HSM_KEY_TYPE_X25519_PAIR    ((Hsm_KeyType)32U) /**< X25519 key pair */
#define HSM_KEY_TYPE_X25519_PUB     ((Hsm_KeyType)33U) /**< X25519 key pair */
#define HSM_KEY_TYPE_SYM            ((Hsm_KeyType)34U) /**< Symmetric key */
#define HSM_KEY_TYPE_AES            ((Hsm_KeyType)35U) /**< AES key */
#define HSM_KEY_TYPE_SM4            ((Hsm_KeyType)36U) /**< SM4 key */
#define HSM_KEY_TYPE_HMAC            ((Hsm_KeyType)37U) /**< MAC key */
#define HSM_KEY_TYPE_SHARED_SECRET  ((Hsm_KeyType)38U) /**< Shared secret used by DH key exchange protocols */
#define HSM_KEY_TYPE_SHE            ((Hsm_KeyType)39U) /**< NA Reserve for future */          
#define HSM_KEY_TYPE_MAX            ((Hsm_KeyType)40U) /**< MAX of key type */

#define HSM_CERT_TYPE_ECC           ((Hsm_KeyType)50U) /**< MAX of key type */
#define HSM_CERT_TYPE_RSA           ((Hsm_KeyType)51U) /**< MAX of key type */
/**
 * @def Hsm_KeyUsageType
 * The key usage type
 */
typedef uint16_t Hsm_KeyUsageType;

#define HSM_KEY_USAGE_GENERAL           ((Hsm_KeyUsageType)0) /**< use for keyimage update */
#define HSM_KEY_USAGE_KIMAGE_UP         ((Hsm_KeyUsageType)1) /**< use for keyimage update */
#define HSM_KEY_USAGE_SBL_SECBOOT       ((Hsm_KeyUsageType)2) /**< use for boot sbl */
#define HSM_KEY_USAGE_BL31_SECBOOT      ((Hsm_KeyUsageType)3) /**< use for boot bl31 */
#define HSM_KEY_USAGE_OPTEE_SECBOOT     ((Hsm_KeyUsageType)4) /**< use for boot optee */
#define HSM_KEY_USAGE_UBOOT_SECBOOT     ((Hsm_KeyUsageType)6) /**< use for boot uboot */
#define HSM_KEY_USAGE_LOAD_BPU          ((Hsm_KeyUsageType)7) /**< use for load bpu model */
#define HSM_KEY_USAGE_LOAD_TA           ((Hsm_KeyUsageType)8) /**< NA Reserved for future */
#define HSM_KEY_USAGE_IMPORT_KEY        ((Hsm_KeyUsageType)9) /**< use for import key */
#define HSM_KEY_USAGE_HOST_RCA          ((Hsm_KeyUsageType)0xa) /**< use for host root cert */
/**
 * @def Hsm_KeyFlagType
 * The key rights type
 */
typedef uint16_t Hsm_KeyFlagType;
#define HSM_KF_FUNC_ENCRYPT             ((Hsm_KeyFlagType)1 << 0) /**< The key use for encrypt */
#define HSM_KF_FUNC_DECRYPT             ((Hsm_KeyFlagType)1 << 1) /**< The key use for decrypt */
#define HSM_KF_FUNC_SIGN                ((Hsm_KeyFlagType)1 << 2) /**< The key use for sign */
#define HSM_KF_FUNC_VERIFY              ((Hsm_KeyFlagType)1 << 3) /**< The key use for verify */
#define HSM_KF_FUNC_EXCHANGE            ((Hsm_KeyFlagType)1 << 4) /**< The key use for exchange */
#define HSM_KF_FUNC_DERIVE              ((Hsm_KeyFlagType)1 << 5) /**< The key use for derive */
#define HSM_KF_ACCESS_HOST_NOT          ((Hsm_KeyFlagType)1 << 6) /**< The key can not use for host api*/
#define HSM_KF_ACCESS_WRITE_PROT        ((Hsm_KeyFlagType)1 << 7) /**< The key slot can be written */
#define HSM_KF_ACCESS_DEBUG_PROT        ((Hsm_KeyFlagType)1 << 8) /**< NA Reserved for future */
#define HSM_KF_ACCESS_EXPORTABLE        ((Hsm_KeyFlagType)1 << 9) /**< The key slot can be readed */
#define HSM_KF_FUNC_MAC                 ((Hsm_KeyFlagType)1 << 10) /**< The key use for MAC */

/**
* @def HSM_KF_USAGE_MASK
* The Key Usage flags mask
*/
#define HSM_KF_USAGE_MASK                                                                                       \
    (HSM_KF_FUNC_ENCRYPT | HSM_KF_FUNC_DECRYPT | HSM_KF_FUNC_SIGN | HSM_KF_FUNC_VERIFY | HSM_KF_FUNC_EXCHANGE | \
     HSM_KF_FUNC_DERIVE  | HSM_KF_ACCESS_WRITE_PROT | HSM_KF_ACCESS_DEBUG_PROT |     \
     HSM_KF_ACCESS_EXPORTABLE | HSM_KF_FUNC_MAC)

/**
* @def Hsm_KeyFlagType
* The rules of key import and export
*/
typedef uint32_t Hsm_KfPortType;
#define HSM_KF_PORT_PLAIN               ((Hsm_KfPortType)1 << 0) /**< This flag represents plaintext import */
#define HSM_KF_PORT_KEYINFO             ((Hsm_KfPortType)1 << 1) /**< This flag for port key with key info */
#define HSM_KF_PORT_PUBKEY              ((Hsm_KfPortType)1 << 2) /**< This flag for port public key */
#define HSM_KF_PORT_UPDATE              ((Hsm_KfPortType)1 << 3) /**< This flag for key update */

typedef uint8_t Hsm_KdfAlgoType;
#define HSM_KDF_ALGO_PBKDF2HMAC          ((Hsm_KdfAlgoType)6U)  /**< This key derivation algorithm */
#define HSM_KDF_ALGO_ANS_X963            ((Hsm_KdfAlgoType)8U)

typedef uint8_t Hsm_EraseKeyOptionsType;
#define HSM_ERASE_NOT_USED  (0U)  /**< Erase key options not used. */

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
#define HSM_RSA_PUB_E_SIZEW_MAX     8u                           /**< E element size in word of RSA */
#define HSM_RSA_PRIV_P_SIZEW_MAX    HSM_KEY_ELT_SIZE_MAX        /**< P element size in word of RSA */
#define HSM_RSA_PRIV_Q_SIZEW_MAX    HSM_KEY_ELT_SIZE_MAX        /**< Q element size in word of RSA */
#define HSM_RSA_PRIV_DP_SIZEW_MAX   HSM_KEY_ELT_SIZE_MAX        /**< DP element size in word of RSA */
#define HSM_RSA_PRIV_DQ_SIZEW_MAX   HSM_KEY_ELT_SIZE_MAX        /**< DQ element size in word of RSA */
#define HSM_RSA_PRIV_QINV_SIZEW_MAX HSM_KEY_ELT_SIZE_MAX        /**< QINV element size in word of RSA */

/**
* @def HSM_RSA_KEY_SIZEW_MAX
* MAX size in word of RSA,1800BYTES;7*256+8
*/
#define HSM_RSA_KEY_SIZEW_MAX \
    (2u * HSM_RSA_PUB_N_SIZEW_MAX + HSM_RSA_PUB_E_SIZEW_MAX + HSM_RSA_PRIV_P_SIZEW_MAX * 5u)


#define HSM_ECC_PARAM_SIZEW_MAX  17u   /**< Param size in word of ECC */
#define HSM_ECC_KEY_SIZEW_MAX   (HSM_ECC_PARAM_SIZEW_MAX * 3u) /**< Param size in word of ECC 204BYTES*/
#define HSM_ECC_KEY_SIZEB_MAX   (HSM_ECC_KEY_SIZEW_MAX*4u) /**< Param size in word of ECC */
#define HSM_KM_ECC_MAX_BIT      (HSM_ECC_KEY_SIZEW_MAX*32u)

#define HSM_ECC_PUB_SIZEB_MAX  (136u) /**< Size of ECC public key.132(x+y):4byte align 68;x/y element 4byte align :68*2;*/
#define HSM_ECC_PRI_SIZEB_MAX  (68u)  /**<Size of ECC private key. 66: 4byte align 68;*/

#define HSM_SM2_PUB_SIZEB       65u                             /**< Size in byte of public SM2 key */
#define HSM_SM2_PUB_SIZEW  		((HSM_SM2_PUB_SIZEB+3u) / 4u)    /**< Size in word of public SM2 key */
#define HSM_SM2_PRI_SIZEB       32u                             /**< Size in byte of private SM2 key */
#define HSM_SM2_PRI_SIZEW       (HSM_SM2_PRI_SIZEB / 4u)        /**< Size in word of private SM2 key */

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
#define HSM_P160_SIZEW (HSM_P160_BIT / 32)   /**< Size in word of NIST-P-160 curve key*/
#define HSM_P192_BIT       192u               /**< Size in bit of NIST-P-192 curve key */
#define HSM_P192_SIZEW (HSM_P192_BIT / 32)   /**< Size in word of NIST-P-192 curve key*/
#define HSM_P224_BIT       224u               /**< Size in bit of NIST-P-224  curve key */
#define HSM_P224_SIZEW (HSM_P224_BIT / 32u)   /**< Size in word of NIST-P-224 curve key*/
#define HSM_P256_BIT       256u               /**< Size in bit of NIST-P-256 curve key */
#define HSM_P256_SIZEW (HSM_P256_BIT / 32u)   /**< Size in word of NIST-P-256 curve key*/
#define HSM_P384_BIT       384u               /**< Size in bit of NIST-P-384  curve key */
#define HSM_P384_SIZEW (HSM_P384_BIT / 32u)   /**< Size in word of NIST-P-384 curve key*/
#define HSM_P521_BIT        521u              /**< Size in bit of NIST-P-521 curve key */
#define HSM_P521_SIZEW (544u / 32u)   /**< Size in word of NIST-P-521 curve key*/
#define HSM_BRAINPOOLP160R1_BIT       160u    /**< Size in word of brainpoolP160r1 curve key*/
#define HSM_BRAINPOOLP160R1_SIZEW (HSM_BRAINPOOLP160R1_BIT / 32u)  // 5 words of 32-bits
#define HSM_BRAINPOOLP224R1_BIT       224u    /**< Size in word of brainpoolP224r1 curve key*/
#define HSM_BRAINPOOLP224R1_SIZEW (HSM_BRAINPOOLP224R1_BIT / 32u)  // 7 words of 32-bits
#define HSM_BRAINPOOLP256R1_BIT       256u    /**< Size in word of brainpoolP256r1 curve key*/
#define HSM_BRAINPOOLP256R1_SIZEW (HSM_BRAINPOOLP256R1_BIT / 32u)  // 8 words of 32-bits
#define HSM_BRAINPOOLP192R1_BIT       192u    /**< Size in word of brainpoolP192r1 curve key*/
#define HSM_BRAINPOOLP192R1_SIZEW (HSM_BRAINPOOLP192R1_BIT / 32u)  // 6 words of 32-bits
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

#define HSM_KEY_SIZEW_MAX MAX(HSM_RSA_KEY_SIZEW_MAX, HSM_ECC_KEY_SIZEW_MAX)           /**< MAX size in word of asym key */

#define HSM_RSA_PUB_N_OFFSET     0                                                    /**< N element offset of stored RSA key */
#define HSM_RSA_PUB_E_OFFSET     (HSM_RSA_PUB_N_OFFSET + HSM_RSA_PUB_N_SIZEW_MAX)     /**< E element offset of stored RSA key */
#define HSM_RSA_PRIV_P_OFFSET    (HSM_RSA_PUB_E_OFFSET + HSM_RSA_PUB_E_SIZEW_MAX)     /**< P element offset of stored RSA key */
#define HSM_RSA_PRIV_Q_OFFSET    (HSM_RSA_PRIV_P_OFFSET + HSM_RSA_PRIV_P_SIZEW_MAX)   /**< Q element offset of stored RSA key */
#define HSM_RSA_PRIV_DP_OFFSET   (HSM_RSA_PRIV_Q_OFFSET + HSM_RSA_PRIV_Q_SIZEW_MAX)   /**< DP element offset of stored RSA key */
#define HSM_RSA_PRIV_DQ_OFFSET   (HSM_RSA_PRIV_DP_OFFSET + HSM_RSA_PRIV_DP_SIZEW_MAX) /**< DQ element offset of stored RSA key */
#define HSM_RSA_PRIV_QINV_OFFSET (HSM_RSA_PRIV_DQ_OFFSET + HSM_RSA_PRIV_DQ_SIZEW_MAX) /**< QINV element offset of stored RSA key */

#define HSM_ECC_PUB_OFFSET        0                                                   /**< Public key offset of stored ECC key */
#define HSM_ECC_PRI_OFFSET       (HSM_ECC_PUB_OFFSET+HSM_ECC_PUB_SIZEB_MAX)           /**< Private key offset of stored ECC key */

#define HSM_KM_SYM_MAX_BYTES    64u   /**< MAX size in bytes of asym key,1024bits */
#define HSM_KM_SYM_MAX_WORD     16u   /**< MAX size in word of asym key,1024bits */
#define HSM_KM_SYM_MAX_BIT      512u  /**< MAX size in bit of asym key,1024bits */

#define HSM_KM_MAC_MAX_BYTES  64

#define HSM_KM_SYM_DATA_MAX   (BYTE_ALIGN((HSM_KM_SYM_MAX_BYTES + HSM_KM_INFO_SIZE), 16u))     /**< MAX size in bytes of sym key and key info 172 bytes*/
#define HSM_KM_RSA_DATA_MAX   (BYTE_ALIGN(((HSM_RSA_KEY_SIZEW_MAX*4u) + HSM_KM_INFO_SIZE), 16u)) /**< MAX size in bytes of rsa key and key info 1908 bytes*/
#define HSM_KM_ECC_DATA_MAX   (BYTE_ALIGN(((HSM_ECC_KEY_SIZEW_MAX*4u) + HSM_KM_INFO_SIZE), 16u)) /**< MAX size in bytes of ecc key and key info 312 bytes*/
#define HSM_KM_KEY_DATA_MAX   HSM_KM_RSA_DATA_MAX

#define HSM_KM_SYM_PORT_MAXB  (HSM_KM_SYM_DATA_MAX + HSM_KM_MAC_MAX_BYTES)   /**< MAX size in bytes of import Sym key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_RSA_PORT_MAXB  (HSM_KM_RSA_DATA_MAX + HSM_KM_MAC_MAX_BYTES) /**< MAX size in bytes of import Rsa key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_ECC_PORT_MAXB  (HSM_KM_ECC_DATA_MAX + HSM_KM_MAC_MAX_BYTES) /**< MAX size in bytes of import Ecc key, key material+SHA256 digest;must be align 16 */
#define HSM_KM_KEY_PORT_MAXB  HSM_KM_RSA_PORT_MAXB
#define HSM_KM_PORT_AUTH_MAXB    (HSM_RSA_PUB_N_SIZEW_MAX*4)  /**< Signature of  rsa 4096 */

#define HSM_KDF_SALT_SIZEW       16  /**< Size of salt value for key derive */

#define HSM_KM_SYM_COUNT         92  /**< Max count of symmetric key slot */

#if defined(CONFIG_RSA_8192)
#define HSM_KM_RSA_COUNT         4   /**< Max count of Rsa key slot when support RSA8192 */
#else
#define HSM_KM_RSA_COUNT         8   /**< Max count of Rsa key slot when no support RSA8192 */
#endif
#define HSM_KM_ECC_COUNT         32  /**< Max count of Ecc key slot */

#define HSM_KM_SLOT_COUNT        (HSM_KM_SYM_COUNT+HSM_KM_RSA_COUNT+HSM_KM_ECC_COUNT)   /**< Max count of key slot */
#define HSM_KM_FIX_SLOT_NUM      14           /**< Max count of fixed symmetric key slot */
#define HSM_INVALID_KEY_SLOT     (0xFFFF)     /**< Invalid key slot id */
#define HSM_MAX_KEKDF_INTERS     (1024)
#define HSM_MAX_KEKDF_SIZE       (32) /**< Bytes */
/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
/**
 * @struct Hsm_KeyPropertyType
 * @brief Describe key property
 * @NO{S06E11C01}
 */
typedef struct {
	Hsm_KeyType KeyType;   	    /**< Key type */
	union {
		Hsm_EccCurveType  CurveType;   /**< Curve type needed by Ecc algo */
		Hsm_HashAlgoType  HmacMode;    /**< Hash algo needed by hmac */
		Hsm_SymModeType   Modes;       /**< Mode for symmetric */
	} m;
	uint16_t          KeyBitLen;    /**< Length in bit of key */
	uint8_t           Pad[2];
	Hsm_KeyUsageType     KeyUsage;
    Hsm_KeyFlagType     KeyFlags;     /**< Flags of key rights */
	Hsm_CoreTypeType  KeyOwner;     /**< Owner core of key */
	uint32_t          SessionId;    /**< Owner channel of key */
	uint32_t          CrcData;
	uint32_t          Reserve;   /**< Reserve for future */
} Hsm_KeyPropertyType;

typedef struct
{
	uint8_t  Hid;
	uint8_t  Reserve[3];
	/* IDB-DATA|PAD[4] */
	HOST_ADDR AddrIdb;
	uint32_t MasterKeyId;
	/* max < HSM_SM9_TEXC_IDB_MAXB byte*/
	uint16_t IdbLen;
	/* default 64Byte */
	uint16_t PubLen;
} Hsm_KeyGenSm9InType;

/**
 * @struct Hsm_KeyInfoType
 * @brief Describe key info
 * @NO{S06E11C01}
 */ 
typedef struct
{
	uint32_t            KeyInfoMagic;  /*HSM_KM_INFO_MAGIC*/
	Hsm_KeyPropertyType    KeyProps;      /**< Key property */

    uint32_t            Reserved[4];   /**< Reserve for future */
} Hsm_KeyInfoType;
/**
 * @struct Hsm_GenKeyReqType
 * @brief Describe the srvice used to generate a key 
 * @NO{S06E11C01}
 */  
typedef struct
{
	uint32_t            KeyId;       /**< Output:Key slot id from hsm */
    Hsm_KeyInfoType        KeyInfo;     /**< Key info for generate */	
	Hsm_KeyGenSm9InType    KeyGenSm9In; /**< Params of sm9 key generate */		
    uint32_t            Reserved[2]; /**< Reserve for future */
} Hsm_GenKeyReqType;

struct HSM_KeyContType
{
	HOST_ADDR         KeyContainerPtr;    /**< Address of the key container. KeyContainerPtr=Hsm_KeyInfoType|KeyMaterial|Digest*/
    HOST_ADDR         KeyInfoAddr;             /**< Hsm_KeyInfoType */
	HOST_ADDR         KeyDataPtr[3];  /**<          INPUT: Pointer to key values.
									*           A asymmetric private key should always be imported together with the public key.
									*           - KeyDataPtr[0]:
									*              - RSA public modulus n (big-endian).n=HSM_RSA_PUB_N_SIZEW_MAX
									*              - ECC the x- and y-coordinate of the public key must be passed one after another
									*                    (the byte length of the stored value of the public key must be twice the byte length of the prime p)
									*              - ED25519 point x.
									*           - KeyDataPtr[1]: HSM_RSA_PUB_E_SIZEW_MAX
									*              - RSA public exponent e (big-endian).
									*				- RSA e=HSM_RSA_PUB_E_SIZEW_MAX
									*              - ECC/ED25519 private scalar (big-endian).
									*           - KeyDataPtr[2]:
									*              - RSA private exponent d (big-endian).HSM_RSA_PRIV_P_SIZEW_MAX
									*				- RSA p/q/dp/dq/qinv=HSM_RSA_PRIV_P_SIZEW_MAX|HSM_RSA_PRIV_Q_SIZEW_MAX|HSM_RSA_PRIV_DP_SIZEW_MAX|HSM_RSA_PRIV_DQ_SIZEW_MAX|HSM_RSA_PRIV_QINV_OFFSET
									*              - The symmetric key (e.g AES, HMAC).
									*/
	uint16_t         KeyContainerLen;  /**< The container length. HSM_KM_INFO_SIZE+key data size */
	uint16_t         KeyDataLen[3]; /**< @brief   INPUT: The length in bytes for the above key values in the same order. <br>
									*                   Note that keyInfo.KeyBitLen specifies the key length in bits.*/
	uint16_t         AuthLen; /** @brief   INPUT: Byte length(s) of the authentication tag(s).
									*                   @note
									*                   - For MAC and RSA signature,  only authLen[0] is used.
									*                   - Both lengths are used for (R,S) (ECC or ED25519). */

	HOST_ADDR        AuthDataPtr; /** @brief   INPUT: Address(es) to authentication tag.
								*                   @note
								*                   - For MAC and RSA signature,  only pAuth is used.
								*                   - FOR Ecdsa are used for (R,S) (ECC or ED25519). */
};
/**
 * @struct Hsm_ImportKeyReqType
 * @brief Describe the srvice used to import a key or to update an existing key
 * @NO{S06E11C01}
 */
typedef struct
{
	uint32_t              KeyId;         /**< Output:Key slot id from hsm */
    Hsm_KeyInfoType          KeyInfo;          /**< Key info for generate */
	Hsm_KfPortType           KeyPortFlag;   /**< Flag of import and export key */

    struct
    {
        uint32_t             CipherKeyHandle;  /**< if no use,Must be HSM_INVALID_KEY_SLOT */
        Hsm_CipherSchemeType CipherScheme;     /**< Reserve for future */
    } cipher;

    struct
    {
        uint32_t             AuthKeyHandle;    /**< if no use,Must be HSM_INVALID_KEY_SLOT */
        Hsm_AuthSchemeType   AuthScheme;       /**< Reserve for future */
    } auth;

	struct HSM_KeyContType KeyContainer;

} Hsm_ImportKeyReqType;

/**
 * @struct Hsm_ExportKeyReqType
 * @brief Describe the srvice used to export a key.
 * @NO{S06E11C01}
 */
typedef struct
{
	uint32_t              KeyId;               /**< Input:Key slot id from hsm */
    Hsm_KeyInfoType       KeyInfo;             /**< Key info for generate */
	Hsm_KfPortType        KeyPortFlag;         /**< Flag of import and export key */	
    struct
    {
        uint32_t             CipherKeyHandle;  /**< if no use,Must be HSM_INVALID_KEY_SLOT */
        Hsm_CipherSchemeType CipherScheme;     /**< Reserve for future */
    } cipher;
	
    struct
    {
        uint32_t    	     AuthKeyHandle;    /**< if no use,Must be HSM_INVALID_KEY_SLOT */
        Hsm_AuthSchemeType   AuthScheme;       /**< Reserve for future */
    } auth;

	struct HSM_KeyContType KeyContainer;

} Hsm_ExportKeyReqType;
/**
 * @struct Hsm_GetKeyInfoReqType
 * @brief Describe the srvice used to get a key info.
 * @NO{S06E11C01}
 */
typedef struct
{
    uint32_t            KeyId;      /**< Key slot id from hsm */
	Hsm_KeyPropertyType    KeyProps;   /**< Key Properties */
} Hsm_GetKeyInfoReqType;

/**
 * @struct Hsm_GetKeyIdReqType
 * @brief Describe the srvice used to get a key id by usage.
 * @NO{S06E11C01}
 */
typedef struct
{
    uint32_t            KeyId;        /**< OutPut:Key slot id from hsm */
    uint32_t            KeyType;      /**< OutPut:Key slot id from hsm */
    uint32_t            CurveType;      /**< OutPut:Key slot id from hsm */
    uint32_t            KeyBitLen;    /**< OutPut:Key slot id from hsm */		
	Hsm_KeyFlagType       KeyFlags;     /**< Key flags */
	Hsm_KeyUsageType       KeyUsage;     /**< Key usages */
} Hsm_GetKeyIdReqType;
/**
 * @struct Hsm_EraseKeyReqType
 * @brief Describe the srvice used to erase keys .
 * @NO{S06E11C01}
 */ 
typedef struct
{
    uint32_t              KeyHandle;        /**< Key slot id from hsm */
    Hsm_EraseKeyOptionsType  EraseKeyOptions;  /**< NA */
    uint32_t              Reserved[2];      /**< Reserve for future */
} Hsm_EraseKeyReqType;

typedef Hsm_ImportKeyReqType Hsm_UpdateKeyReqType;

/**
 * @struct Hsm_PBKDF2SchemeType
 * @brief Describe the srvice use to deriving a cryptographic key .
 * @NO{S06E11C01}
 */
typedef struct
{
    uint32_t      	     SrcKeyId;   /**< The source key slot id used for the operation (shared secret) */
    Hsm_HashAlgoType     HashAlgo;   /**< INPUT: The hash algorithm for HMAC. */
	Hsm_KeyType          DstKeyType; 
	uint16_t	         DstKeyBytes;   /**< Output:<= 64bytes:sym slot size*/
	uint32_t	         DstKeyId;      /**< Output */
    uint32_t             Iterations; /**< INPUT: The number of Iterations to be performed. */
    uint32_t             SaltLength; /**< INPUT: Length of the salt. It must be < 64 bytes. */
    HOST_ADDR            SaltAddr;   /**< INPUT: A salt; 16 bytes or longer (randomly generated) */
    uint32_t             PwdLength; /**< INPUT: Length of the salt. It must be < 64 bytes. */
    HOST_ADDR            PwdAddr;   /**< INPUT: A salt; 16 bytes or longer (randomly generated) */		
} Hsm_PBKDF2SchemeType;
/**
 * @struct Hsm_ANSX963SchemeType
 * @brief Describe the srvice use to deriving a cryptographic key.
 * @NO{S06E11C01}
 */
typedef struct
{
    uint32_t           SrcKeyId;    /**< The source key slot id used for the operation (shared secret) */
	Hsm_HashAlgoType   HashAlgo;    /**< INPUT: The hash algorithm for HMAC. */
	Hsm_KeyType        DstKeyType[2];
    uint8_t            Reserved;    /**< Reserve for future */
	uint16_t	       DstKeyBytes[2];      /**< KeyId1 length*/
	uint32_t	       DstKeyId[2];         /**< Output */
	HOST_ADDR	       PwdAddr;       /**< !NULL if  SrcKeyId equal to HSM_INVALID_KEY_SLOT*/
	uint32_t           PwdLength;    /**< !0 if  SrcKeyId equal to HSM_INVALID_KEY_SLOT*/
    HOST_ADDR          InfoAddr;    /**< @brief INPUT: The Info. */
    uint32_t           InfoLength;  /**< @brief INPUT: Length of the pInfo. It must be <= 256 bytes. */
} Hsm_ANSX963SchemeType;

/**
 * @struct Hsm_DeriveKeyReqType
 * @brief Describe the srvice used to derives one or more secret keys from a secret value.
 * The key material can be derived only in #HSM_KEY_TYPE_SHARED_SECRET slots (specified as srcKeyID),
 * which can not be exported outside HSM. 
 * @NO{S06E11C01}
 */
typedef struct
{
	Hsm_KdfAlgoType         KdfAlgo;   /**< Input key derivation algorithm*/
	uint8_t 			 Reserved[3]; /**< Reserve for future */
    union
    {
        Hsm_PBKDF2SchemeType   PBKDFScheme; /**< Input dkf scheme */
		Hsm_ANSX963SchemeType  X963Scheme; /**< Input dkf scheme */
    } Sch;
} Hsm_DeriveKeyReqType;

/**
 * @struct Hsm_GenKekReqType
 * @brief Describe the srvice used to generate a kek for host 
 * @NO{S06E11C01}
 */
typedef struct
{
	uint32_t             KeyId;      /**< Default:HSM_INVALID_KEY_SLOT   */
	uint32_t             KeyType;    /**< Input:KeyType   */
	uint32_t             KeyIters;   /**< Input:less then HSM_MAX_KEKDF_INTERS   */
    uint32_t             KeyMatLen;  /**< Key material length of Kek  */
	uint32_t             KeyMatAddr; /**< Key material addr of Kek */
} Hsm_GenKekReqType;

/**
 * @struct Hsm_DeriveCopyKeyReqType
 * @brief Describe the srvice used to extract key from the derived key material placed in a shared secret slot
 * @NO{S06E11C01}
 */ 
typedef struct
{
    uint32_t      		SrcKeyId;   /**< INPUT: The key handle to be used to extract a key value  
									  *          The key handle should point to a #HSM_KEY_TYPE_SHARED_SECRET key type.*/
    uint16_t            StartOffset; /**  INPUT: Start offset from where to copy the key. */
    uint8_t             Reserved[2];
    /** @brief   INPUT: Specifies usage flags, restriction access, key bit length etc for the key.
     *                  Note that the length of the copied key is considered to be Hsm_KeyInfoType#KeyBitLen. */
	uint32_t            TargetKeyId; /*output*/
    Hsm_KeyInfoType        KeyInfo; /** @brief   INPUT: Specifies usage flags, restriction access, key bit length etc for the key.
    							  *                  Note that the length of the copied key is considered to be Hsm_KeyInfoType#KeyBitLen. */
} Hsm_DeriveCopyKeyReqType;

/**
 * @struct Hsm_KmReqType
 * @brief Describe key manager serivce supported by hsm
 * @NO{S06E11C01}
 */  
typedef struct {
	uint32_t Version; /**< NA.Reserved for future */
	uint32_t Cmd; /**< Request Cmd of km service. HSM_KM_CMD_GEN_KEY. */
	union
	{
		Hsm_GenKeyReqType                 GenKeyReq;  /**<@ Key generation request of host to hsm. */
		Hsm_EraseKeyReqType               RevokeKeyReq; /**<@ Key deletion request of host to hsm. */
		Hsm_GetKeyInfoReqType             GetKeyInfoReq; /**<@ Key info get request of host to hsm. */
		Hsm_ImportKeyReqType       	      ImportKeyReq; /**<@ Key import request of host to hsm. */
		Hsm_ExportKeyReqType        	  ExportKeyReq; /**<@ Key export request of host to hsm. */
		Hsm_UpdateKeyReqType        	  UpdateKeyReq; /**<@ Key update request of host to hsm. */
		Hsm_DeriveKeyReqType       	      DeriveKeyReq; /**<@ Key derive request of host to hsm. */
		Hsm_GenKekReqType       	 	  GenKekReq; /**<@ Kek generation request of host to hsm. */
		Hsm_DeriveCopyKeyReqType          CopyKeyReq; /**<@ Key material copy request of host to hsm. */
		Hsm_GetKeyIdReqType               GetKeyIdReq; /**<@ Key id get request of host to hsm. */
	} Srv;
} Hsm_KmReqType;

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/

#endif  // _HSM_KM_INTERFACE_H_
