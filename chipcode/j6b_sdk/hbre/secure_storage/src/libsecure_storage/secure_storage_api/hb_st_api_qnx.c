//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_api_qnx.c
 *
 * @NO{S21E05C02}
 * @ASIL{B}
 * @Requirement ID {SYSSW-S21E05C02-00035}
 */

#include "hb_st_api.h"
#include "hsm_crypto_interface.h"

static int64_t get_seed(int32_t *seed)
{
	int32_t fd;
	int64_t ret = HBST_OK, retVal = HBST_OK;

	fd = open("/dev/random", O_RDWR);
	if (fd < 0) {
		ALOGE("%s:%d open hwrng failed %d!\n", __func__, __LINE__, fd);
		fd = open("/dev/random", O_RDONLY);
		if (fd < 0) {
			ALOGE("%s:%d open random failed %d!\n", __func__, __LINE__, fd);
			retVal = HBST_INIT_ERR_OPEN;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_freeEngine;
		}
	}
	ret = read(fd, seed, sizeof(int32_t));
	if (ret != (int64_t)sizeof(int32_t)) {
		ALOGE("%s:%d read hwrng failed %ld!\n", __func__, __LINE__, ret);
		close(fd);
		fd = open("/dev/random", O_RDONLY);
		if (fd < 0) {
			ALOGE("%s:%d open random failed %d!\n", __func__, __LINE__, fd);
			retVal = HBST_INIT_ERR_OPEN;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_freeEngine;
		}
		ret = read(fd, seed, sizeof(int32_t));
		if (ret != (int64_t)sizeof(int32_t)) {
			ALOGE("%s:%d read random failed %ld!\n", __func__, __LINE__, ret);
			close(fd);
			retVal = HBST_INIT_ERR_FILERD;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_freeEngine;
		}
	}
	close(fd);
err_freeEngine:
	return retVal;
}

/**
 * @NO{S21E05C02I}
 * @brief init secure storage and init global variable 初始化secure storage所用的TA并且初始化全局变量
 *
 * @param[in] main_prefix: main storage prefix 主要储存使用的前缀
 * @param[in] backup_prefix: backup storage prefix 备份储存使用的前缀
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_updated s_backupfile_flag: if store file have backup 标识是否使用备份
 * @data_updated s_file_lock: file lock 读写文件使用的锁
 * @data_updated s_sercuremainprefix: main prefix 主要储存的前缀
 * @data_updated s_sercurebackupprefix: backup prefix 备份储存的前缀
 * @data_updated s_completeinit_flag: complete init flag 标识是否初始化完成
 * @data_updated s_ctx_secstor: include secstor context and session 记录secstor TA所用的context与session
 * @data_updated s_ctx_secsav: include secsav context and session 记录secsav TA所用的context与session
 *
 * @retval HBST_OK: init success 成功初始化
 * @retval !=HBST_OK: init fail 初始化失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_init(const char *main_prefix, const char *backup_prefix)
{
	int64_t retVal = HBST_OK;
	static long init_srand = 0;
	int32_t seed;

	pthread_mutex_lock(&init_lock);

	if (s_completeinit_flag == true) {
		retVal = HBST_OK;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		s_init_count++;
		goto err_exit;
	}
	if(main_prefix != NULL) {
		if(strlen(main_prefix) > PREFIX_MAX_LEN - 1u) {
			ALOGE("%s:%d main prefix too long!\n", __func__, __LINE__);
			retVal = HBST_INIT_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
	if(backup_prefix != NULL) {
		if(strlen(backup_prefix) > PREFIX_MAX_LEN - 1u) {
			ALOGE("%s:%d backup prefix too long!\n", __func__, __LINE__);
			retVal = HBST_INIT_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}

	if ((main_prefix != NULL) && (backup_prefix != NULL) ) {
		s_backupfile_flag = true;
		(void)snprintf(s_sercuremainprefix, sizeof(s_sercuremainprefix), "%s", main_prefix);
		(void)snprintf(s_sercurebackupprefix, sizeof(s_sercurebackupprefix), "%s", backup_prefix);
	} else if ((main_prefix == NULL) && (backup_prefix == NULL)) {
		s_backupfile_flag = true;
		(void)snprintf(s_sercuremainprefix, sizeof(s_sercuremainprefix), "%s", DEFAULT_SECURE_PREFIX);
		(void)snprintf(s_sercurebackupprefix, sizeof(s_sercurebackupprefix), "%s", DEFAULT_SECURE_PREFIX_BAK);
	} else {
		s_backupfile_flag = false;
		if (main_prefix != NULL) {
			(void)snprintf(s_sercuremainprefix, sizeof(s_sercuremainprefix), "%s", main_prefix);
		} else {
			(void)snprintf(s_sercuremainprefix, sizeof(s_sercuremainprefix), "%s", backup_prefix);
		}
	}

	hb_st_mutex_init(&s_file_lock);
	if(init_srand == 0) {
		retVal = get_seed(&seed);
		if (retVal != HBST_OK) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		srand((unsigned)seed);
		init_srand = 1;
	}
	s_completeinit_flag = true;
	s_init_count = 1;
err_exit:
	pthread_mutex_unlock(&init_lock);
	return retVal;
}

/**
 * @NO{S21E05C02U}
 * @brief get rand val
 *
 * @param[out] buffer: random out
 * @param[in] buflen: random length
 *
 * @callgraph
 * @callergraph
 * @design
 */
