/*
 *  Horizon Robotics
 *
 *  Copyright (C) 2022 Horizon Robotics Inc.
 *  All rights reserved.
 *
 */

#ifndef _HSM_CRYPTO_INTERFACE_H_
#define _HSM_CRYPTO_INTERFACE_H_

/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <stdio.h>

/*********************************************************************
 ******************* Macro Enumeration Definition *******************
 *********************************************************************/

#define HSM_CRYPT_CMD_SUSPEND   	(0x01)

#define HSM_CRYPT_CMD_RESUME  		(0x02)

#define HSM_CRYPT_CMD_MAC            (0x03)

#define HSM_CRYPT_CMD_HASH           (0x04)

#define HSM_CRYPT_CMD_AEAD           (0x05)

#define HSM_CRYPT_CMD_SYM            (0x06)

#define HSM_CRYPT_CMD_SIGN           (0x07)

#define HSM_CRYPT_CMD_ASYM_ENC       (0x08)

#define HSM_CRYPT_CMD_KPP       	 (0x09)

#define HSM_INITIAL_REQ_ID			  0xFFFFU

#define HSM_MAX_IV_LENGTH				16U
#define HSM_MAX_TAG_LENGTH				16U
#define HSM_MAX_CONTEXT_LENGTH			255U

typedef uint8_t Hsm_SymModeType;
#define HSM_CIPHER_BLOCK_MODE_DEF	((Hsm_SymModeType)0U)
#define HSM_CIPHER_BLOCK_MODE_CTR	((Hsm_SymModeType)10U)
#define HSM_CIPHER_BLOCK_MODE_CBC	((Hsm_SymModeType)11U)
#define HSM_CIPHER_BLOCK_MODE_ECB	((Hsm_SymModeType)12U)
#define HSM_CIPHER_BLOCK_MODE_CFB	((Hsm_SymModeType)13U)
#define HSM_CIPHER_BLOCK_MODE_OFB	((Hsm_SymModeType)14U)
#define HSM_CIPHER_BLOCK_MODE_XTS	((Hsm_SymModeType)15U)

/** @brief   HSM Authenticated cipher/encryption mode (only AES supported). */
typedef uint8_t Hsm_AuthCipherModeType;
#define HSM_AUTH_CIPHER_MODE_CCM	((Hsm_AuthCipherModeType)20U)
#define HSM_AUTH_CIPHER_MODE_GCM	((Hsm_AuthCipherModeType)21U)

/** @brief  authrity. */
typedef uint8_t Hsm_AuthClassType;
#define HSM_AUTH_CLASS_TYPE_MAC	    ((Hsm_AuthClassType)22U)
#define HSM_AUTH_CLASS_TYPE_SIGN  	((Hsm_AuthClassType)23U)

//Describe hsm supported hash algo
typedef uint8_t Hsm_HashAlgoType;
#define HSM_HASH_SHA224   ((Hsm_HashAlgoType)0U)
#define HSM_HASH_SHA256   ((Hsm_HashAlgoType)1U)
#define HSM_HASH_SHA384   ((Hsm_HashAlgoType)2U)
#define HSM_HASH_SHA512   ((Hsm_HashAlgoType)3U)
#define HSM_HASH_SHA3_224 ((Hsm_HashAlgoType)4U)
#define HSM_HASH_SHA3_256 ((Hsm_HashAlgoType)5U)
#define HSM_HASH_SHA3_384 ((Hsm_HashAlgoType)6U)
#define HSM_HASH_SHA3_512 ((Hsm_HashAlgoType)7U)
#define HSM_HASH_SM3_256  ((Hsm_HashAlgoType)8U)

/** @brief   HSM authentication direction: generate/verify.*/
typedef uint8_t Hsm_AuthDirType;
#define HSM_AUTH_DIR_GENERATE        ((Hsm_AuthDirType)1U)            /**< @brief Generate authentication tag */
#define HSM_AUTH_DIR_VERIFY          ((Hsm_AuthDirType)0U)            /**< @brief Verify authentication tag */

/** @brief   HSM cipher direction: Encryption/decryption */
typedef uint8_t Hsm_CipherDirType;
#define HSM_CIPHER_DIR_ENCRYPT       ((Hsm_CipherDirType)1U)         /**< @brief Encrypt */
#define HSM_CIPHER_DIR_DECRYPT       ((Hsm_CipherDirType)0U)         /**< @brief Decrypt */

