/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 /**
 * @file hsm_provider_pkey_rsa.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_RSA_H
#define HSM_PROVIDER_RSA_H

#include "hsm_provider_internal.h"
#include <openssl/rsa.h>

#ifdef __cplusplus
	extern "C" {
#endif

#define ARRAY_SIZE(a) (sizeof (a) / sizeof ((a)[0]))
/* Set salt length to maximum possible */
#define HSM_RSA_PSS_SALTLEN_MAX    -1       /**<  max salt length */
#define HSM_RSA_MAX_SIGNATURE_LENGTH    512	/**<  max signature length */

/**
 * @struct hsm_rsa_algo_st
 * @brief Define the descriptor of rsa algo.
 * @NO{S06EXXCXXI}
 */
struct hsm_rsa_algo_st {
	int opeartion;
    uint32_t hash_algo;
	int padding;
	uint32_t hsm_algo;
};

/**
 * @struct hsm_asym_rsa_st
 * @brief Define the descriptor of rsa context.
 * @NO{S06EXXCXXI}
 */
typedef struct hsm_asym_rsa_st {
	struct hb_crypto_st context;     /**< crypro context*/
	uint32_t flag;                   /**< the flag of rsa*/
    key_serial_t keyid;              /**< the key id */
	uint32_t n_bitlen;               /**< the bit length*/
	uint32_t is_private;             /**< is private data*/
    int pad_mode;                    /**< RSA padding mode */
    EVP_MD *md;                      /**< message digest */
    const EVP_MD *mgf1md;            /**< message digest for MGF1 */
	int	md_set;                      /**< is md set */
	int	mgf1md_set;                  /**< is mg1md set*/
	uint8_t *label;                  /**< the point of label */
    uint32_t label_len;              /**< the label length */
    int saltlen;                     /**< PSS salt length */
} hsm_asym_rsa;

/**
 * @struct PROV_RSA_CTX
 * @brief Define the descriptor of rsa context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
    hsm_asym_rsa hsm_rsa;   /**< rsa context */
    uint32_t rsa_algo;      /**< the algo of rsa */
    void *data;             /**< update data */
    size_t data_len;        /**< update data length */
    unsigned char dgst[64];         /**< rsa digest name */
    int dgst_set;                   /**< is digest set */
    int mode;                /**< rsa mode */
} PROV_RSA_CTX;

/**
 * @global_var hsm rsa asym cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_rsa_signature_functions[];

/**
 * @global_var hsm ossl rsa asym cipher functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_rsa_asym_cipher_functions[];

/**
 * @global_var hsm rsa algo st
 * @range: NULL
 */
extern struct hsm_rsa_algo_st rsa_algos[];

int pkey_rsa_prepare(int operation, hsm_asym_rsa *hsm_rsa, uint32_t *rsa_algo);
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_RSA_H */
