//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_share_pool_allocator.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "hb_mem_err.h"
#include "mem_pool_allocator.h"
#include "utils/mem_log.h"

#define TAG "[MEM_POOL_ALLOCATOR]"

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create a share memory pool management structure.
 *
 * @param[out] pool: the pool manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_share_pool_create(mem_pool_mgr_t ** pool)
{
	int32_t ret = 0;
	mem_pool_mgr_t *new_pool;

	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	new_pool = (mem_pool_mgr_t *)malloc(sizeof(mem_pool_mgr_t));/* PRQA S 2707,5118 */
	if (new_pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate new pool.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(new_pool, 0x00, sizeof(*new_pool));

	(void)pthread_mutexattr_init(&new_pool->lock_attr);
	(void)pthread_mutexattr_setprotocol(&new_pool->lock_attr, PTHREAD_PRIO_INHERIT);

	if (pthread_mutex_init(&new_pool->lock, &new_pool->lock_attr) != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(ret));
		(void)pthread_mutexattr_destroy(&new_pool->lock_attr);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(new_pool);/* PRQA S 5118 */
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	new_pool->ref_cnt = 0;
	new_pool->terminated = 0;
	*pool = new_pool;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the share memory pool manegement structure.
 *
 * @param[in] pool: the pool manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_osal_share_pool_destroy(mem_pool_mgr_t * pool)
{
	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL poll.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_destroy(&pool->lock);
	(void)pthread_mutexattr_destroy(&pool->lock_attr);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(pool);/* PRQA S 5118 */

	return 0;
}
