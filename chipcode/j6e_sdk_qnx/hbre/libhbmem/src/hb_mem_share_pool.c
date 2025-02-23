/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_share_pool.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <string.h>
#include <pthread.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hb_mem_manager.h"
#include "utils/mem_log.h"
#include "utils/mem_tree_node.h"
#include "hb_mem_allocator.h"
#include "hb_mem_pool.h"

#define TAG "[MEM_POOL]"
#define MAX_MEM_POOL_REF_CNT_FOR_DESTORY 2	/**< max share memory pool reference count for destroy.*/

static int32_t monitor_thread_ref_cnt = 0;	/**< monitor thread reference count.*/
static pthread_t monitor_thread;	/**< monitor thread.*/
static pthread_mutex_t mem_share_pool_thread_mutex = PTHREAD_MUTEX_INITIALIZER;	/**< memory share pool thread mutex lock.*/

static int32_t share_pool_free_mem_node_tree(mem_manager_ctx_t * ctx, mem_pool_mgr_t *pool_mgr);
static void *share_pool_monitor_thread(void *arg);

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the share memory pool management reference count.
 *
 * @param[in] manager: the share memory pool management structure.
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
static inline void mem_share_pool_inc_ref(mem_pool_mgr_t * manager)
{
	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL pool manager.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		__sync_fetch_and_add(&manager->ref_cnt, 1);/* PRQA S 3335 */
		MEMLOG(TRACE, "%s <%s:%d> manager->ref_cnt(0x%lx) : %d\n", TAG, __FUNCTION__, __LINE__, &manager->ref_cnt, 
		                manager->ref_cnt);
	}
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free common buffer form share memory pool
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] node: the buffer node in rbtree.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t share_pool_free_com_buf(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret;
	mem_tree_mem_node_t *fd_node, * vaddr_node, *mmap_node;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t com_buf;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	priv_handle = node->priv_handle;
	com_buf = node->buf.com_buf;

	// we need to free vaddr node first
	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)com_buf.virt_addr);
	if (vaddr_node == NULL) {
		MEMLOG(WARN, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			TAG, __FUNCTION__, __LINE__, (uint64_t)com_buf.virt_addr);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, vaddr_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase vaddr memory node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	// some com buffer doesn't have fd tree node, such as hb_mem_import_com_buf_with_paddr
	fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, com_buf.fd);
	if (fd_node == NULL) {
		MEMLOG(WARN, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, com_buf.fd);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_fd_tree, fd_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	mmap_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, com_buf.fd);
	if (mmap_node == NULL) {
		MEMLOG(WARN, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, com_buf.fd);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_mmap_tree, mmap_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free common buffer(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief insert the common buffer to share memory pool vaddr rbtree
 *
 * @param[in] pool_mgr: the share memory pool management structure.
 * @param[in] buf: the common buffer structure.
 * @param[in] priv_handle: the user space asal alloc handle.
 * @param[out] node: the buffer node in rbtree.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t pool_insert_com_buf_vaddr_tree(mem_pool_mgr_t *pool_mgr,
				hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle,
				mem_tree_mem_node_t **node)
{
	int32_t ret;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = mem_create_com_mem_vaddr_node(node, (uint64_t)buf->virt_addr, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(*node)->priv_handle = priv_handle;
	ret = mem_insert_mem_vaddr_node(&pool_mgr->share_pool_buf_node_free, *node);
	if (ret != 0) {
		(void)mem_destroy_mem_node(*node);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the share memory pool managment.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] pool_mgr: the share memory pool management structure.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_free_share_pool_mgr(mem_manager_ctx_t * ctx, mem_pool_mgr_t *pool_mgr)
{
	int32_t ret;

	ret = share_pool_free_mem_node_tree(ctx, pool_mgr);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free memory node(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	ret = mem_osal_share_pool_destroy(pool_mgr);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory pool(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief try to create share memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] num: the buffer number in share memory pool.
 * @param[in] size: the buffer size.
 * @param[in] flags: the alloc flags @mem_usage_t
 * @param[out] pool: the share memory pool structure.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_create_mem_pool_share_locked(mem_manager_ctx_t * ctx,
	uint32_t num, uint64_t size, int64_t flags, hb_mem_share_pool_t * pool)
{
	int32_t ret;
	uint32_t i;
	hb_mem_common_buf_t buf = { 0, };
	mem_tree_pool_node_t *node = NULL;
	mem_tree_mem_node_t *vaddr_node = NULL;
	mem_pool_mgr_t *pool_mgr;
	mem_osal_alloc_handle_t handle = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	if (num == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf num %d.\n",
			TAG, __FUNCTION__, __LINE__, num);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_share_pool_create(&pool_mgr);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> %dFail to create memory pool(%s).\n",
			TAG, __FUNCTION__, __LINE__, ret,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	flags = (uint64_t)flags & (~(uint64_t)HB_MEM_USAGE_MEM_POOL);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	flags = (uint64_t)flags | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL;
	for (i = 0; i < num; i++) {
		ret = mem_try_alloc_com_buf_locked(
			ctx, size, flags, NULL, &buf, &handle);
		if (ret != 0) {
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
			return ret;
		}

		ret = mem_osal_share_pool_register(
			ctx->mem_alloc_fd, buf.share_id, buf.fd);
		if (ret != 0) {
			(void)mem_try_free_buf_locked(ctx, buf.fd);
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to register share pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
			return ret;
		}

		ret = pool_insert_com_buf_vaddr_tree(pool_mgr, &buf, handle, &vaddr_node);
		if (ret != 0) {
			(void)mem_osal_share_pool_unregister(ctx->mem_alloc_fd, buf.share_id, buf.fd);
			(void)mem_try_free_buf_locked(ctx, buf.fd);
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node to pool(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}

		ret = mem_create_pool_node(&node, buf.fd, pool_mgr);
		if (ret != 0) {
			(void)mem_erase_tree_node(&pool_mgr->share_pool_buf_node_free, vaddr_node);
			(void)mem_osal_share_pool_unregister(ctx->mem_alloc_fd, buf.share_id, buf.fd);
			(void)mem_try_free_buf_locked(ctx, buf.fd);
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to create pool node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}

		(void)pthread_mutex_lock(&ctx->mem_share_pool_mutex);
		ret = mem_insert_pool_node(&ctx->share_pool_node_tree, node);
		if (ret != 0) {
			(void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);
			(void)mem_destroy_pool_node(node);
			(void)mem_erase_tree_node(&pool_mgr->share_pool_buf_node_free, vaddr_node);
			(void)mem_osal_share_pool_unregister(ctx->mem_alloc_fd, buf.share_id, buf.fd);
			(void)mem_try_free_buf_locked(ctx, buf.fd);
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to insert pool node(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
		(void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);
	}

	pool_mgr->mem_size = size;
	pool_mgr->com_buf = buf;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool_mgr->share_pool_total_buf_cnt = num;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool_mgr->share_pool_free_buf_cnt = num;

	mem_share_pool_inc_ref(pool_mgr);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool->flags = (uint64_t)buf.flags & (~(uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL);
	pool->fd = buf.fd;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool->total_buf_cnt = num;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool->avail_buf_cnt = num;
	pool->size = size;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create the share memory pool monitor thread.
 *
 * @retval "=0": succeed
 * @retval "=-1": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t create_monitor_thread(void)
{
	int32_t ret = 0, ref_cnt = 0;

	(void)pthread_mutex_lock(&mem_share_pool_thread_mutex);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ref_cnt = __sync_fetch_and_add(&monitor_thread_ref_cnt, 1);
	if (ref_cnt == 0) {
		if ((ret = pthread_create(&monitor_thread, NULL,
				share_pool_monitor_thread, NULL)) != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to create monitor thread.\n",
				TAG, __FUNCTION__, __LINE__);
			ret = -1;
		}
	} else {
        MEMLOG(TRACE, "%s <%s:%d> >>>>>>monitor_thread_ref_cnt is %d, no need to create monitor_thread.\n",
				TAG, __FUNCTION__, __LINE__, monitor_thread_ref_cnt);
	}
	(void)pthread_mutex_unlock(&mem_share_pool_thread_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief create share memory pool.
 *
 * @param[in] num: the buffer number of the share memory pool.
				   range: (0, ); default: 0
 * @param[in] size: the buffer size.
				   range: (0, ); default: 0
 * @param[in] flags: the alloc flags @mem_usage_t
 * @param[out] pool: the share memory pool structure.@hb_mem_share_pool_t
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_share_pool_create(uint32_t num, uint64_t size, int64_t flags, hb_mem_share_pool_t * pool)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	MEMLOG(ERR, "%s <%s:%d> pac not supports share pool now.\n",
			TAG, __FUNCTION__, __LINE__);
	return HB_MEM_ERR_INVALID_PARAMS;
#endif

	if ((num == 0U) || (size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size %lld or buf num %d.\n",
			TAG, __FUNCTION__, __LINE__, size, num);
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

	ret = mem_try_create_mem_pool_share_locked(ctx, num, size, flags, pool);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	} else {
		ret = create_monitor_thread();
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to create memory pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
			ret = HB_MEM_ERR_INSUFFICIENT_MEM;
		}
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the share memory pool management structure.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: the file descriptor.
 * @param[out] out_node: the share memory pool structure node in rbtree.
 * @param[in] update_ref: the updata reference.
 *
 * @retval "mem_pool_mgr_t": share memory pool management structure
 * @retval "=NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mem_pool_mgr_t * mem_get_share_pool_mgr(mem_manager_ctx_t * ctx, int32_t fd,
	mem_tree_pool_node_t ** out_node, int32_t update_ref)
{
	mem_pool_mgr_t *pool_mgr;
	mem_tree_pool_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_share_pool_mutex);
	node = mem_search_pool_node_with_fd(&ctx->share_pool_node_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);
		if (out_node != NULL) {
			*out_node = NULL;
		}
		/* silent log */
		return NULL;
	}
	pool_mgr = node->mgr;
	if (update_ref != 0) {
		mem_share_pool_inc_ref(pool_mgr);
	}
	if (out_node != NULL) {
		*out_node = node;
	}
	(void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);

	return pool_mgr;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief erase the share memory pool management node from rbtree.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] node: the share memory pool structure node in rbtree.
 *
 * @retval "=0": success
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_erase_share_pool_node_locked(mem_manager_ctx_t * ctx,
				mem_tree_pool_node_t * node)
{
	int32_t ret = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_share_pool_mutex);
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free pool node fd %d.\n",
			TAG, __FUNCTION__, __LINE__, node->fd);
	}
#endif

	ret = mem_erase_pool_node(&ctx->share_pool_node_tree, node);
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
	(void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);

	return ret;
}

static int32_t share_pool_free_mem_nolock(mem_manager_ctx_t * ctx, struct hbmem_rb_node *rb_nd,
						mem_tree_mem_node_t **node)
{
	int32_t ret = 0;
	mem_tree_pool_node_t * tnode = NULL;
	mem_tree_mem_node_t *tmp_node = NULL;
	mem_pool_mgr_t *tmp_pool_mgr;

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	tmp_node = container_of(rb_nd, mem_tree_mem_node_t, node);/* PRQA S 2810,0311,3305 */
	if (tmp_node->type == HB_MEM_BUF_TYPE_COMMON) {
		tmp_pool_mgr = mem_get_share_pool_mgr(ctx, tmp_node->buf.com_buf.fd, &tnode, 0);
		if (tmp_pool_mgr != NULL) {
			ret = mem_try_erase_share_pool_node_locked(ctx, tnode);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to erase pool node(ret=%d).\n",
					TAG, __FUNCTION__, __LINE__, ret);
			}
		}

		ret = mem_osal_share_pool_unregister(ctx->mem_alloc_fd,
					tmp_node->buf.com_buf.share_id, tmp_node->buf.com_buf.fd);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to unregister share pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		ret = share_pool_free_com_buf(ctx, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free com buffer(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d. Ignore it.\n",
			TAG, __FUNCTION__, __LINE__, tmp_node->type);
	}
	*node = tmp_node;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the share memory pool buffer node (include free and used).
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] pool_mgr: the share memory pool structure
 *
 * @retval "=0": success
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t share_pool_free_mem_node_tree(mem_manager_ctx_t * ctx, mem_pool_mgr_t *pool_mgr)
{
	int32_t ret = 0, count = 0;
	struct hbmem_rb_node *rb_nd;
	mem_tree_mem_node_t *node = NULL;

	if (pool_mgr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	(void)pthread_mutex_lock(&pool_mgr->lock);
	// here we use vaddr tree, because some buf doesn't have fd tree
	// Also we should release pool buffer first, and then release the pool itself
	while ((rb_nd = hbmem_rb_first(&pool_mgr->share_pool_buf_node_free)) != NULL) {
		count++;
		ret = share_pool_free_mem_nolock(ctx, rb_nd, &node);
		if (ret != 0) {
			// here should not happen
			MEMLOG(ERR, "%s <%s:%d> Fail to free vaddr 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__, node->vaddr);
		}
		(void)mem_erase_tree_node(&pool_mgr->share_pool_buf_node_free, node);
	}

	while ((rb_nd = hbmem_rb_first(&pool_mgr->share_pool_buf_node_used)) != NULL) {
		count++;
		ret = share_pool_free_mem_nolock(ctx, rb_nd, &node);
		if (ret != 0) {
			// here should not happen
			MEMLOG(ERR, "%s <%s:%d> Fail to free vaddr 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__, node->vaddr);
		}
		(void)mem_erase_tree_node(&pool_mgr->share_pool_buf_node_used, node);
	}

	(void)pthread_mutex_unlock(&pool_mgr->lock);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the share memory pool monitor thread.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 *
 * @retval "=0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t destroy_monitor_thread(mem_manager_ctx_t * ctx)
{
	int32_t ref_cnt = 0;

	(void)pthread_mutex_lock(&mem_share_pool_thread_mutex);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ref_cnt = __sync_sub_and_fetch(&monitor_thread_ref_cnt, 1);
	if (ref_cnt == 0) {
		(void)mem_osal_monitor_internal(ctx->mem_alloc_fd, -1, -1);
		(void)pthread_join(monitor_thread, NULL);
		MEMLOG(INFO, "%s <%s:%d> monitor thread quit.\n",
				TAG, __FUNCTION__, __LINE__);
	}
	(void)pthread_mutex_unlock(&mem_share_pool_thread_mutex);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the share memory pool management reference count.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] pool_mgr: the share memory pool management structure.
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
static inline void mem_share_pool_dec_ref(mem_manager_ctx_t * ctx, mem_pool_mgr_t * pool_mgr)
{
	if ((ctx == NULL) || (pool_mgr == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid ctx %p or pool manager %p.\n", TAG, __FUNCTION__, __LINE__,
			ctx, pool_mgr);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_cnt = __sync_sub_and_fetch(&pool_mgr->ref_cnt, 1);/* PRQA S 3335 */
		MEMLOG(TRACE, "%s <%s:%d> pool_mgr->ref_cnt(0x%lx) : %d\n", TAG, __FUNCTION__, __LINE__, &pool_mgr->ref_cnt, 
		                pool_mgr->ref_cnt);
		if (ref_cnt == 0 && pthread_self() != monitor_thread) {
			MEMLOG(TRACE, "%s <%s:%d> Pool reference count is 0. Releasing pool!\n",
				TAG, __FUNCTION__, __LINE__);
			(void)destroy_monitor_thread(ctx);
			(void)mem_free_share_pool_mgr(ctx, pool_mgr);
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destory the share memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] node: the share memory pool management structure node in rbtree.
 * @param[in] force: whether destory the share memory pool force.
 *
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
static int32_t mem_destroy_share_pool_internal(mem_manager_ctx_t * ctx,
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
		if ((force != 0) || ((pool_mgr->ref_cnt <= MAX_MEM_POOL_REF_CNT_FOR_DESTORY)
			&& (pool_mgr->share_pool_free_buf_cnt == pool_mgr->share_pool_total_buf_cnt))) {
			pool_mgr->terminated = 1;
			destroyed = 1;
		} else {
			// silent log
			MEMLOG(WARN, "%s <%s:%d> Pool buffers are not freed(ref_cnt = %d,"
				"free_buf_cnt = %d, total_buf_cnt = %d).\n",
				TAG, __FUNCTION__, __LINE__, pool_mgr->ref_cnt,
				pool_mgr->share_pool_free_buf_cnt, pool_mgr->share_pool_total_buf_cnt);
			ret = HB_MEM_ERR_POOL_BUSY;
		}
	}
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	if (destroyed == 1) {
		mem_share_pool_dec_ref(ctx, pool_mgr);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the  share memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: one of the fd share memory pool buffer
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
static int32_t mem_try_destroy_share_pool_locked(mem_manager_ctx_t * ctx, int32_t fd)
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

	pool_mgr = mem_get_share_pool_mgr(ctx, fd, &node, 1);
	if (pool_mgr != NULL) {
		ret = mem_destroy_share_pool_internal(ctx, node, 0);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory pool(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
		mem_share_pool_dec_ref(ctx, pool_mgr);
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
 * @brief destroy the share memory pool.
 *
 * @param[in] fd: one of the fd of share memory pool buffer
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
int32_t hb_mem_share_pool_destroy(int32_t fd)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	MEMLOG(ERR, "%s <%s:%d> pac not supports share pool now.\n",
			TAG, __FUNCTION__, __LINE__);
	return HB_MEM_ERR_INVALID_PARAMS;
#endif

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

	ret = mem_try_destroy_share_pool_locked(ctx, fd);

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc a memory buffer from share memory pool.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] manager: the share memory pool management structure.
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
static int32_t mem_try_allocate_share_pool_buf_locked(mem_manager_ctx_t * ctx,
	mem_pool_mgr_t * manager, hb_mem_common_buf_t * out_buf)
{
	int32_t ret = 0;
	mem_pool_mgr_t * pool_mgr = manager;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	struct hbmem_rb_node *rb_nd;
	mem_tree_mem_node_t *node = NULL;

	(void)pthread_mutex_lock(&pool_mgr->lock);
	if (pool_mgr->terminated != 0) {
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
		return HB_MEM_ERR_POOL_DESTROYED;
	}

	rb_nd = hbmem_rb_first(&pool_mgr->share_pool_buf_node_free);
	if (rb_nd == NULL) {
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate pool memory.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	node = container_of(rb_nd, mem_tree_mem_node_t, node);
	hbmem_rb_erase(&node->node, &pool_mgr->share_pool_buf_node_free);

	ret = mem_insert_mem_vaddr_node(&pool_mgr->share_pool_buf_node_used, node);
	if (ret != 0) {
		(void)mem_insert_mem_vaddr_node(&pool_mgr->share_pool_buf_node_free, node);
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}

	pool_mgr->share_pool_free_buf_cnt--;
	(void)mem_osal_set_ref_cnt(&node->priv_handle, 1);
	(void)mem_osal_set_cur_ref_cnt(&node->priv_handle, 1);

	(void)memcpy(out_buf, &(node->buf.com_buf), sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc a memory buffer from share memory pool.
 *
 * @param[in] fd: the fd of memory pool
				  range: [0, ); default: 0
 * @param[out] buf: common buffer @hb_mem_common_buf_t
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
int32_t hb_mem_share_pool_alloc_buf(int32_t fd, hb_mem_common_buf_t * buf)
{
	int32_t ret;
	mem_pool_mgr_t * pool_mgr;
	mem_manager_ctx_t * ctx;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	MEMLOG(ERR, "%s <%s:%d> pac not supports share pool now.\n",
			TAG, __FUNCTION__, __LINE__);
	return HB_MEM_ERR_INVALID_PARAMS;
#endif

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", TAG, __FUNCTION__, __LINE__, fd);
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

	pool_mgr = mem_get_share_pool_mgr(ctx, fd, NULL, 1);
	if (pool_mgr != NULL) {
		ret = mem_try_allocate_share_pool_buf_locked(ctx, pool_mgr, buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to allocate pool buffer(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
		mem_share_pool_dec_ref(ctx, pool_mgr);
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
 * @brief get the memory buffer from share memory pool by vaddr.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address
 * @param[out] com_buf: the common buffer
 * @param[out] handle: the user space osal alloc handle.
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
static int32_t share_pool_get_com_buf_with_vaddr(mem_manager_ctx_t * ctx,
	uint64_t vaddr, hb_mem_common_buf_t *com_buf, mem_osal_alloc_handle_t *handle)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	*com_buf = node->buf.com_buf;
	*handle  = node->priv_handle;
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory buffer from share memory pool by vaddr.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] pool_mgr:  the share memory pool management structure.
 * @param[in] vaddr: Virtual address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t share_pool_free_buf(
	mem_manager_ctx_t * ctx, mem_pool_mgr_t * pool_mgr, uint64_t vaddr)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	node = mem_search_mem_node_with_vaddr(
			&pool_mgr->share_pool_buf_node_used, vaddr);
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	hbmem_rb_erase(&node->node, &pool_mgr->share_pool_buf_node_used);
	ret = mem_insert_mem_vaddr_node(&pool_mgr->share_pool_buf_node_free, node);
	if (ret == 0) {
		pool_mgr->share_pool_free_buf_cnt++;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory buffer from share memory pool by vaddr.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_POOL_NOT_FOUN": Can not find the share memory pool
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_free_share_pool_buf_locked(mem_manager_ctx_t * ctx,
				uint64_t vaddr)
{
	int32_t ret, ref_cnt;
	hb_mem_common_buf_t com_buf;
	mem_pool_mgr_t * pool_mgr;
	mem_osal_alloc_handle_t handle;
	// mem_tree_mem_node_t * node;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = share_pool_get_com_buf_with_vaddr(ctx, vaddr, &com_buf, &handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free com buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return ret;
	}

	pool_mgr = mem_get_share_pool_mgr(ctx, com_buf.fd, NULL, 1);
	if (pool_mgr != NULL) {
		(void)pthread_mutex_lock(&pool_mgr->lock);
		if (pool_mgr->terminated != 0) {
			MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
				TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
			ret = HB_MEM_ERR_POOL_DESTROYED;
		} else {
			int32_t cur_ref_cnt = -1;
			ret = mem_osal_get_cur_ref_cnt(&handle, &cur_ref_cnt);
			if (cur_ref_cnt != 1) {
				(void)pthread_mutex_unlock(&pool_mgr->lock);
				mem_share_pool_dec_ref(ctx, pool_mgr);
				MEMLOG(ERR, "%s <%s:%d> buf 0x%llx already freed.\n",
					TAG, __FUNCTION__, __LINE__, vaddr);
				return HB_MEM_ERR_INVALID_VADDR;
			}
			(void)mem_osal_set_cur_ref_cnt(&handle, 0);
			ret = mem_osal_sub_ref_cnt(&handle, &ref_cnt);
			if ((ret == 0) && (ref_cnt == 0)) {
				ret = share_pool_free_buf(ctx, pool_mgr, vaddr);
				if (ret != 0) {
					MEMLOG(ERR, "%s <%s:%d> Fail to free pool memory(ret:%d).\n",
						TAG, __FUNCTION__, __LINE__, ret);
				}
			} else {
                MEMLOG(TRACE, "%s <%s:%d> ret:%d, ref_cnt:%d. Can't free share pool buf.\n",
						TAG, __FUNCTION__, __LINE__, ret, ref_cnt);
			}
		}
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		mem_share_pool_dec_ref(ctx, pool_mgr);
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
 * @brief free the memory buffer from share memory pool by vaddr.
 *
 * @param[in] virt_addr: Virtual address
						 range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_POOL_NOT_FOUN": Can not find the share memory pool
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
int32_t hb_mem_share_pool_free_buf(uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	MEMLOG(ERR, "%s <%s:%d> pac not supports share pool now.\n",
			TAG, __FUNCTION__, __LINE__);
	return HB_MEM_ERR_INVALID_PARAMS;
#endif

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

	ret = mem_try_free_share_pool_buf_locked(ctx, virt_addr);

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief try get the share memory pool information.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] manager:  the share memory pool management structure.
 * @param[out] pool:  the share memory pool structure.
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_share_pool_buf_locked(
	mem_manager_ctx_t * ctx, mem_pool_mgr_t * manager, hb_mem_share_pool_t * pool)
{
	mem_pool_mgr_t *pool_mgr = manager;

	(void)pthread_mutex_lock(&pool_mgr->lock);
	if (pool_mgr->terminated != 0) {
		(void)pthread_mutex_unlock(&pool_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Pool(fd=%d) has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, pool_mgr->com_buf.fd);
		return HB_MEM_ERR_POOL_DESTROYED;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pool->size = pool_mgr->mem_size;
	pool->flags = pool_mgr->com_buf.flags;
	pool->fd = pool_mgr->com_buf.fd;
	pool->total_buf_cnt = pool_mgr->share_pool_total_buf_cnt;
	pool->avail_buf_cnt = pool_mgr->share_pool_free_buf_cnt;
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	return 0;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief try get the share memory pool information.
 *
 * @param[in] fd: the file discriptor.
				  range: [0, ); default: 0
 * @param[out] pool: the share memory pool structure.@hb_mem_share_pool_t
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 * @retval "HB_MEM_ERR_POOL_NOT_FOUN": Can not find the memory pool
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
int32_t hb_mem_share_pool_get_info(int32_t fd, hb_mem_share_pool_t * pool)
{
	int32_t ret = 0;
	mem_pool_mgr_t * pool_mgr;
	mem_manager_ctx_t * ctx;

#ifdef CONFIG_HOBOT_HBMEM_PAC
	MEMLOG(ERR, "%s <%s:%d> pac not supports share pool now.\n",
			TAG, __FUNCTION__, __LINE__);
	return HB_MEM_ERR_INVALID_PARAMS;
#endif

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

	pool_mgr = mem_get_share_pool_mgr(ctx, fd, NULL, 1);
	if (pool_mgr != NULL) {
		ret = mem_try_get_share_pool_buf_locked(ctx, pool_mgr, pool);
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
		mem_share_pool_dec_ref(ctx, pool_mgr);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_osal_update_ref_cnt(mem_manager_ctx_t * ctx, mem_pool_mgr_t *pool_mgr,
					mem_tree_mem_node_t *fd_node, int32_t ref_cnt, int32_t share_id)
{
	int32_t ret = 0;
	int32_t sw_ref_cnt = 0;

	(void)pthread_mutex_lock(&pool_mgr->lock);
	(void)mem_osal_get_ref_cnt(&fd_node->priv_handle, &sw_ref_cnt);
	if ((sw_ref_cnt + ref_cnt) >= 0) {
		(void)mem_osal_set_ref_cnt(&fd_node->priv_handle, sw_ref_cnt + ref_cnt);
	}
	if ((sw_ref_cnt + ref_cnt) == 0) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = share_pool_free_buf(ctx, pool_mgr, (uint64_t)fd_node->buf.com_buf.virt_addr);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free pool memory(ret:%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
	}
	(void)pthread_mutex_unlock(&pool_mgr->lock);

	MEMLOG(INFO, "%s <%s:%d> monitor send ref share_id: %d, sw_ref_cnt: %d\n",
			TAG, __FUNCTION__, __LINE__, share_id, sw_ref_cnt);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief the share memory pool monitor thread.
 *
 * @param[in] arg: the user space address.
 *
 * @retval "=NULL": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/*
对share_pool_monitor_thread的理解：
初始及正常工作阶段流程：
> 如果没有其它进程执行import share id动作，则monitor阻塞在mem_osal_monitor_ref_cnt_internal这句话
> 如果有其它进程打算使用这个share pool并执行了import share id，则mem_osal_monitor_ref_cnt_internal立刻被唤醒，并返回server侧kfifo存储的import cnt及idx值
   注意，此时那个‘其它进程’会阻塞
   monitor将import cnt与sw_ref_cnt相加，做为当前引用share pool buf的所有进程个数和，存储至priv_handle中
   monitor调用mem_osal_monitor_internal，传递idx参数，唤醒那个之前阻塞的进程
> 一次循环结束后，如果没有更多进程使用share pool，则monitor进入阻塞状态；否则继续循环。也就说，每新增一个使用share pool的进程，monitor循环一次。
> 注意，monitor阻塞阶段，server侧的KFIFO为空

结束阶段流程：
>进程释放share pool后，会导致server触发kfifo入队操作，server会将-1写入import cnt，将0写入idx，monitor被唤醒
   monitor将-1与sw_ref_cnt相加，相当于每次将sw_ref_cnt减去1
   mem_share_pool_dec_ref会调用destroy_monitor_thread-->mem_osal_monitor_internal(ctx->mem_alloc_fd, -1, -1)，会导致server侧继续唤醒monitor

 */
static void *share_pool_monitor_thread(void *arg)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	int32_t share_id, share_fd, ref_cnt;
	mem_tree_mem_node_t *fd_node;
	mem_pool_mgr_t *pool_mgr;

	MEMLOG(INFO, "%s <%s:%d> share pool thread enter.\n",	TAG, __FUNCTION__, __LINE__);

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	while (monitor_thread_ref_cnt != 0) {
		ret = mem_osal_monitor_ref_cnt_internal(ctx->mem_alloc_fd, &share_id, &share_fd, &ref_cnt);
		if (ret == 0) {
			int16_t sync_idx = -1, import_cnt = 0;
			int16_t *ptr = (int16_t*)&ref_cnt;

			import_cnt = ptr[0];
			sync_idx = ptr[1];
			//ref_cnt表示除本进程外的其它进程import share id的情况，其实每次只读取kfifo中的一个元素，ref_cnt此时只能是1
			//ref_cnt返回-1，表示server侧的client销毁share buf
			//综上，ref_cnt只能是1或-1，不可能是其它值
			ref_cnt = import_cnt;
			MEMLOG(INFO, "%s <%s:%d> rcv share_id: %d, share_fd: %d, ref_cnt: %d\n",
				TAG, __FUNCTION__, __LINE__, share_id, share_fd, ref_cnt);

			pool_mgr = mem_get_share_pool_mgr(ctx, share_fd, NULL, 1);
			if (pool_mgr != NULL) {
				(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
				fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, share_fd);
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				if (fd_node == NULL) {
					MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
						TAG, __FUNCTION__, __LINE__, share_fd);
				} else {
					(void)mem_osal_update_ref_cnt(ctx, pool_mgr, fd_node, ref_cnt, share_id);
				}
				mem_share_pool_dec_ref(ctx, pool_mgr);
			} else {
				MEMLOG(ERR, "%s <%s:%d> get mgr failed share_id: %d\n", TAG, __FUNCTION__, __LINE__, share_id);
			}
			//用前面mem_osal_monitor_ref_cnt_internal拿到的sync_idx，让server去唤醒某个idx下的share_pool_condvar
			(void)mem_osal_monitor_internal(ctx->mem_alloc_fd, share_id, sync_idx);
		}
	}

	mem_manager_dec_ref(ctx);
	MEMLOG(INFO, "%s <%s:%d> share pool thread quit.\n",	TAG, __FUNCTION__, __LINE__);

	return NULL;
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the share memory pool management rbtree.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mem_free_mem_share_pool_tree(mem_manager_ctx_t * ctx)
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
		MEMLOG(TRACE, "%s <%s:%d> Try to free share pool node tree.\n",
			TAG, __FUNCTION__, __LINE__);
	}
#endif

	// here we won't try to destroy the pool buffers which are added into the mem_node_vaddr_tree
	// during pool alocation, because they will be destoryed in the hb_mem_free_mem_node_tree
	// and mem_free_pool_mgr
	// (void)pthread_mutex_lock(&ctx->mem_share_pool_mutex);
	while ((rb_nd = hbmem_rb_first(&ctx->share_pool_node_tree)) != NULL) {
		count++;

		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		node = container_of(rb_nd, mem_tree_pool_node_t, node);/* PRQA S 2810,0311,3305 */
		pool_mgr = node->mgr;
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free share pool manager(fd=%d).\n",
				TAG, __FUNCTION__, __LINE__,
				pool_mgr ? pool_mgr->com_buf.fd : 0);
		}
#endif

		ret = mem_destroy_share_pool_internal(ctx, node, 1);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to destroy share pool manager(fd=%d).\n",
				TAG, __FUNCTION__, __LINE__, NULL != pool_mgr ? pool_mgr->com_buf.fd : 0);
		}
	}
	// (void)pthread_mutex_unlock(&ctx->mem_share_pool_mutex);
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
