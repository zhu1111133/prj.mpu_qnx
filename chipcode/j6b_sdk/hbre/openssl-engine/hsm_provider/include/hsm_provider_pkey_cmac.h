/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file hsm_provider_pkey_cmac.h
 *
 * @NO{S06EXXCXXI}
 * @ASIL{QM}
 */

#ifndef HSM_PROVIDER_PKEY_CMAC_H
#define HSM_PROVIDER_PKEY_CMAC_H

#include "hsm_provider_internal.h"
#include <openssl/modes.h>
#include <hb_st_key_manager.h>

#ifdef __cplusplus
	extern "C" {
#endif

/**
 * @struct hb_hsm_cmac_ans1_ctx
 * @brief Define the descriptor of cmac context.
 * @NO{S06EXXCXXI}
 */
typedef struct {
    uint32_t algo;		 /**< cmac algo */
	key_serial_t keyid;	 /**< cmac key id */
} hb_hsm_cmac_ans1_ctx;

/**
 * @global_var hsm mac legacy cmac signature functions
 * @range: NULL
 */
extern const  OSSL_DISPATCH ossl_mac_legacy_cmac_signature_functions[];
#ifdef __cplusplus
}
#endif

#endif /* HSM_PROVIDER_PKEY_CMAC_H */
