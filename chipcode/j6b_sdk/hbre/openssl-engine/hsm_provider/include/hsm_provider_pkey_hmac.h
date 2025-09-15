/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 /**
 * @file hsm_provider_pkey_hmac.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_PKEY_HMAC_H
#define HSM_PROVIDER_PKEY_HMAC_H

#include "hsm_provider_internal.h"
#include "hsm_provider_dgst.h"

#ifdef __cplusplus
	extern "C" {
#endif

/**
 * @struct hb_hsm_mac_ctx
 * @brief Define the descriptor of mac context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
	hb_hsm_ctx	tee_ctx;     /**< tee context*/
    uint32_t mac_type;       /**< Type of algorithm i.e HMAC, CMAC ...*/
    uint32_t algo;           /**< Algo to use. */
	size_t block_size;       /**< the block size*/
	key_serial_t keyid;      /**< the key id*/
    size_t keylen;           /**< the legnth of key */

    unsigned char buf[HSM_DGST_MAX_BLOCK_SIZE];	/**< The remaining buffer */
    uint32_t buflen;							/**< The data left in buffer */
} hb_hsm_mac_ctx;

/**
 * @struct PROV_MAC_CTX
 * @brief Define the descriptor of mac context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;   /**< provider lib context */
    unsigned long flags;    /**< the flag of flags */
    hb_hsm_mac_ctx mctx;    /**< mac context */
    char cipher[64];        /**< the name of cipher */
    size_t cipher_set;      /**< cipher name is set */
    char digest[64];        /**< the name of digest */
    size_t digest_set;      /**< digest name is set */
} PROV_MAC_CTX;

/**
 * @global_var hsm mac legacy hmac signature functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_mac_legacy_hmac_signature_functions[];
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_PKEY_HMAC_H */
