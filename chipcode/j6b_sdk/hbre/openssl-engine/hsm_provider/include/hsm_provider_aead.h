/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_aead.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_AEAD_H
#define HSM_PROVIDER_AEAD_H

#include "hsm_provider_internal.h"

#ifdef __cplusplus
	extern "C" {
#endif

#define AES_GCM_BLOCK_SIZE	1           /**< gcm block size */
#define AES_CCM_BLOCK_SIZE	1           /**< ccm block size */
#define AES_MAX_TAG_SIZE	16U         /**< max tag size */
#define HSM_GCM_DEFAULT_IV_LEN		12  /**< gcm default iv length */

#define HSM_CRYPTO_CTX_FLAG_AEAD_SET_AAD        0x4U  /**< set aad  */

#define HSM_AES_GCM_FLAGS   				  \
				((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1   | \
				(uint32_t)EVP_CIPH_CUSTOM_IV 			| \
				(uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER   | \
				(uint32_t)EVP_CIPH_ALWAYS_CALL_INIT 	| \
				(uint32_t)EVP_CIPH_CTRL_INIT 			| \
				(uint32_t)EVP_CIPH_CUSTOM_COPY 		    | \
				(uint32_t)EVP_CIPH_FLAG_AEAD_CIPHER 	| \
				(uint32_t)EVP_CIPH_GCM_MODE)        /**< Flags for AES-GCM method. */

#define HSM_AES_CCM_FLAGS   				  \
				((uint32_t)EVP_CIPH_FLAG_DEFAULT_ASN1   | \
				(uint32_t)EVP_CIPH_CUSTOM_IV 			| \
				(uint32_t)EVP_CIPH_FLAG_CUSTOM_CIPHER   | \
				(uint32_t)EVP_CIPH_ALWAYS_CALL_INIT 	| \
				(uint32_t)EVP_CIPH_CTRL_INIT 			| \
				(uint32_t)EVP_CIPH_CUSTOM_COPY 		    | \
				(uint32_t)EVP_CIPH_FLAG_AEAD_CIPHER 	| \
				(uint32_t)EVP_CIPH_CCM_MODE)        /**< Flags for AES-GCM method. */

/**
 * @struct hb_hsm_aead_ctx
 * @brief Define the descriptor of hsm aead context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
	hb_hsm_ctx		tee_ctx;                /**< Tee context */
	uint32_t		algo;                   /**< aead algo */
    unsigned char 	key[KEY_SIZE_256BIT];   /**< The key */
    unsigned char  iv[AES_BLOCK_SIZE];      /**< IV to use with encrypt/decrypt. */
    uint32_t       ivlen;                   /**< Length of IV data */
    unsigned char  tag[AES_MAX_TAG_SIZE];   /**< Tag created when encrypting or tag set for decryption. */
    uint32_t       taglen;                  /**< Length of tag data stored. */
    unsigned char *aad;                     /**< Additional Authentication Data (AAD) - cumulative. */
    size_t       	aadlen;                 /**< Length of AAD stored. */
    uint32_t        L;                      /**< L */
    size_t        	payloadlen;             /**< payload length */
	int 			encrypt;                /**< encrypt/decrypt mode */
    uint32_t 		key_set;                /**< Set if key initialised */
    uint32_t 		iv_set;                 /**< Set if an iv is set */
    uint32_t 		payloadlen_set;         /**< Set if key initialised */
    uint32_t 		tag_set;                /**< Set if an tag is set when decrypt */
} hb_hsm_aead_ctx;

#define GENERIC_BLOCK_SIZE 16     /**< generic block size */
/**
 * @struct prov_hsm_aead_ctx_st
 * @brief Define the descriptor of hsm aead context.
 * @NO{S06EXXCXXI}
 */
typedef struct prov_hsm_aead_ctx_st {
    size_t keylen;                  /**< key size (in bytes) */
    unsigned int iv_set;            /**< Set when the iv is copied to the iv/oiv buffers */
    OSSL_LIB_CTX *libctx;           /**< procider lib context */
    hb_hsm_aead_ctx aead_ctx;       /**< aead context */
} PROV_HSM_AEAD_CTX;

/**
 * @global_var hsm cipher gcm128 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_gcm128_cipher_functions[];

/**
 * @global_var hsm cipher gcm192 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_gcm192_cipher_functions[];

/**
 * @global_var hsm cipher gcm256 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_gcm256_cipher_functions[];

/**
 * @global_var hsm cipher gcmsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_gcmsm4_cipher_functions[];

/**
 * @global_var hsm cipher ccm128 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ccm128_cipher_functions[];

/**
 * @global_var hsm cipher ccm192 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ccm192_cipher_functions[];

/**
 * @global_var hsm cipher ccm256 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ccm256_cipher_functions[];

/**
 * @global_var hsm cipher ccmsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ccmsm4_cipher_functions[];

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_AEAD_H */
