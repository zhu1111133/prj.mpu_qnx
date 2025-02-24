// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

/**
 * @file crypto_ta.h
 *
 * @NO{S06E02C02U}
 * @ASIL{B}
 */

#ifndef __CRYPTO_TA_H__
#define __CRYPTO_TA_H__

/**
 * @def TA_SKCIPHER_UUID
 * UUID of the skcipher trusted application
 */
#define TA_SKCIPHER_UUID \
	{ 0xe5cbaf39, 0xf1a3, 0x4761, \
		{ 0xac, 0x0f, 0x02, 0xa3, 0xf1, 0xcd, 0x33, 0x04 } }

/**
 * @enum skcipher_algo
 * Describe skcipher algo
 */
enum skcipher_algo {
	TA_ALGO_AES_ECB = 0,
	TA_ALGO_AES_CBC = 1,
	TA_ALGO_AES_CFB = 2,
	TA_ALGO_AES_OFB = 3,
	TA_ALGO_AES_CTR = 4,
	TA_ALGO_AES_XTS = 5,
	TA_ALGO_SM4_ECB = 6,
	TA_ALGO_SM4_CBC = 7,
	TA_ALGO_SM4_CFB = 8,
	TA_ALGO_SM4_OFB = 9,
	TA_ALGO_SM4_CTR = 10,
	TA_ALGO_SM4_XTS = 11
};

/**
 * @def TA_SKCIPHER_CMD_INIT
 * TA_SKCIPHER_CMD_INIT - allocate TEE resources required, set key handle and iv
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_ENCRYPT/EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_INIT		0

/**
 * @def TA_SKCIPHER_CMD_UPDATE
 * TA_SKCIPHER_CMD_UPDATE - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_UPDATE		1

/**
 * @def TA_SKCIPHER_CMD_FINAL
 * TA_SKCIPHER_CMD_FINAL - end skcipher process
 * param[0] unused
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_SKCIPHER_CMD_FINAL		2

/**
 * @def TA_AEAD_UUID
 * UUID of the aead trusted application
 */
#define TA_AEAD_UUID \
	{ 0x7949bc6d, 0x5955, 0x4316, \
		{ 0xbf, 0xe3, 0x73, 0x9f, 0x69, 0xc0, 0x4b, 0x0f } }

/**
 * @enum aead_algo
 * Describe aead algo
 */
enum aead_algo {
	TA_ALGO_AES_CCM = 0,
	TA_ALGO_AES_GCM = 1,
	TA_ALGO_SM4_CCM = 2,
	TA_ALGO_SM4_GCM = 3
};

/**
 * @def TA_AEAD_CMD_INIT
 * TA_AEAD_CMD_INIT - Allocate TEE resources required for the aead operation
 * param[0] (value) a: fisrt 8 bit is algo, last 8 bit id mode, b: taglen
 * param[1] (memref) key handle
 * param[2] (memref) initial vector, size shall equal block length
 * param[3] (value) a: payload_len, b: aad_len
 */
#define TA_AEAD_CMD_INIT       0

/**
 * @def TA_AEAD_CMD_SET_AAD
 * TA_AEAD_CMD_SET_AAD - set associated data
 * param[0] (memref) associated data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_AAD    1

/**
 * @def TA_AEAD_CMD_SET_TAG
 * TA_AEAD_CMD_SET_TAG - set authentication tag, length of the tag for encryption and buffer of the tag for decryption
 * param[0] (memref) buffer: NULL for encryption, tag data pointer for decryption; size: length of tag length for encryption and decryption
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_SET_TAG    2

/**
 * @def TA_AEAD_CMD_GET_TAG
 * TA_AEAD_CMD_GET_TAG - get authentication tag after encryption
 * param[0] (memref) authentication tag data
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_GET_TAG    3

/**
 * @def TA_AEAD_CMD_UPDATE_DATA
 * TA_AEAD_CMD_UPDATE_DATA - send data for encrypt/decrypt
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_UPDATE_DATA       4

/**
 * @def TA_AEAD_CMD_ENC_FINAL
 * TA_AEAD_CMD_ENC_FINAL - end aead encrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_ENC_FINAL        5

/**
 * @def TA_AEAD_CMD_DEC_FINAL
 * TA_AEAD_CMD_DEC_FINAL - end aead decrypt process
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer (shall be bigger than input buffer)
 * param[2] unused
 * param[3] unused
 */