/** @brief   HSM sign direction: sign/verify */
typedef uint8_t Hsm_SignDirType;
#define HSM_SIGN_DIR_SIGN       	((Hsm_SignDirType)1U)         /**< @brief sign */
#define HSM_SIGN_DIR_VERIFY       	((Hsm_SignDirType)0U)         /**< @brief verify */

typedef uint8_t Hsm_MacCipherType;
#define HSM_MAC_ALGO_AES			((Hsm_MacCipherType)HSM_ALGO_AES)
#define HSM_MAC_ALGO_SM4			((Hsm_MacCipherType)HSM_ALGO_SM4)

//Describe hsm supported ecc curve
typedef uint8_t Hsm_EccCurveType;
#define HSM_ECC_CURVE_NIST_P256		((Hsm_EccCurveType)10U)
#define HSM_ECC_CURVE_NIST_P384		((Hsm_EccCurveType)11U)
#define HSM_ECC_CURVE_NIST_P521		((Hsm_EccCurveType)12U)
#define HSM_ECC_CURVE_25519			((Hsm_EccCurveType)13U)
#define HSM_ECC_CURVE_448			((Hsm_EccCurveType)14U)
#define HSM_ECC_CURVE_SM2			((Hsm_EccCurveType)15U)
#define HSM_ECC_CURVE_SM9_PKE		((Hsm_EccCurveType)16U)
#define HSM_ECC_CURVE_SM9_DSA		((Hsm_EccCurveType)17U)
#define HSM_ECC_CURVE_SM9_KEP		((Hsm_EccCurveType)18U)
#define HSM_ECC_CURVE_MAX           ((Hsm_EccCurveType)0xffU)
/**
 * @NO{S06E08C02}
 * @ASIL{B}
 * @enum Hsm_AlgoType
 * Describe hsm supported algo
 */
typedef enum 
{
	HSM_ALGO_AES = 0,
	HSM_ALGO_SM4,
	HSM_ALGO_HASH,
	HSM_ALGO_HMAC,
	HSM_ALGO_CMAC,
	HSM_ALGO_GMAC,		//5
	HSM_ALGO_ECDSA,
	HSM_ALGO_ECIES,
	HSM_ALGO_ED25519,
	HSM_ALGO_ECDH,
	HSM_ALGO_X25519,	//10
	HSM_ALGO_SM2_PKE,
	HSM_ALGO_SM2_DSA,
	HSM_ALGO_SM2_KEP,
	HSM_ALGO_RSASSA_PKCS1_V15,
	HSM_ALGO_RSASSA_PSS,		//15
	HSM_ALGO_RSAES_PKCS1_V15,
	HSM_ALGO_RSAES_OAEP,
	HSM_ALGO_SM9_PKE,
	HSM_ALGO_SM9_DSA,
	HSM_ALGO_SM9_KEP,		//20
	HSM_ALGO_TRNG,
} Hsm_AlgoType;

/**
 * @NO{S06E11C02}
 * @ASIL{B}
 * @enum Hsm_RequestType
 * Describe HSM supported request type 
 */
typedef enum 
{
	HSM_CRYPTO_REQUEST_INIT = 0,
	HSM_CRYPTO_REQUEST_UPDATE,
	HSM_CRYPTO_REQUEST_AAD,
	HSM_CRYPTO_REQUEST_FINAL,
	HSM_CRYPTO_REQUEST_ONESHOT,
	HSM_CRYPTO_REQUEST_DESTROY,
} Hsm_RequestType;

