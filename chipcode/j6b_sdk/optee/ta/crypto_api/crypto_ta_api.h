// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Horizon.ai Limited
 */

#ifndef __CRYPTO_API_H__
#define __CRYPTO_API_H__

#define EN_MODE_ENCRYPT		0U
#define EN_MODE_DECRYPT		1U
#define EN_MODE_SIGN		2U
#define EN_MODE_VERIFY		3U
#define EN_MODE_MAC			4U
#define EN_MODE_DIGEST		5U
#define EN_MODE_DERIVE		6U

#define TA_AEAD_CCM_MODE			1
#define TA_AEAD_GCM_MODE			2

#define AES_BLOCK_SIZE		16U
#define SM4_BLOCK_SIZE		16U

#define TA_KEY_SIZE_128BIT		(128 / 8)
#define TA_KEY_SIZE_192BIT		(192 / 8)
#define TA_KEY_SIZE_256BIT		(256 / 8)

#define 	SZ_1K                   0x400U
#define 	SZ_8K                   0x2000U
#define 	SZ_16K                  0x4000U
#define 	SZ_1M                   0x100000U

#define OPTEE_SOFT_LIBRARY_FLAG 	0x5aU		/**< use optee soft crypto library */

#define HB_KM_PTA_UUID \
	{ \
		0x20734bc5, 0x50d2, 0x4725, \
		{ \
			0x9a, 0x02, 0xbd, 0x12, 0xd6, 0xbe, 0xe3, 0x1c \
		} \
	}

/**
 * @struct skcipher_ctx
 * Define the skcipher ta context
 * @NO{S06E05C04}
 */
struct skcipher_ctx {
	uint32_t algo;					/**< skcipher algorithm TEE_ALG_XX_XX, defined in tee_api_defines.h */
	uint32_t mode;					/**< TEE_MODE_ENCRYPT or TEE_MODE_DECRYPT */
	uint32_t key_size;				/**< sizeof of the keyid form CA */
	uint32_t obj_type;				/**< key size used in OP-TEE */
	uint32_t obj_key_size;			/**< key type used in OP-TEE */

	TEE_OperationHandle op_handle;	/**< skcipher ciphering operation handle */
	TEE_ObjectHandle key_handle;	/**< transient object to load the key */
	TEE_ObjectHandle key_handle2;	/**< transient object to load the key2, only for XTS */
};

TEE_Result crypto_skcipher_alloc_ctx(struct skcipher_ctx **ctx);
void crypto_skcipher_free_ctx(struct skcipher_ctx *ctx);

/**
 * @NO{S06E05C04U}
 * @ASIL{B}
 * @brief init skcipher operation, allocate operation resource and set key 
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] algo: TEE algo
 * @param[in] mode: TEE mode
 * @param[in] key: key id buffer
 * @param[in] key_len: key id length, for xts, length = 2 * sizeof(uint32_t)
 * @param[in] iv: iv buffer
 * @param[in] iv_len: length of iv
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_skcipher_init(struct skcipher_ctx *ctx, uint32_t algo, TEE_OperationMode mode, 
										const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len);

/**
 * @NO{S06E05C04U}
 * @ASIL{B}
 * @brief encrypt or decrypt input data
 *
 * @param[in] ctx: pointer of the struct skcipher_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_skcipher_update(struct skcipher_ctx *ctx, 
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

/**
 * @NO{S06E05C04U}
 * @ASIL{B}
 * @brief finalize the cipher operation
 *
 * @param[in] ctx: pointer of the struct skcipher_ctx
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_skcipher_final(struct skcipher_ctx *ctx, 
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

/**
 * @struct aead_ctx
 * Define the aead ta context
 * @NO{S06E05C03}
 */
struct aead_ctx {
	uint32_t algo;					/**< aead algorithm */
	uint32_t mode;					/**< TEE_MODE_ENCRYPT or TEE_MODE_DECRYPT */
	uint32_t key_size;				/**< sizeof of the keyid form CA */
	uint32_t obj_type;				/**< key size used in OP-TEE */
	uint32_t obj_key_size;			/**< key type used in OP-TEE */

	TEE_OperationHandle op_handle;	/**< aead ciphering operation handle */
	TEE_ObjectHandle key_handle;	/**< transient object to load the key */

