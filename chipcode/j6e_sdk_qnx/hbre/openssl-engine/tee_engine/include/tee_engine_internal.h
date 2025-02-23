/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine_internal.h
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#ifndef HB_TEE_ENGINE_INTERNAL_H
#define HB_TEE_ENGINE_INTERNAL_H

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <openssl/engine.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/ossl_typ.h>
#include <openssl/cmac.h>

#include <hb_st_key_manager.h>
#include <logging.h>

#include <hsm_crypto_interface.h>
#include "tee_engine.h"

#ifdef __cplusplus
	extern "C" {
#endif

#define	DEBUG 1

#ifdef LOG_TAG
#undef LOG_TAG
#endif
	
#define LOG_TAG 					"[TEE_ENGINE]"

#ifdef Log_Debug
#undef Log_Debug
#endif

#ifdef DEBUG
#define Log_Debug(...) 			ALOGD(__VA_ARGS__);
#else
#define Log_Debug
#endif

#ifdef Log_Error
#undef Log_Error
#endif

#define Log_Error(...) 			ALOGE(__VA_ARGS__);

#define ARRAY_SIZE(x)    		(sizeof(x)/sizeof((x)[0]))

#define HSM_KEYID_SIZE			((int)sizeof(int64_t))

#define TEE_CRYPTO_CTX_FLAG_INIT_DONE         	0x2U  /* complete init  */


/* pkey */
int tee_engine_pkeys(ENGINE *e, EVP_PKEY_METHOD **pkey, const int **nids, int nid);

typedef struct tee_asym_ecx_st {
	struct hb_crypto_st context;
	uint32_t algo;
	uint32_t flag;
    key_serial_t 	keyid;
    key_serial_t 	peer_keyid;
	uint32_t curve;
	uint32_t is_private;
} tee_asym_ecx;

/* engine key */
EVP_PKEY *tee_engine_load_pubkey(ENGINE *engine, const char *priv_key,
										UI_METHOD *ui_method, void *callback_data);
EVP_PKEY *tee_engine_load_privkey(ENGINE *engine, const char *priv_key,
											UI_METHOD *ui_method, void *callback_data);

void tee_engine_print_openssl_errors(void);

#ifdef __cplusplus
}
#endif

#endif /* HB_TEE_ENGINE_INTERNAL_H */