typedef enum 
{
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
typedef enum 
{
   ROLE_INITIATOR = 0,				/**< API role is initiator */
   ROLE_RESPONDER					/**< API role is responder */
} Hsm_KeyExchangeRole;

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
#pragma pack(4)
#pragma pack()

/**
 * @struct Hsm_UpdateData
 * Define update data physical address and length
 * @NO{S06E08C04}
 */
typedef struct 
{
	uint8_t		LastBlock;	
    uint8_t     Reserved[7];			/**< Reserved */
    uint32_t  	SrcLength;				/**< length of input data */
	uint32_t  	DstLength;				/**< length of output data */
	uint64_t  	SrcPhyaddr;				/**< physical address of the output data */
	uint64_t  	DstPhyaddr;				/**< physical address of the input data */
} Hsm_UpdateData;

typedef struct 
{
	uint32_t	CipherAlgo;
	uint32_t	EncryptDir;				/**< Encrypt or decrypt direction */
	uint32_t  	KeyId;					/**< key id */
	uint32_t  	IvLength;				/**< length of IV (Initialization Vector) */
    uint8_t  	Iv[HSM_MAX_IV_LENGTH];	/**< IV (Initialization Vector) to use */
    uint32_t  	SrcLength;					/**< length of input data */
	uint32_t  	DstLength;					/**< length of output data */
	uint64_t  	SrcPhyaddr;				/**< physical address of the output data */
	uint64_t  	DstPhyaddr;				/**< physical address of the input data */
} Hsm_OneShot;

/**
 * @struct Hsm_SkcipherInit
 * Define init request params of skcipher operation
 * @NO{S06E08C04}
 */
typedef struct 
{
	uint32_t	EncryptDir;				/**< Encrypt or decrypt direction */
	uint32_t  	KeyId;					/**< key id */
	uint32_t  	TweakKeyId;				/**< tweak key id, only for XTS */
	uint32_t  	IvLength;				/**< length of IV (Initialization Vector) */
    uint8_t  	Iv[HSM_MAX_IV_LENGTH];	/**< IV (Initialization Vector) to use */
} Hsm_SkcipherInit;

/**
 * @struct Hsm_SkcipherReq
 * Define skcipher request ipc message
 * @NO{S06E08C04}
 */
typedef struct 
{
	Hsm_AlgoType 			SkcipherAlgo;		/**< algorithm id */
	uint32_t				SkcipherMode;
	Hsm_RequestType 		ReqType;			/**< request type, init, update, final */
	uint32_t				ReqId;				/**< request id from HSM, represent the whole opeartion */

    union 
    {
        Hsm_SkcipherInit		InitReq;	/**< init reauest params */
        Hsm_UpdateData			UpdateReq;	/**< update reauest params */
        Hsm_UpdateData			FinalReq;	/**< final reauest params */
    } Req;									/**< parameters of the request type */
} Hsm_SkcipherReq;

/**
 * @struct Hsm_HashInit
 * Define init request params of hash operation
 * @NO{S06E08C05}
 */
typedef struct 
{
	uint32_t		HashMode;				/**< hash mode, sha256, sha284 ... */
} Hsm_HashInit;

/**
 * @struct Hsm_HashReq
 * Define hash request ipc message
 * @NO{S06E08C05}
 */
typedef struct 
{
	Hsm_AlgoType 		HashAlgo;				/**< hash algo, HSM_ALGO_HASH */
	Hsm_RequestType 	ReqType;				/**< request type, init, update, final */
	uint32_t			ReqId;					/**< request id from HSM, represent the whole opeartion */
    uint8_t            	Reserved[4];			/**< Reserved */

    union 
	{
        Hsm_HashInit			InitReq;
        Hsm_UpdateData			UpdateReq;
        Hsm_UpdateData			FinalReq;
    } Req;										/**< parameters of the request type */
} Hsm_HashReq;					

/**
 * @struct Hsm_HmacInit
 * Define init request params of hmac operation
 * @NO{S06E08C05}
 */
typedef struct 
{
	uint32_t			HashMode;				/**< hash mode, sha256, sha284 ... */
	uint32_t  			KeyId;				/**< key index to use */
} Hsm_HmacInit;

/**
 * @struct Hsm_CmacInit
 * Define init request params of cmac operation
 * @NO{S06E08C05}
 */
typedef struct 
{
	uint32_t			CipherAlgo;
	uint32_t  			KeyId;				/**< key index to use */
} Hsm_CmacInit;

/**
 * @struct Hsm_GmacInit
 * Define init request params of gmac operation
 * @NO{S06E08C05}
 */
typedef struct 
{
	uint32_t			CipherAlgo;
	uint32_t  			KeyId;				/**< key index to use */
    uint32_t 			IvLength;				/**< initialization vector length. zero is not allowed */
	uint8_t            	Reserved[4];
    uint8_t  			Iv[HSM_MAX_IV_LENGTH];	/**< initialization vector/nonce */
} Hsm_GmacInit;

/**
 * @union Hsm_MacInit
 * Define init request params of mac algo operation
 * @NO{S06E08C05}
 */
typedef union 
{
    Hsm_HmacInit			HmacInit;			/**< hamc init parameters */
    Hsm_CmacInit			CmacInit;			/**< camc init parameters */
    Hsm_GmacInit			GmacInit;			/**< gamc init parameters */
} Hsm_MacInit;

/**
 * @struct Hsm_MacReq
 * Define mac request ipc message
 * @NO{S06E08C05}
 */
typedef struct 
{
	Hsm_AlgoType		MacAlgo;				/**< hash algo, HSM_ALGO_HMAC */
	Hsm_RequestType 	ReqType;				/**< request type, init, update, final */
	uint32_t			ReqId;					/**< request id from HSM, represent the whole opeartion */
    uint8_t            	Reserved[4];			/**< Reserved */

    union 
	{
        Hsm_MacInit			InitReq;
        Hsm_UpdateData		UpdateReq;
        Hsm_UpdateData		FinalReq;
		Hsm_OneShot			OneShotReq;
    } Req;										/**< parameters of the request type */
} Hsm_MacReq;

/**
 * @struct Hsm_AeadInit
 * Define init request params of aead operation
 * @NO{S06E08C03}
 */
typedef struct 
{
	uint32_t 	EncryptDir;				/**< Encrypt or decrypt direction */
	uint32_t  	KeyId;					/**< key index to use */
	
    uint8_t  	Iv[HSM_MAX_IV_LENGTH];	/**< IV (Initialization Vector) to use */
	uint32_t  	IvLength;				/**< length of IV (Initialization Vector) */
	uint32_t  	AadLength;				/**< length of the aad data */
	uint32_t  	TagLength;				/**< length of the tag data */
	uint32_t  	PayloadLength;			/**< total length of the payload */
} Hsm_AeadInit;

/**
 * @struct Hsm_AeadUpdate
 * Define update request params of aead operation
 * @NO{S06E08C03}
 */
typedef struct 
{
	uint32_t 	EncryptDir;				/**< Encrypt or decrypt direction */
    uint8_t 	Reserved[4];			/**< Reserved */
    uint32_t  	SrcLength;				/**< length of input data */
	uint32_t  	DstLength;				/**< length of output data */
	uint32_t  	AadLength;				/**< length of the aad data */
	uint32_t  	TagLength;				/**< length of the tag data */
	uint8_t  	Tag[HSM_MAX_TAG_LENGTH];/**< tag data */
	uint64_t  	SrcPhyaddr;			/**< physical address of the input data */
	uint64_t  	DstPhyaddr;			/**< physical address of the output data */
	uint64_t  	AadPhyaddr;			/**< physical address of the aad data */
} Hsm_AeadUpdate;

/**
 * @struct Hsm_AeadReq
 * Define aead request ipc message
 * @NO{S06E08C03}
 */
typedef struct 
{
	Hsm_AlgoType		AeadAlgo;			/**< Algorithm ID, see HSM_ALGO */	
	Hsm_RequestType 	ReqType;			/**< request type, init, update, final */
	uint32_t			AuthMode;
	uint32_t			ReqId;				/**< request id from HSM, represent the whole opeartion */
    //uint8_t            	Reserved[4];		/**< Reserved */

    union 
    {
        Hsm_AeadInit		InitReq;
        Hsm_AeadUpdate		UpdateReq;
        Hsm_AeadUpdate		FinalReq;
    } Req;									/**< parameters of the request type */
} Hsm_AeadReq;

/**
 * @struct Hsm_EcdsaCtx
 * Define ecdsa parameters needed for signature generate/verify
 * @NO{S06E08C02}
 */
typedef struct 
{
	uint32_t	Curve;	        	/**< curve type */
} Hsm_EcdsaCtx;

/**
 * @struct Hsm_EddsaCtx
 * Define eddsa parameters needed for signature generate/verify
 * @NO{S06E08C02}
 */
typedef struct
{
    Hsm_EddsaMode	Mode;				/**< Whether to pre-hash the input, and perform a HashEddsa signature */
    
    uint32_t		ContextLength;		/**< length of the EDDSA context */
	uint64_t  		ContextPhyaddr;	/**< physical address of the EDDSA context */
} Hsm_EddsaCtx;

/**
 * @struct Hsm_RsaSsaCtx
 * Define rsa sign parameters needed for signature generate/verify
 * @NO{S06E08C02}
 */ 
typedef struct 
{
	uint32_t		AsymHash;			/**< hash algorithm used of the message */
    int32_t        	SaltLength;		/**< length of the salt in bytes
    										- 0 <= saltLength <= 62 if the key length is 128 bytes and SHA-512 is used as hash algorithm;
    										- 0 <= saltLength <= hashLength otherwise, where hashLength denotes the output length of the chosen hash algorithm.
    									*/
} Hsm_RsaSsaCtx;

/**
 * @struct Hsm_Sm2Sm9DsaCtx
 * Define SM2 sign parameters needed for signature generate/verify
 * @NO{S06E08C02}
 */ 
typedef struct 
{
    uint64_t		IdPhyaddr;			/**< physical address of SM2 DSA identity */
    uint32_t       	IdLength;			/**< length of SM2 DSA identity */
	uint8_t			Reserved[4];
} Hsm_Sm2Sm9DsaCtx;

/**
 * @struct Hsm_SignReq
 * Define akcipher sign request ipc message
 * @NO{S06E08C02}
 */
typedef struct 
{
	Hsm_AlgoType	SignAlgo;				/**< sign algo */
	uint32_t  		KeyId;					/**< key index to use */
    uint32_t    	SignDir;				/**< specifies the direction: sign/verify */
	uint8_t			Reserved[4];

    uint32_t  		DataLength;				/**< length of input data */
	uint32_t  		SignatureLength;		/**< length of signature data */
	uint64_t  		DataPhyaddr;			/**< physical address of the message data */
	uint64_t  		SignaturePhyaddr;		/**< physical address of the signature data */

	union 
	{
        Hsm_EcdsaCtx		Ecdsa;		/**< ECDSA signature scheme */
        Hsm_EddsaCtx   		Eddsa;		/**< EDDSA signature scheme */
        Hsm_RsaSsaCtx		RsaSsa;		/**< RSA SSA signature scheme */
		Hsm_Sm2Sm9DsaCtx	Sm2Sm9Dsa;	/**< SM2 signature scheme */
    } Ctx;									/**< scheme for selected Signature algo */
} Hsm_SignReq;

/**
 * @struct Hsm_EciesCtx
 * Includes parameters needed for ECIES
 * @NO{S06E08C02}
 */
typedef struct 
{
	uint32_t	 		Curve;	        		/**< curve type */
	uint32_t			EciesKdfHash;			/**< cipber mode used in ECIES */
	uint32_t 			EciesHmacHash;		/**< mac mode used in ECIES */
    uint32_t         	HmacKeyLen;		
    uint32_t       		KdfShareinfoLen;	/**< length of OAEP label data */
    uint32_t       		HmacShareinfoLen;	/**< length of OAEP label data */
	
    uint64_t        	KdfShareinfoPhyaddr;	/**< physical address of the OAEP label */
    uint64_t        	HmacShareinfoPhyaddr;	/**< physical address of the OAEP label */
} Hsm_EciesCtx;

/**
 * @struct Hsm_RsaEsCtx
 * Includes parameters needed for RSAES OAEP encryption/ decryption
 * @NO{S06E08C02}
 */
typedef struct 
{
	uint32_t		AsymHash;			/**< Hash algorithm for RSA ES padding */
    uint32_t       	LabelLength;		/**< length of OAEP label data */
    uint64_t        LabelPhyaddr;		/**< physical address of the OAEP label */
} Hsm_RsaEsCtx;

/**
 * @struct Hsm_Sm2Sm9PkeCtx
 * Includes parameters needed for SM2 signature generate/verify
 * @NO{S06E08C02}
 */
typedef struct 
{
    Hsm_Sm2PkeOrder	Order;				/**< cipher text order, C1C2C3 or C1C3C2 */
} Hsm_Sm2PkeCtx;

/**
 * @struct hsm_sm_pke_ctx_t
 * Includes parameters needed for SM2 signature generate/verify
 * @NO{S06E11C02}
 */
typedef struct 
{
    uint32_t       	IdLength;			/**< length of SM2 identity */
    uint64_t		IdPhyaddr;			/**< physical address of SM2 identity */
} Hsm_Sm9PkeCtx;

/**
 * @struct hsm_AcipherReq
 * Define akcipher encrypt request ipc message
 * @NO{S06E08C02}
 */
typedef struct 
{
	Hsm_AlgoType	AcipherAlgo;		/**< akcipher Encrypt algo */
	uint32_t  		KeyId;			/**< key index to use */
	uint32_t		EncryptDir;			/**< Encrypt or decrypt direction */
    uint8_t			Reserved[4];		/**< Reserved */
    uint32_t  		SrcLength;			/**< length of input data */
	uint32_t  		DstLength;			/**< length of output data */
	uint64_t  		SrcPhyaddr;		/**< physical address of the input data */
	uint64_t  		DstPhyaddr;		/**< physical address of the output data */
    union 
	{
		Hsm_EciesCtx		Ecies;		/**< ECIES scheme */
        Hsm_RsaEsCtx		RsaEs;		/**< RSA RSA-OAEP scheme */
		Hsm_Sm2PkeCtx		Sm2Pke;		/**< SM2 PKE scheme */
		Hsm_Sm9PkeCtx		Sm9Pke;		/**< SM9 PKE scheme */
    } Ctx;								/**< scheme for selected akcipher algorithm */
} Hsm_AcipherReq;

/**
 * @struct Hsm_EcdhCtx
 * Includes parameters needed for ECDH
 * @NO{S06E08C06}
 */
typedef struct 
{
	uint32_t	Curve;	        	/**< curve type */
} Hsm_EcdhCtx;


/**
 * @struct Hsm_Sm2Sm9KepCtx
 * Includes parameters needed for SM2KEP
 * @NO{S06E08C06}
 */
typedef struct 
{
	Hsm_KeyExchangeRole	Role;				/**< role of the API user */
    uint8_t			Reserved[4];			/**< Reserved */
	uint32_t   		OwnEphemeralKeyId;	/**< own ephemeral key pair index, only for SM2 */
	uint32_t   		PeerEphemeralKeyId;	/**< friend ephemeral key pair index, only for SM2 */
	uint32_t  		OwnIdLength;			/**< length of own identity, only for SM2 */
	uint32_t  		PeerIdLength;			/**< length of friend identity, only for SM2 */
	uint64_t  		OwnIdPhyaddr;			/**< physical address of own identity, only for SM2 */
	uint64_t  		PeerIdPhyaddr;		/**< physical address of friend identity, only for SM2 */
} Hsm_Sm2Sm9KepCtx;

/**
 * @struct Hsm_KppReq
 * Define key exchange request ipc message
 * @NO{S06E08C06}
 */
typedef struct 
{
	Hsm_AlgoType	KppAlgo;			/**< key exchange algo */
    uint32_t		OwnKeyId;			/**< own key id tobe used for the opeartion */
    uint32_t		PeerKeyId;			/**< friend key id tobe used for the opeartion */
	uint32_t		DeriveKeyLen;
	union 
	{
		Hsm_EcdhCtx			Ecdh;		/**< ECDH scheme */
		Hsm_Sm2Sm9KepCtx	Sm2Kep;		/**< SM2 KEP scheme */
		Hsm_Sm2Sm9KepCtx	Sm9Kep;		/**< SM9 KEP scheme */
    } Ctx;								/**< scheme for selected kpp algorithm */
} Hsm_KppReq;

typedef struct 
{
	uint64_t  		CtxPhyaddr;
	uint32_t		CtxLength;
	uint32_t		SkeCtxNum;
	uint32_t		SkeCtxSize;
	uint32_t		HfeCtxNum;
	uint32_t		HfeCtxSize;
} Hsm_CryptoPmReq;

/**
 * @struct hsmCryptoSrv_t
 * Define crypto request ipc message
 * @NO{S06E08C02}
 */
typedef struct 
{
	uint32_t Version;							/**< api version */
	uint32_t Cmd;								/**< cmd for selected crypto request */
	union 
	{
		Hsm_MacReq			MacReq;			/**< mac request */
		Hsm_HashReq			HashReq;		/**< hash request */
		Hsm_AeadReq			AeadReq;		/**< aead request */
		Hsm_SignReq			SignReq;		/**< akcipher sign request */
		Hsm_SkcipherReq		SymReq;			/**< skcipher request */
		Hsm_AcipherReq		AcipherReq;		/**< akcipher Encrypt request */
		Hsm_KppReq			KppReq;			/**< key exchange request */
		Hsm_CryptoPmReq		PmReq;			/**< crypto pm request */
	} Srv;
} Hsm_CryproSrv;

/**
 * @struct hsmCryptoReply_t
 * Define crypto request reply result from ipc message
 * @NO{S06E08C02}
 */
typedef struct 
{
	uint32_t 	Result;					/**< request result success or not */
	uint32_t	HsmId;					/**< contain the request id from HSM after init request */
	uint32_t	OutLen;					/**< length of output data */
	uint32_t	DeriveKeyId;			/**< keyid of the deriver key after kpp opeartion */
	uint8_t		Out[HSM_MAX_TAG_LENGTH];/**< contain the tag data after aead Encrypt opeartion */
} Hsm_CryptoReply;

#endif  // _HSM_CRYPTO_INTERFACE_H_