	uint8_t tag[16];         /**< authentication tag - input for decryption, output for encryption */
    uint32_t taglen;      	/**< length of authentication tag data */
    uint32_t aadlen;
    uint32_t payloadlen;
};

TEE_Result crypto_aead_alloc_ctx(struct aead_ctx **ctx);
void crypto_aead_free_ctx(struct aead_ctx *ctx);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief init aead operation, allocate operation resource and set key 
 *
 * @param[in] ctx: pointer of the struct aead_ctx, must contain algo/mode/tag_len/aad_len/payload_len
 * @param[in] key: key id buffer
 * @param[in] key_len: key id length, should be equal to sizeof(uint32_t)
 * @param[in] iv: iv buffer
 * @param[in] iv_len: length of iv
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_init(struct aead_ctx *ctx, const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len);
/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief set associated data
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] aad: pointer of additional authentication data
 * @param[in] aad_len: length of additional authentication data, shoubel be equal to init 
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_setaad(struct aead_ctx *ctx, uint8_t *aad, uint32_t aad_len);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief set authentication tag, length of the tag for encryption and buffer of the tag for decryption
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] tag: pointer of tag data
 * @param[in] tag_len: length of tag
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_settag(struct aead_ctx *ctx, uint8_t *tag, uint32_t tag_len);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief get authentication tag after encryption
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[out] tag: pointer of tag data
 * @param[in] tag_len: length of tag buffer, must be equal to crypto_aead_settag param
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_gettag(struct aead_ctx *ctx, uint8_t *tag, uint32_t tag_len);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief encrypt or decrypt input data
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_update_data(struct aead_ctx *ctx,
									const uint8_t *src, uint32_t src_len,
									uint8_t *dst, uint32_t *dst_len);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief finalize the encrypt operation
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_encrypt_final(struct aead_ctx *ctx,
										const uint8_t *src, uint32_t src_len,
										uint8_t *dst, uint32_t *dst_len);

/**
 * @NO{S06E05C03U}
 * @ASIL{B}
 * @brief finalize the decrypt operation
 *
 * @param[in] ctx: pointer of the struct aead_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_aead_decrypt_final(struct aead_ctx *ctx,
										const uint8_t *src, uint32_t src_len,
										uint8_t *dst, uint32_t *dst_len);


/**
 * @struct md_ctx
 * Define the md ta context
 * @NO{S06E05C05}
 */
struct md_ctx {
	uint32_t algo;					/**< md algorithm TEE_ALG_XX_XX, defined in tee_api_defines.h */
	uint32_t mode;					/**< TEE_MODE_MAC or TEE_MODE_DIGEST */
	uint32_t key_size;				/**< sizeof of the keyid form CA */
	uint32_t obj_type;				/**< key size used in OP-TEE */
	uint32_t obj_key_size;			/**< key type used in OP-TEE */

	TEE_OperationHandle op_handle;	/**< mseeage digest operation handle */
	TEE_ObjectHandle key_handle;	/**< transient object to load the key */
};

TEE_Result crypto_md_alloc_ctx(struct md_ctx **ctx);
void crypto_md_free_ctx(struct md_ctx *ctx);


/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief init hash operation, allocate operation resource
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] algo: TEE algo
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_hash_init(struct md_ctx *ctx, uint32_t algo);

/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief message digest update function
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] in input data to be hashed
 * @param[in] in_len length of input data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_hash_update(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len);

/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief finalize the message digest operation and output the digest
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] in input data to be hashed
 * @param[in] in_len length of input data in bytes
 * @param[out] out filled with the message digest
 * @param[out] out_len length of returned digest data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_hash_final(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len,
 													   uint8_t *out, uint32_t *out_len);

/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief init mac operation, allocate operation resource and set keyid, set iv for gmac
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] algo: TEE algo
 * @param[in] mode: TEE operation mode
 * @param[in] key: key id buffer
 * @param[in] key_len: key id length, should be equal to sizeof(uint32_t)
 * @param[in] iv: iv buffer
 * @param[in] iv_len: length of iv
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_mac_init(struct md_ctx *ctx, uint32_t algo,
										const uint8_t *key, uint32_t key_len,
										const uint8_t *iv, uint32_t iv_len);