#define TA_AEAD_CMD_DEC_FINAL        6

/**
 * @enum md_algo
 * Describe message digest algo
 */
enum md_algo {
	TA_ALGO_SHA224 = 0,
	TA_ALGO_SHA256,
	TA_ALGO_SHA384,
	TA_ALGO_SHA512,
	TA_ALGO_SHA3_224,
	TA_ALGO_SHA3_256,
	TA_ALGO_SHA3_384,
	TA_ALGO_SHA3_512,
	TA_ALGO_SM3,
	TA_ALGO_HMAC_SHA224,
	TA_ALGO_HMAC_SHA256,
	TA_ALGO_HMAC_SHA384,
	TA_ALGO_HMAC_SHA512,
	TA_ALGO_HMAC_SHA3_224,
	TA_ALGO_HMAC_SHA3_256,
	TA_ALGO_HMAC_SHA3_384,
	TA_ALGO_HMAC_SHA3_512,
	TA_ALGO_HMAC_SM3,
	TA_ALGO_AES_CMAC,
	TA_ALGO_SM4_CMAC,
};

/**
 * @def TA_MD_UUID
 * UUID of the md trusted application f1ea903b-847e-4a10-9eb5-ec87a4cf5280
 */
#define TA_MD_UUID \
	{ 0xf1ea903b, 0x847e, 0x4a10, \
		{ 0x9e, 0xb5, 0xec, 0x87, 0xa4, 0xcf, 0x52, 0x80 } }

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_MD_CMD_INIT       0

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_UPDATE    1

/**
 * @def TA_MD_CMD_FINAL
 * TA_MD_CMD_FINAL - finalize the MD operation with a last chunk of message
 * param[0] (memref) in buffer
 * param[0] (memref) out buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_MD_CMD_FINAL     2

/**
 * @def TA_AKCIPHER_UUID
 * UUID of the acipher example trusted application ff96edcf-bf0b-4422-90bd-a7221864fcc2
 */
#define TA_AKCIPHER_UUID \
	{ 0xff96edcf, 0xbf0b, 0x4422, { \
		0x90, 0xbd, 0xa7, 0x22, 0x18, 0x64, 0xfc, 0xc2 } }

/**
 * @enum akcipher_algo
 * Describe akcipher algo
 */
enum akcipher_algo {
	TA_ALGO_RSASSA_PKCS1_V1_5_SHA256 = 0,
	TA_ALGO_RSASSA_PKCS1_V1_5_SHA384 = 1,
	TA_ALGO_RSASSA_PKCS1_V1_5_SHA512 = 2,
	TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA256 = 3,
	TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA384 = 4,
	TA_ALGO_RSASSA_PKCS1_PSS_MGF1_SHA512 = 5,
	TA_ALGO_RSAES_PKCS1_V1_5 = 6,
	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA256 = 7,
	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA384 = 8,
	TA_ALGO_RSAES_PKCS1_OAEP_MGF1_SHA512 = 9,
	TA_ALGO_ECDSA_P256 = 10,
	TA_ALGO_ECDSA_P384 = 11,
	TA_ALGO_ECDSA_P521 = 12,
	TA_ALG_SM2_PKE = 13,
	TA_ALG_SM2_DSA_SM3 = 14,
	TA_ALGO_ED25519 = 15,
	TA_ALGO_ED448 = 16,
};

