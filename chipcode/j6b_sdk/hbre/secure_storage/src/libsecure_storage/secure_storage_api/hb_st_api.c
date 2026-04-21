//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_st_api.c
 *
 * @NO{S21E05C02}
 * @ASIL{B}
 * @Requirement ID {SYSSW-S21E05C02-00035}
 */

#include "hb_st_api.h"

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
hb_st_mutex s_file_lock;	/* 存储和读取都上锁 */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
char s_sercuremainprefix[PREFIX_MAX_LEN];/* 主存储目录，保存用户指定目录或者默认目录 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
char s_sercurebackupprefix[PREFIX_MAX_LEN];/* 备存储目录，保存用户指定目录或者默认目录 */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
bool s_backupfile_flag = true; /* 是否使用主备文件备份 默认使用 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
bool s_completeinit_flag = false; /* 判断是否已初始化 默认未初始化 */

#ifdef __linux__
static const EVP_CIPHER *(*s_cipherlist[])(void) = {EVP_aes_128_ecb, EVP_aes_192_ecb, EVP_aes_256_ecb,
						  EVP_aes_128_cbc, EVP_aes_192_cbc, EVP_aes_256_cbc,
						  EVP_aes_128_ctr, EVP_aes_192_ctr, EVP_aes_256_ctr};

static const EVP_MD *(*s_hashlist[])(void) = {EVP_sha1, EVP_sha256, EVP_sha512};
#endif

#if defined(CONFIG_OPENSSL_VERSION_1) && defined(__linux__)
static ENGINE *s_HsmEngine = NULL;
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t s_init_count = 0;

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
pthread_mutex_t init_lock;

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief secure storage lock init
 * 
 * @param[in] file_lock: secure storage lock structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t hb_st_mutex_init(hb_st_mutex *file_lock)
{
	if (DEFAULT_LOCK_TYPE) {
		file_lock->fd = open(FCNTL_LOCK_FILE, (int)((uint32_t)O_RDWR | (uint32_t)O_CREAT), 0666);
		if (file_lock->fd == -1) {
			return -1;
		}
	}
	pthread_mutex_init(&file_lock->plock, NULL);
	return 0;
}

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief secure storage lock destroy
 * 
 * @param[in] file_lock: secure storage lock structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t hb_st_mutex_destroy(hb_st_mutex *file_lock)
{
	// struct flock lock;
	if (DEFAULT_LOCK_TYPE) {
		close(file_lock->fd);
	}
	pthread_mutex_destroy(&file_lock->plock);
	return 0;
}

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief secure storage lock lock
 * 
 * @param[in] file_lock: secure storage lock structure
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static inline int32_t hb_st_mutex_lock(hb_st_mutex *file_lock)
{
	if (DEFAULT_LOCK_TYPE) {
		struct flock lock;
		lock.l_type = F_WRLCK;
		lock.l_whence = SEEK_SET;
		lock.l_start = 0;
		lock.l_len = 0;

		if (fcntl(file_lock->fd, F_SETLKW, &lock) == -1) {
			close(file_lock->fd);
			pthread_mutex_destroy(&file_lock->plock);
			ALOGE("LOCK fail\n\r");
			return 1;
		}
	}
	pthread_mutex_lock(&file_lock->plock);
	return 0;
}

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief secure storage lock unlock
 * 
 * @param[in/out] file_lock:
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static inline int32_t hb_st_mutex_unlock(hb_st_mutex *file_lock)
{
	pthread_mutex_unlock(&file_lock->plock);
	if (DEFAULT_LOCK_TYPE) {
		struct flock lock;
		lock.l_type = F_UNLCK;
		lock.l_whence = SEEK_SET;
		lock.l_start = 0;
		lock.l_len = 0;

		if (fcntl(file_lock->fd, F_SETLK, &lock) == -1) {
			close(file_lock->fd);
			pthread_mutex_destroy(&file_lock->plock);
			ALOGE("UNLOCK fail\n\r");
			return 1;
		}
	}
	return 0;
}

#if defined(CONFIG_OPENSSL_VERSION_1) && defined(__linux__)
static int load_hsm_engine(ENGINE **e)
{
	int ret = 0;
	ENGINE *engine = NULL;
	static const char *engine_hsm_id = "hsm_engine";

	OpenSSL_add_all_ciphers();
	OpenSSL_add_all_digests();

	engine = ENGINE_by_id(engine_hsm_id);
	if (engine == NULL) {
		ENGINE_load_dynamic();

		engine = ENGINE_by_id(engine_hsm_id);
		if (engine == NULL) {
			ERR_print_errors_fp(stderr);
			ALOGE("----------------------failed to find hsm engine!\n");
			return -1;
		}
	}
	ENGINE_get_name(engine);
	if (ENGINE_init(engine) == 0) {
		ERR_print_errors_fp(stderr);
		ALOGE("%s %d init failed\n", __func__, __LINE__);
		ENGINE_free(engine);
		return -1;
	}

	*e = engine;

	return ret;
}

static void free_hsm_engine(ENGINE *e)
{
	ENGINE_finish(e);
	ENGINE_free(e);
}
#endif

#ifdef __linux__
static int64_t get_seed(int32_t *seed)
{
	int32_t fd;
	int64_t ret = HBST_OK, retVal = HBST_OK;

	fd = open("/dev/hwrng", O_RDONLY);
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
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
	//coverity[misra_c_2012_rule_15_3_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
	goto err_exit;
err_freeEngine:
#ifdef CONFIG_OPENSSL_VERSION_1
	free_hsm_engine(s_HsmEngine);
	s_HsmEngine = NULL;
#endif
err_exit:
	return retVal;
}
#endif

#ifdef __linux__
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
int64_t hb_st_key_init(const char *main_prefix, const char *backup_prefix)
{
#ifdef CONFIG_OPENSSL_VERSION_1
	int64_t ret = HBST_OK;
#endif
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

#ifdef CONFIG_OPENSSL_VERSION_1
	ret = load_hsm_engine(&s_HsmEngine);
	if (ret != 0) {
		ALOGE("%s:%d load_hsm_engine failed %ld!\n", __func__, __LINE__, ret);
		retVal = HBST_INIT_ERR_OPEN;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
#endif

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

#ifdef CONFIG_OPENSSL_VERSION_1
		free_hsm_engine(s_HsmEngine);
		s_HsmEngine = NULL;
#endif
		memset(s_sercuremainprefix, 0, PREFIX_MAX_LEN);
		memset(s_sercurebackupprefix, 0, PREFIX_MAX_LEN);
		s_backupfile_flag = true;
	}
err_exit:
	pthread_mutex_unlock(&init_lock);
	return HBST_OK;
}
#endif

