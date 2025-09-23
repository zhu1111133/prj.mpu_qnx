/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_pkey_ecc.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_PKEY_ECC_H
#define HSM_PROVIDER_PKEY_ECC_H

#include "hsm_provider_internal.h"
#include <openssl/ec.h>

#ifdef __cplusplus
	extern "C" {
#endif

# define OSSL_MAX_PROPQUERY_SIZE     256 	/**<  Property query strings */
#define HSM_EC_MAX_SIGNATURE_LENGTH 	132	/**<  max signature length */
#define HSM_ECDSA_MAX_SIGNATURE_LENGTH 	141	/**<  max signature length */
#define HSM_ECDH_EXCH_OUT_LENGTH 	66	    /**<  ecdh max out length */

/**
 * @struct hsm_asym_ec_st
 * @brief Define the descriptor of ecc context.
 * @NO{S06EXXCXXI}
 */
typedef struct hsm_asym_ec_st {
	struct hb_crypto_st context;		/**< the crypto context */
	uint32_t algo;						/**< the algo of eddsa*/
	uint32_t flag;						/**< the flag of eddsa */
    key_serial_t keyid;					/**< the key id */
    key_serial_t peer_keyid;			/**< the peer key id */
	int nid;							/**< the nid of eddsa */
	uint32_t is_private;				/**< is peivate data */
	EVP_MD *md;							/**< evp mp */
	struct hb_asym_eddsa_ctx eddsa_ctx;	/**< eddsa context */
    uint32_t mode;                   /**< ecc mode */
} hsm_asym_ec;

/**
 * @struct PROV_ECDSA_CTX
 * @brief Define the descriptor of ecdsa context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;				/**< provider lib context */
    hsm_asym_ec hsm_ec;					/**< ecc context */
    void *data;                         /**< update data */
    size_t data_len;                    /**< update data length */
    unsigned char group_name[64];   /**< provider ecc name */
    int gname_set;                   /**< is group name set */
    unsigned char dgst[64];         /**< ecc digest name */
    int dgst_set;                   /**< is digest set */
} PROV_ECDSA_CTX;

/**
 * @global_var hsm ossl ecdsa signature functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_ecdsa_signature_functions[];
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_PKEY_ECC_H */
