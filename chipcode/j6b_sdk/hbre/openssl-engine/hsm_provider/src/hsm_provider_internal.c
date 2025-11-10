/*
* Copyright (c) 2023 Horizon Robotics.All Rights Reserved.
*/

#include "hsm_provider_internal.h"

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Free memory
 *
 * @param[in] vp: The free memory point.
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void free_vp(void **vp)
{
    if (*vp != NULL){
        OPENSSL_free(*vp);
        *vp = NULL;
    }
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get algo from nid
 *
 * @param[in] md: the nid of hmac
 * @param[in] algo: The hmac alog
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int hsm_md_to_hmac_type(int md, uint32_t *algo)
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
			Log_Error("[%s:%d] unsupported dgst nid type %d\n", __func__, __LINE__, md);
			return 0;
	}

	*algo = hsm_algo;

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Get hash block size
 *
 * @param[in] algo: The alg oof hash
 * @param[in] block_size: The size of block
 *
 * @retval 1: success* @retval others: fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int test_get_hash_block_size(uint32_t algo, size_t *block_size)
{
	switch (algo)
	{
        case (uint32_t)TA_ALGO_AES_CMAC:
        case (uint32_t)TA_ALGO_SM4_CMAC:
            *block_size = 16;
        break;

        case (uint32_t)TA_ALGO_SHA224:
        case (uint32_t)TA_ALGO_SHA256:
		case (uint32_t)TA_ALGO_SM3:
        case (uint32_t)TA_ALGO_HMAC_SHA224:
		case (uint32_t)TA_ALGO_HMAC_SHA256:
		case (uint32_t)TA_ALGO_HMAC_SM3:
            *block_size = 64;
        break;

        case (uint32_t)TA_ALGO_SHA384:
        case (uint32_t)TA_ALGO_SHA512:
		case (uint32_t)TA_ALGO_HMAC_SHA384:
		case (uint32_t)TA_ALGO_HMAC_SHA512:
            *block_size = 128;
        break;

        case (uint32_t)TA_ALGO_SHA3_224:
		case (uint32_t)TA_ALGO_HMAC_SHA3_224:
            *block_size = 144;
        break;

		case (uint32_t)TA_ALGO_SHA3_256:
        case (uint32_t)TA_ALGO_HMAC_SHA3_256:
            *block_size = 136;
        break;

        case (uint32_t)TA_ALGO_SHA3_384:
		case (uint32_t)TA_ALGO_HMAC_SHA3_384:
            *block_size = 104;
        break;

        case (uint32_t)TA_ALGO_SHA3_512:
		case (uint32_t)TA_ALGO_HMAC_SHA3_512:
            *block_size = 72;
        break;

	    default:
			return 0;
	}

	return 1;
}

/**
 * @NO{S06EXXCXXU}
 * @ASIL{QM}
 * @brief Print params name
 *
 * @param[in] name: The name of parms
 * @param[in] desc: The point of desc
 * @param[in] dlen: The length of desc
 *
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
void params_name_print(char *name, const unsigned char *desc, size_t dlen)
{
    if (NULL == name || NULL == desc) {
        printf("[%s:%d] name or desc is NULL\n",__func__, __LINE__);
        return;
    }

    printf("[%s:%d][%s:%ld]", __func__, __LINE__, name, dlen);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (int i = 0; i < dlen; i++) {
        printf("0x%x ", desc[i]);
    }
    printf("\n");
}


