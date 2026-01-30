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
 *  Peripheral           : CRYPTO
 *  Dependencies         : HSM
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
 * @file hsm_crypto_interface.h
 *
 * @NO{S06E11C02}
 * @ASIL{D}
 * @brief HSM crypto external header file
 */

#ifndef _HSM_CRYPTO_INTERFACE_H_
#define _HSM_CRYPTO_INTERFACE_H_

/*======================================================================================================================
 *                                                   INCLUDE FILES
======================================================================================================================*/
#include <Platform_Types.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*======================================================================================================================
 *                                          SOURCE FILE VERSION INFORMATION
======================================================================================================================*/

/*======================================================================================================================
 *                                               FILE VERSION CHECKS
======================================================================================================================*/

/*======================================================================================================================
 *                                                       MACROS
======================================================================================================================*/

#define HSM_CRYPT_CMD_OPEN_SESSION (0x01)

#define HSM_CRYPT_CMD_CLOSE_SESSION (0x02)

#define HSM_CRYPT_CMD_MAC (0x03)

#define HSM_CRYPT_CMD_HASH (0x04)

#define HSM_CRYPT_CMD_AEAD (0x05)

#define HSM_CRYPT_CMD_SYM (0x06)

#define HSM_CRYPT_CMD_SIGN (0x07)

#define HSM_CRYPT_CMD_ASYM_ENC (0x08)

#define HSM_CRYPT_CMD_KPP (0x09)

#define HSM_MAX_IV_LENGTH 16
#define HSM_MAX_TAG_LENGTH 16
#define HSM_MAX_CONTEXT_LENGTH 255

typedef uint8 Hsm_SymModeType;
#define HSM_CIPHER_BLOCK_MODE_DEF ((Hsm_SymModeType)0U)
#define HSM_CIPHER_BLOCK_MODE_CTR ((Hsm_SymModeType)10U)
#define HSM_CIPHER_BLOCK_MODE_CBC ((Hsm_SymModeType)11U)
#define HSM_CIPHER_BLOCK_MODE_ECB ((Hsm_SymModeType)12U)
#define HSM_CIPHER_BLOCK_MODE_CFB ((Hsm_SymModeType)13U)
#define HSM_CIPHER_BLOCK_MODE_OFB ((Hsm_SymModeType)14U)
#define HSM_CIPHER_BLOCK_MODE_XTS ((Hsm_SymModeType)15U)

/** @brief   HSM Authenticated cipher/encryption mode (only AES supported). */
typedef uint8 Hsm_AuthCipherModeType;
#define HSM_AUTH_CIPHER_MODE_CCM ((Hsm_AuthCipherModeType)20U)
#define HSM_AUTH_CIPHER_MODE_GCM ((Hsm_AuthCipherModeType)21U)

/** @brief  authrity. */
typedef uint8 Hsm_AuthClassType;
#define HSM_AUTH_CLASS_TYPE_MAC ((Hsm_AuthClassType)22U)
#define HSM_AUTH_CLASS_TYPE_SIGN ((Hsm_AuthClassType)23U)

// Describe hsm supported hash algo
typedef uint8 Hsm_HashAlgoType;
#define HSM_HASH_SHA224 ((Hsm_HashAlgoType)0U)
#define HSM_HASH_SHA256 ((Hsm_HashAlgoType)1U)
#define HSM_HASH_SHA384 ((Hsm_HashAlgoType)2U)
#define HSM_HASH_SHA512 ((Hsm_HashAlgoType)3U)
#define HSM_HASH_SHA3_224 ((Hsm_HashAlgoType)4U)
#define HSM_HASH_SHA3_256 ((Hsm_HashAlgoType)5U)
#define HSM_HASH_SHA3_384 ((Hsm_HashAlgoType)6U)
#define HSM_HASH_SHA3_512 ((Hsm_HashAlgoType)7U)
#define HSM_HASH_SM3_256 ((Hsm_HashAlgoType)8U)

