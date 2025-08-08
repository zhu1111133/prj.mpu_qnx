/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include <pthread.h>
#include "tee_engine.h"
#include "tee_engine_internal.h"
#include "tee_engine_pkey.h"

/*
 * Engine Id and Name.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const char *engine_tee_id = "tee_engine";

static int tee_engine_init(ENGINE *e)
{
	int ret;

	(void)e;
	ret = tee_engine_create_pkey();
	if (ret != 1) {
		return ret;
	}

	return 1;
}

static int tee_engine_destroy(ENGINE *e)
{
	return 1;
}

/**
 * Bind the tee engine into an engine object.
 *
 * @param  e   [in]  Engine object.
 * @returns  1 on success and 0 on failure.
 */
static int tee_engine_bind(ENGINE *e)
{
	int ret = 1;
	static const char *engine_tee_name = "optee openssl engine support";
	
	if (tee_engine_init(e) != 1) {
		return 0;
	}

	if ((ENGINE_set_id(e, engine_tee_id) == 0)
		|| (ENGINE_set_name(e, engine_tee_name) == 0)
		|| (ENGINE_set_destroy_function(e, tee_engine_destroy) == 0)
		|| (ENGINE_set_pkey_meths(e, tee_engine_pkeys) == 0)
		|| (ENGINE_set_load_pubkey_function(e, tee_engine_load_pubkey) == 0)
		|| (ENGINE_set_load_privkey_function(e, tee_engine_load_privkey) == 0)) {
		Log_Error("optee engine bind fail\n");
		return 0;
	}

	Log_Debug("optee engine bind OK\n");

	return ret;
}

/**
 * Allocate and bind a tee engine ENGINE and return a pointer to it.
 *
 * @returns  NULL on failure, valid pointer on success.
 */
static ENGINE *engine_teeEngine(void)
{
	ENGINE *ret = ENGINE_new();
	if (ret == NULL) {
		Log_Error("New engine fail\n");
		return NULL;
	}

	if (tee_engine_bind(ret) == 0) {
		Log_Error("Bind new engine fail\n");
		ENGINE_free(ret);
		return NULL;
	}
	return ret;
}

/**
 * Static load tee engine into OpenSSL's engine list.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void ENGINE_load_teeEngine(void)
{
	ENGINE *toadd;

	toadd = engine_teeEngine();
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
	if ((id != NULL)&& (strcmp(id, engine_tee_id) != 0))
		return 0;

	if (tee_engine_bind(e) == 0)
		return 0;

	return 1;
}

/** Define implementation of common bind function in OpenSSL engines. */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
IMPLEMENT_DYNAMIC_BIND_FN(dynamic_bind)
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
IMPLEMENT_DYNAMIC_CHECK_FN()
#endif

