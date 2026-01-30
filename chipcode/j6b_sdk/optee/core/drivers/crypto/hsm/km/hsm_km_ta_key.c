// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2018-2019, Linaro Limited
 * Copyright (c) 2020, Arm Limited.
 * Copyright (c) 2020, Open Mobile Platform LLC
 */
/**
 * @file hb_km_format.c
 *
 * @NO{S06E05C01}
 * @ASIL{B}
 */

#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <tee/tee_ta_enc_manager.h>
#include <ta_pub_key.h>

#include <hsm_crypto_drv.h>
#include "hsm_km_drv.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ta_verify_public_key[HSM_RSA_PUB_N_SIZEW_MAX + HSM_RSA_PUB_E_SIZEW_MAX];
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ta_verify_public_key_len = (uint32_t)sizeof(ta_verify_public_key);

uint8_t *ta_pub_key_n;
size_t ta_pub_key_n_size;
uint32_t ta_pub_key_e;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t ta_verify_key_flag = 0;

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
TEE_Result tee_otp_get_ta_enc_key(uint32_t key_type __maybe_unused,
					 uint8_t *buffer, size_t len)
{
	TEE_Result ret;
	static uint8_t ta_enc_key[32];
	static size_t ta_enc_key_len = 0U;
	uint8_t hsm_ta_enc_key[32] = {0x1b, 0x48, 0x1a, 0x09, 0x3c, 0x12, 0xbd, 0x74, 0xd1, 0xdf, 0xc9, 0x9d, 0x62, 0x02, 0x67, 0x06, 
								  0xf8, 0xe5, 0xd4, 0xc2, 0xbf, 0x59, 0x27, 0x3e, 0x00, 0x0a, 0xd4, 0x82, 0x3e, 0xd2, 0x07, 0xbd};

	assert(key_type == (uint32_t)SHDR_ENC_KEY_DEV_SPECIFIC);

	if (ta_enc_key_len != 0U) {
		memcpy(buffer, ta_enc_key, len);
		return TEE_SUCCESS;
	}

	ret = hsm_check_ipc_ready();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		memcpy(buffer, hsm_ta_enc_key, sizeof(hsm_ta_enc_key));
		ret = TEE_SUCCESS;
	} else {
		ret = hsm_km_get_ta_enc_key(buffer, (uint32_t)len);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (ret == TEE_SUCCESS) {
			memcpy(ta_enc_key, buffer, len);
			ta_enc_key_len = len;
		}
	}

	return ret;
}

TEE_Result tee_get_ta_verify_key(void)
{
	TEE_Result ret;
	uint32_t key_bit = 0;
	uint32_t *e;
	uint16_t n_size, e_size, elm_size;

	ret = hsm_check_ipc_ready();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ret != TEE_SUCCESS) {
		DMSG("ipc not ready\n");
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		ta_pub_key_n = (uint8_t *)ta_pub_key_modulus;
		ta_pub_key_n_size = ta_pub_key_modulus_size;
		ta_pub_key_e = (uint32_t)ta_pub_key_exponent;
		ret = TEE_SUCCESS;
	} else {
		if (ta_verify_key_flag == 0U) {
			ret = hsm_km_get_ta_verify_key((uint8_t *)ta_verify_public_key, ta_verify_public_key_len, &key_bit);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ret != TEE_SUCCESS) {
				EMSG("get ta verfiy key from hsm fail\n");
				return ret;
			}

			ret = hsm_km_get_rsakey_size(key_bit, &n_size, &e_size, &elm_size);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (ret != TEE_SUCCESS) {
				EMSG("get rsa key %d size fail\n", key_bit);
				return ret;
			}

			ta_pub_key_n = (uint8_t *)ta_verify_public_key;
			ta_pub_key_n_size = (size_t)n_size;
			reverse_byte_array(ta_pub_key_n, ta_pub_key_n, (uint32_t)ta_pub_key_n_size);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			e = ta_verify_public_key + n_size/4U;
			ta_pub_key_e = *e;

			ta_verify_key_flag = 1;
		}
	}

	return ret;
}