/** @brief   HSM authentication direction: generate/verify.*/
typedef uint8 Hsm_AuthDirType;
#define HSM_AUTH_DIR_GENERATE ((Hsm_AuthDirType)1U) /**< @brief Generate authentication tag */
#define HSM_AUTH_DIR_VERIFY ((Hsm_AuthDirType)0U)   /**< @brief Verify authentication tag */

/** @brief   HSM cipher direction: Encryption/decryption */
typedef uint8 Hsm_CipherDirType;
#define HSM_CIPHER_DIR_ENCRYPT ((Hsm_CipherDirType)1U) /**< @brief Encrypt */
#define HSM_CIPHER_DIR_DECRYPT ((Hsm_CipherDirType)0U) /**< @brief Decrypt */

/** @brief   HSM sign direction: sign/verify */
typedef uint8 Hsm_SignDirType;
#define HSM_SIGN_DIR_SIGN ((Hsm_SignDirType)1U)   /**< @brief sign */
#define HSM_SIGN_DIR_VERIFY ((Hsm_SignDirType)0U) /**< @brief verify */

typedef uint8 Hsm_MacCipherType;
#define HSM_MAC_ALGO_AES ((Hsm_MacCipherType)HSM_ALGO_AES)
#define HSM_MAC_ALGO_SM4 ((Hsm_MacCipherType)HSM_ALGO_SM4)

// Describe hsm supported ecc curve
typedef uint8 Hsm_EccCurveType;
#define HSM_ECC_CURVE_NIST_P256 ((Hsm_EccCurveType)10U)
#define HSM_ECC_CURVE_NIST_P384 ((Hsm_EccCurveType)11U)
#define HSM_ECC_CURVE_NIST_P521 ((Hsm_EccCurveType)12U)
#define HSM_ECC_CURVE_25519 ((Hsm_EccCurveType)13U)
#define HSM_ECC_CURVE_448 ((Hsm_EccCurveType)14U)
#define HSM_ECC_CURVE_SM2 ((Hsm_EccCurveType)15U)
#define HSM_ECC_CURVE_SM9_PKE ((Hsm_EccCurveType)16U)
#define HSM_ECC_CURVE_SM9_DSA ((Hsm_EccCurveType)17U)
#define HSM_ECC_CURVE_SM9_KEP ((Hsm_EccCurveType)18U)
#define HSM_ECC_CURVE_MAX ((Hsm_EccCurveType)0xffU)

/*======================================================================================================================
 *                                        TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
======================================================================================================================*/
/**
 * @NO{S06E11C02}
 * @ASIL{B}
 * @enum Hsm_AlgoType
 * Describe hsm supported algo
 */
typedef enum {
    HSM_ALGO_AES = 0, /* 0 */
    HSM_ALGO_SM4,
    HSM_ALGO_HASH,
    HSM_ALGO_HMAC,
    HSM_ALGO_CMAC,
    HSM_ALGO_GMAC, /* 5 */
    HSM_ALGO_ECDSA,
    HSM_ALGO_ECIES,
    HSM_ALGO_ED25519,
    HSM_ALGO_ECDH,
    HSM_ALGO_X25519, /* 10 */
    HSM_ALGO_SM2_PKE,
    HSM_ALGO_SM2_DSA,
    HSM_ALGO_SM2_KEP,
    HSM_ALGO_RSASSA_PKCS1_V15,
    HSM_ALGO_RSASSA_PSS, /* 15 */
    HSM_ALGO_RSAES_PKCS1_V15,
    HSM_ALGO_RSAES_OAEP,
    HSM_ALGO_SM9_PKE,
    HSM_ALGO_SM9_DSA,
    HSM_ALGO_SM9_KEP, /* 20 */
    HSM_ALGO_TRNG,
} Hsm_AlgoType;

/**
 * @NO{S06E11C02}
 * @ASIL{B}
 * @enum Hsm_RequestType
 * Describe HSM supported request type
 */
typedef enum {
    HSM_CRYPTO_REQUEST_INIT = 0,
    HSM_CRYPTO_REQUEST_UPDATE,
    HSM_CRYPTO_REQUEST_AAD,
    HSM_CRYPTO_REQUEST_FINAL,
    HSM_CRYPTO_REQUEST_ONESHOT,
    HSM_CRYPTO_REQUEST_DESTROY,
} Hsm_RequestType;