/**
 * @def TA_AKCIPHER_CMD_INIT
 * TA_AKCIPHER_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_INIT       0

/**
 * @def TA_AKCIPHER_CMD_ENC
 * TA_AKCIPHER_CMD_ENC - encrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_ENC        1

/**
 * @def TA_AKCIPHER_CMD_DEC
 * TA_AKCIPHER_CMD_DEC - decrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_DEC        2

/**
 * @def TA_AKCIPHER_CMD_SIGN
 * TA_AKCIPHER_CMD_SIGN - performs a sign operation of the message and retrieve the signature data
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_SIGN        3

/**
 * @def TA_AKCIPHER_CMD_VERIFY
 * TA_AKCIPHER_CMD_VERIFY - verify the signature data is valid or not
 * param[0] (memref) message data, not hashed
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_AKCIPHER_CMD_VERIFY      4


/**
 * @def TA_KPP_UUID
 * UUID of the kpp trusted application dd9f392e-b49d-450e-bffa-1791764777a5
 */
#define TA_KPP_UUID \
	{ 0xdd9f392e, 0xb49d, 0x450e, \
		{ 0xbf, 0xfa, 0x17, 0x91, 0x76, 0x47, 0x77, 0xa5 } }

enum kpp_algo {
	TA_ALGO_ECDH_P256 = 0,
	TA_ALGO_ECDH_P384 = 1,
	TA_ALGO_ECDH_P521 = 2,
	TA_ALG_SM2_KEP	= 3,
	TA_ALG_X25519	= 4,
	TA_ALGO_X448	= 5,
};

/**
 * @def TA_KPP_CMD_INIT
 * TA_KPP_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) own key handle
 * param[2] (memref) own ephemeral key handle
 * param[3] (value) a: type of the derived key, b: length of the derived key
 */
#define TA_KPP_CMD_INIT_KEY       1

/**
 * @def TA_KPP_CMD_SM2_SET_ID
 * TA_KPP_CMD_SM2_SET_ID - set own identity and friend identity and API user role for SM2_KEP
 * param[0] (memref) initiator identity
 * param[1] (memref) responser identity
 * param[2] (value) a: role SM2_INITIATOR or SM2_RESPONDER, b: unused
 * param[3] unused
 */
#define TA_KPP_CMD_SM2_SET_PARAM    	2

/**
 * @def TA_KPP_CMD_DERIVE
 * TA_KPP_CMD_DERIVE - compute and retrieve the derived key
 * param[0] (memref) derivedKey id
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_KPP_CMD_DERIVE        3

/**
 * @def TA_GMAC_UUID
 * UUID of the SM9 trusted application
 */
#define TA_GMAC_UUID \
	{ 0xf472b3a9, 0xf31f, 0x4df9, \
		{ 0xa7, 0x3a, 0xab, 0x08, 0x55, 0x0a, 0x3e, 0xfd } }

/**
 * @def TA_MD_CMD_INIT
 * TA_MD_CMD_INIT - allocate TEE resources required for the md operation, set optional key handle for MAC, set iv for GMAC
 * param[0] (value) a: TA_ALGO_xxx, b: unused
 * param[1] (memref) key handle
 * param[2] (memref) iv
 * param[3] unused
 */
#define TA_GMAC_CMD_INIT       0

/**
 * @def TA_MD_CMD_UPDATE
 * TA_MD_CMD_UPDATE - MD update operation, Push a chunk of data into the OP-TEE for transformation
 * param[0] (memref) in buffer
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_GMAC_CMD_GENERATE    1

/**
 * @def TA_ECIES_UUID
 * UUID of the SM9 trusted application
 */
#define TA_ECIES_UUID \
	{ 0xb96a2250, 0x139d, 0x4d3d, \
		{ 0x8e, 0x7e, 0xc3, 0x59, 0x12, 0x2d, 0xee, 0xf3 } }

/**
 * @def TA_AKCIPHER_CMD_INIT
 * TA_AKCIPHER_CMD_INIT - Allocate TEE resources required for the akcipher operation
 * param[0] (value) a: TA_ALGO_xxx, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) key handle
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_INIT       0

/**
 * @def TA_AKCIPHER_CMD_SET_PARAMS
 * TA_AKCIPHER_CMD_SET_PARAMS - set some optional or mandatory params for akcipher algo
 * param[0] (memref) struct hb_akcipher_params params
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_SET_MODE    1

/**
 * @def TA_AKCIPHER_CMD_ENC
 * TA_AKCIPHER_CMD_ENC - encrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_ENC        2

/**
 * @def TA_AKCIPHER_CMD_DEC
 * TA_AKCIPHER_CMD_DEC - decrypt input buffer into output buffer by akcipher
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_ECIES_CMD_DEC        3

/**
 * @def TA_SM9_UUID
 * UUID of the SM9 trusted application
 */
