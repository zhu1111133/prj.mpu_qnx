/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_pool.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <string.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hb_mem_manager.h"
#include "utils/mem_log.h"
#include "utils/mem_tree_node.h"
#include "hb_mem_allocator.h"
#include "hb_mem_pool.h"

#define TAG "[MEM_POOL]"
#define MAX_MEM_POOL_REF_CNT_FOR_DESTORY 2		/**< max memory pool reference count for destroy.*/

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free common buffer pool
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: file descriptor
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_free_com_buf_with_fd(mem_manager_ctx_t * ctx,
				int32_t fd)
{
	int32_t ret;
	mem_tree_mem_node_t * node;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	hb_mem_common_buf_t com_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	int64_t buf_flags;
	hbmem_tree_root_t *tree_root;
	pthread_mutex_t *alloc_mutex;

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free memory pool com buffer %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
	}
#endif

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	tree_root = &ctx->mem_node_fd_tree;
	node = mem_search_mem_node_with_fd(tree_root, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	type = node->type;
	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = node->buf.com_buf;
		priv_com_handle = node->priv_handle;
		buf_flags = com_buf.flags;

		if (((uint64_t)buf_flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) == 0UL) {
			(void)pthread_mutex_unlock(alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> It's not a pool buffer for fd %d.\n",
				TAG, __FUNCTION__, __LINE__, com_buf.fd);
			return HB_MEM_ERR_INVALID_FD;
		}

		ret = mem_erase_tree_node(tree_root, node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret; // should not be here
		}
	} else {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d for memory pool fd %d.\n",
			TAG, __FUNCTION__, __LINE__, node->type, com_buf.fd);
		return HB_MEM_ERR_INVALID_FD;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free common buffer(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; // should not be here
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free pool manager structure
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] manager: pool manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_free_pool_mgr(mem_manager_ctx_t * ctx, mem_pool_mgr_t *manager)
{
	int32_t ret;
	hb_mem_common_buf_t com_buf = { 0, };

	com_buf = manager->com_buf;

	ret = mem_osal_pool_destroy(manager);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory pool(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	ret = mem_free_com_buf_with_fd(ctx, com_buf.fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free com buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the pool manager ref count
 *
 * @param[in] manager: pool manager structure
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
static inline void mem_pool_inc_ref(mem_pool_mgr_t * manager)
{
	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool manager.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		__sync_fetch_and_add(&manager->ref_cnt, 1);/* PRQA S 3335 */
		MEMLOG(TRACE, "%s <%s:%d> manager->ref_cnt(0x%lx) : %d\n", TAG, __FUNCTION__, __LINE__, &manager->ref_cnt, 
		                manager->ref_cnt);
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the pool manager ref count
 *
 * @param[in] ctx: pool manager structure
 * @param[in] manager: pool manager structure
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
static inline void mem_pool_dec_ref(mem_manager_ctx_t * ctx, mem_pool_mgr_t * manager)
{
	if ((ctx == NULL) || (manager == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid ctx %p or pool manager %p.\n", TAG, __FUNCTION__, __LINE__,
			ctx, manager);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_cnt = __sync_sub_and_fetch(&manager->ref_cnt, 1);/* PRQA S 3335 */
		MEMLOG(TRACE, "%s <%s:%d> manager->ref_cnt(0x%lx) : %d\n", TAG, __FUNCTION__, __LINE__, &manager->ref_cnt, 
		                manager->ref_cnt);
		if (ref_cnt == 0) {
			MEMLOG(TRACE, "%s <%s:%d> Pool reference count is 0. Releasing pool!\n",
				TAG, __FUNCTION__, __LINE__);
			(void)mem_free_pool_mgr(ctx, manager);
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Create a memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] size: memory pool size
 * @param[in] flags: Memory pool buffer flags
 * @param[out] pool: Memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_create_mem_pool_locked(mem_manager_ctx_t * ctx, uint64_t size, int64_t flags,
			hb_mem_pool_t * pool)
{
	int32_t ret;
	hb_mem_common_buf_t buf = { 0, };
	mem_tree_pool_node_t *node = NULL;
	mem_pool_mgr_t *pool_mgr;
	mem_osal_alloc_handle_t handle = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *pool_mutex;

	pool_mutex = &ctx->mem_pool_mutex;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	flags = (uint64_t)flags | (uint64_t)HB_MEM_USAGE_MEM_POOL;
	ret = mem_try_alloc_com_buf_locked(ctx, size, flags, NULL, &buf, &handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = mem_osal_pool_create(buf.phys_addr, (uint64_t)buf.virt_addr, buf.size, &pool_mgr);
	if (ret != 0) {
		(void)mem_free_com_buf_with_fd(ctx, buf.fd);
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	pool_mgr->com_buf = buf;
	pool_mgr->handle = handle;

	ret = mem_create_pool_node(&node, buf.fd, pool_mgr);
	if (ret != 0) {
		(void)mem_osal_pool_destroy(pool_mgr);
		(void)mem_free_com_buf_with_fd(ctx, buf.fd);
		MEMLOG(ERR, "%s <%s:%d> Fail to create pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)pthread_mutex_lock(pool_mutex);
	ret = mem_insert_pool_node(&ctx->pool_node_tree, node);
	if (ret != 0) {
		(void)mem_destroy_pool_node(node);
		(void)mem_osal_pool_destroy(pool_mgr);
		(void)mem_free_com_buf_with_fd(ctx, buf.fd);
		(void)pthread_mutex_unlock(pool_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	mem_pool_inc_ref(pool_mgr);
	pool->size = pool_mgr->mem_size;
	pool->flags = buf.flags;
	pool->fd = buf.fd;
	pool->page_size = (int32_t)MEM_POOL_PAGE_SIZE;
	pool->total_page_cnt = pool_mgr->total_page_cnt;
	pool->avail_page_cnt = pool_mgr->free_page_cnt;
	pool->cur_client_cnt = pool_mgr->client_cnt;
	(void)pthread_mutex_unlock(pool_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Create a memory pool.
 *
 * @param[in] size: memory pool size
					range: (0, ); default: 0
 * @param[in] flags: Memory pool buffer flags @mem_usage_t
 * @param[out] pool: Memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_pool_create(uint64_t size, int64_t flags, hb_mem_pool_t * pool)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_create_mem_pool_locked(ctx, size, flags, pool);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the memory pool.manager structure 
 *
 * @param[in] ctx: the module manager structure
 * @param[in] fd: file descriptor
 * @param[out] out_node: the pool node in rbtree of ctx
 *
 * @retval pool_mgr: succeed
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mem_pool_mgr_t * mem_get_pool_mgr(mem_manager_ctx_t * ctx, int32_t fd,
							mem_tree_pool_node_t ** out_node)
{
	mem_pool_mgr_t *pool_mgr;
	mem_tree_pool_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_pool_mutex);
	node = mem_search_pool_node_with_fd(&ctx->pool_node_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_pool_mutex);
		/* silent log */
		return NULL;
	}
	pool_mgr = node->mgr;
	mem_pool_inc_ref(pool_mgr);
	if (out_node != NULL) {
		*out_node = node;
	}
	(void)pthread_mutex_unlock(&ctx->mem_pool_mutex);

	return pool_mgr;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief erase the pool node in rbtree of ctx
 *
 * @param[in] ctx: the module manager structure 
 * @param[in] node: pool node in rbtree of ctx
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
static int32_t mem_try_erase_pool_node_locked(mem_manager_ctx_t * ctx,
				mem_tree_pool_node_t * node)
{
	int32_t ret = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_pool_mutex);
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free pool node fd %d.\n",
			TAG, __FUNCTION__, __LINE__, node->fd);
	}
#endif

	ret = mem_erase_pool_node(&ctx->pool_node_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; //should not be here
	}

	ret = mem_destroy_pool_node(node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; //should not be here
	}
	(void)pthread_mutex_unlock(&ctx->mem_pool_mutex);

	return ret;
}

static int32_t mem_try_erase_pool_node_nolock(mem_manager_ctx_t * ctx,
				mem_tree_pool_node_t * node)
{
	int32_t ret = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free pool node fd %d.\n",
			TAG, __FUNCTION__, __LINE__, node->fd);
	}
#endif

	ret = mem_erase_pool_node(&ctx->pool_node_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; //should not be here
	}

	ret = mem_destroy_pool_node(node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy pool node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; //should not be here
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destory the pool node in rbtree of ctx
 *
 * @param[in] ctx: the module manager structure 
 * @param[in] node: pool node in rbtree of ctx
 * @param[in] force: whether force
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_BUSY": Memory pool is busy
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_destroy_pool_internal(mem_manager_ctx_t * ctx,
					mem_tree_pool_node_t * node, int32_t force)
{
	int32_t ret = 0, destroyed = 0;
	mem_pool_mgr_t * pool_mgr = NULL;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	pool_mgr = node->mgr;

	(void)pthread_mutex_lock(&pool_mgr->lock);
	if (pool_mgr->terminated != 0) {
		MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
		ret = HB_MEM_ERR_POOL_DESTROYED;
	} else {
		if ((force != 0) || (pool_mgr->ref_cnt <= MAX_MEM_POOL_REF_CNT_FOR_DESTORY)) {
			pool_mgr->terminated = 1;
			destroyed = 1;
		} else {
			//silent log
			MEMLOG(WARN, "%s <%s:%d> Pool buffers are not freed(ref_cnt=%d).\n",
				TAG, __FUNCTION__, __LINE__, pool_mgr->ref_cnt);
			ret = HB_MEM_ERR_POOL_BUSY;
		}
	}
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	if (destroyed == 1) {
		if (force != 0) {
			//for module close
			ret = mem_try_erase_pool_node_nolock(ctx, node);
		} else {
			//for pool destory
			ret = mem_try_erase_pool_node_locked(ctx, node);
		}

		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase pool node(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
			return ret;
		}
		mem_pool_dec_ref(ctx, pool_mgr);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy a memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: the fd of memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_BUSY": The memory pool cannot be destroyed. There are unreleased memory chips in the memory pool
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_try_destroy_pool_locked(mem_manager_ctx_t * ctx, int32_t fd)
{
	int32_t ret = 0;
	mem_pool_mgr_t * pool_mgr;
	mem_tree_pool_node_t *node = NULL;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}
	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	pool_mgr = mem_get_pool_mgr(ctx, fd, &node);
	if (pool_mgr != NULL) {
		ret = mem_destroy_pool_internal(ctx, node, 0);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
		mem_pool_dec_ref(ctx, pool_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Memory pool has been destroyed.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_POOL_NOT_FOUND;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief destroy a memory pool.
 *
 * @param[in] fd: the fd of memory pool
				  range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_BUSY": The memory pool cannot be destroyed. There are unreleased memory chips in the memory pool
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_pool_destroy(int32_t fd)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_destroy_pool_locked(ctx, fd);

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc a memory buffer from memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] manager: the memory pool management structure
 * @param[in] size: the buffer size
 * @param[out] out_buf: common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_allocate_pool_buf_locked(mem_manager_ctx_t * ctx, mem_pool_mgr_t * manager,
				uint64_t size, hb_mem_common_buf_t * out_buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *vaddr_node = NULL;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t in_buf = { 0, };
	hb_mem_common_buf_t return_buf = { 0, };
	uint64_t phys_addr;
	mem_pool_mgr_t * pool_mgr = manager;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *pool_mgr_lock;
	pthread_mutex_t *alloc_mutex;

	pool_mgr_lock = &pool_mgr->lock;
	(void)pthread_mutex_lock(pool_mgr_lock);
	if (pool_mgr->terminated != 0) {
		(void)pthread_mutex_unlock(pool_mgr_lock);
		MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
		return HB_MEM_ERR_POOL_DESTROYED;
	}
	ret = mem_osal_pool_alloc(pool_mgr, size, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(pool_mgr_lock);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate pool memory(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	in_buf.fd = pool_mgr->com_buf.fd;
	in_buf.share_id = pool_mgr->com_buf.share_id;
	in_buf.phys_addr = phys_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	in_buf.virt_addr = (uint8_t *)(phys_addr - pool_mgr->base_paddr + pool_mgr->base_vaddr);
	in_buf.size = size;
	in_buf.flags = pool_mgr->com_buf.flags;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	in_buf.offset = (uint64_t)((uint64_t)in_buf.virt_addr - (uint64_t)pool_mgr->com_buf.virt_addr);

	ret = mem_osal_import_com_buf_with_pool(ctx->mem_alloc_fd, &in_buf, &pool_mgr->handle,
			&return_buf, &priv_handle);
	if (ret != 0) {
		(void)mem_osal_pool_free(pool_mgr, phys_addr);
		(void)pthread_mutex_unlock(pool_mgr_lock);
		MEMLOG(ERR, "%s <%s:%d> Fail to import pool memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return ret;
	}
	(void)pthread_mutex_unlock(pool_mgr_lock);

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_com_buf_vaddr_tree(ctx, &return_buf, priv_handle, &vaddr_node);
	if (ret != 0) {
		(void)pthread_mutex_lock(pool_mgr_lock);
		(void)mem_osal_pool_free(pool_mgr, phys_addr);
		(void)pthread_mutex_unlock(pool_mgr_lock);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)memcpy(out_buf, &return_buf,sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(alloc_mutex);

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Success to import common buffer"
			"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx, "
			"offset=0x%llx).\n",
			TAG, __FUNCTION__, __LINE__,
			return_buf.virt_addr, return_buf.phys_addr, return_buf.fd,
			return_buf.share_id, return_buf.size, return_buf.flags,
			return_buf.offset);
	}
#endif
	mem_pool_inc_ref(pool_mgr);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc a memory buffer from memory pool.
 *
 * @param[in] fd: the fd of memory pool
				  range: [0, ); default: 0
 * @param[in] size: the buffer size
					range: (0, ); default: 0
 * @param[out] buf: common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_pool_alloc_buf(int32_t fd, uint64_t size, hb_mem_common_buf_t * buf)
{
	int32_t ret;
	mem_pool_mgr_t * pool_mgr;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	pool_mgr = mem_get_pool_mgr(ctx, fd, NULL);
	if (pool_mgr != NULL) {
		ret = mem_try_allocate_pool_buf_locked(ctx, pool_mgr, size, buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to allocate pool buffer(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
		mem_pool_dec_ref(ctx, pool_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Memory pool has been destroyed.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_POOL_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get and free the memory buffer to memory pool by vaddr
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address
 * @param[out] com_buf: the common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_get_and_free_com_buf_with_vaddr(mem_manager_ctx_t * ctx,
				uint64_t vaddr, hb_mem_common_buf_t *com_buf)
{
	int32_t ret;
	mem_tree_mem_node_t * node;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	type = node->type;
	if (type == HB_MEM_BUF_TYPE_COMMON) {
		*com_buf = node->buf.com_buf;
		priv_com_handle = node->priv_handle;

		if (((uint64_t)com_buf->flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) == 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> It's not a pool buffer for vaddr 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__, vaddr);
			return HB_MEM_ERR_INVALID_VADDR;
		}

		ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase vaddr memory node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret; // should not be here
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d for pool buffer vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, node->type, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, com_buf, &priv_com_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free common buffer(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret; // should not be here
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory buffer to memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_try_free_pool_buf_locked(mem_manager_ctx_t * ctx,
				uint64_t vaddr)
{
	int32_t ret;
	hb_mem_common_buf_t com_buf;
	mem_pool_mgr_t * pool_mgr;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_get_and_free_com_buf_with_vaddr(ctx, vaddr, &com_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free com buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	pool_mgr = mem_get_pool_mgr(ctx, com_buf.fd, NULL);
	if (pool_mgr != NULL) {
		(void)pthread_mutex_lock(&pool_mgr->lock);
		if (pool_mgr->terminated != 0) {
			MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
				TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
			ret = HB_MEM_ERR_POOL_DESTROYED;
		} else {
			ret = mem_osal_pool_free(pool_mgr, com_buf.phys_addr);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to free pool memory(%s).\n",
					TAG, __FUNCTION__, __LINE__, strerror(ret));
			}
		}
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		mem_pool_dec_ref(ctx, pool_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Memory pool has been destroyed.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_POOL_NOT_FOUND;
	}
	if (ret == 0) {
		mem_pool_dec_ref(ctx, pool_mgr);
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief free the memory buffer to memory pool.
 *
 * @param[in] virt_addr: Virtual address
						range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_pool_free_buf(uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_free_pool_buf_locked(ctx, virt_addr);

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get real-time information of memory pool
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] manager: memory pool manager
 * @param[out] pool: memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_pool_buf_locked(mem_manager_ctx_t * ctx, mem_pool_mgr_t * manager,
				hb_mem_pool_t * pool)
{
	mem_pool_mgr_t *pool_mgr = manager;

	(void)pthread_mutex_lock(&pool_mgr->lock);
	if (pool_mgr->terminated != 0) {
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
		return HB_MEM_ERR_POOL_DESTROYED;
	}
	pool->size = pool_mgr->mem_size;
	pool->flags = pool_mgr->com_buf.flags;
	pool->fd = pool_mgr->com_buf.fd;
	pool->page_size = (int32_t)MEM_POOL_PAGE_SIZE;
	pool->total_page_cnt = pool_mgr->total_page_cnt;
	pool->avail_page_cnt = pool_mgr->free_page_cnt;
	pool->cur_client_cnt = pool_mgr->client_cnt;
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	return 0;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get real-time information of memory pool
 *
 * @param[in] fd: the fd of memory pool
				  range: [0, ); default: 0
 * @param[out] pool: memory pool
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUND": Can not find the memory pool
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_pool_get_info(int32_t fd, hb_mem_pool_t * pool)
{
	int32_t ret = 0;
	mem_pool_mgr_t * pool_mgr;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (pool == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	pool_mgr = mem_get_pool_mgr(ctx, fd, NULL);
	if (pool_mgr != NULL) {
		ret = mem_try_get_pool_buf_locked(ctx, pool_mgr, pool);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to get pool info(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Memory pool has been destroyed.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_POOL_NOT_FOUND;
	}

	if (pool_mgr != NULL) {
		mem_pool_dec_ref(ctx, pool_mgr);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the pool rbtree in ctx
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mem_free_mem_pool_tree(mem_manager_ctx_t * ctx)
{
	int32_t ret = 0, count = 0;
	struct hbmem_rb_node *rb_nd;
	mem_tree_pool_node_t *node = NULL;
	mem_pool_mgr_t * pool_mgr;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free pool node tree.\n",
			TAG, __FUNCTION__, __LINE__);
	}
#endif

	// here we won't try to destroy the pool buffers which are added into the mem_node_vaddr_tree
	// during pool alocation, because they will be destoryed in the hb_mem_free_mem_node_tree
	// and mem_free_pool_mgr
	(void)pthread_mutex_lock(&ctx->mem_pool_mutex);
	while ((rb_nd = hbmem_rb_first(&ctx->pool_node_tree)) != NULL) {
		count++;

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		node = container_of(rb_nd, mem_tree_pool_node_t, node);/* PRQA S 2810,0311,3305 */
		pool_mgr = node->mgr;
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free pool manager(fd=%d).\n",
				TAG, __FUNCTION__, __LINE__,
				(pool_mgr != NULL) ? pool_mgr->com_buf.fd : 0);
		}
#endif
		ret = mem_destroy_pool_internal(ctx, node, 1);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to destroy pool manager(fd=%d).\n",
				TAG, __FUNCTION__, __LINE__, (pool_mgr != NULL) ? pool_mgr->com_buf.fd : 0);
		}
	}
	(void)pthread_mutex_unlock(&ctx->mem_pool_mutex);
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		if (count != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Free pool tree member %d.\n",
				TAG, __FUNCTION__, __LINE__, count);
		}
	}
#endif

	return 0;
}