typedef enum {
    HSM_EDDSA_DEFAULT = 0,
    HSM_EDDSA_CTX,
    HSM_EDDSA_PH,
    HSM_EDDSA_ERROR,
} Hsm_EddsaMode;

typedef enum {
    HSM_SM2_C1C3C2 = 0,
    HSM_SM2_C1C2C3,
} Hsm_Sm2PkeOrder;

/**
 * @enum Hsm_KeyExchangeRole
 * roles for SM2 key exchange API user
 * @NO{S06E08C06}
 */
typedef enum {
    ROLE_INITIATOR = 0, /**< API role is initiator */
    ROLE_RESPONDER      /**< API role is responder */
} Hsm_KeyExchangeRole;

/**
 * @struct Hsm_UpdateData
 * Define update data physical address and length
 * @NO{S06E11C02}
 */
typedef struct {
    uint8 LastBlock;
    uint8 Reserved[7]; /**< Reserved */
    uint32 SrcLength;  /**< length of input data */
    uint32 DstLength;  /**< length of output data */
    uint64 SrcPhyaddr; /**< physical address of the output data */
    uint64 DstPhyaddr; /**< physical address of the input data */
} Hsm_UpdateData;

typedef struct {
    uint32 CipherAlgo;
    uint32 EncryptDir;           /**< Encrypt or decrypt direction */
    uint32 KeyId;                /**< key id */
    uint32 IvLength;             /**< length of IV (Initialization Vector) */
    uint8 Iv[HSM_MAX_IV_LENGTH]; /**< IV (Initialization Vector) to use */
    uint32 SrcLength;            /**< length of input data */
    uint32 DstLength;            /**< length of output data */
    uint64 SrcPhyaddr;           /**< physical address of the output data */
    uint64 DstPhyaddr;           /**< physical address of the input data */
} Hsm_OneShot;

/**
 * @struct hsm_skcipher_init_t
 * Define init request params of skcipher operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 EncryptDir;           /**< Encrypt or decrypt direction */
    uint32 KeyId;                /**< key id */
    uint32 TweakKeyId;           /**< tweak key id, only for XTS */
    uint32 IvLength;             /**< length of IV (Initialization Vector) */
    uint8 Iv[HSM_MAX_IV_LENGTH]; /**< IV (Initialization Vector) to use */
} Hsm_SkcipherInit;

/**
 * @struct Hsm_SkcipherReq
 * Define skcipher request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType SkcipherAlgo; /**< algorithm id */
    uint32 SkcipherMode;
    Hsm_RequestType ReqType; /**< request type, init, update, final */
    uint32 ReqId;            /**< request id from HSM, represent the whole opeartion */

    union {
        Hsm_SkcipherInit InitReq; /**< init reauest params */
        Hsm_UpdateData UpdateReq; /**< update reauest params */
        Hsm_UpdateData FinalReq;  /**< final reauest params */
    } Req;                        /**< parameters of the request type */
} Hsm_SkcipherReq;

/**
 * @struct Hsm_HashInit
 * Define init request params of hash operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 HashMode; /**< hash mode, sha256, sha284 ... */
} Hsm_HashInit;

/**
 * @struct Hsm_HashReq
 * Define hash request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType HashAlgo;   /**< hash algo, HSM_ALGO_HASH */
    Hsm_RequestType ReqType; /**< request type, init, update, final */
    uint32 ReqId;            /**< request id from HSM, represent the whole opeartion */
    uint8 Reserved[4];       /**< Reserved */

    union {
        Hsm_HashInit InitReq;
        Hsm_UpdateData UpdateReq;
        Hsm_UpdateData FinalReq;
    } Req; /**< parameters of the request type */
} Hsm_HashReq;

/**
 * @struct Hsm_HmacInit
 * Define init request params of hmac operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 HashMode; /**< hash mode, sha256, sha284 ... */
    uint32 KeyId;    /**< key index to use */
} Hsm_HmacInit;

/**
 * @struct hsm_CmacInit_t
 * Define init request params of cmac operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 CipherAlgo;
    uint32 KeyId; /**< key index to use */
} Hsm_CmacInit;