void hb_st_get_rand(char *buffer, size_t buflen)
{
    static uint64_t count = 0;
    pid_t pid = getpid();
	int32_t len;
    len = snprintf(buffer, buflen, "%d-%ld-%d", pid, count, rand());
	if (len < 0) {
		ALOGE("%s %d: bad lenth\n", __func__, __LINE__);
	}
    count++;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (count > UINT64_MAX - 1) {
        count = 0;
    }
}

//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static TEEC_Result hb_skcipher_hsm_crypto(uint32_t algo, uint32_t mode,
								unsigned char *src, size_t src_len,
								const unsigned char *key, uint32_t keylen,
								const unsigned char *iv, int iv_len,
								unsigned char *out, size_t *out_len)
{
    TEEC_Result result;
	struct hb_crypto_st context;
	hb_skcipher_config config;
	uint32_t block_size = 16;
	size_t update_size;
	size_t final_size;
	size_t leftlen = 0;
	size_t sleftlen = 0;
	size_t totallen = 0;

	memset(&config, 0, sizeof(config));

	config.algo = algo;
	config.mode = mode;
	config.key = key;
	config.keylen = keylen;
	config.iv = iv;
	config.ivlen = (uint32_t)iv_len;

    // Step 1: Initialize the hashing context
    result = hb_skcipher_init(&context, &config);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (result != TEEC_SUCCESS) {
        ALOGE("Failed to initialize skcipher context: 0x%x\n", result);
        return result;
    }

	final_size = src_len % block_size;
	update_size = src_len - final_size;

	leftlen = *out_len;

	// Step 2: Update the context with the message
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (update_size > 0) {
	    result = hb_skcipher_update(&context, src, update_size, out, &leftlen);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	    if (result != TEEC_SUCCESS) {
	        ALOGE("Failed to update hashing context: 0x%x\n", result);
			hb_skcipher_destroy(&context);
	        return result;
	    }
	}

	totallen += leftlen;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	out += leftlen;
	sleftlen = *out_len - leftlen;
	leftlen = sleftlen;

    // Step 3: Finalize the hashing process and get the hash output
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (final_size > 0) {
        final_size = 16;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        result = hb_skcipher_update(&context, src + update_size, final_size, out, &sleftlen);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (result != TEEC_SUCCESS) {
            ALOGE("Failed to finalize hashing context: 0x%x\n", result);
            hb_skcipher_destroy(&context);
            return result;
        }
	    totallen += sleftlen;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	    out += sleftlen;
        leftlen = leftlen - sleftlen;
	}

    result = hb_skcipher_final(&context, NULL, 0, out, &leftlen);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (result != TEEC_SUCCESS) {
        ALOGE("Failed to finalize hashing context: 0x%x\n", result);
		hb_skcipher_destroy(&context);
        return result;
    }
	totallen += leftlen;
	*out_len = totallen;

	hb_skcipher_destroy(&context);

    return TEEC_SUCCESS;
}