static int64_t hb_st_strtoul(const uint8_t **ptr, int32_t data_type, uint64_t *outputdata) {
	const uint8_t *startstr = *ptr;
	uint8_t *stopstr;
	int64_t ret = 0;
	// if (errno != 0) {
	// 	errno = 0;
	// }
	errno = 0;
	*outputdata = (uint64_t)strtoul((const char *)startstr, (char **)&stopstr, data_type);
	if (errno != 0) {
		ALOGE("[%s]%d: Not found ul\n\r", __func__, __LINE__);
		ret = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (stopstr == *ptr) {
		ALOGE("[%s]%d: Not found ul\n\r", __func__, __LINE__);
		ret = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	*ptr = stopstr;
err_exit:
	return ret;
}

static int64_t before_add_check(const char *description, const void *payload, size_t plen)
{
	if (NULL == description || description[0] == '\0' || NULL == payload||
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	    strlen(description) >= HB_MAX_PATH_LEN || ((const uint8_t *)payload)[plen] != (uint8_t)'\0') {
		return HBST_ERR_PARAM;
	}
	return HBST_OK;
}

/**
 * @NO{S21E05C02I}
 * @brief key create 自动创建key
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] type: key type key的类型
 * @param[in] description: key description key的名称
 * @param[in] payload: secure key add option key导入的参数
 * @param[in] plen: option len payload的长度
 * @param[in] ringid: keyring id
 *
 * @return key_id: key create success key的创建成功，返回keyid, errno: fail key的创建失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_add(const char *type,
	const char *description,
	const void *payload,
	size_t plen,
	key_serial_t ringid)
{
	hb_key_desc key_info = {0};
	const uint8_t *stopstr = NULL;
	uint64_t keylen;
	uint64_t keytype;
	const char *head = "new ";
	const char *typehead = " keytype=";
	const char *masterkeyidhead = " masterkeyid=";
	const char *idaddrhead = " idaddr=";
	const char *idsizehead = " idsize=";
	key_serial_t ret;
	uint64_t tmpdata;
	uint64_t masterkeyid;
	uint64_t id_len;

	ret = before_add_check(description, payload, plen);
	if (ret != HBST_OK) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (strncmp(payload, head, strlen(head))) {
		ALOGE("%s:%d payload don't have right head!\n", __func__, __LINE__);
		ret = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	stopstr = (const uint8_t *)payload + strlen(head);
	ret = hb_st_strtoul(&stopstr, 10, &keylen);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (strncmp((const char *)stopstr, typehead, strlen(typehead))) {
		ALOGE("%s:%d payload don't have right keytype!\n", __func__, __LINE__);
		ret = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	stopstr = stopstr + strlen(typehead);
	ret = hb_st_strtoul(&stopstr, 16, &keytype);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (keytype == (uint32_t)TEE_TYPE_SM9_TEM_KEP_KEYPAIR || keytype == (uint32_t)TEE_TYPE_SM9_TEM_KEP_PUBLIC_KEY) {
		if (strncmp((const char *)stopstr, masterkeyidhead, strlen(masterkeyidhead))) {
			ALOGE("%s:%d payload don't have right masterkeyidhead!\n", __func__, __LINE__);
			ret = HBST_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		stopstr = stopstr + strlen(masterkeyidhead);
		ret = hb_st_strtoul(&stopstr, 16, &masterkeyid);
		if (ret != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		key_info.srv.gen_req.masterkeyid = (uint32_t)masterkeyid;

		if (strncmp((const char *)stopstr, idaddrhead, strlen(idaddrhead))) {
			ALOGE("%s:%d payload don't have right idaddrhead!\n", __func__, __LINE__);
			ret = HBST_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		stopstr = stopstr + strlen(idaddrhead);
		ret = hb_st_strtoul(&stopstr, 16, &tmpdata);
		if (ret != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		key_info.srv.gen_req.id_addr = (uint8_t *)tmpdata;

		if (strncmp((const char *)stopstr, idsizehead, strlen(idsizehead))) {
			ALOGE("%s:%d payload don't have right idsizehead!\n", __func__, __LINE__);
			ret = HBST_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		stopstr = stopstr + strlen(idsizehead);
		ret = hb_st_strtoul(&stopstr, 16, &id_len);
		if (ret != 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		key_info.srv.gen_req.id_len = (uint32_t)id_len;
	}

#ifdef __linux__
	strncpy(key_info.srv.gen_req.key_name, description, HB_MAX_PATH_LEN);
#endif
#ifdef __QNX__
	strlcpy(key_info.srv.gen_req.key_name, description, HB_MAX_PATH_LEN);
#endif
	key_info.srv.gen_req.key_type = (uint32_t)keytype;
	key_info.srv.gen_req.key_bit_len = (uint32_t)keylen;
	key_info.magic = HB_KM_HEAD_MAGIC;

	ret = hb_km_key_add(&key_info, sizeof(hb_key_desc));

err_exit:
	return ret;
}

/*
 * @NO{S21E05C02U}
 * @brief change a char from hex to binary
 *
 * @param[in] ch: char need to change
 *
 * @return >=0: output binary
 * @return -1: error
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hex_to_bin(int8_t ch)
{
	int32_t ret = -1;
	if ((ch >= (int8_t)'0') && (ch <= (int8_t)'9')) {
		ret = (int32_t)ch - (int32_t)'0';
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if ((ch >= (int8_t)'A') && (ch <= (int8_t)'F'))
		ch -= 'A' - 'a';
	if ((ch >= (int8_t)'a') && (ch <= (int8_t)'f')) {
		ret = (int32_t)ch - (int32_t)'a' + (int32_t)10;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
err_exit:
	return ret;
}

/*
 * @NO{S21E05C02U}
 * @brief change source from hex to binary
 *
 * @param[out] dst: output binary val
 * @param[in] src: input hex val
 * @param[in] count: binary length
 *
 * @return >=0: output binary
 * @return -1: error
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hex2bin(uint8_t *dst, const uint8_t *src, size_t count)
{
	while (count--) {
		int32_t hi = hex_to_bin((int8_t)*src++);
		int32_t lo = hex_to_bin((int8_t)*src++);

		if ((hi < 0) || (lo < 0))
			return -1;

		*dst++ = ((uint8_t)hi << 4u) | (uint8_t)lo;
	}

	return 0;
}

/**
 * @NO{S21E05C02I}
 * @brief key update
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] id: update keyid
 * @param[in] payload: secure key add option
 * @param[in] plen: option len
 *
 * @data_updated s_ctx_secsav: include secsav context and session
 *
 * @return HBST_OK: key create success, errno: fail
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_update(key_serial_t id, const void *payload, size_t plen)
{
	// uint8_t *stopstr = NULL;
	uint32_t keylen;
	uint32_t keytype;
	const char *head = "update ";
	uint8_t *key = NULL;
	int64_t ret;
	TEEC_Result res;
	int64_t retval = HBST_OK;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (payload == NULL || plen == 0u || ((const uint8_t *)payload)[plen] != (uint8_t)'\0') {
		ALOGE("%s:%d payload isn't a legal string!\n", __func__, __LINE__);
		retval = HBST_UPDATE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (strncmp(payload, head, strlen(head))) {
		ALOGE("%s:%d payload don't have right head!\n", __func__, __LINE__);
		retval = HBST_UPDATE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	keylen = (uint32_t)(strlen((const char *)payload + strlen(head)) / 2u);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	key = malloc(keylen);
	if (key == NULL) {
		ALOGE("%s:%d malloc failed\n", __func__, __LINE__);
		retval = HBST_UPDATE_ERR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	ret = hex2bin(key, payload + strlen(head), keylen);
	if (ret < 0) {
		ALOGE("%s:%d get binary fail!\n", __func__, __LINE__);
		retval = HBST_UPDATE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	keytype = IMP_ENCKEY_MAGIC;

	res = hb_secsav_update_key(keytype, keylen, key, keylen, id);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key update failed %u!\n", __func__, __LINE__, res);
		retval = HBST_UPDATE_ERR_GENERIC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

err_exit:
	if (key != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(key);
	}
	return retval;
}

/**
 * @NO{S21E05C02I}
 * @brief key read 读取key的内容
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] id: key id 需要读取的key的id
 * @param[out] buffer: key infomation 读取出的key信息
 * @param[in] buflen: buffer len 供读取出的key信息存放的空间大小
 *
 * @return length: read length or read need length 读取出来的数据长度或需要的空间大小, errno: fail 读取失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_skey_read(key_serial_t id, char *buffer, size_t buflen)
{
	hb_key_desc key_info = {0};
	TEEC_Result res;
	int64_t ret;

	if (buffer == NULL || buflen == 0u) {
		ret = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	key_info.srv.export_req.key_id = id;
	key_info.srv.export_req.key_data_addr = (uint8_t *)buffer;
	key_info.srv.export_req.key_data_len = (uint32_t)buflen;
	res = hb_km_key_read(&key_info, sizeof(key_info));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key read failed ret = %x!\n", __func__, __LINE__, res);
		ret = HBST_LOAD_ERR_GENERIC;
	} else {
		ret = (int64_t)key_info.srv.export_req.key_data_len;
	}
err_exit:
	return ret;
}

/**
 * @NO{S21E05C02I}
 * @brief pubkey key read 公钥读取
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] id: key id 读取的公钥的key id
 * @param[out] buffer: key infomation 读取出的key信息
 * @param[in] buflen: buffer len 供读取出的key信息存放的空间大小
 *
 * @return length: read length or read need length 读取出来的数据长度或需要的空间大小, errno: fail 读取失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_pubkey_read(key_serial_t id, char *buffer, size_t buflen)
{
	hb_key_desc key_info = {0};
	TEEC_Result res;
	int64_t ret;

	if (buffer == NULL || buflen == 0u) {
		ret = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	key_info.srv.export_req.key_id = id;
	key_info.srv.export_req.key_data_addr = (uint8_t *)buffer;
	key_info.srv.export_req.key_data_len = (uint32_t)buflen;
	key_info.srv.export_req.key_export_flag |= HB_KF_PORT_PUBKEY;
	res = hb_km_key_read(&key_info, sizeof(key_info));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key read failed %u!\n", __func__, __LINE__, res);
		ret = HBST_LOAD_ERR_GENERIC;
	} else {
		ret = (int64_t)key_info.srv.export_req.key_data_len;
	}
err_exit:
	return ret;
}

/**
 * @NO{S21E05C02I}
 * @brief special key read 特殊的key读取方式
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] id: key id 需要读取的key id
 * @param[out] buffer: key infomation 读出的数据存放的地址
 * @param[out] buflen: buffer len 读出的数据存放空间的大小
 * @param[in] cmd: special read cmd 特殊读取的指令
 *
 * @data_updated s_ctx_secsav: include secsav context and session 包含secsav TA使用的context与session
 *
 * @return length: read length or read need length 读取出来的数据长度或需要的空间大小, errno: fail 读取失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_spec_read(key_serial_t id, char *buffer, size_t buflen, unsigned char cmd)
{
	TEEC_Result res;
	int64_t ret;

	if (buffer == NULL || buflen == 0u) {
		ret = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = hb_secsav_export_spec((int32_t)id, buffer, &buflen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key spec read failed!\n", __func__, __LINE__);
		ret =  HBST_LOAD_ERR_GENERIC;
	} else {
		ret = (int64_t)buflen;
	}
err_exit:
	return ret;
}

/**
 * @NO{S21E05C02I}
 * @brief key search 搜索对应的keyid
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] ringid: key ring id
 * @param[in] type: key type key的类型
 * @param[in] description: key name key的名称
 * @param[in] destringid: key destringid 目标ring id
 *
 * @return keyid: searched key id 搜索到的key id
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_search(key_serial_t ringid, const char *type, const char *description, key_serial_t destringid)
{
	hb_key_desc key_info = {0};
	int64_t ret;

	if (NULL == description || strlen(description) >= HB_MAX_PATH_LEN) {
		ALOGE("description is NULL or description is too long!\n");
		ret = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	strncpy(key_info.srv.search_req.key_name, description, HB_MAX_PATH_LEN - 1);
	//key_info.srv.search_req.key_type = strtoul(type, NULL, 16);
	key_info.srv.search_req.key_id_target = destringid;

	ret = hb_km_key_search(&key_info, sizeof(key_info));
err_exit:
	return ret;
}

/**
 * @NO{S21E05C02I}
 * @brief invalidate key 作废key
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @param[in] id: key id 需要作废的key id
 *
 * @retval HBST_OK: invalidate success 成功使key无效
 * @retval !=HBST_OK: invalidate fail 使key无效失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_invalidate(key_serial_t id)
{
	hb_key_desc key_info = {0};
	TEEC_Result res;

	key_info.srv.revoke_req.key_id = id;
	key_info.magic = HB_KM_HEAD_MAGIC;
	res = hb_km_key_invalidate(&key_info, sizeof(key_info));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key invalidate failed %x!\n", __func__, __LINE__, res);
		return HBST_DELETE_ERR_GENERIC;
	}
	return HBST_OK;
}
/**
 * @NO{S21E05C02I}
 * @brief delete all keys 使所有key注销
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval HBST_OK: invalidate success 成功使key无效
 * @retval !=HBST_OK: invalidate fail 使key无效失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_clear_all(void)
{
	TEEC_Result res;

	res = hb_km_clear_all_key(NULL, 0);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS) {
		ALOGE("%s:%d key invalidate failed!\n", __func__, __LINE__);
		return HBST_DELETE_ERR_GENERIC;
	}
	return HBST_OK;
}
/**
 * @NO{S21E05C02I}
 * @brief show key list 输出所有key信息
 *
 * @param[in] key_list: key info list 输出key信息的位置
 * @param[in] key_list_size: key_list size 输出key_list可用大小以及实际使用大小
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval HBST_OK: show key list success 成功读取密钥信息
 * @retval !=HBST_OK: show key list fail 读取密钥信息失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_show(struct hobot_km_base_info *key_list, uint32_t *key_list_size)
{
	TEEC_Result res;
	int64_t ret = HBST_OK;

	if (NULL == key_list || NULL == key_list_size) {
		ALOGE("%s:%d bad param!\n", __func__, __LINE__);
		ret = HBST_LOAD_ERR_GENERIC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = hb_secsav_show_key((uint8_t *)key_list, key_list_size);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (res != TEEC_SUCCESS && res != TEEC_ERROR_SHORT_BUFFER) {
		ALOGE("%s:%d load failed!\n", __func__, __LINE__);
		ret = HBST_LOAD_ERR_GENERIC;
	}
	if (res == TEEC_ERROR_SHORT_BUFFER) {
		ALOGE("%s:%d buffer short!\n", __func__, __LINE__);
		ret = HBST_LOAD_ERR_MALLOC;
	}
err_exit:
	return ret;
}
#ifdef __linux__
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void hb_st_get_rand(char *buffer, size_t buflen)
{
	int32_t data;
	int32_t len;

	data = rand();
	len = snprintf(buffer, buflen, "%08x", data);
	if (len < 0) {
		ALOGE("%s %d: bad lenth\n", __func__, __LINE__);
	}
}
#endif

/**
 * @NO{S21E05C02U}
 * @brief get backup filename
 *
 * @param[in] key_name: main filename
 * @param[out] file_name: backup filename
 *
 * @data_read s_sercuremainprefix: main prefix
 * @data_read s_sercurebackupprefix: backup prefix
 *
 * @retval HBST_OK: get backup name success
 * @retval !=HBST_OK: get backup name fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_get_backup_filename(const char *key_name, char *file_name)
{
	uint32_t kp_len;

	kp_len = (uint32_t)strlen(key_name);
	if (kp_len + strlen(s_sercurebackupprefix) - strlen(s_sercuremainprefix) > (FILE_NAME_USABLE_MAX_LEN - 1u)) {
		ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
		return HBST_ERR_KEYNAME;
	}
	if (strncmp(key_name, s_sercurebackupprefix, strlen(s_sercurebackupprefix)) == 0) {
		ALOGE("%s:%d prefix can't be used %s!\n", __func__, __LINE__, s_sercurebackupprefix);
		return HBST_ERR_KEYNAME;
	}
	if (strncmp(key_name, s_sercuremainprefix, strlen(s_sercuremainprefix)) != 0) {
		ALOGE("%s:%d prefix must be used %s!\n", __func__, __LINE__, s_sercuremainprefix);
		return HBST_ERR_KEYNAME;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	(void)snprintf(file_name, FILE_NAME_USABLE_MAX_LEN, "%s%s", s_sercurebackupprefix, key_name + strlen(s_sercuremainprefix));

	return HBST_OK;
}

/* 会返回一段申请的内存 */
/**
 * @NO{S21E05C02U}
 * @brief encrypt input data and put encrypted data in another buffer
 *
 * @param[in] meta_data: encrypt data information
 * @param[out] buffer: encrypted data
 *
 * @data_read s_ctx_secsav: ctx for secure save TA
 *
 * @retval HBST_OK:encrypt data success
 * @retval !=HBST_OK: encrypt data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_data_encrypt(hb_key_meta_data *meta_data, unsigned char **buffer, uint32_t *buflen)
{
	uint8_t *dst;
	uint32_t dst_len, src_len;
	TEEC_Result res;

	src_len = (uint32_t)(sizeof(hb_key_meta_data) + meta_data->keydata_len + meta_data->digest_len);
	dst_len = src_len + 32u + 32u;	/*hb_key_meta_data->key_len+ hb_key_meta_data->digest_len+sizeof(hb_key_meta_data)+32（sha256）+32(对齐pad);*/
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	dst = malloc(dst_len);
	if (NULL == dst) {
		ALOGE("%s:%d malloc failed!\n", __func__, __LINE__);
		return HBST_STORE_ERR_MALLOC;
	}

	res = hb_secsav_store((uint8_t *)meta_data, src_len, dst, &dst_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(dst);
		dst_len = (uint32_t)(dst_len + sizeof(unsigned long));
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		dst = malloc(dst_len);
		if (NULL == dst) {
			ALOGE("%s:%d malloc failed!\n", __func__, __LINE__);
			return HBST_STORE_ERR_MALLOC;
		}
		res = hb_secsav_store((uint8_t *)meta_data, src_len, dst, &dst_len);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEEC_SUCCESS != res) {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(dst);
			ALOGE("%s:%d store failed!\n", __func__, __LINE__);
			return HBST_STORE_ERR_GENERIC;
		}
	}
	*buffer = dst;
	*buflen = dst_len;
	return HBST_OK;
}