/**
 * @struct hsm_GmacInit_t
 * Define init request params of gmac operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 CipherAlgo;
    uint32 KeyId;    /**< key index to use */
    uint32 IvLength; /**< initialization vector length. zero is not allowed */
    uint8 Reserved[4];
    uint8 Iv[HSM_MAX_IV_LENGTH]; /**< initialization vector/nonce */
} Hsm_GmacInit;

/**
 * @union Hsm_MacInit
 * Define init request params of mac algo operation
 * @NO{S06E11C02}
 */
typedef union {
    Hsm_HmacInit HmacInit; /**< hamc init parameters */
    Hsm_CmacInit CmacInit; /**< camc init parameters */
    Hsm_GmacInit GmacInit; /**< gamc init parameters */
} Hsm_MacInit;

/**
 * @struct Hsm_MacReq
 * Define mac request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType MacAlgo;    /**< hash algo, HSM_ALGO_HMAC */
    Hsm_RequestType ReqType; /**< request type, init, update, final */
    uint32 ReqId;            /**< request id from HSM, represent the whole opeartion */
    uint8 Reserved[4];       /**< Reserved */

    union {
        Hsm_MacInit InitReq;
        Hsm_UpdateData UpdateReq;
        Hsm_UpdateData FinalReq;
        Hsm_OneShot OneShotReq;
    } Req; /**< parameters of the request type */
} Hsm_MacReq;

/**
 * @struct hsm_aead_init_t
 * Define init request params of aead operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 EncryptDir; /**< Encrypt or decrypt direction */
    uint32 KeyId;      /**< key index to use */

    uint8 Iv[HSM_MAX_IV_LENGTH]; /**< IV (Initialization Vector) to use */
    uint32 IvLength;             /**< length of IV (Initialization Vector) */
    uint32 AadLength;            /**< length of the aad data */
    uint32 TagLength;            /**< length of the tag data */
    uint32 PayloadLength;        /**< total length of the payload */
} Hsm_AeadInit;

/**
 * @struct Hsm_AeadUpdate
 * Define update request params of aead operation
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 EncryptDir;             /**< Encrypt or decrypt direction */
    uint8 Reserved[4];             /**< Reserved */
    uint32 SrcLength;              /**< length of input data */
    uint32 DstLength;              /**< length of output data */
    uint32 AadLength;              /**< length of the aad data */
    uint32 TagLength;              /**< length of the tag data */
    uint8 Tag[HSM_MAX_TAG_LENGTH]; /**< tag data */
    uint64 SrcPhyaddr;             /**< physical address of the input data */
    uint64 DstPhyaddr;             /**< physical address of the output data */
    uint64 AadPhyaddr;             /**< physical address of the aad data */
} Hsm_AeadUpdate;

/**
 * @struct Hsm_AeadReq
 * Define aead request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType AeadAlgo;   /**< Algorithm ID, see HSM_ALGO */
    Hsm_RequestType ReqType; /**< request type, init, update, final */
    uint32 AuthMode;
    uint32 ReqId; /**< request id from HSM, represent the whole opeartion */

    // uint8         Reserved[4];		/**< Reserved */

    union {
        Hsm_AeadInit InitReq;
        Hsm_AeadUpdate UpdateReq;
        Hsm_AeadUpdate FinalReq;
    } Req; /**< parameters of the request type */
} Hsm_AeadReq;

/**
 * @struct Hsm_EcdsaCtx
 * Define ecdsa parameters needed for signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 Curve; /**< curve type */
} Hsm_EcdsaCtx;

/**
 * @struct Hsm_EddsaCtx
 * Define eddsa parameters needed for signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_EddsaMode Mode; /**< Whether to pre-hash the input, and perform a HashEddsa signature */

    uint32 ContextLength;  /**< length of the EDDSA context */
    uint64 ContextPhyaddr; /**< physical address of the EDDSA context */
} Hsm_EddsaCtx;

