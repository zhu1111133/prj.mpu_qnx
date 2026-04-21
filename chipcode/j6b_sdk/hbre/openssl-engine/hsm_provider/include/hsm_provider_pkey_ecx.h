/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file hsm_provider_pkey_ecx.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_PKEY_ECX_H
#define HSM_PROVIDER_PKEY_ECX_H

#include "hsm_provider_internal.h"
#include "evp.h"

#ifdef __cplusplus
	extern "C" {
#endif


#define HSM_X448_EXCH_OUT_LENGTH 	56	/**<  x448 max out length */
#define HSM_X25519_EXCH_OUT_LENGTH 	32	/**<  x25519 max out length */
#define HSM_ED448_MAX_SIGNATURE_LENGTH 	114	    /**<  ed448 max signature length */
#define HSM_ED25519_MAX_SIGNATURE_LENGTH 	64	/**<  ed25519 max signature length */

/**
 * @struct hsm_asym_ecx_st
 * @brief Define the descriptor of ecx context.
 * @NO{S06EXXCXXI}
 */
typedef struct hsm_asym_ecx_st {
	struct hb_crypto_st context;	/**< crypto context */
	uint32_t algo;					/**< the algo of ecx */
	uint32_t flag;					/**< the ecx flag */
    key_serial_t keyid;				/**< the key id*/
    key_serial_t peer_keyid;		/**< the peer key id */
	uint32_t curve;					/**< the curve data */
	uint32_t is_private;			/**< is private data */
	struct hb_asym_eddsa_ctx eddsa_ctx;	/**< eddsa context */
    size_t out_len;                 /**< exch out length */
} hsm_asym_ecx;

/**
 * @struct PROV_EDDSA_CTX
 * @brief Define the descriptor of ecx context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;	/**< provider lib context */
    hsm_asym_ecx hsm_ecx;	/**< ecx context */
    size_t sigmax;          /**< signature max length*/
    unsigned char dgst[64];         /**< eddsa digest name */
    int dgst_set;                   /**< is digest set */
    unsigned char group_name[64];   /**< provider eddsa group name */
    uint32_t mode;                  /**< eddsa mode */
} PROV_EDDSA_CTX;

/**
 * @global_var hsm eddsa signature functions
 * @range: NULL
 */
extern const OSSL_DISPATCH ossl_eddsa_signature_functions[];

#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_PKEY_ECX_H */