/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief message digest (mac mode)update function
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] in input data to be maced
 * @param[in] in_len length of input data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_mac_update(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len);

/**
 * @NO{S06E05C05U}
 * @ASIL{B}
 * @brief finalize the message digest (mac) operation and output the digest
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] in input data to be maced
 * @param[in] in_len length of input data in bytes
 * @param[out] out filled with the message digest
 * @param[out] out_len length of returned digest data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_md_mac_final(struct md_ctx *ctx, const uint8_t *in, uint32_t in_len,
 													   uint8_t *out, uint32_t *out_len);

struct akcipher_algo_tab {
	uint32_t ta_algo;
	uint32_t tee_algo;
	uint32_t obj_type;				/**< key size used in OP-TEE */
	uint32_t obj_key_size;			/**< key type used in OP-TEE */
	uint32_t curve;					/**< ecc curve */
};

/**
 * @struct akcipher_ctx
 * Define the akcipher ta context
 * @NO{S06E05C02}
 */
struct akcipher_ctx {
	uint32_t tee_algo;				/**< akcipher algorithm TEE_ALG_XX_XX, defined in tee_api_defines.h */
	uint32_t ree_algo;				/**< store the algo defined in CA */
	uint32_t mode;					/**< TEE operation mode */
	uint32_t key_size;				/**< sizeof of the keyid form CA */
	uint32_t obj_type;				/**< key size used in OP-TEE */
	uint32_t obj_key_size;			/**< key type used in OP-TEE */
	TEE_OperationHandle op_handle;	/**< akcipher ciphering operation handle */
	TEE_ObjectHandle key_handle;	/**< transient object to load the key */

	uint32_t curve;					/**< ecc curve */

    uint32_t salt_len;        		/**< saltlen used by RSA-PSS */

	const uint8_t *label;    		/**< label used by RSA-OAEP */
    uint32_t label_len;        		/**< length of label */

	const uint8_t *identity;   		/**< pointer to identity, used by SM2 */
    uint32_t identity_len;       	/**< length of identity */

	uint8_t prehash_flag;			/**< ph flag, used by eddsa */
	const uint8_t *context;   		/**< pointer to context, used by eddsa */
    uint32_t context_len;      		/**< length of context */
};

extern struct akcipher_algo_tab akcipher_algos[];
extern int akcipher_algo_count;


/*static const uint8_t sm2_testvector2_private[] = {
	0x39, 0x45, 0x20, 0x8F, 0x7B, 0x21, 0x44, 0xB1, 0x3F, 0x36, 0xE3, 0x8A,
	0xC6, 0xD3, 0x9F, 0x95, 0x88, 0x93, 0x93, 0x69, 0x28, 0x60, 0xB5, 0x1A,
	0x42, 0xFB, 0x81, 0xEF, 0x4D, 0xF7, 0xC5, 0xB8
};
static const uint8_t sm2_testvector2_public_x[] = {
	0x09, 0xF9, 0xDF, 0x31, 0x1E, 0x54, 0x21, 0xA1, 0x50, 0xDD, 0x7D, 0x16,
	0x1E, 0x4B, 0xC5, 0xC6, 0x72, 0x17, 0x9F, 0xAD, 0x18, 0x33, 0xFC, 0x07,
	0x6B, 0xB0, 0x8F, 0xF3, 0x56, 0xF3, 0x50, 0x20
};
static const uint8_t sm2_testvector2_public_y[] = {
	0xCC, 0xEA, 0x49, 0x0C, 0xE2, 0x67, 0x75, 0xA5, 0x2D, 0xC6, 0xEA, 0x71,
	0x8C, 0xC1, 0xAA, 0x60, 0x0A, 0xED, 0x05, 0xFB, 0xF3, 0x5E, 0x08, 0x4A,
	0x66, 0x32, 0xF6, 0x07, 0x2D, 0xA9, 0xAD, 0x13
};
static const uint8_t x25519_alice_private[] = {
	0x77, 0x07, 0x6d, 0x0a, 0x73, 0x18, 0xa5, 0x7d,
	0x3c, 0x16, 0xc1, 0x72, 0x51, 0xb2, 0x66, 0x45,
	0xdf, 0x4c, 0x2f, 0x87, 0xeb, 0xc0, 0x99, 0x2a,
	0xb1, 0x77, 0xfb, 0xa5, 0x1d, 0xb9, 0x2c, 0x2a
};
static const uint8_t x25519_alice_public[] = {
	0x85, 0x20, 0xf0, 0x09, 0x89, 0x30, 0xa7, 0x54,
	0x74, 0x8b, 0x7d, 0xdc, 0xb4, 0x3e, 0xf7, 0x5a,
	0x0d, 0xbf, 0x3a, 0x0d, 0x26, 0x38, 0x1a, 0xf4,
	0xeb, 0xa4, 0xa9, 0x8e, 0xaa, 0x9b, 0x4e, 0x6a
};*/
/* Ed25519 test vectors (RFC 8032 - 7.1) */