/**
 * @struct Hsm_RsaSsaCtx
 * Define rsa sign parameters needed for signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 AsymHash; /**< hash algorithm used of the message */
    int SaltLength;  /**< length of the salt in bytes
                         - 0 <= SaltLength <= 62 if the key length is 128 bytes and SHA-512 is used as hash algorithm;
                         - 0 <= SaltLength <= hashLength otherwise, where hashLength denotes the output length of the
                        chosen hash algorithm.
                     */
} Hsm_RsaSsaCtx;

/**
 * @struct Hsm_Sm2Sm9DsaCtx
 * Define SM2 sign parameters needed for signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    uint64 IdPhyaddr; /**< physical address of SM2 DSA identity */
    uint32 IdLength;  /**< length of SM2 DSA identity */
    uint8 Reserved[4];
} Hsm_Sm2Sm9DsaCtx;

/**
 * @struct Hsm_SignReq
 * Define akcipher sign request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType SignAlgo; /**< sign algo */
    uint32 KeyId;          /**< key index to use */
    uint32 SignDir;        /**< specifies the direction: sign/verify */
    uint8 Reserved[4];

    uint32 DataLength;       /**< length of input data */
    uint32 SignatureLength;  /**< length of signature data */
    uint64 DataPhyaddr;      /**< physical address of the message data */
    uint64 SignaturePhyaddr; /**< physical address of the signature data */

    union {
        Hsm_EcdsaCtx Ecdsa;         /**< ECDSA signature scheme */
        Hsm_EddsaCtx Eddsa;         /**< EDDSA signature scheme */
        Hsm_RsaSsaCtx RsaSsa;       /**< RSA SSA signature scheme */
        Hsm_Sm2Sm9DsaCtx Sm2Sm9Dsa; /**< SM2 signature scheme */
    } Ctx;                          /**< scheme for selected Signature algo */
} Hsm_SignReq;

/**
 * @struct Hsm_EciesCtx
 * Includes parameters needed for ECIES
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 Curve;         /**< curve type */
    uint32 EciesKdfHash;  /**< cipber mode used in ECIES */
    uint32 EciesHmacHash; /**< mac mode used in ECIES */
    uint32 HmacKeyLen;
    uint32 KdfShareinfoLen;      /**< length of OAEP label data */
    uint32 HmacShareinfoLen;     /**< length of OAEP label data */
    uint64 KdfShareinfoPhyaddr;  /**< physical address of the OAEP label */
    uint64 HmacShareinfoPhyaddr; /**< physical address of the OAEP label */
} Hsm_EciesCtx;

/**
 * @struct Hsm_RsaEsCtx
 * Includes parameters needed for RSAES OAEP Encryption/ decryption
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 AsymHash;     /**< Hash algorithm for RSA ES padding */
    uint32 LabelLength;  /**< length of OAEP label data */
    uint64 LabelPhyaddr; /**< physical address of the OAEP label */
} Hsm_RsaEsCtx;

/**
 * @struct hsm_sm_pke_ctx_t
 * Includes parameters needed for SM2 signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_Sm2PkeOrder Order; /**< cipher text order, C1C2C3 or C1C3C2 */
} Hsm_Sm2PkeCtx;

/**
 * @struct hsm_sm_pke_ctx_t
 * Includes parameters needed for SM2 signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 IdLength;  /**< length of SM2 identity */
    uint64 IdPhyaddr; /**< physical address of SM2 identity */
} Hsm_Sm9PkeCtx;

/**
 * @struct Hsm_AcipherReq
 * Define akcipher Encrypt request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType AcipherAlgo; /**< akcipher Encrypt algo */
    uint32 KeyId;             /**< key index to use */
    uint32 EncryptDir;        /**< Encrypt or decrypt direction */
    uint8 Reserved[4];        /**< Reserved */
    uint32 SrcLength;         /**< length of input data */
    uint32 DstLength;         /**< length of output data */
    uint64 SrcPhyaddr;        /**< physical address of the input data */
    uint64 DstPhyaddr;        /**< physical address of the output data */

    union {
        Hsm_EciesCtx Ecies;   /**< ECIES scheme */
        Hsm_RsaEsCtx RsaEs;   /**< RSA RSA-OAEP scheme */
        Hsm_Sm2PkeCtx Sm2Pke; /**< SM2 PKE scheme */
        Hsm_Sm9PkeCtx Sm9Pke; /**< SM9 PKE scheme */
    } Ctx;                    /**< scheme for selected akcipher algorithm */
} Hsm_AcipherReq;