static TEEC_Result hb_hash_hsm_crypto(uint32_t algo, uint8_t *msg, size_t len,
        uint8_t *digest, size_t *digest_len, uint32_t block_size)
{
    TEEC_Result result;
	struct hb_crypto_st context;
	hb_md_config md_config;
	uint32_t update_size;
	uint32_t final_size;

	memset(&md_config, 0, sizeof(md_config));

	md_config.algo = algo;
	md_config.key = NULL;
	md_config.keylen = 0;

    // Step 1: Initialize the hashing context
    result = hb_md_init(&context, &md_config);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (result != TEEC_SUCCESS) {
        ALOGE("Failed to initialize hashing context: 0x%x\n", result);
        return result;
    }

	final_size = (uint32_t)(len % block_size);
	update_size = (uint32_t)(len - final_size);

	// Step 2: Update the context with the message
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (update_size > 0) {
	    result = hb_md_update(&context, msg, update_size);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	    if (result != TEEC_SUCCESS) {
	        ALOGE("Failed to update hashing context: 0x%x\n", result);
			hb_md_destroy(&context);
	        return result;
	    }
	}

    // Step 3: Finalize the hashing process and get the hash output
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (final_size > 0) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    	result = hb_md_final(&context, msg + update_size, final_size, digest, digest_len);
	} else {
    	result = hb_md_final(&context, NULL, 0, digest, digest_len);
	}
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (result != TEEC_SUCCESS) {
        ALOGE("Failed to finalize hashing context: 0x%x\n", result);
		hb_md_destroy(&context);
        return result;
    }

	hb_md_destroy(&context);

    return TEEC_SUCCESS;
}

/* 会申请内存 */
/**
 * @NO{S21E05C02U}
 * @brief encrypt data and output result
 *
 * @param[in] file_data: data information
 * @param[out] buffer: encrypted data
 * @param[out] buflen: encrypted data len
 *
 * @data_read s_cipherlist: get cipher
 * @data_read s_hashlist: get hash
 *
 * @retval HBST_OK: encrypt data success
 * @retval !=HBST_OK: encrypt data fail
 * @callgraph
 * @callergraph
 * @design
 */