/**
 * @NO{S21E05C02U}
 * @brief verify data and output encrypted data head when meta_data isn't null
 *
 * @param[in] buffer: data need verify
 * @param[in] buflen: data length need verify
 * @param[out] meta_data: data decrypted header
 *
 * @data_updated s_ctx_secsav: include secsav context and session
 *
 * @retval HBST_OK: verify data success
 * @retval !=HBST_OK: verify data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_data_verify(unsigned char *buffer, size_t buflen, hb_key_meta_data *meta_data)
{
	hb_key_meta_data metadata = {0};
	TEEC_Result res;
	uint64_t metadata_size = sizeof(hb_key_meta_data);

	res = hb_secsav_info_inq((hb_key_meta_data *)buffer, buflen, &metadata, &metadata_size);
	if (res != 0u) {
		ALOGE("%s:%d key read failed %u!\n", __func__, __LINE__, res);
		return HBST_ERR_VERIFY;
	}
	if (meta_data != NULL) {
		memcpy(meta_data, &metadata, sizeof(hb_key_meta_data));
	}

	return HBST_OK;
}

#if defined(CONFIG_OPENSSL_VERSION_1) && defined(__linux__)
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int64_t hb_st_file_decrypt(unsigned char *buffer, size_t buflen, const hb_key_meta_data *file_data)
{
	hb_key_meta_data *temp_data;
	unsigned char digest[512] = {0};
	key_serial_t keyid;
	EVP_CIPHER_CTX *evp_ctx = NULL;
	size_t outlen;
	int64_t ret;
	int64_t retVal = HBST_OK;
	size_t before_decrypt_len = buflen;
	// char key[32] = "";

	keyid = (key_serial_t)file_data->keyid;
	temp_data = (hb_key_meta_data *)buffer;
	if (buflen == 0u) {
		retVal = HBST_ERR_NULLOBJ;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	// memcpy(key, &keyid, sizeof(key_serial_t));

	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	evp_ctx = EVP_CIPHER_CTX_new();
	if (NULL == evp_ctx) {
		ALOGE("%s:%d ctx create failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if ((EVP_DecryptInit_ex(evp_ctx, s_cipherlist[file_data->cipher](), s_HsmEngine,
				(unsigned char *)&keyid, (const uint8_t *)"1234567890123456") == 0) ||
		(EVP_DecryptUpdate(evp_ctx, buffer, (int *)&buflen, buffer, (int)buflen) == 0) ||
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(EVP_DecryptFinal_ex(evp_ctx, buffer + buflen, (int *)&outlen) == 0)) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		EVP_CIPHER_CTX_free(evp_ctx);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	buflen += outlen;
	EVP_CIPHER_CTX_free(evp_ctx);

	if (sizeof(hb_key_meta_data) + temp_data->keydata_len > before_decrypt_len) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 计算hash值 */
	ret = EVP_Digest(buffer, sizeof(hb_key_meta_data) + temp_data->keydata_len,
					 digest, (unsigned int *)&temp_data->digest_len,
					 s_hashlist[file_data->hash](), s_HsmEngine);
	if (ret == 0) {
		ALOGE("%s:%d hash failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 验证完整性和一致性 */
	if (memcmp(digest, &temp_data->payload[temp_data->keydata_len], temp_data->digest_len) != 0) {
		ALOGE("%s:%d data verify failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

err_exit:
	return retVal;
}
#endif

#if defined(CONFIG_OPENSSL_VERSION_3) && defined(__linux__)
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int64_t hb_st_file_decrypt(unsigned char *buffer, size_t buflen, const hb_key_meta_data *file_data)
{
	hb_key_meta_data *temp_data;
	unsigned char digest[512] = {0};
	key_serial_t keyid;
	EVP_CIPHER_CTX *evp_ctx = NULL;
	size_t outlen;
	int64_t ret;
	int64_t retVal = HBST_OK;
	size_t before_decrypt_len = buflen;
	// char key[:2] = "";
	EVP_CIPHER *cipher = NULL;
	const EVP_MD *dgst = NULL;
	EVP_MD_CTX *ctx = NULL;
	const char *algorithm_name = NULL;
	const char *pro_name = "provider=libhsm_provider";
	OSSL_LIB_CTX *libctx = NULL;
	int pad = 1;

	keyid = (key_serial_t)file_data->keyid;
	temp_data = (hb_key_meta_data *)buffer;
	if (buflen == 0u) {
		retVal = HBST_ERR_NULLOBJ;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	// memcpy(key, &keyid, sizeof(key_serial_t));


	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	libctx = OSSL_LIB_CTX_new();
	if (libctx == NULL) {
		ALOGE("Failed to create OSSL_LIB_CTX");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!OSSL_LIB_CTX_load_config(libctx, "/etc/ssl/openssl.cnf")) {
		ALOGE("Failed to load config");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	algorithm_name = EVP_CIPHER_get0_name(s_cipherlist[file_data->cipher]());
	cipher = EVP_CIPHER_fetch(libctx, algorithm_name, pro_name);
	if (NULL == cipher) {
		ALOGE("%s:%d cipher fetch failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	evp_ctx = EVP_CIPHER_CTX_new();
	if (NULL == evp_ctx) {
		ALOGE("%s:%d ctx create failed!\n", __func__, __LINE__);
		EVP_CIPHER_free(cipher);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if ((EVP_DecryptInit_ex2(evp_ctx, cipher, (unsigned char *)&keyid,
		    (const uint8_t *)"1234567890123456", NULL) != 1) ||
		(EVP_CIPHER_CTX_set_padding(evp_ctx, pad) != 1) ||
		(EVP_DecryptUpdate(evp_ctx, buffer, (int *)&buflen, buffer, (int)buflen) != 1) ||
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(EVP_DecryptFinal_ex(evp_ctx, buffer + buflen, (int *)&outlen) != 1)) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		EVP_CIPHER_CTX_free(evp_ctx);
		EVP_CIPHER_free(cipher);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	buflen += outlen;

	EVP_CIPHER_CTX_free(evp_ctx);
	EVP_CIPHER_free(cipher);

	if (sizeof(hb_key_meta_data) + temp_data->keydata_len > before_decrypt_len) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	algorithm_name = EVP_MD_name(s_hashlist[file_data->hash]());
	dgst = EVP_MD_fetch(libctx, algorithm_name, pro_name);
	if (NULL == dgst) {
		ALOGE("%s:%d hash fetch failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ctx = EVP_MD_CTX_new();
	if (NULL == ctx) {
		ALOGE("%s:%d hash new ctx failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestInit_ex2(ctx, dgst, NULL);
	if (1 != ret) {
		ALOGE("%s:%d hash init failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestUpdate(ctx, buffer, sizeof(hb_key_meta_data) + temp_data->keydata_len);
	if (1 != ret) {
		ALOGE("%s:%d hash update failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestFinal_ex(ctx, digest, (unsigned int *)&temp_data->digest_len);
	if (1 != ret) {
		ALOGE("%s:%d hash failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 验证完整性和一致性 */
	if (memcmp(digest, &temp_data->payload[temp_data->keydata_len], temp_data->digest_len) != 0) {
		ALOGE("%s:%d data verify failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		retVal = HBST_ERR_VERIFY;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	EVP_MD_free((EVP_MD *)dgst);
	EVP_MD_CTX_free(ctx);
err_exit:
	if (NULL != libctx) {
		OSSL_LIB_CTX_free(libctx);
	}
	return retVal;
}
#endif

/**
 * @NO{S21E05C02U}
 * @brief get store mode from key_data
 *
 * @param[in] key_data: data store info
 *
 * @data_updated s_ctx_secstor: include secstor context and session
 *
 * @retval store mode
 * @callgraph
 * @callergraph
 * @design
 */
static uint32_t get_storage_type(hb_key_meta_data *key_data)
{
	return (uint32_t)((key_data != NULL) ? key_data->store_mode : SECURE_STORAGE_PRIVATE_RPMB);
}

/**
 * @NO{S21E05C02U}
 * @brief secure storage store data and verify data
 *
 * @param[in] key_name: data store name
 * @param[in] key_data: data store info
 * @param[in] buffer: encrypted data
 * @param[in] buflen: encrypted data length
 *
 * @data_updated s_ctx_secstor: include secstor context and session
 *
 * @retval HBST_OK: store success
 * @retval !=HBST_OK: store fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_write_data(const char *key_name, hb_key_meta_data *key_data, unsigned char *buffer, size_t buflen)
{
	size_t encrypt_len;
	unsigned char *encrypt_buf = NULL;
	int64_t ret;
	TEEC_Result res;
	uint32_t obj;
	uint32_t store_mode = get_storage_type(key_data);

	res = hb_secstor_prepare_tee_session();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open failed! errno:%x\n", __func__, __LINE__, res);
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_create(store_mode, key_name, (uint32_t)strlen(key_name), NULL, 0u,
					DATA_FLAG_ACCESS_READ |
					DATA_FLAG_ACCESS_WRITE |
					DATA_FLAG_ACCESS_WRITE_META |
					DATA_FLAG_OVERWRITE, &obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open %s failed! errno:%d\n", __func__, __LINE__, key_name, errno);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_write(obj, buffer, buflen);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d write file failed! buflen:%ld bufsize:%ld errno:%d\n", __func__, __LINE__, buflen, sizeof(buffer), errno);
		if (res == TEEC_ERROR_STORAGE_NO_SPACE) {
			res = hb_secstor_delete(obj);
			hb_secstor_terminate_tee_session();
			return HBST_ERR_MALLOC;
		}
		if (res == TEEC_ERROR_OUT_OF_MEMORY || res == TEEC_ERROR_TARGET_DEAD) {
			res = hb_secstor_prepare_tee_session();
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (TEEC_SUCCESS != res) {
				ALOGE("%s:%d open failed! errno:%x\n", __func__, __LINE__, res);
				return HBST_ERR_OPEN;
			}
			res = hb_secstor_delete(obj);
			hb_secstor_terminate_tee_session();
			return HBST_ERR_MALLOC;
		}
		hb_secstor_close(obj);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_WR;
	}

	encrypt_len = buflen;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	encrypt_buf = malloc(encrypt_len);
	if (NULL == encrypt_buf) {
		hb_secstor_close(obj);
		ALOGE("%s:%d malloc failed! errno:%d\n", __func__, __LINE__, errno);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_MALLOC;
	}
	res = hb_secstor_seek(obj, 0, (int32_t)DATA_SEEK_SET);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		hb_secstor_close(obj);
		ALOGE("%s:%d write file failed! errno:%d\n", __func__, __LINE__, errno);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		hb_secstor_terminate_tee_session();
		return HBST_DELETE_ERR_FILERD;
	}

	res = hb_secstor_read(obj, encrypt_buf, encrypt_len, &encrypt_len);
	hb_secstor_close(obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d write file failed! errno:%d\n", __func__, __LINE__, errno);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		hb_secstor_terminate_tee_session();
		return HBST_DELETE_ERR_FILERD;
	}
	if (key_data->data_type == 0u) /* 指示数据还是密钥类型 */
		ret = hb_st_data_verify(encrypt_buf, encrypt_len, NULL);
	else {
		ret = hb_st_file_decrypt(encrypt_buf, encrypt_len, key_data);
		if (ret < 0)
			ALOGE("%s:%d verify failed!\n", __func__, __LINE__);
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(encrypt_buf);
	hb_secstor_terminate_tee_session();
	return ret;
}

/**
 * @NO{S21E05C02}
 * @ASIL{B}
 * @brief 
 * 
 * @param[in] key_name: read key name
 * @param[in] key_data: key data information
 * @param[out] buffer: output buffer
 * @param[out] buflen: output buffer length
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_read_data_keyname(const char *key_name, hb_key_meta_data *key_data, unsigned char **buffer, size_t *buflen)
{
	TEEC_Result res;
	uint32_t obj;
	unsigned char *encrypt_buf = NULL;
	size_t encrypt_len = 0;
	uint32_t store_mode = get_storage_type(key_data);

	res = hb_secstor_prepare_tee_session();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open failed! errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_open(store_mode, key_name, (uint32_t)strlen(key_name),
					DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open %s failed! errno:%d\n", __func__, __LINE__, key_name, errno);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_OPEN;
	}
	res = hb_secstor_read(obj, NULL, 0, &encrypt_len);
	if(TEEC_ERROR_SHORT_BUFFER != res) {
		hb_secstor_close(obj);
		hb_secstor_terminate_tee_session();
		ALOGE("%s:%d get file len failed! len:%ld errno:%d res:%u\n", __func__, __LINE__, encrypt_len, errno, res);
		return HBST_ERR_NULLOBJ;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	encrypt_buf = malloc(encrypt_len);
	if(NULL == encrypt_buf) {
		hb_secstor_close(obj);
		hb_secstor_terminate_tee_session();
		ALOGE("%s:%d malloc failed! errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_MALLOC;
	}
	res = hb_secstor_read(obj, encrypt_buf, 0, &encrypt_len);
	hb_secstor_close(obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		encrypt_buf = NULL;
		hb_secstor_close(obj);
		hb_secstor_terminate_tee_session();
		ALOGE("%s:%d read file failed! errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_RD;
	}
	*buffer = encrypt_buf;
	*buflen = encrypt_len;
	hb_secstor_terminate_tee_session();
	return HBST_OK;
}

/**
 * @NO{S21E05C02U}
 * @brief read main data fail or write backup data fail to rollback data
 *
 * @param[in] read_name: The name give data to rollback
 * @param[in] write_name: The name need to rollback
 * @param[in] key_data: rollback data information
 * @param[out] buffer: rollback information read
 *
 * @data_read s_ctx_secstor: secstor context
 *
 * @retval HBST_OK: rollback success
 * @retval !=HBST_OK: rollback fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_rollback_data(const char *read_name, const char *write_name, hb_key_meta_data *key_data, unsigned char **buffer)
{
	size_t encrypt_len = 0;
	unsigned char *encrypt_buf = NULL;
	int64_t ret;
	uint32_t obj_wr;
	TEEC_Result res;
	uint32_t store_mode = get_storage_type(key_data);

	ret = hb_st_read_data_keyname(read_name, key_data, &encrypt_buf, &encrypt_len);
	if (ret != HBST_OK) {
		ALOGE("%s:%d read failed! errno:%ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	res = hb_secstor_prepare_tee_session();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open failed! errno:%d\n", __func__, __LINE__, errno);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_free;
	}

	/*1.打开文件*/
	res = hb_secstor_create(store_mode,
				write_name, (uint32_t)strlen(write_name), NULL, 0u,
				DATA_FLAG_ACCESS_READ | DATA_FLAG_ACCESS_WRITE | DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_OVERWRITE, &obj_wr);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open %s failed! errno:%d\n", __func__, __LINE__, write_name, errno);
		ret = HBST_ERR_OPEN;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_pre;
	}

	/*2. 写入文件 */
	res = hb_secstor_write(obj_wr, encrypt_buf, encrypt_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(TEEC_SUCCESS != res) {
		ALOGE("%s:%d write file failed! errno:%d\n", __func__, __LINE__, errno);
		ret = HBST_ERR_WR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}
	res = hb_secstor_seek(obj_wr, 0, (int32_t)DATA_SEEK_SET);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d write file failed! errno:%d\n", __func__, __LINE__, errno);
		ret = HBST_ERR_WR;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}
	/*3. 验证写入文件 */
	res = hb_secstor_read(obj_wr, encrypt_buf, encrypt_len, &encrypt_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if(TEEC_SUCCESS != res) {
		ALOGE("%s:%d read file failed! errno:%d\n", __func__, __LINE__, errno);
		ret = HBST_ERR_RD;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}
	/* 判断数据类型还是密钥类型文件 */
	if (key_data->data_type == 0u) {
		ret = hb_st_data_verify(encrypt_buf, (size_t)encrypt_len, key_data);/*拷贝到key_data*/
	} else {
		ret = hb_st_file_decrypt(encrypt_buf, (size_t)encrypt_len, key_data);/* 拷贝到encrypt_buf，key_data仅做入参 */
		if((buffer != NULL) && (ret == HBST_OK)) {/* 返回完整数据（包含数据头） */
			*buffer = encrypt_buf;
			hb_secstor_close(obj_wr);
			hb_secstor_terminate_tee_session();
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
err_close:
	hb_secstor_close(obj_wr);
err_pre:
	hb_secstor_terminate_tee_session();
err_free:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(encrypt_buf);
	encrypt_buf = NULL;
err_exit:
	return ret;
}

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief main and back file store
 * 
 * @param[in] filename_m: main filename
 * @param[in] filename_b: backup filename
 * @param[in] file_data: store information
 * @param[in] buf: store data
 * @param[in] buflen: store data length
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated s_file_lock: file lock
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_mainback_store(char *filename_m, char *filename_b, hb_key_meta_data *file_data,
				    unsigned char *buf, uint32_t buflen)
{
	int64_t ret;

	hb_st_mutex_lock(&s_file_lock);
	if (s_completeinit_flag != true) {
		hb_st_mutex_unlock(&s_file_lock);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buf);
		ALOGE("%s:%d must be init, store operation failed\n", __func__, __LINE__);
		return HBST_STORE_ERR_BASE;
	}
	if (s_backupfile_flag != true) {
		ret = hb_st_write_data(filename_m, file_data, buf, buflen);
		hb_st_mutex_unlock(&s_file_lock);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buf);
		if((ret == HBST_ERR_OPEN) || (ret == HBST_ERR_WR) || (ret == HBST_ERR_RD)) {/*文件操作失败，直接返回*/
			ALOGE("%s:%d file operation error! ret = %ld\n", __func__, __LINE__, ret);
			return ret + HBST_STORE_ERR_BASE;
		}
		if(ret < 0) {
			return HBST_STORE_ERR_BADFILE; /* 存储失败，返回 */
		} else {
			return HBST_OK;	/* 存储成功 */
		}
	}
	/* 2. 更新备 */
	ret = hb_st_write_data(filename_b, file_data, buf, buflen);
	if ((ret == HBST_ERR_OPEN) || (ret == HBST_ERR_WR) || (ret == HBST_ERR_RD)) {/*文件操作失败，直接返回*/
		hb_st_mutex_unlock(&s_file_lock);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buf);
		ALOGE("%s:%d file operation error! ret = %ld\n", __func__, __LINE__, ret);
		return ret + HBST_STORE_ERR_BASE;
	}
	if (ret < 0) {
		/*3. 如果校验失败，数据回滚*/
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buf);
		ret = hb_st_rollback_data(filename_m, filename_b, file_data, NULL);
		hb_st_mutex_unlock(&s_file_lock);
		if (ret < 0) {
			ALOGE("%s:%d file and memory operation error! ret = %ld\n", __func__, __LINE__, ret);
			return ret + HBST_STORE_ERR_BASE;	/* 存储失败，返回 */
		} else {
			return HBST_STORE_ERR_OLDFILE;	/* 存储失败，数据已恢复*/
		}
	} else {
	/*4. 如果校验成功，更新主*/
		ret = hb_st_write_data(filename_m, file_data, buf, buflen);
		hb_st_mutex_unlock(&s_file_lock);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(buf);
		if (ret < 0) {
			ALOGE("%s:%d file store error! ret = %ld\n", __func__, __LINE__, ret);
			return ret + HBST_STORE_ERR_BASE; /* 存储失败，返回 */
		} else {
			return HBST_OK;	/* 存储成功 */
		}
	}
}

/**
 * @NO{S21E05C02I}
 * @brief input key encrypt and store 对于输入的key进行加密并储存
 *
 * @param[in] key_name: The key name to store key 储存key所使用的名称
 * @param[in] key_data: key information and data key保存的信息以及key的数据
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_read s_backupfile_flag: if store file have backup 标志是否使用备份保存
 * @data_updated s_file_lock: file lock 读写文件所使用的锁
 * @data_read s_completeinit_flag: complete init flag 标识是否初始化完成
 *
 * @retval HBST_OK: store success 加密并储存成功
 * @retval !=HBST_OK: store fail 加密并储存失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_store(const char *key_name, hb_key_meta_data *key_data)
{
	char filename_m[FILE_NAME_USABLE_MAX_LEN];
	char filename_b[FILE_NAME_USABLE_MAX_LEN] = "";
	unsigned char *encrypt_buf = NULL;
	uint32_t encrypt_len;
	int64_t ret;
	int64_t retVal = HBST_OK;
	int32_t len;

	if (NULL == key_name || '\0' == key_name[0] || NULL == key_data) {
		ALOGE("%s:%d param error!\n", __func__, __LINE__);
		retVal = HBST_STORE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (s_completeinit_flag != true) {
		ALOGE("%s:%d must be init, load operation failed\n", __func__, __LINE__);
		retVal = HBST_STORE_ERR_GENERIC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (strlen(key_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
		ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
		retVal = HBST_STORE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	len = snprintf(filename_m, sizeof(filename_m), "%s", key_name);
	if (len < 0) {
		retVal = HBST_STORE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (s_backupfile_flag == true) {
		ret = hb_st_get_backup_filename(key_name, filename_b);
		if (ret != HBST_OK) {
			ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
			retVal = ret + HBST_STORE_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
	key_data->data_type = 0;/* key类型文件 */
	ret = hb_st_data_encrypt(key_data, &encrypt_buf, &encrypt_len);/* 申请内存，如果返回成功，记得要处理释放内存 */
	if (ret < 0) {
		ALOGE("%s:%d encrypt error! ret = %ld\n", __func__, __LINE__, ret);
		retVal = ret + HBST_STORE_ERR_BASE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	retVal = hb_st_mainback_store(filename_m, filename_b, key_data, encrypt_buf, encrypt_len);
err_exit:
	return retVal;
}

/* 数据类型文件会申请内存，外面需释放 */
/**
 * @NO{S21E05C02U}
 * @brief read data and decrypt data
 *
 * @param[in] key_name: The name to read data
 * @param[in] key_data: read information
 * @param[out] buffer: decrypted data
 *
 * @data_read s_ctx_secstor: secstor context
 *
 * @retval HBST_OK: data read success
 * @retval !=HBST_OK: data read fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_read_data(const char *key_name, hb_key_meta_data *key_data, unsigned char **buffer)
{
	size_t encrypt_len;
	unsigned char *encrypt_buf = NULL;
	int64_t ret;
	// uint32_t obj;
	// TEEC_Result res;

	if ((key_name == NULL) && (key_data->data_type == 0u)) {
		ALOGE("%s:%d key type data need file name errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_PARAM;
	}
	if (key_name != NULL) {
		ret = hb_st_read_data_keyname(key_name, key_data, &encrypt_buf, &encrypt_len);
		if (ret != HBST_OK) {
			ALOGE("%s:%d read failed! errno:%ld\n", __func__, __LINE__, ret);
			return ret;
		}
	} else {
		encrypt_len = key_data->keydata_len;
		if(encrypt_len == 0u) {
			ALOGE("%s:%d decrypt data len is 0 errno:%d\n", __func__, __LINE__, errno);
			return HBST_ERR_PARAM;
		}
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		encrypt_buf = malloc(encrypt_len);
		if(NULL == encrypt_buf) {
			ALOGE("%s:%d malloc failed! errno:%d\n", __func__, __LINE__, errno);
			return HBST_ERR_MALLOC;
		}
		memcpy(encrypt_buf, key_data->payload, encrypt_len);
	}

	if (key_data->data_type == 0u) {/* 指示数据还是密钥类型 */
		ret = hb_st_data_verify(encrypt_buf, (size_t)encrypt_len, key_data); /* 数据会拷贝到key_data里面 */
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		encrypt_buf = NULL;
	} else {
		ret = hb_st_file_decrypt(encrypt_buf, (size_t)encrypt_len, key_data);/* 返回完整数据（包含数据头） */
		if((buffer != NULL) && (ret == HBST_OK)) {
			*buffer = encrypt_buf;
		} else {
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
			free(encrypt_buf);
			encrypt_buf = NULL;
		}
	}
	return ret;
}

/**
 * @NO{S21E05C02U}
 * @ASIL{B}
 * @brief main and backup file load
 * 
 * @param[in] filename_m: main filename
 * @param[in] filename_b: backup filename
 * @param[in] key_data: key data information
 * @param[out] load_buf: read buffer
 * 
 * @retval =0: success
 * @retval <0: failure
 * 
 * @data_read None
 * @data_updated s_file_lock: file lock
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_mainback_load(char *filename_m, char *filename_b, hb_key_meta_data *key_data,
			    unsigned char **load_buf)
{
	int64_t ret;

	hb_st_mutex_lock(&s_file_lock);
	if (s_completeinit_flag != true) {
		ALOGE("%s:%d must be init, load operation failed\n", __func__, __LINE__);
		hb_st_mutex_unlock(&s_file_lock);
		return HBST_LOAD_ERR_BASE;
	}
	/* 读主区内容 */
	ret = hb_st_read_data(filename_m, key_data, load_buf);/* 不区分具体错误，只要失败，就转备读 */
	if(ret == HBST_ERR_OPEN) {
		hb_st_mutex_unlock(&s_file_lock);
		return HBST_LOAD_ERR_BADFILE;/* 如果没有文件，不读取备 */
	}
	if(ret < 0) {
		if (s_backupfile_flag == true) {
			ret = hb_st_rollback_data(filename_b, filename_m, key_data, load_buf);/* 取备 */
		}
		if(ret < 0) {
			hb_st_mutex_unlock(&s_file_lock);
			ALOGE("%s:%d read encrypt file failed! ret = %ld\n", __func__, __LINE__, ret);
			return HBST_LOAD_ERR_BADFILE;/* 读取失败 */
		}
	}
	hb_st_mutex_unlock(&s_file_lock);
	return HBST_OK;
}

/**
 * @NO{S21E05C02I}
 * @brief read key information 读取key储存信息
 *
 * @param[in] key_name: The name to read data 读取的key储存用的名称
 * @param[in] key_data: read key information 读取的key的信息
 * @param[out] key_data: read key information 读取的key的信息
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_read s_backupfile_flag: if store file have backup 标志是否使用备份保存
 * @data_updated s_file_lock: file lock 读写文件所使用的锁
 * @data_read s_completeinit_flag: complete init flag 标志初始化是否完成
 *
 * @retval HBST_OK: key information read success 成功读取key的信息
 * @retval !=HBST_OK: key information read fail 读取kei的信息失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_info_read (const char *key_name, hb_key_meta_data *key_data)
{
	char filename_m[FILE_NAME_USABLE_MAX_LEN];
	char filename_b[FILE_NAME_USABLE_MAX_LEN] = "";
	int64_t ret;
	int64_t retVal = HBST_OK;

	if (s_completeinit_flag != true) {
		ALOGE("%s:%d must be init, load operation failed\n", __func__, __LINE__);
		retVal = HBST_LOAD_ERR_GENERIC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if(NULL == key_name || '\0' == key_name[0] || NULL == key_data) {
		ALOGE("%s:%d param error!\n", __func__, __LINE__);
		retVal = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if(strlen(key_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
		ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
		retVal = HBST_LOAD_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	(void)snprintf(filename_m, sizeof(filename_m), "%s", key_name);

	if(s_backupfile_flag == true) {
		ret = hb_st_get_backup_filename(key_name, filename_b);
		if(ret != HBST_OK) {
			ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
			retVal = ret + HBST_LOAD_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}

	key_data->data_type = 0;/* key类型文件 */
	retVal = hb_st_mainback_load(filename_m, filename_b, key_data, NULL);
err_exit:
	return retVal;
}

/* 从介质读取导入tee */
/**
 * @NO{S21E05C02U}
 * @brief import key from key name
 *
 * @param[in] key_name: The name to import key
 * @param[in] key_data: import key information
 * @param[in] desc: key description
 *
 * @data_read s_ctx_secstor: secstor context
 * @data_read s_ctx_secsav: secsav context
 *
 * @retval HBST_OK: key import success
 * @retval !=HBST_OK: key import fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_data_import(const char *key_name, hb_key_meta_data *key_data, const char *desc)
{
	size_t encrypt_len = 0;
	unsigned char *encrypt_buf = NULL;
	TEEC_Result res;
	uint32_t key_type;
	uint32_t keysize;
	int64_t keyid = 0;
	int32_t keyid_in = 0;
	uint32_t store_mode = get_storage_type(key_data);
	uint32_t obj;

	res = hb_secstor_prepare_tee_session();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open failed! errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_open(store_mode, key_name, (uint32_t)strlen(key_name),
			      DATA_FLAG_ACCESS_WRITE_META | DATA_FLAG_ACCESS_READ | DATA_FLAG_SHARE_READ, &obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGI("%s:%d not open %s. errno:%u\n", __func__, __LINE__, key_name, res);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_OPEN;
	}
	res = hb_secstor_read(obj, NULL, 0, &encrypt_len);
	if(TEEC_ERROR_SHORT_BUFFER != res) {
		hb_secstor_close(obj);
		ALOGE("%s:%d get file len failed! len:%ld errno:%u\n", __func__, __LINE__, encrypt_len, res);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_NULLOBJ;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	encrypt_buf = malloc(encrypt_len);
	if(NULL == encrypt_buf) {
		hb_secstor_close(obj);
		ALOGE("%s:%d malloc failed! errno:%u\n", __func__, __LINE__, res);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_MALLOC;
	}
	res = hb_secstor_read(obj, encrypt_buf, 0, &encrypt_len);
	hb_secstor_close(obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		encrypt_buf = NULL;
		ALOGE("%s:%d read file failed! errno:%u\n", __func__, __LINE__, res);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_RD;
	}

	res = hb_secsav_import_enc((hb_key_meta_data *)encrypt_buf, encrypt_len, desc, &key_type, &keysize, &keyid_in, key_data);
	keyid = (int32_t)keyid_in;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(encrypt_buf);
	encrypt_buf = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d read file failed! errno:%u\n", __func__, __LINE__, res);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_RD;
	}
	hb_secstor_terminate_tee_session();

	return keyid;
}

/**
 * @NO{S21E05C02U}
 * @brief import key from main and backup space
 *
 * @param[in] filename_m: main filename
 * @param[in] filename_b: backup filename
 * @param[in] key_data: import key information
 * @param[in] description: key description
 *
 * @data_read s_ctx_secstor: secstor context
 * @data_read s_ctx_secsav: secsav context
 *
 * @retval HBST_OK: key import success
 * @retval !=HBST_OK: key import fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_mainback_import(const char *filename_m, const char *filename_b,
					  hb_key_meta_data *key_data, const char *description)
{
	int64_t ret;
	int32_t keyid;

	hb_st_mutex_lock(&s_file_lock);
	/* 读主区内容 */
	keyid = (int32_t)hb_st_data_import(filename_m, key_data, description);
	if(keyid < 0) {	/*如果导入失败，从备份区取数据 */
		if(s_backupfile_flag == true) {
			keyid = (int32_t)hb_st_data_import(filename_b, key_data, description);
			if(keyid >= 0) {
				ret = hb_st_rollback_data(filename_b, filename_m, key_data, NULL);/* 取备恢复主 */
				if (ret < 0) {
					hb_st_mutex_unlock(&s_file_lock);
					ALOGE("%s:%d recover key file failed! ret = %ld\n", __func__, __LINE__, ret);
					return HBST_IMPORT_ERR_BADFILE;/*导入失败*/
				}
			}
		}
		if(keyid < 0) {
			hb_st_mutex_unlock(&s_file_lock);
			ALOGI("%s:%d not import key. keyid = %d\n", __func__, __LINE__, keyid);
			return HBST_IMPORT_ERR_BADFILE;/*导入失败*/
		}
	}
	hb_st_mutex_unlock(&s_file_lock);
	return keyid;
}

/**
 * @NO{S21E05C02I}
 * @brief import key from name or key data 从储存名称或者key内容中导入key
 *
 * @param[in] key_name: The name to import key key储存时所使用的名称
 * @param[in] key_data: import key data 导入的key的信息与数据
 * @param[in] description: key description key导入后使用的名称
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_read s_ctx_secsav: secsav context 包含secsav TA所使用的context与session
 * @data_read s_backupfile_flag: if store file have backup  标志储存时是否使用备份
 * @data_updated s_file_lock: file lock 读写文件时所使用的锁
 * @data_read s_completeinit_flag: complete init flag 标志初始化是否完成
 *
 * @retval keyid: key import success 导入key成功，返回keyid
 * @retval !=keyid: key import fail 导入key失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_keydesc_import(const char *key_name, hb_key_meta_data *key_data, const char *description)
{
	int32_t keyid = 0;
	char filename_m[FILE_NAME_USABLE_MAX_LEN] = "";
	char filename_b[FILE_NAME_USABLE_MAX_LEN] = "";
	char des[FILE_NAME_USABLE_MAX_LEN];
	int64_t ret;
	// int64_t retVal = HBST_OK;
	TEEC_Result res;
	hb_key_meta_data tmp_data = {0};

	if((NULL == key_name || '\0' == key_name[0]) && NULL == key_data) {
		keyid = HBST_IMPORT_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (description == NULL) {
		hb_st_get_rand(des, sizeof(des));
		description = des;
	}
	if (NULL == key_data) {
		key_data = &tmp_data;
	}
	/* 从介质导入 */
	if(key_name != NULL && key_name[0] != '\0') {
		if(strlen(key_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
			ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
			keyid = HBST_IMPORT_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		(void)snprintf(filename_m, sizeof(filename_m), "%s", key_name);

		if (s_completeinit_flag != true) {
			ALOGE("%s:%d must be init, import operation failed\n", __func__, __LINE__);
			keyid = HBST_IMPORT_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		if(s_backupfile_flag == true) {
			ret = hb_st_get_backup_filename(key_name, filename_b);
			if(ret != HBST_OK) {
				ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
				keyid = (int32_t)(ret + HBST_IMPORT_ERR_BASE);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_exit;
			}
		}

		keyid = (int32_t)hb_st_mainback_import(filename_m, filename_b, key_data, description);
		// if (keyid < 0)
		// 	return keyid;
	} else {
		res = hb_secsav_import_raw(key_data, (uint32_t)sizeof(hb_key_meta_data), description, &keyid);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (TEEC_SUCCESS != res) {
			ALOGE("%s:%d import key failed! keyid = %d\n", __func__, __LINE__, keyid);
			keyid = HBST_IMPORT_ERR_BADFILE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
err_exit:
	return keyid;
}

/*出参带keyid*/
/**
 * @NO{S21E05C02I}
 * @brief import key from name or key data 从储存名称或者key内容中导入key
 *
 * @param[in] key_name: The name to import key key储存时所使用的名称
 * @param[in] key_data: import key data 导入的key的信息与数据
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval keyid: key import success 导入key成功，返回keyid
 * @retval !=keyid: key import fail 导入key失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_import(const char *key_name, hb_key_meta_data *key_data)
{
	return hb_st_keydesc_import(key_name, key_data, NULL);
}

/**
 * @NO{S21E05C02U}
 * @brief delete data in given name
 *
 * @param[in] data_name: The name to delete
 * @param[in] key_data: delete data information
 *
 * @data_read s_ctx_secstor: secstor context
 *
 * @retval HBST_OK: delete data success
 * @retval !=HBST_OK: delete data fail
 * @callgraph
 * @callergraph
 * @design
 */
static int64_t hb_st_delete_data(const char *data_name, hb_key_meta_data *key_data)
{
	// int64_t ret;
	TEEC_Result res;
	uint32_t obj;
	uint32_t store_mode = get_storage_type(key_data);

	res = hb_secstor_prepare_tee_session();
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open failed! errno:%d\n", __func__, __LINE__, errno);
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_open(store_mode, data_name, (uint32_t)strlen(data_name),
					DATA_FLAG_ACCESS_WRITE | DATA_FLAG_ACCESS_WRITE_META, &obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d open %s failed! errno:%d\n", __func__, __LINE__, data_name, errno);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_OPEN;
	}

	res = hb_secstor_delete(obj);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (TEEC_SUCCESS != res) {
		ALOGE("%s:%d delete %s failed! errno:%d\n", __func__, __LINE__, data_name, errno);
		hb_secstor_terminate_tee_session();
		return HBST_ERR_BADFILE;
	}

	hb_secstor_terminate_tee_session();

	return HBST_OK;
}

/**
 * @NO{S21E05C02I}
 * @brief delete data with given data name 删除储存的数据
 *
 * @param[in] data_name: data name 储存数据所使用的名称
 * @param[in] key_data: data information 数据的信息
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_updated s_file_lock: file lock 读写文件使用的锁
 * @data_read s_backupfile_flag: if store file have backup 标志是否使用备份
 * @data_read s_completeinit_flag: complete init flag 标志是否初始化完成
 *
 * @retval HBST_OK: delete data success 删除数据成功
 * @retval !=HBST_OK: delete data fail 删除数据失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_data_delete(const char *data_name, hb_key_meta_data *key_data)
{
	char filename_m[FILE_NAME_USABLE_MAX_LEN] = {0};
	char filename_b[FILE_NAME_USABLE_MAX_LEN] = {0};
	int64_t ret;
	int64_t retVal = HBST_OK;
	hb_key_meta_data tmp_data = {0};

	if(data_name != NULL) {/* 处理文件路径 */
		if (strlen(data_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
			ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
			retVal = HBST_DELETE_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		/* 获取主备路径 */
		(void)snprintf(filename_m, sizeof(filename_m), "%s", data_name);
		if(s_backupfile_flag == true) {
			ret = hb_st_get_backup_filename(data_name, filename_b);
			if(ret != HBST_OK) {
				ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
				retVal = ret + HBST_DELETE_ERR_BASE;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_exit;
			}
		}
	}
	else {
		ALOGE("%s:%d open file failed!\n", __func__, __LINE__);
		retVal = HBST_DELETE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if (key_data == NULL) {
		key_data = &tmp_data;
	}

	hb_st_mutex_lock(&s_file_lock);
	if (s_completeinit_flag != true) {
		ALOGE("%s:%d must be init, store operation failed\n", __func__, __LINE__);
		hb_st_mutex_unlock(&s_file_lock);
		retVal = HBST_DELETE_ERR_BASE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
		
	}
	if (s_backupfile_flag != true) {
		ret = hb_st_delete_data(filename_m, key_data);
		hb_st_mutex_unlock(&s_file_lock);
		if(ret < 0) {
			ALOGE("%s:%d delete error! ret = %ld\n", __func__, __LINE__, ret);
			retVal = ret + HBST_DELETE_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		} else {
			retVal = HBST_OK;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}

	ret = hb_st_delete_data(filename_b, key_data);
	if ((ret == HBST_ERR_OPEN) || (ret == HBST_ERR_WR) || (ret == HBST_ERR_RD)) {
		hb_st_mutex_unlock(&s_file_lock);
		ALOGE("%s:%d file operation error! ret = %ld\n", __func__, __LINE__, ret);
		retVal = ret + HBST_DELETE_ERR_BASE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (ret < 0) {
		ret = hb_st_rollback_data(filename_m, filename_b, key_data, NULL);
		hb_st_mutex_unlock(&s_file_lock);
		if (ret < 0) {
			ALOGE("%s:%d rollback error! ret = %ld\n", __func__, __LINE__, ret);
			retVal = ret + HBST_DELETE_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		} else {
			retVal = HBST_DELETE_ERR_OLDFILE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	} else {
		ret = hb_st_delete_data(filename_m, key_data);
		hb_st_mutex_unlock(&s_file_lock);
		if (ret < 0) {
			ALOGE("%s:%d delete error! ret = %ld\n", __func__, __LINE__, ret);
			retVal = ret + HBST_DELETE_ERR_BASE;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		} else {
			retVal = HBST_OK;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
	}
err_exit:
	return retVal;
}

/**
 * @NO{S21E05C02I}
 * @brief delete data with given data name 删除储存的key
 *
 * @param[in] data_name: data name 储存key所使用的名称
 * @param[in] key_data: data information key的信息
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @retval HBST_OK: delete data success 删除key成功
 * @retval !=HBST_OK: delete data fail 删除key失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_key_delete(const char *data_name, hb_key_meta_data *key_data)
{
	return hb_st_data_delete(data_name, key_data);
}

#if defined(CONFIG_OPENSSL_VERSION_1) && defined(__linux__)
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int64_t hb_st_file_encrypt(hb_key_meta_data *file_data, unsigned char **buffer, size_t *buflen)
{
	hb_key_meta_data *filehead;
	size_t data_len;
	int32_t encrypt_len;
	int32_t outlen;
	unsigned char *encrypt_buf = NULL;
	key_serial_t keyid;
	EVP_CIPHER_CTX *evp_ctx;
	int64_t ret;
	// char key[32] = "";
	int64_t retVal = HBST_OK;
	unsigned int digest_len;

	keyid = (key_serial_t)file_data->keyid;
	/* 填充数据结构 */
	// memcpy(key, &keyid, sizeof(key_serial_t));

	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	data_len = file_data->keydata_len;

	switch(file_data->hash) {
		case 1:
			digest_len = 32;
			break;
		case 2:
			digest_len = 64;
			break;
		default:
			digest_len = 0;
	}

	encrypt_len = (int32_t)sizeof(hb_key_meta_data) + (int32_t)data_len + (int32_t)digest_len + 16;/* head + data + digest */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	encrypt_buf = malloc((size_t)encrypt_len);
	if (NULL == encrypt_buf) {
		retVal = HBST_ERR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	filehead = (hb_key_meta_data *)encrypt_buf;
	memcpy(filehead, file_data, sizeof(hb_key_meta_data) + data_len);


	/* 以上buffer 填充了head和data */
	/* 先计算hash值，用作完整性校验 */
	ret = EVP_Digest(encrypt_buf, sizeof(hb_key_meta_data) + data_len,
			 &filehead->payload[data_len], (unsigned int *)&file_data->digest_len,
			 s_hashlist[file_data->hash](), s_HsmEngine);
	if (1 != ret) {
		ALOGE("%s:%d hash failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	/* 加密 */
	evp_ctx = EVP_CIPHER_CTX_new();
	if (NULL == evp_ctx) {
		ALOGE("%s:%d ctx create failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if ((EVP_EncryptInit_ex(evp_ctx, s_cipherlist[file_data->cipher](), s_HsmEngine,
				(unsigned char *)&keyid, (const uint8_t *)"1234567890123456") == 0) ||
		(EVP_EncryptUpdate(evp_ctx, encrypt_buf, &encrypt_len, encrypt_buf, (int)sizeof(hb_key_meta_data) + (int)data_len + (int)digest_len) == 0) ||
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(EVP_EncryptFinal_ex(evp_ctx, encrypt_buf + encrypt_len, &outlen) == 0)) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		EVP_CIPHER_CTX_free(evp_ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	encrypt_len += outlen;

	EVP_CIPHER_CTX_free(evp_ctx);

	*buffer = encrypt_buf;
	*buflen = (size_t)encrypt_len;
err_exit:
	return retVal;
}
#endif

#if defined(CONFIG_OPENSSL_VERSION_3) && defined(__linux__)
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int64_t hb_st_file_encrypt(hb_key_meta_data *file_data, unsigned char **buffer, size_t *buflen)
{
	hb_key_meta_data *filehead;
	size_t data_len;
	int32_t encrypt_len;
	int32_t outlen;
	unsigned char *encrypt_buf = NULL;
	key_serial_t keyid;
	EVP_CIPHER_CTX *evp_ctx;
	int64_t ret;
	// char key[32] = "";
	int64_t retVal = HBST_OK;
	unsigned int digest_len;
	EVP_CIPHER *cipher = NULL;
	const EVP_MD *dgst = NULL;
	EVP_MD_CTX *ctx = NULL;
	const char *algorithm_name = NULL;
	const char *pro_name = "provider=libhsm_provider";
	OSSL_LIB_CTX *libctx = NULL;
	int pad = 1;

	keyid = (key_serial_t)file_data->keyid;
	/* 填充数据结构 */
	// memcpy(key, &keyid, sizeof(key_serial_t));

	if (file_data->cipher >= SUPPORT_CIPHER_NUM || file_data->hash >= SUPPORT_HASH_NUM) {
		ALOGE("bad cipher and hash\n");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	libctx = OSSL_LIB_CTX_new();
	if (libctx == NULL) {
		ALOGE("Failed to create OSSL_LIB_CTX");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (!OSSL_LIB_CTX_load_config(libctx, "/etc/ssl/openssl.cnf")) {
		ALOGE("Failed to load config");
		retVal = HBST_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	data_len = file_data->keydata_len;

	switch(file_data->hash) {
		case 1:
			digest_len = 32;
			break;
		case 2:
			digest_len = 64;
			break;
		default:
			digest_len = 0;
	}

	encrypt_len = (int32_t)sizeof(hb_key_meta_data) + (int32_t)data_len + (int32_t)digest_len + 16;/* head + data + digest */
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	encrypt_buf = malloc((size_t)encrypt_len);
	if (NULL == encrypt_buf) {
		retVal = HBST_ERR_MALLOC;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	filehead = (hb_key_meta_data *)encrypt_buf;
	memcpy(filehead, file_data, sizeof(hb_key_meta_data) + data_len);

	/* 以上buffer 填充了head和data */
	/* 先计算hash值，用作完整性校验 */
	algorithm_name = EVP_MD_name(s_hashlist[file_data->hash]());
	dgst = EVP_MD_fetch(libctx, algorithm_name, pro_name);
	if (NULL == dgst) {
		ALOGE("%s:%d hash fetch failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ctx = EVP_MD_CTX_new();
	if (NULL == ctx) {
		ALOGE("%s:%d hash new ctx failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestInit_ex2(ctx, dgst, NULL);
	if (1 != ret) {
		ALOGE("%s:%d hash init failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestUpdate(ctx, encrypt_buf, sizeof(hb_key_meta_data) + data_len);
	if (1 != ret) {
		ALOGE("%s:%d hash update failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = EVP_DigestFinal_ex(ctx, &filehead->payload[data_len], (unsigned int *)&file_data->digest_len);
	if (1 != ret) {
		ALOGE("%s:%d hash failed! ret = %ld\n", __func__, __LINE__, ret);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
		EVP_MD_free((EVP_MD *)dgst);
		EVP_MD_CTX_free(ctx);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	EVP_MD_free((EVP_MD *)dgst);
	EVP_MD_CTX_free(ctx);

	/* 加密 */
	algorithm_name = EVP_CIPHER_get0_name(s_cipherlist[file_data->cipher]());
	cipher = EVP_CIPHER_fetch(libctx, algorithm_name, pro_name);
	if (NULL == cipher) {
		ALOGE("%s:%d cipher fetch failed!\n", __func__, __LINE__);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	evp_ctx = EVP_CIPHER_CTX_new();
	if (NULL == evp_ctx) {
		ALOGE("%s:%d ctx create failed!\n", __func__, __LINE__);
		EVP_CIPHER_free(cipher);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if ((EVP_EncryptInit_ex2(evp_ctx, cipher, (unsigned char *)&keyid,
		    (const uint8_t *)"1234567890123456", NULL) != 1) ||
		(EVP_CIPHER_CTX_set_padding(evp_ctx, pad) != 1) ||
		(EVP_EncryptUpdate(evp_ctx, encrypt_buf, &encrypt_len, encrypt_buf,
			   (int)sizeof(hb_key_meta_data) + (int)data_len + (int)digest_len) != 1) ||
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(EVP_EncryptFinal_ex(evp_ctx, encrypt_buf + encrypt_len, &outlen) != 1)) {
		ALOGE("%s:%d cipher failed!\n", __func__, __LINE__);
		EVP_CIPHER_CTX_free(evp_ctx);
		EVP_CIPHER_free(cipher);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(encrypt_buf);
		retVal = HBST_ERR_ENCRYPT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	encrypt_len += outlen;

	EVP_CIPHER_CTX_free(evp_ctx);
	EVP_CIPHER_free(cipher);

	*buffer = encrypt_buf;
	*buflen = (size_t)encrypt_len;

err_exit:
	if (NULL != libctx) {
		OSSL_LIB_CTX_free(libctx);
	}
	return retVal;
}
#endif

/* 存储数据类型文件
ret 返回值返回数据长度
*/
/**
 * @NO{S21E05C02I}
 * @brief encrypt data and store data 加密数据并且进行储存
 *
 * @param[in] data_name: data store file name 数据储存使用的名称
 * @param[in] file_data: data information 数据储存的信息与内容
 * @param[out] outbuf: output data 加密后的输出数据
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_read s_file_lock: file lock 读写文件使用的锁
 * @data_read s_backupfile_flag: if store file have backup 标志是否使用备份
 * @data_read s_completeinit_flag: complete init flag 标志是否初始化完成
 *
 * @retval >=0: store data success,return data length or success
 		储存数据成功，返回加密数据长度，或者成功标记
 * @retval <0: store data fail 储存数据失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_file_store(const char *data_name, hb_key_meta_data *file_data, unsigned char **outbuf)
{
	size_t store_len;
	unsigned char *store_buf = NULL;
	char filename_m[FILE_NAME_USABLE_MAX_LEN] = {0};
	char filename_b[FILE_NAME_USABLE_MAX_LEN] = {0};
	int64_t ret;

	if (file_data == NULL || ((data_name == NULL || data_name[0] == '\0') && outbuf == NULL)) {
		ALOGE("%s:%d ERROR PARAM!\n", __func__, __LINE__);
		ret = HBST_STORE_ERR_PARAM;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	if(data_name != NULL) {/* 处理文件路径 */
		if (strlen(data_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
			ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
			ret = HBST_STORE_ERR_PARAM;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_exit;
		}
		/* 获取主备路径 */
		(void)snprintf(filename_m, sizeof(filename_m), "%s", data_name);
		if(s_backupfile_flag == true) {
			ret = hb_st_get_backup_filename(data_name, filename_b);
			if(ret != HBST_OK) {
				ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
				ret = ret + HBST_STORE_ERR_BASE;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err_exit;
			}
		}
	}
	file_data->data_type = 1;/* 数据类型文件 */

	ret = hb_st_file_encrypt(file_data, &store_buf, &store_len);/* 会申请内存 */
	if (ret < 0) {
		ALOGE("%s:%d data encrypt failed! ret = %ld\n", __func__, __LINE__, ret);
		ret = ret + HBST_STORE_ERR_BASE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}
	if (outbuf != NULL) {/* 纯加密操作，返回加密后的数据，加密后的数据里面包含头部信息 */
		*outbuf = store_buf;
		ret = (int64_t)store_len;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_exit;
	}

	ret = hb_st_mainback_store(filename_m, filename_b, file_data, store_buf, (uint32_t)store_len);
err_exit:
	return ret;
}

/* 存储数据类型文件
ret 返回值返回数据长度
*/
/**
 * @NO{S21E05C02I}
 * @brief load data and decrypt data 读取并且解密数据
 *
 * @param[in] data_name: data load file name 需要进行读取的数据名称
 * @param[in] file_data: data information 读取的数据信息与内容
 * @param[out] outbuf: output data 解密后的输出数据，附带hb_key_meta_data的头
 *
 * @compatibility HW: J5/J6
 *
 * @compatibility SW: 1.1.0
 *
 * @data_read s_file_lock: file lock 读写文件使用的锁
 * @data_read s_backupfile_flag: if store file have backup 标志是否使用备份
 * @data_read s_completeinit_flag: complete init flag 标志是否初始化完成
 *
 * @retval HBST_OK: load data success 读取数据成功
 * @retval !=HBST_OK: load data fail 读取数据失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_file_load(const char *data_name, hb_key_meta_data *file_data, unsigned char **outbuf)
{
	unsigned char *load_buf = NULL;
	char filename_m[FILE_NAME_USABLE_MAX_LEN];
	char filename_b[FILE_NAME_USABLE_MAX_LEN];
	int64_t ret;

	if ((file_data == NULL) || (outbuf == NULL)) {
		ALOGE("%s:%d ERROR PARAM!\n", __func__, __LINE__);
		return HBST_LOAD_ERR_PARAM;
	}
	if (data_name != NULL) {
		if (strlen(data_name) > FILE_NAME_USABLE_MAX_LEN - 1u) {
			ALOGE("%s:%d key name too long!\n", __func__, __LINE__);
			return HBST_LOAD_ERR_PARAM;
		}
		/* 获取主备路径 */
		(void)snprintf(filename_m, sizeof(filename_m), "%s", data_name);
		if(s_backupfile_flag == true) {
			ret = hb_st_get_backup_filename(data_name, filename_b);
			if(ret != HBST_OK) {
				ALOGE("%s:%d get backup filename failed! ret = %ld\n", __func__, __LINE__, ret);
				return ret + HBST_LOAD_ERR_BASE;
			}
		}
	}
	file_data->data_type = 1;/* 数据类型文件 */

	if (data_name == NULL || data_name[0] == '\0') {
		ret = hb_st_read_data(NULL, file_data, &load_buf);/* 读外部的buffer，解密数据 */
		if(ret < 0) {
			ALOGE("%s:%d read encrypt file failed! ret = %ld\n", __func__, __LINE__, ret);
			return HBST_LOAD_ERR_BADFILE;/* 读取失败 */
		}
		*outbuf = load_buf;
		return HBST_OK; /* 读取并解密成功，解密后的数据有头信息，无需数据长度 */
	}

	ret = hb_st_mainback_load(filename_m, filename_b, file_data, &load_buf);
	if (ret < 0) {
		return ret;
	}
	*outbuf = load_buf;
	return HBST_OK; /* 读取并解密成功 解密后的数据有头信息，无需数据长度 */
}

/**
 * @NO{S21E05C02I}
 * @brief get keyid by key info 通过密钥信息获取keyid
 *
 * @param[in] key_flag: functionality supported by the key 密钥支持的功能
 * @param[in] key_usage: the purpose of key support 密钥支持的用途
 *
 * @compatibility HW: J6
 *
 * @compatibility SW: 1.1.0
 *
 * @return key_id: key create success key的创建成功，返回keyid, errno: fail key的创建失败
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int64_t hb_st_get_keyid_by_usage(uint32_t key_flag, uint32_t key_usage)
{
	return hb_km_get_keyid_by_usage(key_flag, key_usage);
}
