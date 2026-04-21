/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_cipher.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_CIPHER_H
#define HSM_PROVIDER_CIPHER_H

#include "hsm_provider_internal.h"

#ifdef __cplusplus
	extern "C" {
#endif

#define PROV_CIPHER_FLAG_AEAD             0x0001    /**< aead flag */
#define PROV_CIPHER_FLAG_CUSTOM_IV        0x0002    /**< custom flag */
#define PROV_CIPHER_FLAG_CTS              0x0004    /**< cts flag */
#define PROV_CIPHER_FLAG_TLS1_MULTIBLOCK  0x0008    /**< tls1 multblock flag */
#define PROV_CIPHER_FLAG_RAND_KEY         0x0010    /**< rand key flag */

#define PROV_CIPHER_FLAG_VARIABLE_LENGTH  0x0100    /**< variable length flag */
#define PROV_CIPHER_FLAG_INVERSE_CIPHER   0x0200    /**< inverse cipher flag */


#define TA_ALGO_AES_ECB		0U  /**< aes ecb skcipher algo*/
#define TA_ALGO_AES_CBC		1U  /**< aes cbc skcipher algo */
#define TA_ALGO_AES_CFB		2U  /**< aes cfb skcipher algo */
#define TA_ALGO_AES_OFB		3U  /**< aes ofb skcipher algo */
#define TA_ALGO_AES_CTR		4U  /**< aes ctr skcipher algo */
#define TA_ALGO_AES_XTS		5U  /**< aes xts skcipher algo */
#define TA_ALGO_SM4_ECB		6U  /**< sm4 ecb skcipher algo */
#define TA_ALGO_SM4_CBC		7U  /**< sm4 cbc skcipher algo */
#define TA_ALGO_SM4_CFB		8U  /**< sm4 cfb skcipher algo */
#define TA_ALGO_SM4_OFB		9U  /**< sm4 ofb skcipher algo */
#define TA_ALGO_SM4_CTR		10U /**< sm4 ctr skcipher algo */
#define TA_ALGO_SM4_XTS		11U /**< sm4 xts skcipher algo */

#define AES_IV_LEN			16  /**< aes iv length */
#define GENERIC_BLOCK_SIZE 16   /**< generic block size */

typedef struct prov_hsm_cipher_ctx_st PROV_HSM_CIPHER_CTX;

/**
 * @struct prov_hsm_cipher_ctx_st
 * @brief Define the descriptor of hsm cipher context.
 * @NO{S06EXXCXXI}
 */
struct prov_hsm_cipher_ctx_st {
    unsigned char key[KEY_SIZE_256BIT];   /**< The key */
    size_t keylen;             /**< key size (in bytes) */
    size_t ivlen;              /**< in size */
    size_t blocksize;          /**< block  size */
    unsigned int pad;          /**< Whether padding should be used or not */
    unsigned int iv_set;       /**< Set when the iv is copied to the iv/oiv buffers */
    unsigned char iv[GENERIC_BLOCK_SIZE];/**< The original value of the iv */
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
    unsigned long flag;     /**< cipher flag */
    unsigned int mode;      /**< encrypt/decrypt mode */
    unsigned long aes_mode; /**< aes mode */
    unsigned char remain[2 * GENERIC_BLOCK_SIZE];   /**< update remain data */
    size_t remain_len;      /**< update remain data */
    size_t stream;          /**< is stream */
    hb_skcipher_config init_config; /**< init config */
    hb_hsm_ctx actx;        /**< cipher context */
};

/**
 * @global_var hsm cipher ecb cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ecb_cipher_functions[];

/**
 * @global_var hsm cipher cbc cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_cbc_cipher_functions[];

/**
 * @global_var hsm cipher ctr cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ctr_cipher_functions[];

/**
 * @global_var hsm cipher cfb cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_cfb_cipher_functions[];

/**
 * @global_var hsm cipher ofb cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ofb_cipher_functions[];

/**
 * @global_var hsm cipher xts cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_xts_cipher_functions[];

/**
 * @global_var hsm cipher cbcsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_cbcsm4_cipher_functions[];

/**
 * @global_var hsm cipher ecbsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ecbsm4_cipher_functions[];

/**
 * @global_var hsm cipher ctrsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ctrsm4_cipher_functions[];

/**
 * @global_var hsm cipher cfbsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_cfbsm4_cipher_functions[];

/**
 * @global_var hsm cipher ofbsm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_ofbsm4_cipher_functions[];

/**
 * @global_var hsm cipher xtssm4 cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH hsm_cipher_xtssm4_cipher_functions[];

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_CIPHER_H */
