/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file tee_engine_pkey.c
 *
 * @NO{S06E02C02I}
 * @ASIL{B}
 */

#include "tee_engine_internal.h"
#include "tee_engine_pkey.h"

struct tee_pkey_meth tee_pkey_method;

int tee_engine_pkeys(ENGINE *e, EVP_PKEY_METHOD **pkey, const int **nids, int nid)
{
	int ret = 1;
	/** List of supported pkeys algorithms as numeric ids. */
	static const int tee_pkey_nids[] = {
		EVP_PKEY_X25519,
	};

	if (pkey == NULL) {
		/* Return a list of supported NIDs (Numerical IDentifiers) */
		*nids = tee_pkey_nids;
		ret = (int)(sizeof(tee_pkey_nids) / sizeof(tee_pkey_nids[0]));
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto error;
	}

	switch (nid) {
	case EVP_PKEY_X25519:
		*pkey = tee_pkey_method.x25519;
		break;
	default:
		Log_Error("unsupported pkey nid: %d\n", nid);
		*pkey = NULL;
		ret = 0;
		break;
	}

error:
	return ret;
}

int tee_engine_create_pkey(void)
{
	int ret;

	ret = tee_pkey_create_ecxdh();
	if (ret != 1) {
		Log_Error("create ecxdh pkey meth failed %d\n", ret);
		return 0;
	}

	return 1;
}