#define TA_SM9_UUID \
	{ 0x220ecb13, 0x18a1, 0x4b32, \
		{ 0x86, 0x7b, 0x03, 0x2b, 0x1d, 0x2f, 0xd7, 0x97 } }

/**
 * @def TA_SM9_CMD_INIT
 * TA_SM9_CMD_INIT - Allocate resources required for the SM9 operation
 * param[0] (value) a: TA_ALGO_SM9_XX, b: EN_MODE_SIGN、EN_MODE_VERIFY、EN_MODE_ENCRYPT、EN_MODE_DECRYPT
 * param[1] (memref) masterkey handle
 * param[2] (memref) identity
 * param[3] unused
 */
#define TA_SM9_CMD_INIT       0

/**
 * @def TA_SM9_CMD_ENCRYPT
 * TA_SM9_CMD_ENCRYPT - encrypt input buffer into output buffer by sm9
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_ENCRYPT		1

/**
 * @def TA_SM9_CMD_DECRYPT
 * TA_SM9_CMD_DECRYPT - decrypt input buffer into output buffer by sm9
 * param[0] (memref) input buffer
 * param[1] (memref) output buffer
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_DECRYPT		2

/**
 * @def TA_SM9_CMD_SIGN
 * TA_SM9_CMD_SIGN - performs a sign operation of the message and retrieve the signature data by sm9
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_SIGN			3

/**
 * @def TA_SM9_CMD_VERIFY
 * TA_SM9_CMD_VERIFY - verify the signature data of sm9 is valid or not
 * param[0] (memref) message data
 * param[1] (memref) signature data
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_VERIFY		4

/**
 * @def TA_SM9_CMD_SET_KEYEXCHANGE_PARAM
 * TA_SM9_CMD_SET_KEYEXCHANGE_PARAM - set necessary params for sm9 keyexchange
 * param[0] (memref) own ephemeral key id
 * param[1] (memref) friend ephemeral key id
 * param[2] (memref) friend identity
 * param[3] (value) a: role, b: unuse
 */
#define TA_SM9_CMD_SET_KEYEXCHANGE_PARAM	5

/**
 * @def TA_SM9_CMD_KEYEXCHANGE
 * TA_SM9_CMD_KEYEXCHANGE - compute and retrieve the derived key by sm9
 * param[0] (memref) derivedKey id
 * param[1] unused
 * param[2] unused
 * param[3] unused
 */
#define TA_SM9_CMD_KEYEXCHANGE		6

/* UUID of the SECSAV trusted application */
/**
 * @def TA_SECSAV_UUID
 * secure save TA UUID
 */
#define TA_SECSAV_UUID \
	{ 0xdcc75b9c, 0x4af2, 0x4067, \
		{ 0xad, 0x6f, 0xb6, 0x57, 0x7b, 0xe8, 0x24, 0xae } }
/**
 * @def HOBOT_SECSAVE_CMD_UPDATE
 * in	params[0].value a:keytype b:keysize
 * in	params[1].memref source key
 * in	params[2].value a:update keyid
 */
#define HOBOT_SECSAVE_CMD_UPDATE		0x01
/**
 * @def HOBOT_SECSAVE_CMD_IMPORT_RAW
 * in   params[0].memref hb_key_meta_data header
 * in   params[1].memref hb_key_meta_data payload
 * in	params[2].memref key name
 * out	params[3].value a:keyid
 */
#define HOBOT_SECSAVE_CMD_IMPORT_RAW		0x02

/**
 * @def HOBOT_SECSAVE_CMD_IMPORT_ENC
 * in   params[0].memref hb_key_meta_data in ciphertext
 * in	params[1].memref key name
 * out	params[2].value a:key type b:key size
 * out	params[3].value a:keyid
 */
