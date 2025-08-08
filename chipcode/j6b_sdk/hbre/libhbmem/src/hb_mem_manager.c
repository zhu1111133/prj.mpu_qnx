/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_manager.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include "hb_mem_err.h"
#include "hb_mem_manager.h"
#include "utils/mem_log.h"
#include "hb_mem_pool.h"
#include "hb_mem_queue.h"
#include "hb_mem_allocator.h"
#include "mem_allocator/mem_allocator_osal.h"

#define TAG "[MEM_MANAGER]"

/**
 * Purpose: Context structure, contains reference count etc
 * Value: NA
 * Range: NA
 * Attention: NA
 */
static mem_manager_ctx_t *g_mem_mgr_ctx = NULL;	/**< Context structure, contains reference count etc*/

/**
 * Purpose: protect @g_mem_mgr_ctx from simultaneous access
 * Value: initialize as PTHREAD_MUTEX_INITIALIZER
 * Range: NA
 * Attention: NA
 */
static pthread_mutex_t g_mem_mgr_mutex = PTHREAD_MUTEX_INITIALIZER; /* PRQA S 3004 */

static int32_t hb_mem_check_version(void)
{
	int32_t ret = 0;
	uint32_t major, minor;
	mem_manager_ctx_t * ctx;

	major = USER_API_VERSION_MAJOR;
	minor = USER_API_VERSION_MINOR;

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_osal_check_version(ctx->mem_alloc_fd, major, minor);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> check version failed (ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief release the module manager struct when the ref count equal zero
 *
 * @param[in] ctx: module manager struct
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_manager_release_ctx(mem_manager_ctx_t * ctx)
{
	int32_t ret = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager ctx.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	(void)pthread_mutex_destroy(&ctx->mem_share_pool_mutex);
	(void)pthread_mutex_destroy(&ctx->mem_pool_mutex);
	(void)pthread_mutex_destroy(&ctx->mem_alloc_mutex);
	(void)pthread_mutex_destroy(&ctx->mem_queue_mutex);
	(void)pthread_mutex_destroy(&ctx->mem_share_mutex);
	(void)pthread_mutexattr_destroy(&ctx->lock_attr);

	ret = mem_osal_allocator_close(ctx->mem_alloc_fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to close memory allocator(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
	}
	(void)memset(ctx, 0x00, sizeof(*ctx));
	ctx->mem_alloc_fd = -1;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(ctx);/* PRQA S 5118 */
	g_mem_mgr_ctx = NULL;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the module ref count
 *
 * @param[in] ctx: module manager struct
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void mem_manager_inc_ref(mem_manager_ctx_t * ctx)
{
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager ctx.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		__sync_fetch_and_add(&ctx->ref_cnt, 1);/* PRQA S 3335 */
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the module ref count
 *
 * @param[in] ctx: module manager struct
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void mem_manager_dec_ref(mem_manager_ctx_t * ctx)
{
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager ctx.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_cnt = __sync_sub_and_fetch(&ctx->ref_cnt, 1);/* PRQA S 3335 */
		if (ref_cnt == 0) {
			MEMLOG(TRACE, "%s <%s:%d> Manager reference count is 0. Releasing manager!\n",
				TAG, __FUNCTION__, __LINE__);
			(void)mem_manager_release_ctx(ctx);
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the module manager struct
 *
 * @retval ctx: the module manager structure
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
mem_manager_ctx_t * mem_manager_get_ctx(void)
{
	mem_manager_ctx_t * ctx;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_mem_mgr_ctx != NULL) {
		mem_manager_inc_ref(g_mem_mgr_ctx);
	}
	ctx = g_mem_mgr_ctx;
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ctx;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int hb_mem_get_ion_fd(void)
{
	return mem_manager_get_ctx()->mem_alloc_fd;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the memory module version.
 *
 * @param[out] major: major version number
 * @param[out] minor: minor version number
 * @param[out] patch_version: patch version number
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mem_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch_version)
{
	int32_t ret = 0;

	if ((major == NULL) || (minor == NULL) || (patch_version == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ptr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	*major = USER_API_VERSION_MAJOR;
	*minor = USER_API_VERSION_MINOR;
	*patch_version = USER_API_VERSION_PATCH;

	return ret;
}

#if 0
static void hb_mem_setlimit(void)
{
	struct rlimit64 rlp64;

	rlp64.rlim_cur = 20000;
	rlp64.rlim_max = 20000;
	setrlimit64(RLIMIT_NOFILE, &rlp64);
	memset(&rlp64, 0, sizeof(struct rlimit64));
	getrlimit64(RLIMIT_NOFILE, &rlp64);
	MEMLOG(TRACE, "%s <%s:%d> rlimit64: set number of files that can be open at once to %ld:%ld.\n",
			TAG, __FUNCTION__, __LINE__, rlp64.rlim_cur, rlp64.rlim_max);
}
#endif

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Open the memory module.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_OPEN_FAIL": Unable to open memory module
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hb_mem_module_open(void)
{
	mem_manager_ctx_t *ctx;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	int32_t ret = 0;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if (g_mem_mgr_ctx != NULL) {
		g_mem_mgr_ctx->open_cnt++;
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		MEMLOG(WARN, "%s <%s:%d> Memory module has been opened.\n",
			TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ctx = (mem_manager_ctx_t *) malloc(sizeof(*ctx));/* PRQA S 5118,2707 */
	if (ctx == NULL) {
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate ctx.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(ctx, 0x00, sizeof(*ctx));

	ctx->mem_alloc_fd = mem_osal_allocator_open();
	if (ctx->mem_alloc_fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to open memory allocator(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ctx->mem_alloc_fd , mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(ctx);/* PRQA S 5118 */
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		return HB_MEM_ERR_MODULE_OPEN_FAIL;
	}

	(void)pthread_mutexattr_init(&ctx->lock_attr);
	(void)pthread_mutexattr_setprotocol(&ctx->lock_attr, PTHREAD_PRIO_INHERIT);
	(void)pthread_mutex_init(&ctx->mem_alloc_mutex, &ctx->lock_attr);
	(void)pthread_mutex_init(&ctx->mem_queue_mutex, &ctx->lock_attr);
	(void)pthread_mutex_init(&ctx->mem_share_mutex, &ctx->lock_attr);
	(void)pthread_mutex_init(&ctx->mem_pool_mutex, &ctx->lock_attr);
	(void)pthread_mutex_init(&ctx->mem_share_pool_mutex, &ctx->lock_attr);

	ctx->open_cnt = 1;
	ctx->debug = 0;
	mem_manager_inc_ref(ctx);
	g_mem_mgr_ctx = ctx;
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	ret = hb_mem_check_version();
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> check version failed(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ctx->mem_alloc_fd , mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		mem_manager_dec_ref(ctx);
		return ret;
	}
	return 0;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Close memory module.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mem_module_close(void)
{
	int32_t ret = 0;
	mem_manager_ctx_t *ctx = g_mem_mgr_ctx;

	(void)pthread_mutex_lock(&g_mem_mgr_mutex);
	if ((ctx == NULL) || (ctx->open_cnt <= 0)) {
		(void)pthread_mutex_unlock(&g_mem_mgr_mutex);
		MEMLOG(ERR, "%s <%s:%d> Memory module has been closed.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ctx->open_cnt--;
	if (ctx->open_cnt == 0) {
		// we should release all the allocator/queue/share
		// 0. check the share pool
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Reclaim memory share pools.\n",
				TAG, __FUNCTION__, __LINE__);
		}
#endif
		(void)hb_mem_free_mem_share_pool_tree(ctx);

		// 1. check the allocator
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Reclaim memory nodes.\n",
				TAG, __FUNCTION__, __LINE__);
		}
#endif
		(void)hb_mem_free_mem_node_tree(ctx);

		// 2. check the sharer

		// 3. check the queue
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Reclaim memory queues.\n",
				TAG, __FUNCTION__, __LINE__);
		}
#endif
		(void)hb_mem_free_mem_queue_tree(ctx);

		// 4. check the pool
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Reclaim memory pools.\n",
				TAG, __FUNCTION__, __LINE__);
		}
#endif
		(void)hb_mem_free_mem_pool_tree(ctx);

		mem_manager_dec_ref(ctx);

		g_mem_mgr_ctx = NULL;
	}
	(void)pthread_mutex_unlock(&g_mem_mgr_mutex);

	return ret;
}