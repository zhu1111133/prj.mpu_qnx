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
} hsm_asym_ecx;

/**
 * @struct PROV_EDDSA_CTX
 * @brief Define the descriptor of ecx context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    OSSL_LIB_CTX *libctx;	/**< provider lib context */
    hsm_asym_ecx hsm_ecx;	/**< ecx context */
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