#define HOBOT_SECSAVE_CMD_IMPORT_ENC		0x03

/**
 * @def HOBOT_SECSAVE_CMD_INFO_INQ
 * in   params[0].memref hb_key_meta_data in ciphertext
 * out  params[1].memref hb_key_meta_data header
 */
#define HOBOT_SECSAVE_CMD_INFO_INQ		0x04

/**
 * @def HOBOT_SECSAVE_CMD_STORE
 * in   params[0].memref src_shm
 * out  params[1].memref dst_shm
 */
#define HOBOT_SECSAVE_CMD_STORE			0x05

/**
 * @def HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC
 * in	params[0].value a:keyid
 * out	params[1].memref output key data
 */
#define HOBOT_SECSAVE_CMD_EXPORT_KEY_SPEC	0x06

#define HOBOT_KM_CMD_GEN_KEY	  0x07

#define HOBOT_KM_CMD_EXPORT_KEY	  0x08

#define HOBOT_KM_CMD_GET_INFO     0x09

#define HOBOT_KM_CMD_DEL_KEY	  0x0a

#define HOBOT_KM_CMD_SEARCH_KEY	  0x0b

#define HOBOT_KM_CMD_DERIVE_KEY	  0x0c

#define HOBOT_KM_CMD_CLEAR_ALL	  0x0d

#define HOBOT_KM_CMD_RESET   	  0x20

#define EXPORT_KEY_MAGIC 0xe477cea9
#define IMP_ENCKEY_MAGIC 0x0a94b3d6

#define HSM_CORE_ID_MAIN_A78     (2)
#define HSM_CORE_TYPE_MAIN_A78     (0x1<<HSM_CORE_ID_MAIN_A78)

#define HB_KM_HEAD_MAGIC        0x6b646174
#define HB_MAX_PATH_LEN         128

typedef int64_t key_serial_t;

#define TEE_TYPE_STDATA						0xA00000C0
#define TEE_TYPE_CMAC_AES					0xA00000C1
#define TEE_TYPE_TYPE_SM2_PKE_KEYPAIR      	0xA1000047
#define TEE_TYPE_TYPE_SM9_DSA_PUBLIC_KEY   	0xA000004a
#define TEE_TYPE_TYPE_SM9_DSA_KEYPAIR      	0xA100004a
#define TEE_TYPE_TYPE_SM9_KEP_PUBLIC_KEY   	0xA000004b
#define TEE_TYPE_TYPE_SM9_KEP_KEYPAIR      	0xA100004b
#define TEE_TYPE_TYPE_SM9_PKE_PUBLIC_KEY   	0xA000004c
#define TEE_TYPE_TYPE_SM9_PKE_KEYPAIR      	0xA100004c

#define TEE_TYPE_TYPE_GENERIC_SECRET       	0xA0000000
#define TEE_TYPE_TYPE_ED448_PUBLIC_KEY     	0xA0000048
#define TEE_TYPE_TYPE_ED448_KEYPAIR        	0xA1000048
#define TEE_TYPE_TYPE_X448_PUBLIC_KEY      	0xA0000049
#define TEE_TYPE_TYPE_X448_KEYPAIR         	0xA1000049
#define TEE_TYPE_TYPE_FDE_DERIVE_KEY       	0xA00000EE

typedef struct {
	uint16_t key_flags; /**< HB_KF_FUNC_ENCRYPT */
	uint16_t key_usage; /**< HB_KEY_USAGE_SBL_SECBOOT */
	uint32_t reserved;
} hb_key_perm;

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

typedef struct
{
    key_serial_t  key_id; /**< delete the key */
} hb_key_revoke_req;

typedef struct {
	uint32_t magic; /**< magic naumber. HB_KM_HEAD_MAGIC. */
	uint32_t version; /**< NA */
	union
	{
		hb_key_gen_req                 gen_req;    /**< generate a key request. */
		hb_key_revoke_req              revoke_req; /**< revoke a key request. */
	} srv;
} hb_key_desc;

#endif /* __CRYPTO_TA_H__ */
