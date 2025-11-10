/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include <pthread.h>
#include "hsm_engine.h"
#include "hsm_engine_internal.h"
#include "hsm_engine_pkey.h"

/*
 * Engine Id and Name.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const char *engine_hsm_id = "hsm_engine";

static int hsm_engine_destroy_crypto(void)
{
	hsm_engine_destroy_cipher();
	hsm_engine_destroy_digest();

	return 1;
}

static int hsm_engine_init(ENGINE *e)
{
	/*
	 * Only initialize the *_key_handle_control once.
	 */
	static pthread_once_t rsa_key_handle_control = PTHREAD_ONCE_INIT;
	static pthread_once_t ec_key_handle_control = PTHREAD_ONCE_INIT;
	int ret;

	(void)e;

	ret = hsm_engine_create_cipher();
	if (ret != 1) {
		return ret;
	}

	ret = hsm_engine_create_digest();
	if (ret != 1) {
		return ret;
	}

	ret = hsm_engine_create_pkey();
	if (ret != 1) {
		return ret;
	}

    /* We need a handle in the keys types as well for keygen if it's not already initialized. */
    pthread_once(&rsa_key_handle_control, hsm_alloc_rsa_ex_index);
    /* We need a handle in the keys types as well for keygen if it's not already initialized. */
    pthread_once(&ec_key_handle_control, hsm_alloc_ec_ex_index);

	return 1;
}

static int hsm_engine_destroy(ENGINE *e)
{
	(void)hsm_engine_destroy_crypto();
	return 1;
}

/**
 * Bind the hsm engine into an engine object.
 *
 * @param  e   [in]  Engine object.
 * @returns  1 on success and 0 on failure.
 */
static int hsm_engine_bind(ENGINE *e)
{
	int ret = 1;
	static const char *engine_hsm_name = "hsm openssl engine support";
	
	if (hsm_engine_init(e) != 1){
		return 0;
	}

	if ((ENGINE_set_id(e, engine_hsm_id) == 0)
		|| (ENGINE_set_name(e, engine_hsm_name) == 0)
		|| (ENGINE_set_destroy_function(e, hsm_engine_destroy) == 0)
		|| (ENGINE_set_ciphers(e, hsm_engine_ciphers) == 0)
		|| (ENGINE_set_digests(e, hsm_engine_digests) == 0)
		|| (ENGINE_set_pkey_meths(e, hsm_engine_pkeys) == 0)
		|| (ENGINE_set_pkey_asn1_meths(e, hsm_engine_pkey_asn1_meths) == 0)
		|| (ENGINE_set_flags(e, ENGINE_FLAGS_NO_REGISTER_ALL) == 0)
		|| (ENGINE_set_load_pubkey_function(e, hsm_engine_load_pubkey) == 0)
		|| (ENGINE_set_load_privkey_function(e, hsm_engine_load_privkey) == 0)) {
		Log_Error("Hsm engine bind fail\n");
		return 0;
	}

	Log_Debug("Hsm engine bind OK\n");

	return ret;
}

/**
 * Allocate and bind a hsm engine ENGINE and return a pointer to it.
 *
 * @returns  NULL on failure, valid pointer on success.
 */
static ENGINE *engine_hsmEngine(void)
{
	ENGINE *ret = ENGINE_new();
	if (ret == NULL) {
		Log_Error("New engine fail\n");
		return NULL;
	}
	if (hsm_engine_bind(ret) == 0) {
		Log_Error("Bind new engine fail\n");
		ENGINE_free(ret);
		return NULL;
	}
	return ret;
}

/**
 * Static load hsm engine into OpenSSL's engine list.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void ENGINE_load_hsmEngine(void)
{
	ENGINE *toadd;

	toadd = engine_hsmEngine();
	if (toadd == NULL)
		return;
	ENGINE_add(toadd);
	ENGINE_free(toadd);
	ERR_clear_error();
}

/* Dynamic engine load */
#ifndef OPENSSL_NO_DYNAMIC_ENGINE

static int dynamic_bind(ENGINE *e, const char *id)
{
	if ((id != NULL)&& (strcmp(id, engine_hsm_id) != 0))
		return 0;

	if (hsm_engine_bind(e) == 0)
		return 0;

	return 1;
}

/** Define implementation of common bind function in OpenSSL engines. */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
IMPLEMENT_DYNAMIC_BIND_FN(dynamic_bind)
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
IMPLEMENT_DYNAMIC_CHECK_FN()
#endif