int64_t hb_st_file_encrypt(hb_key_meta_data *file_data, unsigned char **buffer, size_t *buflen)
{
    hb_key_meta_data *filehead;
	size_t data_len;
	key_serial_t keyid;
	uint32_t ret;
	int64_t retVal = HBST_OK;
	unsigned int digest_len = 0;

    unsigned char *encry_buf = NULL;
    size_t encrypt_len = 0;
    const unsigned char iv[16] = "1234567890123456";
    int iv_len = 0;
    uint32_t algo = 0;
	uint32_t block_size = 64;
	/* unsigned char 	key[64] = {0}; */

	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

    keyid = (key_serial_t)file_data->keyid;
	data_len = file_data->keydata_len;
    iv_len = (int)sizeof(iv);

	switch(file_data->hash) {
		case 1:
			digest_len = 32;
            algo = 1;
            block_size = 64;
			break;
		case 2:
			digest_len = 64;
            algo = 3;
            block_size = 128;
			break;
		default:
		    ALOGE("%s:%d hash sha1 is not support!\n", __func__, __LINE__);
			retVal = HBST_ERR_ENCRYPT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
	}

    if (file_data->digest_len < digest_len) {
        file_data->digest_len = digest_len;
    }

    //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
    encrypt_len = (size_t)((int32_t)sizeof(hb_key_meta_data) + (int32_t)data_len + (int32_t)digest_len + 16);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
    encry_buf = (unsigned char *)malloc((size_t)encrypt_len);;
	if (NULL == encry_buf) {
		retVal = HBST_ERR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
    memset(encry_buf, 0, encrypt_len);
	filehead = (hb_key_meta_data *)encry_buf;
	memcpy(filehead, file_data, sizeof(hb_key_meta_data) + data_len);

    ret = hb_hash_hsm_crypto(algo, encry_buf, sizeof(hb_key_meta_data) + data_len,
            &filehead->payload[data_len], (size_t *)&file_data->digest_len, block_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != ret) {
		ALOGE("%s:%d hash failed! ret = %d\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encry_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

    switch(file_data->cipher) {
		case 0:
		case 1:
		case 2:
			algo = 0;
			break;
		case 3:
		case 4:
		case 5:
			algo = 1;
			break;
		default:
			algo = 4;
	}

    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_03
    ret = hb_skcipher_hsm_crypto(algo, EN_MODE_ENCRYPT, encry_buf,
            (size_t)((int)sizeof(hb_key_meta_data) + (int)data_len + (int)digest_len),
            (unsigned char *)&keyid, (uint32_t)sizeof(keyid),
            iv, iv_len, encry_buf, (size_t *)&encrypt_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != ret) {
		ALOGE("%s:%d skcipher encrypt failed! ret = %d\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encry_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	*buffer = encry_buf;
	*buflen = (size_t)encrypt_len;
err_exit:
	return retVal;
}

/* 对称加密 数据长度加密前后相同
INOUT buffer 入参也是出参 ,将解密后的数据放到该buffer中 */
/**
 * @NO{S21E05C02U}
 * @brief decrypt data
 *
 * @param[inout] buffer: data need decrypt and save data decrypted
 * @param[out] buflen: data length
 * @param[in] file_data: data decrypt information
 *
 * @data_read s_cipherlist: get cipher
 * @data_read s_hashlist: get hash
 *
 * @retval HBST_OK: decrypt data success
 * @retval !=HBST_OK: decrypt data fail
 * @callgraph
 * @callergraph
 * @design
 */
int64_t hb_st_file_decrypt(unsigned char *buffer, size_t buflen, const hb_key_meta_data *file_data)
{
	hb_key_meta_data *temp_data;
	key_serial_t keyid;
	uint32_t ret;
	int64_t retVal = HBST_OK;
	size_t before_decrypt_len = buflen;
    unsigned char digest[512] = {0};
    const unsigned char iv[16] = "1234567890123456";
    int iv_len = 0;
    uint32_t algo = 0;
	uint32_t block_size = 64;

	keyid = (key_serial_t)file_data->keyid;
    temp_data = (hb_key_meta_data *)buffer;
	if (buflen == 0u) {
		retVal = HBST_ERR_NULLOBJ;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

    iv_len = (int)sizeof(iv);
    switch(file_data->cipher) {
		case 0:
		case 1:
		case 2:
			algo = 0;
			break;
		case 3:
		case 4:
		case 5:
			algo = 1;
			break;
		default:
			algo = 4;
	}

    ret = hb_skcipher_hsm_crypto(algo, EN_MODE_DECRYPT, buffer, buflen, (unsigned char *)&keyid,
            (uint32_t)sizeof(keyid), iv, iv_len, buffer, (size_t *)&buflen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != ret) {
		ALOGE("%s:%d skcipher decrypt failed! ret = %d\n", __func__, __LINE__, ret);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (sizeof(hb_key_meta_data) + temp_data->keydata_len > before_decrypt_len) {
        ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
        retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto err_exit;
	}

    switch(file_data->hash) {
		case 1:
            algo = 1;
            block_size = 64;
			break;
		case 2:
            algo = 3;
            block_size = 128;
			break;
		default:
		    ALOGE("%s:%d hash sha1 is not support!\n", __func__, __LINE__);
			retVal = HBST_ERR_ENCRYPT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
	}

    ret = hb_hash_hsm_crypto(algo, buffer, sizeof(hb_key_meta_data) + temp_data->keydata_len,
            digest, (size_t *)&temp_data->digest_len, block_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != ret) {
		ALOGE("%s:%d hash failed! ret = %d\n", __func__, __LINE__, ret);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 验证完整性和一致性 */
	if (memcmp(&digest, &temp_data->payload[temp_data->keydata_len], temp_data->digest_len) != 0) {
		ALOGE("%s:%d data verify failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

err_exit:
	return retVal;
}

/**
 * @NO{S21E05C02I}
 * @brief deinit secure storage and deinit global variable 反初始化secure storage所用的TA并且反初始化全局变量
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_updated s_file_lock: file lock 读写文件使用的锁
 * @data_updated s_completeinit_flag: complete init flag 标识是否初始化完成
 * @data_updated s_ctx_secstor: include secstor context and session 记录secstor TA所用的context与session
 * @data_updated s_ctx_secsav: include secsav context and session 记录secsav TA所用的context与session
 *
 * @retval true: deinit success 成功反初始化
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_deinit(void)
{
	pthread_mutex_lock(&init_lock);
	if (s_completeinit_flag) {
		--s_init_count;
		if (s_init_count > 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		s_completeinit_flag = false;
		hb_st_mutex_destroy(&s_file_lock);

		memset(s_sercuremainprefix, 0, PREFIX_MAX_LEN);
		memset(s_sercurebackupprefix, 0, PREFIX_MAX_LEN);
		s_backupfile_flag = true;
	}
err_exit:
	pthread_mutex_unlock(&init_lock);
	return HBST_OK;
}