/**
 * @struct Hsm_EcdhCtx
 * Includes parameters needed for ECDH
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 Curve; /**< curve type */
} Hsm_EcdhCtx;

/**
 * @struct Hsm_Sm2Sm9KepCtx
 * Includes parameters needed for SM2KEP
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_KeyExchangeRole Role;  /**< role of the API user */
    uint8 Reserved[4];         /**< Reserved */
    uint32 OwnEphemeralKeyId;  /**< own ephemeral key pair index, only for SM2 */
    uint32 PeerEphemeralKeyId; /**< friend ephemeral key pair index, only for SM2 */
    uint32 OwnIdLength;        /**< length of own identity, only for SM2 */
    uint32 PeerIdLength;       /**< length of friend identity, only for SM2 */
    uint64 OwnIdPhyaddr;       /**< physical address of own identity, only for SM2 */
    uint64 PeerIdPhyaddr;      /**< physical address of friend identity, only for SM2 */
} Hsm_Sm2Sm9KepCtx;

/**
 * @struct Hsm_KppReq
 * Define key exchange request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    Hsm_AlgoType KppAlgo; /**< key exchange algo */
    uint32 OwnKeyId;      /**< own key id tobe used for the opeartion */
    uint32 PeerKeyId;     /**< friend key id tobe used for the opeartion */
    uint32 DeriveKeyLen;

    // uint32		DeriveKeyType;
    // uint32		DeriveKeyLen;
    // uint32  		DeriveKeyNameLen;			/**< length of friend identity, only for SM2 */
    // uint64  		DeriveKeyNamePhyaddr;		/**< physical address of own identity, only for SM2 */
    union {
        Hsm_EcdhCtx Ecdh;        /**< ECDH scheme */
        Hsm_Sm2Sm9KepCtx Sm2Kep; /**< SM2 KEP scheme */
        Hsm_Sm2Sm9KepCtx Sm9Kep; /**< SM9 KEP scheme */
    } Ctx;                       /**< scheme for selected kpp algorithm */
} Hsm_KppReq;

/**
 * @struct hsmCryptoSrv_t
 * Define crypto request ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 Version; /**< api version */
    uint32 Cmd;     /**< cmd for selected crypto request */

    union {
        Hsm_MacReq MacReq;         /**< mac request */
        Hsm_HashReq HashReq;       /**< hash request */
        Hsm_AeadReq AeadReq;       /**< aead request */
        Hsm_SignReq SignReq;       /**< akcipher sign request */
        Hsm_SkcipherReq SymReq;    /**< skcipher request */
        Hsm_AcipherReq AcipherReq; /**< akcipher Encrypt request */
        Hsm_KppReq KppReq;         /**< key exchange request */
    } Srv;
} Hsm_CryproSrv;

/**
 * @struct hsmCryptoReply_t
 * Define crypto request reply Result from ipc message
 * @NO{S06E11C02}
 */
typedef struct {
    uint32 Result;                 /**< request Result success or not */
    uint32 HsmId;                  /**< contain the request id from HSM after init request */
    uint32 OutLen;                 /**< length of output data */
    uint32 DeriveKeyId;            /**< keyid of the deriver key after kpp opeartion */
    uint8 Out[HSM_MAX_TAG_LENGTH]; /**< contain the tag data after aead Encrypt opeartion */
} Hsm_CryptoReply;

/*======================================================================================================================
 *                                                 GLOBAL CONSTANTS
======================================================================================================================*/

/*======================================================================================================================
 *                                                 GLOBAL VARIABLES
======================================================================================================================*/

/*======================================================================================================================
 *                                                FUNCTION DEFINITIONS
======================================================================================================================*/

#ifdef __cplusplus
}
#endif

#endif // _HSM_CRYPTO_INTERFACE_H_
