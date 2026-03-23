/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include <crypto/evp.h>
#include <openssl/ossl_typ.h>
#include "hsm_provider.h"

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief EVP sm4 xts
 *
 *
 * @retval sm4_xts_mode: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const EVP_CIPHER *EVP_sm4_xts(void)
{
	static const EVP_CIPHER sm4_xts_mode = {
		NID_sm4_xts, 1, 32, 16,
		EVP_CIPH_XTS_MODE,
		NULL,
		NULL,
		NULL,
		128,
		NULL, NULL, NULL, NULL
	};

    return &sm4_xts_mode;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief EVP sm4 gcm
 *
 *
 * @retval sm4_gcm_mode: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const EVP_CIPHER *EVP_sm4_gcm(void)
{
	static const EVP_CIPHER sm4_gcm_mode = {
		NID_sm4_gcm, 1, 16, 16,
		EVP_CIPH_GCM_MODE,
		NULL,
		NULL,
		NULL,
		128,
		NULL, NULL, NULL, NULL
	};

    return &sm4_gcm_mode;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief EVP sm4 ccm
 *
 *
 * @retval sm4_ccm_mode: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
const EVP_CIPHER *EVP_sm4_ccm(void)
{
	static const EVP_CIPHER sm4_ccm_mode = {
		NID_sm4_ccm, 1, 16, 16,
		EVP_CIPH_CCM_MODE,
		NULL,
		NULL,
		NULL,
		128,
		NULL, NULL, NULL, NULL
	};

    return &sm4_ccm_mode;
}