TEE_Result crypto_akcipher_alloc_ctx(struct akcipher_ctx **ctx);
void crypto_akcipher_free_ctx(struct akcipher_ctx *ctx);


/**
 * @NO{S06E05C02U}
 * @ASIL{B}
 * @brief init mac operation, allocate operation resource and set keyid, set iv for gmac
 *
 * @param[in] ctx: pointer of the struct md_ctx
 * @param[in] algo: TEE algo
 * @param[in] mode: TEE operation mode
 * @param[in] key: key id buffer
 * @param[in] key_len: key id length, should be equal to sizeof(uint32_t)
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_akcipher_init(struct akcipher_ctx *ctx, uint32_t algo, TEE_OperationMode mode,
										uint8_t *key, uint32_t key_len);


/**
 * @NO{S06E05C02U}
 * @ASIL{B}
 * @brief encrypt data with akcipher
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_rsa_pkcsv1_5_encrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

/**
 * @NO{S06E05C02U}
 * @ASIL{B}
 * @brief decrypt data with akcipher
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] src input data
 * @param[in] src_len length of input data in bytes
 * @param[out] dst output data
 * @param[out] dst_len length of returned output data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_rsa_pkcsv1_5_decrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

TEE_Result crypto_sm2_pke_encrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

TEE_Result crypto_sm2_pke_decrypt(struct akcipher_ctx *ctx,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);


TEE_Result crypto_rsa_oaep_encrypt(struct akcipher_ctx *ctx, const uint8_t *label, uint32_t label_len,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);

TEE_Result crypto_rsa_oaep_decrypt(struct akcipher_ctx *ctx, const uint8_t *label, uint32_t label_len,
											const uint8_t *src, uint32_t src_len,
											uint8_t *dst, uint32_t *dst_len);






/**
 * @NO{S06E05C02U}
 * @ASIL{B}
 * @brief generate the signature for the hashed message
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] msg hashed message data
 * @param[in] msg_len length of input data in bytes
 * @param[out] sig signature data
 * @param[out] sig_len length of returned sig data in bytes
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_rsa_pkcsv1_5_sign(struct akcipher_ctx *ctx, 
										const uint8_t *msg, uint32_t msg_len,
										uint8_t *sig, uint32_t *sig_len);

/**
 * @NO{S06E05C02U}
 * @ASIL{B}
 * @brief verify a signature of the hased message is valid or not
 *
 * @param[in] ctx: pointer of the struct akcipher_ctx
 * @param[in] msg hashed message data
 * @param[in] msg_len length of input data in bytes
 * @param[in] sig signature data
 * @param[in] sig_len max length of sig buffer
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_rsa_pkcsv1_5_verify(struct akcipher_ctx *ctx, 
										const uint8_t *msg, uint32_t msg_len,
										const uint8_t *sig, uint32_t sig_len);

TEE_Result crypto_rsa_pss_sign(struct akcipher_ctx *ctx, int32_t salt_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len);

TEE_Result crypto_rsa_pss_verify(struct akcipher_ctx *ctx, uint32_t salt_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len);

TEE_Result crypto_sm2_dsa_sign(struct akcipher_ctx *ctx, const uint8_t *id, uint32_t id_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len);

TEE_Result crypto_sm2_dsa_verify(struct akcipher_ctx *ctx, const uint8_t *id, uint32_t id_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len);

TEE_Result crypto_ecdsa_sign(struct akcipher_ctx *ctx,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len);

TEE_Result crypto_ecdsa_verify(struct akcipher_ctx *ctx,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len);

TEE_Result crypto_eddsa_sign(struct akcipher_ctx *ctx, uint32_t ph_flag, 
									const uint8_t *context, uint32_t context_len,
									const uint8_t *msg, uint32_t msg_len,
									uint8_t *sig, uint32_t *sig_len);

TEE_Result crypto_eddsa_verify(struct akcipher_ctx *ctx, uint32_t ph_flag, 
									const uint8_t *context, uint32_t context_len,
									const uint8_t *msg, uint32_t msg_len,
									const uint8_t *sig, uint32_t sig_len);


#define SM2_INITIATOR        0U
#define SM2_RESPONDER        1U


/**
 * @struct kpp_ctx
 * Define the key exchange ta context
 * @NO{S06E05C06}
 */
