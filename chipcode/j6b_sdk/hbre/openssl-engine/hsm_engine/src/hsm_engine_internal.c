/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_engine_internal.h"

int hsm_md_to_hash_type(int md, int mac, uint32_t *algo)
{
	uint32_t hsm_algo;

	assert(algo != NULL);

	switch (md) {
		case NID_sha224:
			hsm_algo = TA_ALGO_SHA224;
			break;
		case NID_sha256:
			hsm_algo = TA_ALGO_SHA256;
			break;
		case NID_sha384:
			hsm_algo = TA_ALGO_SHA384;
			break;
		case NID_sha512:
			hsm_algo = TA_ALGO_SHA512;
			break;
		case NID_sha3_224:
			hsm_algo = TA_ALGO_SHA3_224;
			break;
		case NID_sha3_256:
			hsm_algo = TA_ALGO_SHA3_256;
			break;
		case NID_sha3_384:
			hsm_algo = TA_ALGO_SHA3_384;
			break;
		case NID_sha3_512:
			hsm_algo = TA_ALGO_SHA3_512;
			break;
		case NID_sm3:
			hsm_algo = TA_ALGO_SM3;
			break;
		default:
			Log_Error("unsupported dgst nid type %d\n", md);
			return 0;
	}

	*algo = hsm_algo;

	return 1;
}


int hsm_md_to_hmac_type(int md, int mac, uint32_t *algo)
{
	uint32_t hsm_algo;

	assert(algo != NULL);

	switch (md) {
		case NID_sha224:
			hsm_algo = TA_ALGO_HMAC_SHA224;
			break;
		case NID_sha256:
			hsm_algo = TA_ALGO_HMAC_SHA256;
			break;
		case NID_sha384:
			hsm_algo = TA_ALGO_HMAC_SHA384;
			break;
		case NID_sha512:
			hsm_algo = TA_ALGO_HMAC_SHA512;
			break;
		case NID_sha3_224:
			hsm_algo = TA_ALGO_HMAC_SHA3_224;
			break;
		case NID_sha3_256:
			hsm_algo = TA_ALGO_HMAC_SHA3_256;
			break;
		case NID_sha3_384:
			hsm_algo = TA_ALGO_HMAC_SHA3_384;
			break;
		case NID_sha3_512:
			hsm_algo = TA_ALGO_HMAC_SHA3_512;
			break;
		case NID_sm3:
			hsm_algo = TA_ALGO_HMAC_SM3;
			break;
		default:
			Log_Error("unsupported dgst nid type %d\n", md);
			return 0;
	}

	*algo = hsm_algo;

	return 1;
}

static int hsm_engine_err_cb(const char *str, size_t len, void *u)
{
	Log_Error("%.*s", (int)len, str);
	return 0;
}

void hsm_engine_print_openssl_errors(void)
{
	ERR_print_errors_fp(stderr);
	ERR_print_errors_cb(hsm_engine_err_cb, NULL);
}