struct kpp_ctx {
	uint32_t algo;						/**< kpp algorithm TEE_ALG_XX_XX, defined in tee_api_defines.h */
	uint32_t mode;						/**< TEE_MODE_DERIVE */
	uint32_t optee_soft_lib_flag;		/**< use optee crypto library */
	uint32_t key_size;					/**< sizeof of the keyid form CA */
	uint32_t obj_type;					/**< key size used in OP-TEE */
	uint32_t obj_key_size;				/**< key type used in OP-TEE */
	TEE_OperationHandle op_handle;		/**< akcipher ciphering operation handle */
	TEE_ObjectHandle key_handle;		/**< transient object to load the key */
	TEE_ObjectHandle key_handle2;		/**< transient object to load the key2 */
	TEE_ObjectHandle derived_key_handle;	/**< transient object to load the derived key */

	uint32_t curve;						/**< ecc curve */

	uint32_t peer_key_id;   			/**< id of friend key */

    /* following is only for sm2 */
    uint32_t role;						/**< API role, initiator or responder */
	uint32_t peer_ephemeral_key_id;		/**< id of friend ephemeral key */

	uint8_t *initiator_identity;	/**< initiator identity*/
    uint32_t initiator_identity_len;	/**< length of initiator identity */

    uint8_t *responder_identity;	/**< responder identity*/
    uint32_t responder_identity_len;	/**< length of responder identity */
};

TEE_Result crypto_kpp_alloc_ctx(struct kpp_ctx **ctx);
void crypto_kpp_free_ctx(struct kpp_ctx *ctx);


/**
 * @NO{S06E05C06U}
 * @ASIL{B}
 * @brief init kpp operation, allocate operation resource and set keyid
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] algo: TEE algo
 * @param[in] own_key: own key id buffer
 * @param[in] own_keylen: own key id length, should be equal to sizeof(uint32_t)
 * @param[in] own_ephemeral_key: own ephemeral key id buffer
 * @param[in] own_ephemeral_keylen: own ephemeral key id length, should be equal to sizeof(uint32_t)
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_kpp_init(struct kpp_ctx *ctx, uint32_t algo, 
								uint8_t *own_key, uint32_t own_keylen,
								uint8_t *own_ephemeral_key, uint32_t own_ephemeral_keylen);

/**
 * @NO{S06E05C06U}
 * @ASIL{B}
 * @brief set identity params for sm2
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[in] initiatorid: initiator's identity
 * @param[in] initiatorid_len: length of the initiator's identity
 * @param[in] responderid: responder's identity
 * @param[in] responderid_len: length of the responder's identity
 * @param[in] role: API role, initiator or responder
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_kpp_sm2_set_param(struct kpp_ctx *ctx, uint8_t *peer_eph_key, uint32_t peer_eph_key_len, 
											uint8_t *initiatorid, uint32_t initiatorid_len,
											uint8_t *responderid, uint32_t responderid_len, uint32_t role);

/**
 * @NO{S06E05C06U}
 * @ASIL{B}
 * @brief compute the shared secret as defined by the algorithm
 *
 * @param[in] ctx: pointer of the struct kpp_ctx
 * @param[out] out: derived key id
 * @param[out] out_len: length of the derived key id
 *
 * @retval TEE_SUCCESS: success
 * @retval others: fail
 *
 * @callgraph
 * @callergraph
 * @design
 */
TEE_Result crypto_kpp_derive(struct kpp_ctx *ctx, uint8_t *peer_key, uint32_t peer_keylen,
									uint8_t *out, uint32_t *out_len);

#endif /* __CRYPTO_API_H__ */
