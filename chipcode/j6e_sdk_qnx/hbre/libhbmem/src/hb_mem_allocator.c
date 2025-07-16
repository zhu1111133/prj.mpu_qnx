/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_allocator.c 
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
#include "hb_mem_pool.h"
#include "hb_mem_allocator.h"
#ifdef __linux__
#include "./mem_allocator/linux/ion.h"
#endif

#ifdef __QNX__
#define MAX_PROCESS_INFO 16 
#endif


#define MEM_TAG "[MEM_ALLOCATOR]"

static int32_t mem_try_dec_com_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_common_buf_t *buf,
					int32_t *user_ref_cnt);
static int32_t mem_try_dec_graph_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_graphic_buf_t *buf,
					int32_t *user_ref_cnt);

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief insert the common buffer handle into the fd rb tree
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion, fd red-black tree node
 * @param[in] buf: common buffer
 * @param[in] priv_handle: the ion handle from mem_alloc_handle_and_buf
 * @param[out] node: the comon buffer handle fd rb tree node
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_insert_com_buf_fd_tree(mem_manager_ctx_t * ctx,
				hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle,
				mem_tree_mem_node_t **node)
{
	int32_t ret;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_create_com_mem_fd_node(node, buf->fd, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(*node)->priv_handle = priv_handle;
	ret = mem_insert_mem_fd_node(&ctx->mem_node_fd_tree, *node);
	if (ret != 0) {
		(void)mem_destroy_mem_node(*node);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief insert the common buffer handle into the vaddr rb tree
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion, fd red-black tree node
 * @param[in] buf: common buffer
 * @param[in] priv_handle: the ion handle from mem_alloc_handle_and_buf
 * @param[out] node: the comon buffer handle vaddr rb tree node
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_insert_com_buf_vaddr_tree(mem_manager_ctx_t * ctx,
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
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(*node)->priv_handle = priv_handle;
	ret = mem_insert_mem_vaddr_node(&ctx->mem_node_vaddr_tree, *node);
	if (ret != 0) {
		(void)mem_destroy_mem_node(*node);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief insert the common buffer handle into the mmap rb tree
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion, fd red-black tree node
 * @param[in] buf: common buffer
 * @param[in] priv_handle: the ion handle from mem_alloc_handle_and_buf
 * @param[out] node: the comon buffer handle mmap rb tree node
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": The fd is abnormal.
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_insert_com_buf_mmap_tree(mem_manager_ctx_t * ctx,
				hb_mem_common_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle,
				mem_tree_mem_node_t **node)
{
	int32_t ret;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_create_com_mem_mmap_node(node, buf->fd, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	(*node)->vaddr = (uint64_t)buf->virt_addr;
	ret = mem_insert_mem_fd_node(&ctx->mem_node_mmap_tree, *node);
	if (ret != 0) {
		(void)mem_destroy_mem_node(*node);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief erase the rbtree node from the rbtree
 *
 * @param[in] tree_root: the rbtree root
 * @param[in] node: the rbtree node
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
int32_t mem_erase_tree_node(hbmem_tree_root_t * tree_root,
				mem_tree_mem_node_t *node)
{
	int32_t ret;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_erase_mem_node(tree_root, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	ret = mem_destroy_mem_node(node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void mem_modify_node_label(const char * lable, mem_tree_mem_node_t *fd_node,
				mem_tree_mem_node_t *vaddr_node)
{
	if (lable != NULL) {
		if (fd_node != NULL) {
			(void)strncpy(fd_node->label, lable, TREE_NODE_LABLE_LEN - 1);
			fd_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
		}
		if (vaddr_node != NULL) {
			(void)strncpy(vaddr_node->label, lable, TREE_NODE_LABLE_LEN - 1);
			vaddr_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
		}
	} else {
		if (fd_node != NULL) {
			(void)strncpy(fd_node->label, DEFAULT_TREE_NODE_LABLE, strlen(DEFAULT_TREE_NODE_LABLE) + 1ULL);
			fd_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
		}
		if (vaddr_node != NULL) {
			(void)strncpy(vaddr_node->label, DEFAULT_TREE_NODE_LABLE, strlen(DEFAULT_TREE_NODE_LABLE) + 1ULL);
			vaddr_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc common buffer
 *
 * @param[in] ctx: Including handle, fd red-black tree node, virtual address red-black tree node and other information
 * @param[in] size: alloc memory size
 * @param[in] flags: memory flags
 * @param[in] lable: Can be blank, and the label assigned this time can be customized when it is not blank
 * @param[out] buf: return common buffer
 * @param[out] handle: Can be empty, and store the allocated handle when it is not empty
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
int32_t mem_try_alloc_com_buf_locked(mem_manager_ctx_t * ctx,
			uint64_t size, int64_t flags, const char * lable, hb_mem_common_buf_t * buf,
			mem_osal_alloc_handle_t * handle)
{
	int32_t ret;
	mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL, *mmap_node = NULL;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t out_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hbmem_tree_root_t *fd_tree = NULL, *vaddr_tree = NULL;
	int32_t alloc_fd = 0;
	pthread_mutex_t *alloc_mutex;
	uint64_t out_buf_flags;

	alloc_fd = ctx->mem_alloc_fd;
	ret = mem_osal_alloc_com_buf(alloc_fd, size, flags, &out_buf, &priv_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_com_buf_fd_tree(ctx, &out_buf, priv_handle, &fd_node);
	if (ret != 0) {
		(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	fd_tree = &ctx->mem_node_fd_tree;
	vaddr_tree = &ctx->mem_node_vaddr_tree;
	out_buf_flags = (uint64_t)out_buf.flags;
	// when the buffer is used as pool memory, don't insert its vaddr to tree
	if ((out_buf_flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) == 0UL) {
		ret = mem_insert_com_buf_vaddr_tree(ctx, &out_buf, priv_handle, &vaddr_node);
		if (ret != 0) {
			(void)mem_erase_tree_node(fd_tree, fd_node);
			(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
			(void)pthread_mutex_unlock(alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
	}

	if ((out_buf_flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) == 0UL) {
		ret = mem_insert_com_buf_mmap_tree(ctx, &out_buf, priv_handle, &mmap_node);
		if (ret != 0) {
			(void)mem_erase_tree_node(fd_tree, fd_node);
			(void)mem_erase_tree_node(vaddr_tree, vaddr_node);
			(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
			(void)pthread_mutex_unlock(alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
	}

	mem_modify_node_label(lable, fd_node, vaddr_node);

	(void)memcpy(buf, &out_buf, sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(alloc_mutex);
	if (handle != NULL) {
		*handle = priv_handle;
	}

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Success to allocate common buffer"
			"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			out_buf.virt_addr, out_buf.phys_addr, out_buf.fd,
			out_buf.share_id, out_buf.size, out_buf.flags);
	}
#endif

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc common buffer
 *
 * @param[in] size: buffer size
					range: (0, ); default: 0
 * @param[in] flags: buffer flags @mem_usage_t
 * @param[out] buf: common buffer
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
int32_t hb_mem_alloc_com_buf(uint64_t size, int64_t flags,
			hb_mem_common_buf_t * buf)
{
	int32_t ret;
	int64_t new_flags;
	mem_manager_ctx_t * ctx;

	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	// Don't use the memory pool flag
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	new_flags = (uint64_t)flags &
		(~((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
	ret = mem_try_alloc_com_buf_locked(ctx, size, new_flags, NULL, buf, NULL);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc common buffer with label
 *
 * @param[in] size: buffer size
 * @param[in] flags: buffer flags @mem_usage_t
 * @param[in] lable: String to identify the memory space
 * @param[out] buf: common buffer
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
int32_t hb_mem_alloc_com_buf_with_lable(uint64_t size, int64_t flags, const char * lable,
			hb_mem_common_buf_t * buf)
{
	int32_t ret;
	int64_t new_flags;
	mem_manager_ctx_t * ctx;

	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	// Don't use the memory pool flag
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	new_flags = (uint64_t)flags &
		(~((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
	ret = mem_try_alloc_com_buf_locked(ctx, size, new_flags, lable, buf, NULL);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free common buffer
 *
 * @param[in] ctx: the module manager structure
 * @param[in] node: rb tree node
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
static int32_t mem_free_com_buf(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret, com_fd;
	mem_tree_mem_node_t *fd_node, * vaddr_node, *mmap_node;
	hbmem_tree_root_t *mmap_tree, *vaddr_tree, *fd_tree;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t com_buf;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	uint64_t com_virt_addr;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	priv_handle = node->priv_handle;
	com_buf = node->buf.com_buf;

	mmap_tree = &ctx->mem_node_mmap_tree;
	com_fd = com_buf.fd;
	mmap_node = mem_search_mem_node_with_fd(mmap_tree, com_fd);
	if (mmap_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd 0x%d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_fd);
	} else {
		ret = mem_erase_tree_node(mmap_tree, mmap_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase mmap memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	vaddr_tree = &ctx->mem_node_vaddr_tree;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	com_virt_addr = (uint64_t)com_buf.virt_addr;
	// we need to free vaddr node first
	vaddr_node = mem_search_mem_node_with_vaddr(vaddr_tree, com_virt_addr);
	if (vaddr_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_virt_addr);
	} else {
		ret = mem_erase_tree_node(vaddr_tree, vaddr_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase vaddr memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	fd_tree = &ctx->mem_node_fd_tree;
	// some com buffer doesn't have fd tree node, such as hb_mem_import_com_buf_with_paddr
	fd_node = mem_search_mem_node_with_fd(fd_tree, com_fd);
	if (fd_node == NULL) {
		MEMLOG(WARN, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_fd);
	} else {
		ret = mem_erase_tree_node(fd_tree, fd_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free common buffer(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Find the fd you want to find in the red-black tree, and then return the corresponding buf to the user
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: Fd to find
 * @param[out] buf: common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_com_buf_locked(mem_manager_ctx_t * ctx, int32_t fd, hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Fail to find common buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}
	if (node->type != HB_MEM_BUF_TYPE_COMMON) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Buffer fd(%d) is not common buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd, node->type);
		return HB_MEM_ERR_INVALID_FD;
	}

	*buf = node->buf.com_buf;
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get common buffer info by fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[out] buf: common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_get_com_buf(int32_t fd, hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_com_buf_locked(ctx, fd, buf);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Create fd nodes according to the number of graphic buffers created and insert them into the red-black tree
 *
 * @param[in] ctx: Memory management structure
 * @param[in] buf: graphic buffer
 * @param[in] priv_handle0: ion handle0
 * @param[in] priv_handle1: ion handle1
 * @param[in] priv_handle2: ion handle2
 * @param[out] node0: Fd node structure allocated for buffer
 * @param[out] node1: Fd node structure allocated for buffer
 * @param[out] node2: Fd node structure allocated for buffer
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
static int32_t mem_insert_graph_buf_fd_tree(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle0,
				mem_osal_alloc_handle_t priv_handle1,
				mem_osal_alloc_handle_t priv_handle2,
				mem_tree_mem_node_t **node0,
				mem_tree_mem_node_t **node1,
				mem_tree_mem_node_t **node2)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS, i, j, count;
	mem_tree_mem_node_t *node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP];
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hbmem_tree_root_t *fd_tree;

	priv_handle[0] = priv_handle0;
	priv_handle[1] = priv_handle1;
	priv_handle[2] = priv_handle2;

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;

	for (i = 0; i < count; i++) {
		ret = mem_create_graph_mem_fd_node(&node[i], buf->fd[i], i, buf);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to create graphic node %d(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
		node[i]->priv_handle = priv_handle[i];
	}

	fd_tree = &ctx->mem_node_fd_tree;
	for (i = 0; i < count; i++) {
		ret = mem_insert_mem_fd_node(fd_tree, node[i]);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_erase_mem_node(fd_tree, node[j]);
			}
			for (j = 0; j < count; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic node %d(%s).",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
	}

	*node0 = node[0];
	*node1 = node[1];
	*node2 = node[2];

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Create vaddr nodes according to the number of graphic buffers created and insert them into the red-black tree
 *
 * @param[in] ctx: Memory management structure
 * @param[in] buf: graphic buffer
 * @param[in] priv_handle0: ion handle0
 * @param[in] priv_handle1: ion handle1
 * @param[in] priv_handle2: ion handle2
 * @param[out] node0: Fd node structure allocated for buffer
 * @param[out] node1: Fd node structure allocated for buffer
 * @param[out] node2: Fd node structure allocated for buffer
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
static int32_t mem_insert_graph_buf_vaddr_tree(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle0,
				mem_osal_alloc_handle_t priv_handle1,
				mem_osal_alloc_handle_t priv_handle2,
				mem_tree_mem_node_t **node0,
				mem_tree_mem_node_t **node1,
				mem_tree_mem_node_t **node2)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS, i, j, count;
	mem_tree_mem_node_t *node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP];
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hbmem_tree_root_t *vaddr_tree = NULL;

	priv_handle[0] = priv_handle0;
	priv_handle[1] = priv_handle1;
	priv_handle[2] = priv_handle2;

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;

	vaddr_tree = &ctx->mem_node_vaddr_tree;
	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = mem_create_graph_mem_vaddr_node(&node[i], (uint64_t)buf->virt_addr[i], i, buf);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to create graphic node %d(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
		node[i]->priv_handle = priv_handle[i];
	}

	for (i = 0; i < count; i++) {
		ret = mem_insert_mem_vaddr_node(vaddr_tree, node[i]);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_erase_mem_node(vaddr_tree, node[j]);
			}
			for (j = 0; j < count; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic node %d(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
	}

	*node0 = node[0];
	*node1 = node[1];
	*node2 = node[2];

	return ret;
}

static int32_t mem_insert_graph_buf_mmap_tree(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_t * buf,
				mem_osal_alloc_handle_t priv_handle0,
				mem_osal_alloc_handle_t priv_handle1,
				mem_osal_alloc_handle_t priv_handle2,
				mem_tree_mem_node_t **node0,
				mem_tree_mem_node_t **node1,
				mem_tree_mem_node_t **node2)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS, i, j, count;
	mem_tree_mem_node_t *node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP];
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	priv_handle[0] = priv_handle0;
	priv_handle[1] = priv_handle1;
	priv_handle[2] = priv_handle2;

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;

	for (i = 0; i < count; i++) {
		ret = mem_create_graph_mem_mmap_node(&node[i], buf->fd[i], i, buf);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to create graphic node %d(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			return ret;
		}
		node[i]->priv_handle = priv_handle[i];
	}

	for (i = 0; i < count; i++) {
		ret = mem_insert_mem_fd_node(&ctx->mem_node_mmap_tree, node[i]);
		if (ret != 0) {
			for (j = 0; j < i; j++) {
				(void)mem_erase_mem_node(&ctx->mem_node_mmap_tree, node[j]);
			}
			for (j = 0; j < count; j++) {
				(void)mem_destroy_mem_node(node[j]);
			}
			MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic node %d(%s).",
				MEM_TAG, __FUNCTION__, __LINE__, i,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			return ret;
		}
	}

	*node0 = node[0];
	*node1 = node[1];
	*node2 = node[2];

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_try_insert_graph_buf_node(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_t * out_buf,
					mem_osal_alloc_handle_t priv_handle0,
					mem_osal_alloc_handle_t priv_handle1,
					mem_osal_alloc_handle_t priv_handle2)
{
	mem_tree_mem_node_t *fd_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL}, *vaddr_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	mem_tree_mem_node_t *mmap_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};
	int32_t ret = 0, count = 0, i = 0;
	pthread_mutex_t *alloc_mutex;
	hbmem_tree_root_t *vaddr_tree = NULL;
	hbmem_tree_root_t *fd_tree = NULL;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	count = (out_buf->is_contig != 0) ? 1 : out_buf->plane_cnt;
	ret = mem_insert_graph_buf_fd_tree(ctx, out_buf,
				priv_handle0, priv_handle1, priv_handle2,
				&fd_node[0], &fd_node[1], &fd_node[2]);
	if (ret != 0) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to create fd graphic node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	fd_tree = &ctx->mem_node_fd_tree;
	ret = mem_insert_graph_buf_vaddr_tree(ctx, out_buf,
				priv_handle0, priv_handle1, priv_handle2,
				&vaddr_node[0], &vaddr_node[1], &vaddr_node[2]);
	if (ret != 0) {
		for (i = 0; i < count; i++) {
			(void)mem_erase_tree_node(fd_tree, fd_node[i]);
		}
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to create vaddr graphic node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	vaddr_tree = &ctx->mem_node_vaddr_tree;
	ret = mem_insert_graph_buf_mmap_tree(ctx, out_buf,
				priv_handle0, priv_handle1, priv_handle2,
				&mmap_node[0], &mmap_node[1], &mmap_node[2]);
	if (ret != 0) {
		for (i = 0; i < count; i++) {
			(void)mem_erase_tree_node(fd_tree, fd_node[i]);
			(void)mem_erase_tree_node(vaddr_tree, vaddr_node[i]);
		}
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to create mmap graphic node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc graphic buffer
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] w: Image width
 * @param[in] h: Image heigh
 * @param[in] format: Image format, divided into RGB and YUV @mem_pixel_format_t
 * @param[in] flags: buffer flags @mem_usage_t
 * @param[in] stride: Image horizontal span
 * @param[in] vstride: Image vertical span
 * @param[out] buf: graphic buffer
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
static int32_t mem_try_alloc_graph_buf_locked(mem_manager_ctx_t * ctx,
			int32_t w, int32_t h, int32_t format, int64_t flags,
			int32_t stride, int32_t vstride, hb_mem_graphic_buf_t * buf)
{
	int32_t ret;
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP];
	hb_mem_graphic_buf_t out_buf = { 0, }, in_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	int32_t alloc_fd;

	alloc_fd = ctx->mem_alloc_fd;
	in_buf.width = w;
	in_buf.height = h;
	in_buf.stride = stride;
	in_buf.vstride = vstride;
	in_buf.format = format;
	in_buf.flags = flags;
	ret = mem_osal_alloc_graph_buf(alloc_fd, &in_buf, &out_buf,
			&priv_handle[0], &priv_handle[1], &priv_handle[2]);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	ret = mem_try_insert_graph_buf_node(ctx, &out_buf, priv_handle[0], priv_handle[1], priv_handle[2]);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graph buffer node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		(void)mem_osal_free_graph_buf(alloc_fd, &out_buf,
			&priv_handle[0], &priv_handle[1], &priv_handle[2]);
		return ret;
	}

	*buf = out_buf;

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		for (i = 0; i < out_buf.plane_cnt; i++) {
			MEMLOG(TRACE, "%s <%s:%d> Success to allocate graphic buffer"
				"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				out_buf.virt_addr[i], out_buf.phys_addr[i], out_buf.fd[i],
				out_buf.share_id[i], out_buf.size[i], out_buf.flags);
		}
	}
#endif

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief alloc graphic buffer
 *
 * @param[in] w: Image width
				 range: (0, ); default: 0
 * @param[in] h: Image height
				 range: (0, ); default: 0
 * @param[in] format: Image format @mem_pixel_format_t
 * @param[in] flags: buffer flag @mem_usage_t
 * @param[in] stride: Image horizontal span
					  range: (0, ); default: 0
 * @param[in] vstride: Image vertical span
					   range: (0, ); default: 0
 * @param[out] buf: graphic buffer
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
int32_t hb_mem_alloc_graph_buf(int32_t w, int32_t h, int32_t format, int64_t flags,
			int32_t stride, int32_t vstride, hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	int64_t new_flags;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (w <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid width %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, w);
	} else if (h <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid height %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, h);
	} else if ((format <= (int32_t)MEM_PIX_FMT_NONE) || (format >= (int32_t)MEM_PIX_FMT_TOTAL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d. Should be (%d, %d).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			format, MEM_PIX_FMT_NONE, MEM_PIX_FMT_TOTAL);
	} else if ((stride != 0) && (stride < w)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid stride %d. Should be 0 or [%d, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, stride, w);
	} else if ((vstride != 0) && (vstride < h)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid vstride %d. Should be 0 or [%d, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, vstride, h);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	// Don't use the memory pool flag
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	new_flags = (uint64_t)flags &
		(~((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
	ret = mem_try_alloc_graph_buf_locked(ctx, w, h, format, new_flags, stride, vstride, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate graphic buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graph buffer
 *
 * @param[in] ctx: buffer size
 * @param[in] node: rb tree node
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_free_graph_buf(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret, i, count;
	hb_mem_graphic_buf_t nd_buf;
	mem_tree_mem_node_t * tmp_node;
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	nd_buf = node->buf.graph_buf;
	count = (nd_buf.is_contig != 0) ? 1 : nd_buf.plane_cnt;

	for (i = 0; i < count; i++) {
		tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, nd_buf.fd[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_mmap_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	// we should release vaddr node first
	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		tmp_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)nd_buf.virt_addr[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	for (i = 0; i < count; i++) {
		tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, nd_buf.fd[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_fd_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	ret = mem_osal_free_graph_buf(ctx->mem_alloc_fd, &nd_buf, &priv_handle[0],
			&priv_handle[1], &priv_handle[2]);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free graph buffer (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get graphic buffer info by fd
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: buffer fd
 * @param[out] buf: graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_graph_buf_locked(mem_manager_ctx_t * ctx, int32_t fd, hb_mem_graphic_buf_t *buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Fail to find graph buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}
	if (node->type != HB_MEM_BUF_TYPE_GRAPHIC) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Buffer fd(%d) is not graphic buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd, node->type);
		return HB_MEM_ERR_INVALID_FD;
	}

	*buf = node->buf.graph_buf;
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get graphic buffer info by fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[out] buf: graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_get_graph_buf(int32_t fd, hb_mem_graphic_buf_t *buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_graph_buf_locked(ctx, fd, buf);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get graphic buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free com buffer in fd rbtree and vaddr rbtree
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] node: the rbtree node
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
static int32_t mem_try_free_com_buf(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret;
	mem_tree_mem_node_t * vaddr_node, *mmap_node;
	hb_mem_common_buf_t com_buf;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	com_buf = node->buf.com_buf;

	mmap_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, com_buf.fd);
	if (mmap_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd 0x%d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_buf.fd);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_mmap_tree, mmap_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase mmap memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	// we need to free vaddr node first
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)com_buf.virt_addr);
	if (vaddr_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)com_buf.virt_addr);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, vaddr_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase vaddr memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	ret = mem_erase_tree_node(&ctx->mem_node_fd_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free com buffer in fd rbtree and vaddr rbtree
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] node: the rbtree node
 * @param[out] priv_graph_handle_0: the graph ion handle0
 * @param[out] priv_graph_handle_1: the graph ion handle1
 * @param[out] priv_graph_handle_2: the graph ion handle2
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_free_graph_buf(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node,
				mem_osal_alloc_handle_t * priv_graph_handle_0,
				mem_osal_alloc_handle_t * priv_graph_handle_1,
				mem_osal_alloc_handle_t * priv_graph_handle_2)
{
	int32_t ret = 0, i, count;
	hb_mem_graphic_buf_t nd_buf;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };
	mem_tree_mem_node_t * tmp_node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	nd_buf = node->buf.graph_buf;
	count = (nd_buf.is_contig != 0) ? 1 : nd_buf.plane_cnt;

	for (i = 0; i < count; i++) {
		tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, nd_buf.fd[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_mmap_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	// we should release vaddr node first
	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		tmp_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)nd_buf.virt_addr[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	for (i = 0; i < count; i++) {
		tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, nd_buf.fd[i]);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, nd_buf.fd[i]);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(&ctx->mem_node_fd_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	*priv_graph_handle_0 = priv_graph_handle[0];
	*priv_graph_handle_1 = priv_graph_handle[1];
	*priv_graph_handle_2 = priv_graph_handle[2];

	return ret;
}

static int32_t mem_get_graph_buf_group_nolock(mem_manager_ctx_t *ctx, mem_tree_mem_node_t *group_node,
						hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	uint32_t i;
	uint32_t bitmap;
	hb_mem_graphic_buf_t graph_group[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };

	bitmap = group_node->group_data->bitmap;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t * tmp_node;
			int32_t buf_fd = group_node->group_data->fd[i];

			tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, buf_fd);
			if (tmp_node == NULL) {
				MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, buf_fd);
				return HB_MEM_ERR_INVALID_FD;
			}
			graph_group[i] = tmp_node->buf.graph_buf;
		}
	}

	//rebuild the graphic buffer
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			buf_group->graph_group[i] = graph_group[i];
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get graphic buffer group with fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: the fd in graphic buffer group
 * @param[out] buf_group: graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_try_get_graph_buf_group_locked(mem_manager_ctx_t *ctx, int32_t fd,
					hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0, groupid;
	mem_tree_mem_node_t *node = NULL, *group_node = NULL;
	uint32_t bitmap;
	pthread_mutex_t *alloc_mutex;
	hbmem_tree_root_t *fd_tree = NULL;

	alloc_mutex = &ctx->mem_alloc_mutex;
	fd_tree = &ctx->mem_node_fd_tree;
	//find graph buffer in graph buffer fd tree to get group id
	(void)pthread_mutex_lock(alloc_mutex);
	node = mem_search_mem_node_with_fd(fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}
	if (node->type != HB_MEM_BUF_TYPE_GRAPHIC) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Buffer fd(%d) is not graphic buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd, node->type);
		return HB_MEM_ERR_INVALID_FD;
	}
	groupid = node->group_id;

	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, groupid);
	if (group_node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, groupid);
		return HB_MEM_ERR_INVALID_GROUPID;
	}

	bitmap = group_node->group_data->bitmap;
	//find graphic buffer group in group id rb-tree
	ret = mem_get_graph_buf_group_nolock(ctx, group_node, buf_group);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		(void)pthread_mutex_unlock(alloc_mutex);
		return ret;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	buf_group->bit_map = bitmap;
	buf_group->group_id = groupid;

	return ret;
}

static int32_t mem_try_set_graph_buf_offset(uint64_t virt_addr, hb_mem_graphic_buf_t *buf,
					hb_mem_graphic_buf_t *tmp_buf, int32_t plane_idx)
{
	int32_t ret = 0, i;

	if (tmp_buf->is_contig == 1) {
		for (i = 0; i < tmp_buf->plane_cnt; i++) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			if ((virt_addr >= (uint64_t)tmp_buf->virt_addr[i]) &&
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				(virt_addr < ((uint64_t)tmp_buf->virt_addr[i] + tmp_buf->size[i]))) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				buf->offset[i] = virt_addr - (uint64_t)tmp_buf->virt_addr[i];
			}
		}
	} else {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		if ((virt_addr < (uint64_t)tmp_buf->virt_addr[plane_idx]) ||
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			(virt_addr >= ((uint64_t)tmp_buf->virt_addr[plane_idx] + tmp_buf->size[plane_idx]))) {
			MEMLOG(ERR, "%s <%s:%d> Wrong plane idx %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, plane_idx);
		} else {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			buf->offset[plane_idx] = virt_addr - (uint64_t)tmp_buf->virt_addr[plane_idx];
		}
	}

	return ret;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mem_get_graph_buf_group_with_vaddr_nolock(mem_manager_ctx_t *ctx,
			uint64_t virt_addr, mem_tree_mem_node_t *group_node, hb_mem_graphic_buf_group_t *buf_group,
			int32_t plane_idx)
{
	int32_t ret = 0, j = 0;
	uint32_t i;
	hb_mem_graphic_buf_t graph_group[HB_MEM_MAXIMUM_GRAPH_BUF] = {0, };
	//hb_mem_graphic_buf_t *tmp_buf;
	uint32_t bitmap;

	bitmap = group_node->group_data->bitmap;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t * tmp_node;
			int32_t fd = group_node->group_data->fd[i];

			tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
			if (tmp_node == NULL) {
				MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, fd);
				return HB_MEM_ERR_INVALID_FD;
			}

			graph_group[i] = tmp_node->buf.graph_buf;
			for (j = 0; j < graph_group[i].plane_cnt; j++) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				if ((virt_addr >= (uint64_t)graph_group[i].virt_addr[j]) &&
					//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
					(virt_addr < (uint64_t)graph_group[i].virt_addr[j] + (uint64_t)graph_group[i].size[j]))
					break;
			}

			if (j >= graph_group[i].plane_cnt)
				continue;

			//tmp_buf = &tmp_node->buf.graph_buf;
			ret = mem_try_set_graph_buf_offset(virt_addr, &graph_group[i],
						&tmp_node->buf.graph_buf, plane_idx);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Set offset for graphic buffer failed.\n",
					MEM_TAG, __FUNCTION__, __LINE__);

				return ret;
			}
		}
	}

	//rebuild the graphic buffer
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			buf_group->graph_group[i] = graph_group[i];
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get graphic buffer group with vaddr
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: the vaddr in graphic buffer group
 * @param[out] buf_group: graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": invalid virt_addr
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_try_get_graph_buf_group_with_vaddr_locked(mem_manager_ctx_t *ctx, uint64_t virt_addr,
							hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0, groupid, plane_idx;
	mem_tree_mem_node_t * node, *group_node;
	uint32_t bitmap;
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	//find graph buffer in graph buffer fd tree to get group id
	(void)pthread_mutex_lock(alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (node->type != HB_MEM_BUF_TYPE_GRAPHIC) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Buffer vaddr(0x%llx) is not graphic buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, node->type);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	plane_idx = node->plane_idx;
	groupid = node->group_id;

	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, groupid);
	if (group_node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, groupid);
		return HB_MEM_ERR_INVALID_GROUPID;
	}

	bitmap = group_node->group_data->bitmap;
	//find graphic buffer group in group id rb-tree
	ret = mem_get_graph_buf_group_with_vaddr_nolock(ctx, virt_addr, group_node, buf_group, plane_idx);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		(void)pthread_mutex_unlock(alloc_mutex);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(alloc_mutex);
	
	buf_group->bit_map = bitmap;
	buf_group->group_id = groupid;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graphic buffer group
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf_group: graphic buffer group
 * @param[in] virt_addr: the vaddr in graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": invalid virt_addr
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_try_free_graph_buf_group_lock(mem_manager_ctx_t * ctx,
			hb_mem_graphic_buf_group_t * buf_group, uint32_t max_index)
{
	int32_t ret = 0;
	uint32_t i;
	uint32_t bitmap = buf_group->bit_map;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	for (i = 0; i < (uint32_t)max_index; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t * node;
			int32_t fd = buf_group->graph_group[i].fd[0];

			node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
			if (node == NULL) {
				MEMLOG(TRACE, "%s <%s:%d> Fail to find buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, fd);
				//return HB_MEM_ERR_INVALID_FD;
				continue;
			}
			ret = mem_free_graph_buf(ctx, node);
			if (ret != 0) {
				MEMLOG(TRACE, "%s <%s:%d> Fail to free graphic buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, fd);
				continue;
			}
		}
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

static int32_t mem_unregister_and_free_graph_buf_group(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;

	ret = mem_osal_unregister_graph_buf(ctx->mem_alloc_fd, buf_group->group_id);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to unregister graph buf group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}

	ret = mem_try_free_graph_buf_group_lock(ctx, buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to free graph buf group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graphic buffer group with fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf_group: graphic buffer group
 * @param[in] fd: the fd in graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": invalid fd
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_free_graph_buf_group(mem_manager_ctx_t * ctx, int32_t fd)
{
	int32_t ret = 0;
	hb_mem_graphic_buf_group_t buf_group= {0, };
	int32_t ref_cnt;
	mem_tree_mem_node_t *group_node = NULL;

	ret = mem_try_get_graph_buf_group_locked(ctx, fd, &buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf group with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, buf_group.group_id);
	if (group_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf_group.group_id);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ref_cnt = __sync_sub_and_fetch(&group_node->group_data->ref_cnt, 1);/* PRQA S 3335 */
	if (ref_cnt != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		ret = mem_osal_free_graph_buf_group(ctx->mem_alloc_fd, &buf_group);
		if (ret != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Group buffer free failed!\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			//return HB_MEM_ERR_INVALID_FD;
		}

		return ret;
	}
	ret = mem_erase_tree_node(&ctx->mem_node_groupid_tree, group_node);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to erase groupid node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	(void)mem_unregister_and_free_graph_buf_group(ctx, &buf_group);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free graphic buffer group with vaddr
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf_group: graphic buffer group
 * @param[in] virt_addr: the vaddr in graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": invalid virt_addr
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_free_graph_buf_group_with_vaddr(mem_manager_ctx_t * ctx, uint64_t virt_addr)
{
	int32_t ret;
	hb_mem_graphic_buf_group_t buf_group;
	int32_t ref_cnt;
	mem_tree_mem_node_t *group_node = NULL;

	ret = mem_try_get_graph_buf_group_with_vaddr_locked(ctx, virt_addr, &buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf group with virt_addr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, buf_group.group_id);
	if (group_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, buf_group.group_id);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	//when ref_cnt don't equal 0, just dec the ion handle ref count in driver
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ref_cnt = __sync_sub_and_fetch(&group_node->group_data->ref_cnt, 1);/* PRQA S 3335 */
	if (ref_cnt != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		ret = mem_osal_free_graph_buf_group(ctx->mem_alloc_fd, &buf_group);
		if (ret != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Group buffer free failed!\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			//return HB_MEM_ERR_INVALID_FD;
		}

		return ret;
	}

	//remove the groupid node
	ret = mem_erase_tree_node(&ctx->mem_node_groupid_tree, group_node);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to erase groupid node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	//dec the ion share group handle ref count
	ret = mem_osal_unregister_graph_buf(ctx->mem_alloc_fd, buf_group.group_id);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to unregister graph buf group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}

	//when ref_cnt equal 0, free the graph buffer group
	ret = mem_try_free_graph_buf_group_lock(ctx, &buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to free graph buf group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get graphic buffer info by fd
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: fd of the free buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_try_free_buf_locked(mem_manager_ctx_t * ctx, int32_t fd)
{
	int32_t ret;
	mem_tree_mem_node_t * node;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t nd_buf;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	int32_t ref_cnt = -1, hb_fd = 0;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	type = node->type;

	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = node->buf.com_buf;
		ref_cnt = node->user_ref_cnt;
		priv_com_handle = node->priv_handle;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(WARN, "%s <%s:%d> It's a memory pool(fd=%d). It's better to use pool destory interface.\n",
				MEM_TAG, __FUNCTION__, __LINE__, com_buf.fd);
			ret = mem_try_destroy_pool_locked(ctx, com_buf.fd);
			return ret;
		} else if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(WARN, "%s <%s:%d> It's a memory share pool. "
			"please use share pool interface.\n", MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_NOT_ALLOW;
		} else {
			//don nothing
			;
		}
		if (ref_cnt == 1) {
			(void)mem_try_free_com_buf(ctx, node);
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_try_dec_com_buf_user_consume_cnt(ctx, &com_buf, &ref_cnt);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to dec common buffer user consume count with fd:%d(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
				return HB_MEM_ERR_INVALID_FD;
			}
			if (ref_cnt == 0) {
				(void)mem_try_free_com_buf(ctx, node);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else if (type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			hb_fd = node->buf.graph_buf.fd[0];
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_try_free_graph_buf_group(ctx, hb_fd);
		} else {
			nd_buf = node->buf.graph_buf;
			ret = mem_try_dec_graph_buf_user_consume_cnt(ctx, &nd_buf, &ref_cnt);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to dec graphic buffer user consume count with fd:%d(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
				return HB_MEM_ERR_INVALID_FD;
			}
			if (ref_cnt == 0) {
				ret = mem_try_free_graph_buf(ctx, node, &priv_graph_handle[0],
							&priv_graph_handle[1], &priv_graph_handle[2]);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d for fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, node->type, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (ref_cnt == 0) {
		if (type == HB_MEM_BUF_TYPE_COMMON) {
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_osal_free_graph_buf(ctx->mem_alloc_fd, &nd_buf, &priv_graph_handle[0],
					&priv_graph_handle[1], &priv_graph_handle[2]);
		}
	}

	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer type %d (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, type,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief free buffer by fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_free_buf(int32_t fd)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_free_buf_locked(ctx, fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// Should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get buffer info by fd
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: file descriptor
 * @param[out] buf_size: buffer size
 * @param[out] buf_handle: buffer ion handle
 * @param[out] virt_addr: virtual address
 * @param[out] phys_addr: physical address
 *
 * @retval "0": succeed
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_get_fd_info(mem_manager_ctx_t * ctx, int32_t fd, uint64_t *buf_size,
				mem_osal_alloc_handle_t *buf_handle, uint8_t **virt_addr, uint64_t *phys_addr)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;
	hb_mem_common_buf_t *com_buf;
	hb_mem_graphic_buf_t *graph_buf;
	int32_t plane_idx;

	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = &node->buf.com_buf;
		*buf_size = com_buf->size;
		*virt_addr = com_buf->virt_addr;
		*phys_addr = com_buf->phys_addr;
		*buf_handle = node->priv_handle;
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		graph_buf = &node->buf.graph_buf;
		plane_idx = node->plane_idx;
		if ((plane_idx < 0) || (plane_idx >= graph_buf->plane_cnt)) {
			MEMLOG(ERR, "%s <%s:%d> Invalid plane idx %d. Should be [0, %d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, plane_idx,
				graph_buf->plane_cnt);
			return HB_MEM_ERR_INVALID_FD;
		}
		if (graph_buf->is_contig == 0) {
			*buf_size = graph_buf->size[plane_idx];
		} else {
			*buf_size = graph_buf->size[0] +
				graph_buf->size[1] +
				graph_buf->size[2];
		}
		*virt_addr = graph_buf->virt_addr[plane_idx];
		*phys_addr = graph_buf->phys_addr[plane_idx];
		*buf_handle = node->priv_handle;
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, node->type);
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief invalidate buffer by fd
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: file descriptor
 * @param[in] offset: the invalidate buffer offset
 * @param[in] size: the invalidate size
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
static int32_t mem_try_invalidate_buf_locked(mem_manager_ctx_t * ctx, int32_t fd,
			uint64_t offset, uint64_t size)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	if ((offset + size) > buf_size) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer offset %llu or size %llu. Should be (0, %llu].\n",
			MEM_TAG, __FUNCTION__, __LINE__, offset, size, buf_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_osal_invalidate_pac_buf(ctx->mem_alloc_fd, &buf_handle,
			phys_addr + offset, offset, size);
#else
	ret = mem_osal_invalidate_buf(ctx->mem_alloc_fd, &buf_handle,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			phys_addr + offset, (uint64_t)virt_addr + offset, size);
#endif
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief invalidate buffer by fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[in] offset: address offset in buffer
					  range: [0, ); default: 0
 * @param[in] size: invlidate size
					range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_invalidate_buf(int32_t fd, uint64_t offset, uint64_t size)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_invalidate_buf_locked(ctx, fd, offset, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief flush buffer by fd
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] fd: file descriptor
 * @param[in] offset: address offset in buffer
 * @param[in] size: flush size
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
static int32_t mem_try_flush_buf_locked(mem_manager_ctx_t * ctx, int32_t fd,
			uint64_t offset, uint64_t size)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	if ((offset + size) > buf_size) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer offset %llu or size %llu. Should be [0, %llu].\n",
			MEM_TAG, __FUNCTION__, __LINE__, offset, size, buf_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_osal_flush_pac_buf(ctx->mem_alloc_fd, &buf_handle,
			phys_addr + offset, offset, size);
#else
	ret = mem_osal_flush_buf(ctx->mem_alloc_fd, &buf_handle,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			phys_addr + offset, (uint64_t)virt_addr + offset, size);
#endif
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to flush memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief flush buffer by fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[in] offset: address offset in buffer
					  range: [0, ); default: 0
 * @param[in] size: flush size
					range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_flush_buf(int32_t fd, uint64_t offset, uint64_t size)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_flush_buf_locked(ctx, fd, offset, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to flush buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// Should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get buffer info by vaddr
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] virt_addr: virtual address
 * @param[out] buf_size: buffer size
 * @param[out] buf_handle: buffer ion handle
 * @param[out] start_virt_addr: the start virtual address
 * @param[out] phys_addr: physical address
 * @param[out] flags: buffer flags
 *
 * @retval "0": succeed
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mem_get_vaddr_info(mem_manager_ctx_t * ctx, uint64_t virt_addr, uint64_t *buf_size,
				mem_osal_alloc_handle_t *buf_handle, uint8_t **start_virt_addr, uint64_t *phys_addr, int64_t *flags)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;
	hb_mem_common_buf_t *com_buf;
	hb_mem_graphic_buf_t *graph_buf;
	int32_t plane_idx;

	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		MEMLOG(INFO, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = &node->buf.com_buf;
		*buf_size = com_buf->size;
		*start_virt_addr = com_buf->virt_addr;
		*phys_addr = com_buf->phys_addr;
		*buf_handle = node->priv_handle;
		*flags = com_buf->flags;
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		graph_buf = &node->buf.graph_buf;
		plane_idx = node->plane_idx;
		if ((plane_idx < 0) || (plane_idx >= graph_buf->plane_cnt)) {
			MEMLOG(ERR, "%s <%s:%d> Invalid plane idx %d. Should be [0, %d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, plane_idx,
				graph_buf->plane_cnt);
			return HB_MEM_ERR_INVALID_VADDR;
		}
		if (graph_buf->is_contig == 0) {
			*buf_size = graph_buf->size[plane_idx];
		} else {
			*buf_size = graph_buf->size[0] +
				graph_buf->size[1] +
				graph_buf->size[2];
		}
		*start_virt_addr = graph_buf->virt_addr[node->plane_idx];
		*phys_addr = graph_buf->phys_addr[node->plane_idx];
		*buf_handle = node->priv_handle;
		*flags = graph_buf->flags;
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, node->type);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Determine whether the virtual address entered is a valid address assigned from the memory module
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] virt_addr: Virtual address
 * @param[in] size: buffer size
 * @param[out] valid: Is the virtual address valid
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_check_valid_buf_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr,
			uint64_t size, int32_t *valid)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t start_phys_addr;
	int64_t flags;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&start_phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if ((virt_addr >= (uint64_t)start_virt_addr) &&
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		((virt_addr + size) <= ((uint64_t)start_virt_addr + buf_size))) {
		*valid = 1;
	} else {
		*valid = 0;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief flush buffer by fd
 *
 * @param[in] virt_addr: Virtual address
						 range: (0, ); default: 0
 * @param[in] size: buffer size
					range: (0, ); default: 0
 * @param[out] valid: Whether the virtual address is valid, 0: invalid, 1: valid
 *
 * @retval "0": succeed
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
int32_t hb_mem_is_valid_buf(uint64_t virt_addr, uint64_t size, int32_t *valid)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (valid == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL valid ptr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_check_valid_buf_locked(ctx, virt_addr, size, valid);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to check valid buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get the physical address information corresponding to the input virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address
 * @param[out] phys_addr: Corresponding physical address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_phys_addr_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr, uint64_t * phys_addr)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t start_phys_addr;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&start_phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(INFO, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*phys_addr = (virt_addr - (uint64_t)start_virt_addr) + start_phys_addr;

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the physical address information corresponding to the input virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] phys_addr: Corresponding physical address
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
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
int32_t hb_mem_get_phys_addr(uint64_t virt_addr, uint64_t * phys_addr)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (phys_addr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL phys_addr ptr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_phys_addr_locked(ctx, virt_addr, phys_addr);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get physical buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get the starting virtual address and buffer size information corresponding to the input virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
 * @param[out] start: Corresponding starting virtual address
 * @param[out] size: Corresponding buffer size
 * @param[out] flags: Corresponding buffer flags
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
static int32_t mem_try_get_buf_info_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr,
			uint64_t *start, uint64_t *size, int64_t *flags)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t start_phys_addr;
	int64_t internal_flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&start_phys_addr, &internal_flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(INFO, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	*start = (uint64_t)start_virt_addr;
	*size = buf_size;
	*flags = internal_flags;

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the starting virtual address and buffer size information corresponding to the input virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] start: Corresponding starting virtual address
 * @param[out] size: buffer size
 * @param[out] flags: buffer flag
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_get_buf_info(uint64_t virt_addr, uint64_t *start, uint64_t *size, int64_t *flags)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (start == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL start ptr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL size ptr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (flags == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL flags ptr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_buf_info_locked(ctx, virt_addr, start, size, flags);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get buffer info(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free com buffer in fd rbtree and vaddr rbtree with vaddr
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] node: the rbtree node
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
static int32_t mem_try_free_com_buf_with_vaddr(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret;
	hb_mem_common_buf_t com_buf;
	mem_tree_mem_node_t * fd_node, *mmap_node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	com_buf = node->buf.com_buf;

	mmap_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, com_buf.fd);
	if (mmap_node == NULL) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_buf.fd);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_mmap_tree, mmap_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	// we need to free vaddr node first
	ret = mem_erase_tree_node(&ctx->mem_node_vaddr_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase vaddr memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	// some com buffer doesn't have fd tree node
	fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, com_buf.fd);
	if (fd_node == NULL) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to find buf with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, com_buf.fd);
	} else {
		ret = mem_erase_tree_node(&ctx->mem_node_fd_tree, fd_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			//return ret;
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free com buffer in fd rbtree and vaddr rbtree with vaddr
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion
 * @param[in] node: the rbtree node
 * @param[out] priv_graph_handle_0: the graph ion handle0
 * @param[out] priv_graph_handle_1: the graph ion handle1
 * @param[out] priv_graph_handle_2: the graph ion handle2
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_free_graph_buf_with_vaddr(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node,
				mem_osal_alloc_handle_t * priv_graph_handle_0,
				mem_osal_alloc_handle_t * priv_graph_handle_1,
				mem_osal_alloc_handle_t * priv_graph_handle_2)
{
	int32_t ret = 0, i, count;
	hb_mem_graphic_buf_t nd_buf;
	mem_tree_mem_node_t * tmp_node;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hbmem_tree_root_t *fd_tree = NULL, *vaddr_tree = NULL, *mmap_tree = NULL;
	int32_t hb_fd;
	uint64_t hb_virt_addr;

	nd_buf = node->buf.graph_buf;
	count = (nd_buf.is_contig != 0) ? 1 : nd_buf.plane_cnt;

	mmap_tree = &ctx->mem_node_mmap_tree;
	for (i = 0; i < count; i++) {
		hb_fd = nd_buf.fd[i];
		tmp_node = mem_search_mem_node_with_fd(mmap_tree, hb_fd);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(mmap_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	// we should release vaddr node first
	vaddr_tree = &ctx->mem_node_vaddr_tree;
	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		hb_virt_addr = (uint64_t)nd_buf.virt_addr[i];
		tmp_node = mem_search_mem_node_with_vaddr(vaddr_tree, hb_virt_addr);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with vaddr 0x%lx.\n",
				MEM_TAG, __FUNCTION__, __LINE__, hb_virt_addr);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(vaddr_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}

	fd_tree = &ctx->mem_node_fd_tree;
	for (i = 0; i < count; i++) {
		hb_fd = nd_buf.fd[i];
		tmp_node = mem_search_mem_node_with_fd(fd_tree, hb_fd);
		if (tmp_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
			continue;
		}
		priv_graph_handle[i] = tmp_node->priv_handle;

		ret = mem_erase_tree_node(fd_tree, tmp_node);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to erase fd memory node(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			//return ret;
		}
	}
	*priv_graph_handle_0 = priv_graph_handle[0];
	*priv_graph_handle_1 = priv_graph_handle[1];
	*priv_graph_handle_2 = priv_graph_handle[2];

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free buffer with virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address, can be the offset virtual address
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_free_buf_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t vaddr)
{
	int32_t ret;
	mem_tree_mem_node_t * node;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t nd_buf;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	int32_t ref_cnt = -1;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	type = node->type;

	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = node->buf.com_buf;
		ref_cnt = node->user_ref_cnt;
		priv_com_handle = node->priv_handle;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(WARN, "%s <%s:%d> It's a memory pool buffer(vaddr=0x%llx). "
				"It's better to use pool buffer free interface.\n",
				MEM_TAG, __FUNCTION__, __LINE__, vaddr);
			ret = mem_try_free_pool_buf_locked(ctx, vaddr);
			return ret;
		} else if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(WARN, "%s <%s:%d> It's a memory share pool. please"
				" use share pool interface.\n",	MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_NOT_ALLOW;
		} else {
			//do nothing
			;
		}
		if (ref_cnt == 1) {
			(void)mem_try_free_com_buf_with_vaddr(ctx, node);
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_try_dec_com_buf_user_consume_cnt(ctx, &com_buf, &ref_cnt);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to dec common buffer user consume count with vaddr:0x%lx(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, vaddr, ret);
				return HB_MEM_ERR_INVALID_VADDR;
			}
			if (ref_cnt == 0) {
				(void)mem_try_free_com_buf_with_vaddr(ctx, node);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else if (type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_try_free_graph_buf_group_with_vaddr(ctx, vaddr);
		} else {
			nd_buf = node->buf.graph_buf;
			ret = mem_try_dec_graph_buf_user_consume_cnt(ctx, &nd_buf, &ref_cnt);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to dec graphic buffer user consume count with vaddr:0x%lx(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, vaddr, ret);
				return HB_MEM_ERR_INVALID_VADDR;
			}
			if (ref_cnt == 0) {
				ret = mem_try_free_graph_buf_with_vaddr(ctx, node, &priv_graph_handle[0],
							&priv_graph_handle[1], &priv_graph_handle[2]);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid node type %d for vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, node->type, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (ref_cnt == 0) {
		if (type == HB_MEM_BUF_TYPE_COMMON) {
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_osal_free_graph_buf(ctx->mem_alloc_fd, &nd_buf, &priv_graph_handle[0],
					&priv_graph_handle[1], &priv_graph_handle[2]);
		}
	}

	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer type %d (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, type,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief free buffer with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_free_buf_with_vaddr(uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_free_buf_with_vaddr_locked(ctx, virt_addr);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to free buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief invalidate buffer with Virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
 * @param[in] size: invalidate buffer size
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
static int32_t mem_try_invalidate_buf_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, uint64_t size)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t offset;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	offset = virt_addr - (uint64_t)start_virt_addr;

	if ((offset < 0) || (((uint64_t)offset + size) > buf_size)) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer vaddr 0x%llx with offset %lld and size %llu. Size should be (0, %llu].\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, offset, size, buf_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
#ifdef CONFIG_HOBOT_HBMEM_PAC
    ret = mem_osal_invalidate_pac_buf(ctx->mem_alloc_fd, &buf_handle,
			phys_addr + (uint64_t)offset, (uint64_t)offset, size);
#else
	ret = mem_osal_invalidate_buf(ctx->mem_alloc_fd, &buf_handle,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			phys_addr + (uint64_t)offset, (uint64_t)start_virt_addr + (uint64_t)offset, size);
#endif
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}


/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief invalidate buffer with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[in] size: invalidate buffer size
					range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_invalidate_buf_with_vaddr(uint64_t virt_addr, uint64_t size)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_invalidate_buf_with_vaddr_locked(ctx, virt_addr, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief flush buffer with Virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
 * @param[in] size: flush buffer size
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
static int32_t mem_try_flush_buf_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, uint64_t size)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t offset;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	offset = virt_addr - (uint64_t)start_virt_addr;

	if ((offset < 0) || (((uint64_t)offset + size) > buf_size)) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer vaddr 0x%llx with offset %lld and size %llu. Size should be (0, %llu].\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, offset, size, buf_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

#ifdef CONFIG_HOBOT_HBMEM_PAC
	ret = mem_osal_flush_pac_buf(ctx->mem_alloc_fd, &buf_handle,
			phys_addr + (uint64_t)offset, (uint64_t)offset, size);
#else
	ret = mem_osal_flush_buf(ctx->mem_alloc_fd, &buf_handle,
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			phys_addr + (uint64_t)offset, (uint64_t)start_virt_addr + (uint64_t)offset, size);
#endif

	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to invalidate memory(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief flush buffer with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[in] size: flush buffer size
					range: (0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_flush_buf_with_vaddr(uint64_t virt_addr, uint64_t size)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_flush_buf_with_vaddr_locked(ctx, virt_addr, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to flush buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get common buffer with virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
 * @param[out] buf: common buffer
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
static int32_t mem_try_get_com_buf_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr,
				hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (node->type != HB_MEM_BUF_TYPE_COMMON) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Buffer fd(0x%llx) is not common buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, node->type);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	*buf = node->buf.com_buf;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	buf->offset = virt_addr - (uint64_t)node->buf.com_buf.virt_addr;
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get common buffer with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] buf: common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_get_com_buf_with_vaddr(uint64_t virt_addr,  hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_com_buf_with_vaddr_locked(ctx, virt_addr, buf);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get common buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get graphic buffer with virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
 * @param[out] buf: graphic buffer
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
static int32_t mem_try_get_graph_buf_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr,
				hb_mem_graphic_buf_t *buf)
{
	int32_t ret = 0, plane_idx;
	mem_tree_mem_node_t * node;
	hb_mem_graphic_buf_t *tmp_buf;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (node->type != HB_MEM_BUF_TYPE_GRAPHIC) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(TRACE, "%s <%s:%d> Buffer fd(0x%llx) is not graphic buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, node->type);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	*buf = node->buf.graph_buf;
	plane_idx = node->plane_idx;
	tmp_buf = &node->buf.graph_buf;
	ret = mem_try_set_graph_buf_offset(virt_addr, buf, tmp_buf, plane_idx);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Set offset for graphic buffer failed.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get graphic buffer with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] buf: graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_get_graph_buf_with_vaddr(uint64_t virt_addr,  hb_mem_graphic_buf_t *buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_graph_buf_with_vaddr_locked(ctx, virt_addr, buf);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get graphic buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_free_groupid_node(mem_manager_ctx_t * ctx, mem_tree_mem_node_t * node)
{
	int32_t ret;
	uint32_t i;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	uint32_t bitmap;

	if (node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL node.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_osal_unregister_graph_buf(ctx->mem_alloc_fd, node->group_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to unregister graph buf group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
	}

	bitmap = node->group_data->bitmap;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t *tmp_node = NULL;

			tmp_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, node->group_data->fd[i]);
			if (tmp_node == NULL) {
				MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, node->group_data->fd[i]);
				continue;
			}

			ret = mem_free_graph_buf(ctx, tmp_node);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to free graphic buf with fd %d.\n",
					MEM_TAG, __FUNCTION__, __LINE__, node->group_data->fd[i]);
				continue;
			}
		}
	}

	//remove groupid node
	ret = mem_erase_tree_node(&ctx->mem_node_groupid_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase groupid memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief add groupid into graphic buffer node
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf: graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_insert_groupid_to_graph_buf_node(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t * buf)
{
	int32_t ret = 0, j, node_fd = -1;
	uint32_t i;
	uint32_t bitmap = buf->bit_map;
	uint64_t node_vaddr = 0ULL;

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL, *mmap_node = NULL;
			int32_t count;

			count = (buf->graph_group[i].is_contig != 0) ? 1 : buf->graph_group[i].plane_cnt;

			for (j = 0; j < count; j++) {
				node_fd = buf->graph_group[i].fd[j];
				fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree,
									node_fd);
				if (fd_node == NULL) {
					MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
						MEM_TAG, __FUNCTION__, __LINE__, node_fd);
					return HB_MEM_ERR_INVALID_FD;
				}
				fd_node->group_id = buf->group_id;
			}

			for (j = 0; j < count; j++) {
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				node_vaddr = (uint64_t)buf->graph_group[i].virt_addr[j];
				vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree,
									node_vaddr);
				if (vaddr_node == NULL) {
					MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with vaddr 0x%llx.\n", MEM_TAG,
						__FUNCTION__, __LINE__, node_vaddr);
					return HB_MEM_ERR_INVALID_VADDR;
				}
				vaddr_node->group_id = buf->group_id;
			}

			for (j = 0; j < count; j++) {
				node_fd = buf->graph_group[i].fd[j];
				mmap_node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree,
									node_fd);
				if (mmap_node == NULL) {
					MEMLOG(ERR, "%s <%s:%d> Fail to find graphic buf with fd %d.\n",
						MEM_TAG, __FUNCTION__, __LINE__, node_fd);
					return HB_MEM_ERR_INVALID_VADDR;
				}
				mmap_node->group_id = buf->group_id;
			}
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief insert graphic buffer group into rbtree
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf: graphic buffer group
 * @param[out] back_node: the tree node
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t mem_insert_graph_buf_groupid_tree(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t * buf,
					mem_tree_mem_node_t **back_node)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS;
	mem_tree_mem_node_t *node = NULL;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_create_graph_mem_groupid_node(&node, buf->group_id, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to create graphic node (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	ret = mem_insert_mem_groupid_node(&ctx->mem_node_groupid_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to insert groupid node (%s).",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	*back_node = node;

	return ret;
}

static int32_t hb_mem_free_groupid_tree_nolock(mem_manager_ctx_t * ctx)
{
	int32_t ret = 0, count = 0;
	struct hbmem_rb_node *rb_nd;
	mem_tree_mem_node_t *node = NULL;

	while ((rb_nd = hbmem_rb_first(&ctx->mem_node_groupid_tree)) != NULL) {
		count++;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		node = container_of(rb_nd, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free memory groupid %d buffer type %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->group_id, node->type);
		}
#endif
		if (node->type == HB_MEM_BUF_TYPE_GRAPHIC_GROUP) {
			ret = mem_free_groupid_node(ctx, node);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid node type %d. Ignore it.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->type);
		}
		if (ret != 0) {
			// here should not happen
			MEMLOG(ERR, "%s <%s:%d> Fail to free fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->fd);
		}
	}

	return ret;
}

// locked
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory tree
 *
 * @param[in] ctx: the module manager structure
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hb_mem_free_mem_node_tree(mem_manager_ctx_t * ctx)
{
	int32_t ret = 0, count = 0;
	struct hbmem_rb_node *rb_nd;
	mem_tree_mem_node_t *node = NULL;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free memory node tree.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
	}
#endif

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	// here we use vaddr tree, because some buf doesn't have fd tree
	// Also we should release pool buffer first, and then release the pool itself
	while ((rb_nd = hbmem_rb_first(&ctx->mem_node_vaddr_tree)) != NULL) {
		count++;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		node = container_of(rb_nd, mem_tree_mem_node_t, node);/* PRQA S 2810,0311,3305 */
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free memory vaddr 0x%llx buffer type %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->vaddr, node->type);
		}
#endif
		if (node->type == HB_MEM_BUF_TYPE_COMMON) {
			if (((uint64_t)node->buf.com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(WARN, "%s <%s:%d> It's a memory pool buffer(vaddr=%p).\n",
					MEM_TAG, __FUNCTION__, __LINE__, node->buf.com_buf.virt_addr);
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				ret = mem_try_free_pool_buf_locked(ctx, (uint64_t)node->buf.com_buf.virt_addr);
				(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
			} else {
				ret = mem_free_com_buf(ctx, node);
			}
		} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
			ret = mem_free_graph_buf(ctx, node);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid node type %d. Ignore it.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->type);
		}
		if (ret != 0) {
			// here should not happen
			MEMLOG(ERR, "%s <%s:%d> Fail to free vaddr 0x%llx.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->vaddr);
		}
	}
	// here we traverse fd tree, because some buf doesn't have vaddr tree, such as memory pool node.
	while ((rb_nd = hbmem_rb_first(&ctx->mem_node_fd_tree)) != NULL) {
		count++;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		node = container_of(rb_nd, mem_tree_mem_node_t, node);/* PRQA S 2810,3305,0311 */
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free memory fd %d buffer type %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->fd, node->type);
		}
#endif
		if (node->type == HB_MEM_BUF_TYPE_COMMON) {
			if (((uint64_t)node->buf.com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(WARN, "%s <%s:%d> It's a memory pool(fd=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, node->buf.com_buf.fd);
				ret = mem_try_destroy_pool_locked(ctx, node->buf.com_buf.fd);
				(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
			} else {
				ret = mem_free_com_buf(ctx, node);
			}
		} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
			ret = mem_free_graph_buf(ctx, node);
		} else {
			MEMLOG(ERR, "%s <%s:%d> Invalid node type %d. Ignore it.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->type);
		}
		if (ret != 0) {
			// here should not happen
			MEMLOG(ERR, "%s <%s:%d> Fail to free fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, node->fd);
		}
	}
	(void)hb_mem_free_groupid_tree_nolock(ctx);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
#ifdef CONFIG_HBMEM_DEBUG
	if ((ctx->debug != 0) && (count != 0)) {
		MEMLOG(TRACE, "%s <%s:%d> Free allocator tree member %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, count);
	}
#endif

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get the number of shared clients corresponding to the buffer through Fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: file descriptor
 * @param[out] share_client_cnt: The number of shared clients corresponding to the buffer of fd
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
static int32_t mem_try_get_share_info_locked(mem_manager_ctx_t * ctx, int32_t fd,
			int32_t * share_client_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_get_share_info(ctx->mem_alloc_fd, &buf_handle,
			share_client_cnt);
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the number of shared clients corresponding to the buffer through Fd
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[out] share_client_cnt: The number of shared clients corresponding to the buffer of fd
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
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
int32_t hb_mem_get_share_info(int32_t fd, int32_t * share_client_cnt)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_client_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL share_client_cnt.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_share_info_locked(ctx, fd, share_client_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(ret=%d,%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret, strerror(-ret));
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get the number of shared clients corresponding to the buffer through virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, which can be the offset virtual address
 * @param[out] share_client_cnt: The number of shared clients corresponding to the buffer of fd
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
static int32_t mem_try_get_share_info_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, int32_t * share_client_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_get_share_info(ctx->mem_alloc_fd, &buf_handle,
			share_client_cnt);
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Get the number of shared clients corresponding to the buffer through virtual address
 *
 * @param[in] virt_addr: Virtual address, which can be the offset virtual address
						 range: (0, )
 * @param[out] share_client_cnt: The number of shared clients corresponding to the buffer of fd
 *
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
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
int32_t hb_mem_get_share_info_with_vaddr(uint64_t virt_addr, int32_t * share_client_cnt)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_client_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL share_client_cnt.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_share_info_with_vaddr_locked(ctx, virt_addr, share_client_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief The number of shared clients waiting for the corresponding buffer of fd is less than or equal to the target value
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: file descriptor
 * @param[in] share_client_cnt: The number of shared clients corresponding to the buffer of fd
 * @param[in] timeout: Timeout (ms)
 * @param[out] result_cnt: the return client count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_wait_share_info_locked(mem_manager_ctx_t * ctx, int32_t fd,
			int32_t share_client_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_wait_share_info(ctx->mem_alloc_fd, &buf_handle,
			share_client_cnt, timeout, result_cnt);
	if ((ret != 0) && (ret != HB_MEM_ERR_TIMEOUT)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief The number of shared clients waiting for the corresponding buffer of fd is less than or equal to the target value
 *
 * @param[in] fd: file descriptor
				  range: [0, ); default: 0
 * @param[in] share_client_cnt: The number of shared clients corresponding to the buffer of fd
								range: [0, ); default: 0
 * @param[in] timeout: Timeout (ms)
					   range: [0, ); default: 0
 *
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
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
int32_t hb_mem_wait_share_status(int32_t fd, int32_t share_client_cnt, int64_t timeout)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	int32_t result_cnt = 0;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_client_cnt < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_client_cnt %d. Should be [0, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_client_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_wait_share_info_locked(ctx, fd, share_client_cnt, timeout, &result_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	if ((timeout == 0) && (result_cnt > share_client_cnt)) {
		ret = HB_MEM_ERR_WAIT_SHARE_FAILURE;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief The number of shared clients waiting for the corresponding buffer of virtual address is less than or equal to the target value
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: Virtual address, which can be the offset virtual address
 * @param[in] share_client_cnt: The number of shared clients corresponding to the buffer of fd
 * @param[in] timeout: Timeout (ms)
 * @param[out] result_cnt: the return client count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_wait_share_info_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, int32_t share_client_cnt, int64_t timeout,
			int32_t * result_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_wait_share_info(ctx->mem_alloc_fd, &buf_handle,
			share_client_cnt, timeout, result_cnt);
	if (ret != 0) {
		if (ret != HB_MEM_ERR_TIMEOUT) {
			MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		}
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief The number of shared clients waiting for the corresponding buffer of virtual address is less than or equal to the target value
 *
 * @param[in] virt_addr: Virtual address, which can be the offset virtual address
						 range: [0, ); default: 0
 * @param[in] share_client_cnt: The number of shared clients corresponding to the buffer of fd
								range: [0, ); default: 0
 * @param[in] timeout: Timeout (ms)
					   range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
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
int32_t hb_mem_wait_share_status_with_vaddr(uint64_t virt_addr, int32_t share_client_cnt, int64_t timeout)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	int32_t result_cnt = 0;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_client_cnt < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_client_cnt %d. Should be [0, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_client_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_wait_share_info_with_vaddr_locked(ctx, virt_addr,
			share_client_cnt, timeout, &result_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	if ((timeout == 0) && (result_cnt > share_client_cnt)) {
		ret = HB_MEM_ERR_WAIT_SHARE_FAILURE;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get all the process pid of the buffer
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: virtal address, @hb_mem_common_buf_t
 * @param[out] pid: process pid which hold the buffer
 * @param[in] num: target num of the process which hold the buffer
 * @param[out] ret_num: total num of the process which hold the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
static int32_t mem_try_get_process_info_locked(
	mem_manager_ctx_t * ctx, uint64_t virt_addr, int32_t *pid, int32_t num, int32_t *ret_num)
{
	int32_t ret;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	mem_tree_mem_node_t * node;
	int32_t share_id;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		MEMLOG(INFO, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		share_id = node->buf.graph_buf.share_id[node->plane_idx];
	} else {
		share_id = node->buf.com_buf.share_id;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_get_buffer_process_info(ctx->mem_alloc_fd, share_id, pid, num, ret_num);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get all the process pid of the buffer
 *
 * @param[in] virt_addr: virtal address, @hb_mem_common_buf_t
 * @param[out] pid: process pid which hold the buffer
 * @param[in] num: target num of the process which hold the buffer
 * @param[out] ret_num: total num of the process which hold the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_buffer_process_info(uint64_t virt_addr, int32_t *pid, int32_t num, int32_t *ret_num)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if ((virt_addr == 0ULL) || (pid == NULL) || (ret_num == NULL) || (num <= 0) || (num > MAX_PROCESS_INFO)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid param(virt_addr: %lld, pid: %p, num: %d, ret_num: %p).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, pid, num, ret_num);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_process_info_locked(ctx, virt_addr, pid, num, ret_num);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mem_try_get_process_info_locked(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get all the process pid of the buffer with share id
 *
 * @param[in] share_id: buffer share id  @hb_mem_common_buf_t
 * @param[out] pid: process pid which hold the buffer
 * @param[in] num: target num of the process which hold the buffer
 * @param[out] ret_num: total num of the process which hold the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_buffer_process_info_with_share_id(int32_t share_id, int32_t *pid, int32_t num, int32_t *ret_num)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	if ((share_id <= 0) || (pid == NULL) || (ret_num == NULL) || (num <= 0) || (num > MAX_PROCESS_INFO)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid param(share_id: %d, pid: %p, num: %d, ret_num: %p).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_id, pid, num, ret_num);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_osal_get_buffer_process_info(ctx->mem_alloc_fd, share_id, pid, num, ret_num);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mem_osal_get_buffer_process_info(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get buffer type with virtual address
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address, can be the offset virtual address
 * @param[out] type: the buffer type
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
static int32_t mem_try_get_buf_type_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t vaddr, hb_mem_buffer_type_t *type)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		*type = HB_MEM_BUFFER_TYPE_COMMON;
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			*type = HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP;
		} else {
			*type = HB_MEM_BUFFER_TYPE_GRAPHIC;
		}
	} else {
		*type = HB_MEM_BUFFER_TYPE_MAX;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get the buffer type with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] type: the buffer type
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_buf_type_with_vaddr(uint64_t virt_addr, hb_mem_buffer_type_t *type)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid 0 virt_addr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (type == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_buf_type_with_vaddr_locked(ctx, virt_addr, type);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buffer type with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_change_com_buf_to_graph_buf(hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	int32_t ret = 0;

	graph_buf->fd[0] = com_buf->fd;
	graph_buf->is_contig = 1;
	graph_buf->share_id[0] = com_buf->share_id;
	graph_buf->flags = com_buf->flags;
	graph_buf->size[0] = com_buf->size;
	graph_buf->virt_addr[0] = com_buf->virt_addr;
	graph_buf->phys_addr[0] = com_buf->phys_addr;
	graph_buf->offset[0] = com_buf->offset;
	graph_buf->plane_cnt = 1;

	return ret;
}

static int32_t mem_change_graph_buf_to_com_buf(hb_mem_graphic_buf_t *graph_buf, hb_mem_common_buf_t *com_buf)
{
	int32_t ret = 0, i = 0;
	uint64_t size = 0;

	if (graph_buf->is_contig != 1) {
		MEMLOG(ERR, "%s <%s:%d> Can not change un contigious graphic buffer to common buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	com_buf->fd = graph_buf->fd[0];
	com_buf->share_id = graph_buf->share_id[0];
	com_buf->flags = graph_buf->flags;
	for (i = 0; i < graph_buf->plane_cnt; i++) {
		size += graph_buf->size[i];
	}
	com_buf->virt_addr = graph_buf->virt_addr[0];
	com_buf->phys_addr = graph_buf->phys_addr[0];
	com_buf->offset = graph_buf->offset[0];
	com_buf->size = size;

	return ret;
}

static int32_t mem_try_get_com_buf_and_type_nolock(mem_tree_mem_node_t * node, uint64_t vaddr,
				hb_mem_buffer_type_t *type, hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	int32_t ret = 0;

	if ((com_buf == NULL) && (graph_buf == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type of common buffer and graphic buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((graph_buf == NULL) && (com_buf != NULL)) {
		*com_buf = node->buf.com_buf;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		com_buf->offset = vaddr - (uint64_t)node->buf.com_buf.virt_addr;
	} else if ((graph_buf != NULL) && (com_buf == NULL)) {
		ret = mem_change_com_buf_to_graph_buf(&node->buf.com_buf, graph_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Can not change common buffer to graphic buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);

			return ret;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		graph_buf->offset[0] = vaddr - (uint64_t)node->buf.com_buf.virt_addr;
	} else {
		ret = mem_change_com_buf_to_graph_buf(&node->buf.com_buf, graph_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Can not change common buffer to graphic buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return ret;
		}
		*com_buf = node->buf.com_buf;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		com_buf->offset = vaddr - (uint64_t)node->buf.com_buf.virt_addr;
		graph_buf->offset[0] = com_buf->offset;
	}
	*type = HB_MEM_BUFFER_TYPE_COMMON;

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_get_graph_buf_and_type_nolock(mem_tree_mem_node_t * node, uint64_t vaddr,
				hb_mem_buffer_type_t *type, hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	int32_t ret = 0, plane_idx = 0;
	hb_mem_graphic_buf_t *tmp_buf;

	if ((com_buf == NULL) && (graph_buf == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type of common buffer and graphic buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((graph_buf == NULL) && (com_buf != NULL)) {
		ret = mem_change_graph_buf_to_com_buf(&node->buf.graph_buf, com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Can not change graphic buffer to common buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return ret;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		com_buf->offset = vaddr - (uint64_t)node->buf.graph_buf.virt_addr[0];
	} else if ((graph_buf != NULL) && (com_buf == NULL)) {
		*graph_buf = node->buf.graph_buf;
		tmp_buf = &node->buf.graph_buf;
		plane_idx = node->plane_idx;
		ret = mem_try_set_graph_buf_offset(vaddr, graph_buf, tmp_buf, plane_idx);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Set offset for graphic buffer failed.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return ret;
		}
	} else {
		ret = mem_change_graph_buf_to_com_buf(&node->buf.graph_buf, com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Can not change graphic buffer to common buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return ret;
		}
		*graph_buf = node->buf.graph_buf;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		com_buf->offset = vaddr - (uint64_t)node->buf.graph_buf.virt_addr[0];
		plane_idx = node->plane_idx;
		tmp_buf = &node->buf.graph_buf;
		ret = mem_try_set_graph_buf_offset(vaddr, graph_buf, tmp_buf, plane_idx);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Set offset for graphic buffer failed.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return ret;
		}
	}
	*type = HB_MEM_BUFFER_TYPE_GRAPHIC;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get buffer type and buffer with virtual address;
 *	  1. when input contiguous graphic buffer vaddr, can get totally changed common buffer info from input common
 * 	  buffer struct; 2. when input uncontiguous graphic buffer vaddr, can not get changed common buffer info from
 * 	  input common buffer struct; 3. when input common buffer vaddr, can get fd, share_id, flags, size and so on
 * 	  info from input graphic buffer struct, but can not get w, h, wstride, vstride and format info;
 *
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] vaddr: Virtual address, can be the offset virtual address
 * @param[out] type: the buffer type
 * @param[out] com_buf: the return common buffer structure
 * @param[out] graph_buf: the return graphic buffer structure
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
static int32_t mem_try_get_buf_type_and_buf_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t vaddr,
			hb_mem_buffer_type_t *type, hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	if ((com_buf == NULL) && (graph_buf == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type of common buffer and graphic buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, vaddr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		ret = mem_try_get_com_buf_and_type_nolock(node, vaddr, type, com_buf, graph_buf);
		if (ret < 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to get buf with vaddr 0x%llx.\n",
				MEM_TAG, __FUNCTION__, __LINE__, vaddr);
		}
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		ret = mem_try_get_graph_buf_and_type_nolock(node, vaddr, type, com_buf, graph_buf);
		if (ret < 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to get buf with vaddr 0x%llx.\n",
				MEM_TAG, __FUNCTION__, __LINE__, vaddr);
		}
	} else {
		*type = HB_MEM_BUFFER_TYPE_MAX;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get the buffer type with virtual address
 *
 * @param[in] virt_addr: Virtual address, can be the offset virtual address
						 range: (0, ); default: 0
 * @param[out] type: the buffer type
 * @param[out] com_buf: the return common buffer structure
 * @param[out] graph_buf: the return graphic buffer structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_buf_type_and_buf_with_vaddr(uint64_t virt_addr, hb_mem_buffer_type_t *type,
			hb_mem_common_buf_t *com_buf, hb_mem_graphic_buf_t *graph_buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid 0 virt_addr.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (type == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((com_buf == NULL) && (graph_buf == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type of common buffer and graphic buffer.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_buf_type_and_buf_with_vaddr_locked(ctx, virt_addr, type, com_buf, graph_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buffer type and buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the consume count of the buffer with fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: the file discriptor.
 * @param[out] share_consume_cnt: the consume count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": The fd is abnormal.
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_consume_info_locked(mem_manager_ctx_t * ctx, int32_t fd,
			int32_t * share_consume_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}

	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_get_consume_info(ctx->mem_alloc_fd, &buf_handle,
			share_consume_cnt);
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the consume count of the buffer with fd
 *
 * @param[in] fd: the fd descriptor
 * @param[in] share_consume_cnt: the target consume count for the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": The fd is abnormal.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_consume_info(int32_t fd, int32_t * share_consume_cnt)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_consume_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL share_consume_cnt.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_consume_info_locked(ctx, fd, share_consume_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the consume count of the buffer with vaddr
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: the virtual address
 * @param[out] share_consume_cnt: the consume count of the buffer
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
static int32_t mem_try_get_consume_info_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, int32_t * share_consume_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	mem_osal_allocator_inc_ref(ctx->mem_alloc_fd, &buf_handle);
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_get_consume_info(ctx->mem_alloc_fd, &buf_handle,
			share_consume_cnt);
	(void)mem_osal_allocator_dec_ref(ctx->mem_alloc_fd, &buf_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Get the consume count of the buffer with vaddr
 *
 * @param[in] virt_addr: the virtual address
 * @param[out] share_consume_cnt: the consume count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_consume_info_with_vaddr(uint64_t virt_addr, int32_t * share_consume_cnt)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_consume_cnt == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL share_consume_cnt.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_consume_info_with_vaddr_locked(ctx, virt_addr, share_consume_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait for the consume count of the buffer with fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] fd: the file descriptor
 * @param[in] share_consume_cnt: the target consume count of the buffer
 * @param[in] timeout: the wait time
 * @param[out] result_cnt: the current consume count of the buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": The fd is abnormal.
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_wait_consume_info_locked(mem_manager_ctx_t * ctx, int32_t fd,
			int32_t share_consume_cnt, int64_t timeout, int32_t * result_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *virt_addr;
	uint64_t phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_fd_info(ctx, fd, &buf_size, &buf_handle, &virt_addr, &phys_addr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get fd(%d) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_FD;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_wait_consume_info(ctx->mem_alloc_fd, &buf_handle,
			share_consume_cnt, timeout, result_cnt);
	if ((ret != 0) && (ret != HB_MEM_ERR_TIMEOUT)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait for the consume count of the buffer with fd
 *
 * @param[in] fd: the fd descriptor
 * @param[in] share_consume_cnt: the target consume count for the buffer
 * @param[in] timeout: the wait time
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_FD": The fd is abnormal.
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_wait_consume_status(int32_t fd, int32_t share_consume_cnt, int64_t timeout)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	int32_t result_cnt = 0;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_consume_cnt < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_consume_cnt %d. Should be [0, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_consume_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_wait_consume_info_locked(ctx, fd, share_consume_cnt, timeout, &result_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, strerror(-ret));
	}
	if ((timeout == 0) && (result_cnt > share_consume_cnt)) {
		ret = HB_MEM_ERR_WAIT_SHARE_FAILURE;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait for the consume count of the buffer with fd
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: buffer virtual address
 * @param[in] share_consume_cnt: the target consume count of the buffer
 * @param[in] timeout: the wait time
 * @param[out] result_cnt: the current consume count of the buffer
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
static int32_t mem_try_wait_consume_info_with_vaddr_locked(mem_manager_ctx_t * ctx,
			uint64_t virt_addr, int32_t share_consume_cnt, int64_t timeout,
			int32_t * result_cnt)
{
	int32_t ret;
	uint64_t buf_size;
	mem_osal_alloc_handle_t buf_handle;
	uint8_t *start_virt_addr;
	uint64_t phys_addr;
	int64_t flags;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	ret = mem_get_vaddr_info(ctx, virt_addr, &buf_size, &buf_handle, &start_virt_addr,
			&phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr(0x%llx) informaion(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INVALID_VADDR;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	ret = mem_osal_wait_consume_info(ctx->mem_alloc_fd, &buf_handle,
			share_consume_cnt, timeout, result_cnt);
	if (ret != 0) {
		if (ret != HB_MEM_ERR_TIMEOUT) {
			MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(%s).\n",
				MEM_TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		}
		return ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief wait for the consume count of the buffer with vaddr
 *
 * @param[in] virt_addr: buffer virtual address
 * @param[in] share_consume_cnt: the target consume count for the buffer
 * @param[in] timeout: the wait time
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INVALID_VADDR": The virtual address is abnormal. There is an abnormal virtual address
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_wait_consume_status_with_vaddr(uint64_t virt_addr, int32_t share_consume_cnt, int64_t timeout)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	int32_t result_cnt = 0;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virtual address.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (share_consume_cnt < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_consume_cnt %d. Should be [0, ).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_consume_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_wait_consume_info_with_vaddr_locked(ctx, virt_addr,
			share_consume_cnt, timeout, &result_cnt);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to wait share information(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	if ((timeout == 0) && (result_cnt > share_consume_cnt)) {
		ret = HB_MEM_ERR_WAIT_SHARE_FAILURE;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief check alloc graphic buffer group paramters
 *
 * @param[in] w: the Image width array
 * @param[in] h: the Image height array
 * @param[in] format: Image format array @mem_pixel_format_t
 * @param[in] flags: buffer flag array @mem_usage_t
 * @param[in] stride: Image horizontal span array
 * @param[in] vstride: Image vertical span array
 * @param[in] bitmap: the bitmap for graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
*/
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_check_graph_buf_group_paramters(int32_t *w, int32_t *h, int32_t *format, int64_t *flags,
						int32_t *stride, int32_t *vstride, uint32_t bitmap)
{
	int32_t ret = 0;
	uint32_t i;

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			if ((w[i] < 0) || (h[i] < 0)) {
				MEMLOG(ERR, "%s <%s:%d> Invalid w %d or h %d, error num %d\n",
					MEM_TAG, __FUNCTION__, __LINE__, w[i], h[i], i);
				return HB_MEM_ERR_INVALID_PARAMS;
			}

			if ((stride[i] < 0) || ((stride[i] != 0) && (stride[i] < w[i]))) {
				MEMLOG(ERR, "%s <%s:%d> Invalid stride %d. Should be 0 or [%d, ), error num %d\n",
					MEM_TAG, __FUNCTION__, __LINE__, stride[i], w[i], i);
				return HB_MEM_ERR_INVALID_PARAMS;
			}

			if ((vstride[i] < 0) || ((vstride[i] != 0) && (vstride[i] < h[i]))) {
				MEMLOG(ERR, "%s <%s:%d> Invalid stride %d. Should be 0 or [%d, ), error num %d\n",
					MEM_TAG, __FUNCTION__, __LINE__, vstride[i], h[i], i);
				return HB_MEM_ERR_INVALID_PARAMS;
			}

			if ((format[i] <= (int32_t)MEM_PIX_FMT_NONE) || (format[i] >= (int32_t)MEM_PIX_FMT_TOTAL)) {
				MEMLOG(ERR, "%s <%s:%d> Invalid format %d. Should be (%d, %d), error num %d\n",
					MEM_TAG, __FUNCTION__, __LINE__, format[i], MEM_PIX_FMT_NONE, MEM_PIX_FMT_TOTAL, i);
				return HB_MEM_ERR_INVALID_PARAMS;
			}
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief alloc graphic buffer group
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] w: the Image width array
 * @param[in] h: the Image height array
 * @param[in] format: Image format array @mem_pixel_format_t
 * @param[in] flags: buffer flag array @mem_usage_t
 * @param[in] stride: Image horizontal span array
 * @param[in] vstride: Image vertical span array
 * @param[out] buf_group: graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_alloc_graph_buf_group_locked(mem_manager_ctx_t *ctx,
			int32_t *w, int32_t *h, int32_t *format, int64_t *flags,
			int32_t *stride, int32_t *vstride, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret;
	uint32_t i;
	int64_t new_flags;
	uint32_t bitmap = buf_group->bit_map;
	int32_t group_id = 0;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	mem_tree_mem_node_t *node = NULL;
	pthread_mutex_t *alloc_mutex;
	int32_t alloc_fd;

	//check the input paramters
	ret = mem_check_graph_buf_group_paramters(w, h, format, flags, stride, vstride, bitmap);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Check graph buffer group paramters faild(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);

		return ret;
	}

	//cycle alloc graphic buffer
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			new_flags = (uint64_t)flags[i] &
					(~((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
			ret = mem_try_alloc_graph_buf_locked(ctx, w[i], h[i], format[i], new_flags,
							stride[i], vstride[i], &buf_group->graph_group[i]);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to allocate graphic buffer(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, ret);
				(void)mem_try_free_graph_buf_group_lock(ctx, buf_group, i);

				return ret;
			}
		}
	}

	//register graphic buffer group ，get group id
	alloc_fd = ctx->mem_alloc_fd;
	ret = mem_osal_register_graph_buf(alloc_fd, buf_group, &group_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to register graphic buffer group(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
		(void)mem_try_free_graph_buf_group_lock(ctx, buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);

		return HB_MEM_ERR_REGISTER_FAIL;
	}
	buf_group->group_id = group_id;

	alloc_mutex = &ctx->mem_alloc_mutex;
	//insert graph buffer group into rb-tree with key group id
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_graph_buf_groupid_tree(ctx, buf_group, &node);
	if (ret != 0) {
		(void)pthread_mutex_unlock(alloc_mutex);
		(void)mem_osal_unregister_graph_buf(alloc_fd, group_id);
		(void)mem_try_free_graph_buf_group_lock(ctx, buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic buffer group (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	} else {
		MEMLOG(TRACE, "%s <%s:%d> Insert graphic buffer group_id %d to tree 0x%lx with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id, &ctx->mem_node_groupid_tree, ctx->mem_alloc_fd);
	}
	__sync_fetch_and_add(&node->group_data->ref_cnt, 1);

	//insert group id into graphic buffer tree node
	ret = mem_insert_groupid_to_graph_buf_node(ctx, buf_group);
	if (ret != 0) {
		(void)mem_erase_tree_node(&ctx->mem_node_groupid_tree, node);
		(void)pthread_mutex_unlock(alloc_mutex);
		(void)mem_osal_unregister_graph_buf(alloc_fd, group_id);
		(void)mem_try_free_graph_buf_group_lock(ctx, buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic buffer group (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	return ret;
}

static int32_t mem_alloc_graph_buf_group_param_check(int32_t *w, int32_t *h, int32_t *format, int64_t *flags, int32_t *stride,
			int32_t *vstride, hb_mem_graphic_buf_group_t * buf_group, uint32_t bitmap)
{
	int32_t ret = 0;

	if ((w == NULL) || (h == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL w or h array.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (format == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL format array.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (flags == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL flags array.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((stride == NULL) || (vstride == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL stride or vstride array.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf_group.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (bitmap == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid bitmap.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_alloc_graph_buf_group(int32_t *w, int32_t *h, int32_t *format, int64_t *flags, int32_t *stride,
			int32_t *vstride, hb_mem_graphic_buf_group_t * buf_group, uint32_t bitmap)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;
	hb_mem_graphic_buf_group_t tmp_buf_group = {0, };

	ret = mem_alloc_graph_buf_group_param_check(w, h, format, flags, stride, vstride,
				buf_group, bitmap);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid bitmap.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	tmp_buf_group.bit_map = bitmap;
	ret = mem_try_alloc_graph_buf_group_locked(ctx, w, h, format, flags, stride, vstride, &tmp_buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate graphic buffer group (ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	} else {
		(void)memcpy(buf_group, &tmp_buf_group, sizeof(hb_mem_graphic_buf_group_t));
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_graph_buf_group(int32_t fd, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL fd.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_graph_buf_group_locked(ctx, fd, buf_group);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get graphic buffer group with fd(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_graph_buf_group_with_vaddr(uint64_t virt_addr, hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL vaddr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_graph_buf_group_with_vaddr_locked(ctx, virt_addr, buf_group);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get graphic buffer group with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get buffer and buffer type with vaddr
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] virt_addr: the vaddr of buffer
 * @param[out] type: the buffer type
 * @param[out] com_buf: the common buffer
 * @param[out] graph_buf: the graphic buffer
 * @param[out] graph_group: the graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 * @retval "HB_MEM_ERR_INVALID_FD": File handle exception
 * @retval "HB_MEM_ERR_TOO_MANY_FD": The number of file handles exceeds the maximum
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_get_buf_and_type_with_vaddr_locked(mem_manager_ctx_t *ctx, uint64_t virt_addr,
					hb_mem_buffer_type_t *type, hb_mem_common_buf_t *com_buf,
					hb_mem_graphic_buf_t *graph_buf, hb_mem_graphic_buf_group_t *graph_group)
{
	int32_t ret = 0, plane_idx = 0;
	mem_tree_mem_node_t * node;
	hb_mem_graphic_buf_t *tmp_buf;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr 0x%llx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		*com_buf = node->buf.com_buf;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		com_buf->offset = virt_addr - (uint64_t)node->buf.com_buf.virt_addr;
		*type = HB_MEM_BUFFER_TYPE_COMMON;
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_try_get_graph_buf_group_with_vaddr_locked(ctx, virt_addr, graph_group);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to get graph buf group with vaddr 0x%llx.\n",
					MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
				return HB_MEM_ERR_INVALID_VADDR;
			}
			(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
			*type = HB_MEM_BUFFER_TYPE_GRAPHIC_GROUP;
		} else {
			*graph_buf = node->buf.graph_buf;
			*type = HB_MEM_BUFFER_TYPE_GRAPHIC;
			plane_idx = node->plane_idx;
			tmp_buf = &node->buf.graph_buf;
			ret = mem_try_set_graph_buf_offset(virt_addr, graph_buf, tmp_buf, plane_idx);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Set offset for graphic buffer failed.\n",
					MEM_TAG, __FUNCTION__, __LINE__);
			}
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Error buffer type, please check the information.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
		*type = HB_MEM_BUFFER_TYPE_MAX;
		ret = HB_MEM_ERR_UNKNOWN;
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_buf_and_type_with_vaddr(uint64_t virt_addr, hb_mem_buffer_type_t *type, hb_mem_common_buf_t *com_buf,
					hb_mem_graphic_buf_t *graph_buf, hb_mem_graphic_buf_group_t *graph_group)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL vaddr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (type == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL type.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (com_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL com_buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (graph_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL graph_buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (graph_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL graph_group.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_get_buf_and_type_with_vaddr_locked(ctx, virt_addr, type, com_buf, graph_buf, graph_group);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get buffer and type with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_inc_com_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL;

	if ((buf->share_id == 0) && (buf->fd == 0)) {
		fd_node = NULL;
	} else {
		fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, buf->fd);
		if (fd_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd);
			return HB_MEM_ERR_INVALID_FD;
		}
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)buf->virt_addr);
	if (vaddr_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with vaddr 0x%lx.\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)buf->virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (fd_node != NULL)
		__sync_fetch_and_add(&fd_node->user_ref_cnt, 1);
	__sync_fetch_and_add(&vaddr_node->user_ref_cnt, 1);

	return ret;
}

static int32_t mem_try_dec_com_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_common_buf_t *buf,
					int32_t *user_ref_cnt)
{
	int32_t ret = 0, ref_cnt_fd = 0, ref_cnt_vaddr = 0;
	mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL;

	if ((buf->share_id == 0) && (buf->fd == 0)) {
		fd_node = NULL;
	} else {
		fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, buf->fd);
		if (fd_node == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd);
			return HB_MEM_ERR_INVALID_FD;
		}
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)buf->virt_addr);
	if (vaddr_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with vaddr 0x%lx.\n",
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)buf->virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ref_cnt_vaddr = __sync_sub_and_fetch(&vaddr_node->user_ref_cnt, 1);
	if (fd_node != NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ref_cnt_fd = __sync_sub_and_fetch(&fd_node->user_ref_cnt, 1);
		if (ref_cnt_fd != ref_cnt_vaddr) {
			__sync_fetch_and_add(&fd_node->user_ref_cnt, 1);
			__sync_fetch_and_add(&vaddr_node->user_ref_cnt, 1);
			MEMLOG(ERR, "%s <%s:%d> Fd_node ref cnt(%d) is not equal Vaddr_node ref cnt(%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ref_cnt_fd, ref_cnt_vaddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}
	*user_ref_cnt = ref_cnt_vaddr;

	return ret;
}

static int32_t mem_try_inc_graph_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_graphic_buf_t *buf)
{
	int32_t ret = 0, i, count;
	mem_tree_mem_node_t *fd_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL},
		*vaddr_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;

	for (i = 0; i < count; i++) {
		fd_node[i] = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, buf->fd[i]);
		if (fd_node[i] == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd[i]);
			return HB_MEM_ERR_INVALID_FD;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		vaddr_node[i] = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)buf->virt_addr[i]);
		if (vaddr_node[i] == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with vaddr 0x%lx.\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)buf->virt_addr[i]);
			return HB_MEM_ERR_INVALID_VADDR;
		}
	}

	for (i = 0; i < count; i++) {
		__sync_fetch_and_add(&fd_node[i]->user_ref_cnt, 1);
		__sync_fetch_and_add(&vaddr_node[i]->user_ref_cnt, 1);
	}

	return ret;
}

static int32_t mem_try_dec_graph_buf_user_consume_cnt(mem_manager_ctx_t *ctx, struct hb_mem_graphic_buf_t *buf,
					int32_t *user_ref_cnt)
{
	int32_t ret = 0, i, count;
	int32_t ref_cnt_fd = 0, ref_cnt_vaddr = 0;
	mem_tree_mem_node_t *fd_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL},
		*vaddr_node[MAX_GRAPHIC_BUF_COMP] = {NULL, NULL, NULL};

	count = (buf->is_contig != 0) ? 1 : buf->plane_cnt;

	for (i = 0; i < count; i++) {
		fd_node[i] = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, buf->fd[i]);
		if (fd_node[i] == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with fd %d.\n",
				MEM_TAG, __FUNCTION__, __LINE__, buf->fd[i]);
			return HB_MEM_ERR_INVALID_FD;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		vaddr_node[i] = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, (uint64_t)buf->virt_addr[i]);
		if (vaddr_node[i] == NULL) {
			MEMLOG(ERR, "%s <%s:%d> Fail to find common buf with vaddr 0x%lx.\n",
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				MEM_TAG, __FUNCTION__, __LINE__, (uint64_t)buf->virt_addr[i]);
			return HB_MEM_ERR_INVALID_VADDR;
		}
	}

	for (i = 0; i < count; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ref_cnt_fd = __sync_sub_and_fetch(&fd_node[i]->user_ref_cnt, 1);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ref_cnt_vaddr = __sync_sub_and_fetch(&vaddr_node[i]->user_ref_cnt, 1);
		if (ref_cnt_fd != ref_cnt_vaddr) {
			__sync_fetch_and_add(&fd_node[i]->user_ref_cnt, 1);
			__sync_fetch_and_add(&vaddr_node[i]->user_ref_cnt, 1);
			MEMLOG(ERR, "%s <%s:%d> Fd_node ref cnt(%d) is not equal Vaddr_node ref cnt(%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ref_cnt_fd, ref_cnt_vaddr);
			return HB_MEM_ERR_INVALID_PARAMS;
		}
	}
	*user_ref_cnt = ref_cnt_fd;

	return ret;
}

static int32_t mem_try_inc_user_consume_cnt_locked(mem_manager_ctx_t *ctx, int32_t hb_fd)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *fd_node = NULL;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, hb_fd);
	if (fd_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf node with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (fd_node->type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = fd_node->buf.com_buf;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support memory pool buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_FD;
		}
		ret = mem_try_inc_com_buf_user_consume_cnt(ctx, &com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to inc common buffer user consume count with fd:%d(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
		}
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
	} else if (fd_node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (fd_node->group_id > 0) {
			//graphic buffer group
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support for graphic buffer group with fd(%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
			return HB_MEM_ERR_INVALID_FD;
		} else {
			//graphif buffer
			graph_buf = fd_node->buf.graph_buf;
			ret = mem_try_inc_graph_buf_user_consume_cnt(ctx, &graph_buf);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to inc graphic buffer user consume count with fd:%d(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Buffer fd(%d) is not valid buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, hb_fd, fd_node->type);
		ret = HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_dec_user_consume_cnt_locked(mem_manager_ctx_t *ctx, int32_t hb_fd)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *fd_node = NULL;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t user_ref_cnt = -1;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	fd_node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, hb_fd);
	if (fd_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf node with fd %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	type = fd_node->type;
	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = fd_node->buf.com_buf;
		priv_com_handle = fd_node->priv_handle;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support memory pool buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_FD;
		}
		ret = mem_try_dec_com_buf_user_consume_cnt(ctx, &com_buf, &user_ref_cnt);
		if (ret != 0) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Fail to dec common buffer user consume count with fd:%d(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
			return HB_MEM_ERR_INVALID_FD;
		}
		if (user_ref_cnt == 0) {
			(void)mem_try_free_com_buf(ctx, fd_node);
		}
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
	} else if (type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (fd_node->group_id > 0) {
			//graphic buffer group
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support for graphic buffer group with fd(%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
			return HB_MEM_ERR_INVALID_FD;
		} else {
			//graphif buffer
			graph_buf = fd_node->buf.graph_buf;
			ret = mem_try_dec_graph_buf_user_consume_cnt(ctx, &graph_buf, &user_ref_cnt);
			if (ret != 0) {
				(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to dec graphic buffer user consume count with fd:%d(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, hb_fd, ret);
				return HB_MEM_ERR_INVALID_FD;
			}
			if (user_ref_cnt == 0) {
				ret = mem_try_free_graph_buf(ctx, fd_node, &priv_graph_handle[0],
							&priv_graph_handle[1], &priv_graph_handle[2]);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Buffer fd(%d) is not valid buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, hb_fd, type);
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (user_ref_cnt == 0) {
		if (type == HB_MEM_BUF_TYPE_COMMON) {
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_osal_free_graph_buf(ctx->mem_alloc_fd, &graph_buf, &priv_graph_handle[0],
					&priv_graph_handle[1], &priv_graph_handle[2]);
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_inc_user_consume_cnt(int32_t hb_fd)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (hb_fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_inc_user_consume_cnt_locked(ctx, hb_fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_dec_user_consume_cnt(int32_t hb_fd)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (hb_fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, hb_fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_dec_user_consume_cnt_locked(ctx, hb_fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_inc_user_consume_cnt_with_vaddr_locked(mem_manager_ctx_t *ctx, uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *vaddr_node = NULL;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	hb_mem_buf_type_t type;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (vaddr_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf node buf with vaddr 0x%lx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	type = vaddr_node->type;
	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = vaddr_node->buf.com_buf;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support memory pool buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_VADDR;
		}
		ret = mem_try_inc_com_buf_user_consume_cnt(ctx, &com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to inc common buffer user consume count with vaddr:0x%lx(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, virt_addr, ret);
			ret = HB_MEM_ERR_INVALID_VADDR;
		}
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
	} else if (type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (vaddr_node->group_id > 0) {
			//graphic buffer group
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support for graphic buffer group with vaddr(0x%lx).\n",
					MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
			return HB_MEM_ERR_INVALID_VADDR;
		} else {
			//graphif buffer
			graph_buf = vaddr_node->buf.graph_buf;
			ret = mem_try_inc_graph_buf_user_consume_cnt(ctx, &graph_buf);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to inc graphic buffer user consume count with vaddr(ret=0x%lx).\n",
					MEM_TAG, __FUNCTION__, __LINE__, virt_addr, ret);
				ret = HB_MEM_ERR_INVALID_VADDR;
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Buffer vaddr(0x%lx) is not valid buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, type);
		ret = HB_MEM_ERR_INVALID_VADDR;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_inc_user_consume_cnt_with_vaddr(uint64_t virt_addr)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_inc_user_consume_cnt_with_vaddr_locked(ctx, virt_addr);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get common buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_dec_user_consume_cnt_with_vaddr_locked(mem_manager_ctx_t *ctx, uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *vaddr_node = NULL;
	hb_mem_common_buf_t com_buf = {0, };
	hb_mem_graphic_buf_t graph_buf = {0, };
	int32_t user_ref_cnt = -1;
	hb_mem_buf_type_t type;
	mem_osal_alloc_handle_t priv_com_handle;
	mem_osal_alloc_handle_t priv_graph_handle[MAX_GRAPHIC_BUF_COMP] = { 0, };

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (vaddr_node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf node with vaddr 0x%lx.\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	type = vaddr_node->type;
	if (type == HB_MEM_BUF_TYPE_COMMON) {
		com_buf = vaddr_node->buf.com_buf;
		priv_com_handle = vaddr_node->priv_handle;
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support memory pool buffer.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_VADDR;
		}
		ret = mem_try_dec_com_buf_user_consume_cnt(ctx, &com_buf, &user_ref_cnt);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to dec common buffer user consume count with vaddr:0x%lx(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, virt_addr, ret);
			ret = HB_MEM_ERR_INVALID_VADDR;
		}
		if (user_ref_cnt == 0) {
			(void)mem_try_free_com_buf_with_vaddr(ctx, vaddr_node);
		}
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
	} else if (type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (vaddr_node->group_id > 0) {
			//graphic buffer group
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			MEMLOG(ERR, "%s <%s:%d> Not support for graphic buffer group with vaddr(0x%lx).\n",
					MEM_TAG, __FUNCTION__, __LINE__, virt_addr);
			return HB_MEM_ERR_INVALID_VADDR;
		} else {
			//graphif buffer
			graph_buf = vaddr_node->buf.graph_buf;
			ret = mem_try_dec_graph_buf_user_consume_cnt(ctx, &graph_buf, &user_ref_cnt);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to dec graphic buffer user consume count with vaddr(ret=0x%lx).\n",
					MEM_TAG, __FUNCTION__, __LINE__, virt_addr, ret);
				ret = HB_MEM_ERR_INVALID_VADDR;
			}
			if (user_ref_cnt == 0) {
				ret = mem_try_free_graph_buf_with_vaddr(ctx, vaddr_node, &priv_graph_handle[0],
							&priv_graph_handle[1], &priv_graph_handle[2]);
			}
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Buffer vaddr(0x%lx) is not valid buffer(type=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, virt_addr, type);
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	if (user_ref_cnt == 0) {
		if (type == HB_MEM_BUF_TYPE_COMMON) {
			ret = mem_osal_free_com_buf(ctx->mem_alloc_fd, &com_buf, &priv_com_handle);
		} else {
			ret = mem_osal_free_graph_buf(ctx->mem_alloc_fd, &graph_buf, &priv_graph_handle[0],
					&priv_graph_handle[1], &priv_graph_handle[2]);
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_dec_user_consume_cnt_with_vaddr(uint64_t virt_addr)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (virt_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL virt_addr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_dec_user_consume_cnt_with_vaddr_locked(ctx, virt_addr);
	if (ret != 0) {
		MEMLOG(INFO, "%s <%s:%d> Fail to get common buffer with vaddr(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}
	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_check_in_heap_carveout(uint64_t phy_addr, uint64_t len, int32_t *ion_ret)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_osal_check_in_heap_carveout(ctx->mem_alloc_fd, phy_addr, len, ion_ret);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to mem_try_get_process_info_locked(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static int32_t mem_try_import_dma_buf_with_shareid(mem_manager_ctx_t * ctx, int32_t share_id, hb_mem_common_buf_t * buf)
{
	int32_t ret;
	mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL, *mmap_node = NULL;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t out_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hbmem_tree_root_t *fd_tree = NULL, *vaddr_tree = NULL;
	int32_t alloc_fd = 0;
	pthread_mutex_t *alloc_mutex;

	alloc_fd = ctx->mem_alloc_fd;

	if (share_id == 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_id 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}
	
    ret = mem_osal_import_dma_buf_with_share_id(ctx->mem_alloc_fd, share_id, &out_buf, &priv_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import dam buf with shareid %d (%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__, share_id, 
			hb_mem_make_error_string(ret, mem_err_str, (size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_com_buf_fd_tree(ctx, &out_buf, priv_handle, &fd_node);
	if (ret != 0) {
		(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	fd_tree = &ctx->mem_node_fd_tree;
	vaddr_tree = &ctx->mem_node_vaddr_tree;
	// when the buffer is used as pool memory, don't insert its vaddr to tree
	ret = mem_insert_com_buf_vaddr_tree(ctx, &out_buf, priv_handle, &vaddr_node);
	if (ret != 0) {
		(void)mem_erase_tree_node(fd_tree, fd_node);
		(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	ret = mem_insert_com_buf_mmap_tree(ctx, &out_buf, priv_handle, &mmap_node);//仍然使用了fd作为索引
	if (ret != 0) {
		(void)mem_erase_tree_node(fd_tree, fd_node);
		(void)mem_erase_tree_node(vaddr_tree, vaddr_node);
		(void)mem_osal_free_com_buf(alloc_fd, &out_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			MEM_TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	if (fd_node != NULL) {
		(void)strncpy(fd_node->label, DEFAULT_TREE_NODE_LABLE, strlen(DEFAULT_TREE_NODE_LABLE) + 1ULL);
		fd_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
	}
	if (vaddr_node != NULL) {
		(void)strncpy(vaddr_node->label, DEFAULT_TREE_NODE_LABLE, strlen(DEFAULT_TREE_NODE_LABLE) + 1ULL);
		vaddr_node->label[TREE_NODE_LABLE_LEN - 1] = '\0';
	}

	(void)memcpy(buf, &out_buf, sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(alloc_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_import_dma_buf_with_shareid(int32_t share_id, hb_mem_common_buf_t * buf)
{
	int32_t ret;
	mem_manager_ctx_t * ctx;

	if (share_id == 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid share_id 0.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	// Don't use the memory pool flag
	ret = mem_try_import_dma_buf_with_shareid(ctx, share_id, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_set_com_buf_rw_permission(mem_manager_ctx_t * ctx, hb_mem_common_buf_t * com_buf,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0;

	ret = mem_osal_set_permission(ctx->mem_alloc_fd, com_buf->share_id, owner_flags, group_flags, other_flags);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to set permission for common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	return ret;
}

static int32_t mem_try_set_graph_buf_rw_permission(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_t * graph_buf,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0, i = 0;
	int32_t plane_cnt = 0, is_contig = 0;

	plane_cnt = graph_buf->plane_cnt;
	is_contig = graph_buf->is_contig;

	if (is_contig != 0) {
		ret = mem_osal_set_permission(ctx->mem_alloc_fd, graph_buf->share_id[0], owner_flags, group_flags, other_flags);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret);
		}
	} else {
		for (i = 0; i < plane_cnt; i++) {
			ret = mem_osal_set_permission(ctx->mem_alloc_fd, graph_buf->share_id[i], owner_flags, group_flags, other_flags);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, ret);
				break;
			}
		}
	}

	return ret;
}

static int32_t mem_try_set_graph_buf_group_rw_permission(mem_manager_ctx_t * ctx, int32_t group_id,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *group_node = NULL;
	hb_mem_graphic_buf_group_t buf_group = {0, };
	uint32_t bitmap, i = 0U;

	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, group_id);
	if (group_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id);
		return HB_MEM_ERR_INVALID_GROUPID;
	}

	bitmap = group_node->group_data->bitmap;
	//find graphic buffer group in group id rb-tree
	ret = mem_get_graph_buf_group_nolock(ctx, group_node, &buf_group);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buf with group_id %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id);
		return ret;
	}

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			ret = mem_try_set_graph_buf_rw_permission(ctx, &buf_group.graph_group[i], owner_flags, group_flags, other_flags);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer group(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, ret);

				return ret;
			}
		}
	}

	return ret;
}

static int32_t mem_try_set_buf_rw_permission(mem_manager_ctx_t * ctx, int32_t fd,
		int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd 0x%d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		ret = mem_try_set_com_buf_rw_permission(ctx, &node->buf.com_buf,
			owner_flags, group_flags, other_flags);
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			ret = mem_try_set_graph_buf_group_rw_permission(ctx, node->group_id,
				owner_flags, group_flags, other_flags);
		} else {
			ret = mem_try_set_graph_buf_rw_permission(ctx, &node->buf.graph_buf,
				owner_flags, group_flags, other_flags);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Error buffer type, please check the information.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_UNKNOWN;
	}

	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> set buf rw permission failed.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_set_buf_rw_permission(int32_t fd, int64_t owner_flags, int64_t group_flags, int64_t other_flags)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_set_buf_rw_permission(ctx, fd, owner_flags, group_flags, other_flags);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_set_com_buf_gid(mem_manager_ctx_t * ctx, hb_mem_common_buf_t * com_buf,
		gid_t hb_gid)
{
	int32_t ret = 0;

	ret = mem_osal_set_gid(ctx->mem_alloc_fd, com_buf->share_id, hb_gid);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to set permission for common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	return ret;
}

static int32_t mem_try_set_graph_buf_gid(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_t * graph_buf,
		gid_t hb_gid)
{
	int32_t ret = 0, i = 0;
	int32_t plane_cnt = 0, is_contig = 0;

	plane_cnt = graph_buf->plane_cnt;
	is_contig = graph_buf->is_contig;

	if (is_contig != 0) {
		ret = mem_osal_set_gid(ctx->mem_alloc_fd, graph_buf->share_id[0], hb_gid);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer(ret=%d).\n",
				MEM_TAG, __FUNCTION__, __LINE__, ret);
		}
	} else {
		for (i = 0; i < plane_cnt; i++) {
			ret = mem_osal_set_gid(ctx->mem_alloc_fd, graph_buf->share_id[i], hb_gid);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, ret);
				break;
			}
		}
	}

	return ret;
}

static int32_t mem_try_set_graph_buf_group_gid(mem_manager_ctx_t * ctx, int32_t group_id,
		gid_t hb_gid)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *group_node = NULL;
	hb_mem_graphic_buf_group_t buf_group = {0, };
	uint32_t bitmap, i = 0U;

	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, group_id);
	if (group_node == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf with groupid %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id);
		return HB_MEM_ERR_INVALID_GROUPID;
	}

	bitmap = group_node->group_data->bitmap;
	//find graphic buffer group in group id rb-tree
	ret = mem_get_graph_buf_group_nolock(ctx, group_node, &buf_group);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to get buf with group_id %d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, group_id);
		return ret;
	}

	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			ret = mem_try_set_graph_buf_gid(ctx, &buf_group.graph_group[i], hb_gid);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to set permission for graphic buffer group(ret=%d).\n",
					MEM_TAG, __FUNCTION__, __LINE__, ret);

				return ret;
			}
		}
	}

	return ret;
}

static int32_t mem_try_set_buf_gid(mem_manager_ctx_t * ctx, int32_t fd,
		gid_t hb_gid)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd 0x%d.\n",
			MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (node->type == HB_MEM_BUF_TYPE_COMMON) {
		ret = mem_try_set_com_buf_gid(ctx, &node->buf.com_buf, hb_gid);
	} else if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			ret = mem_try_set_graph_buf_group_gid(ctx, node->group_id, hb_gid);
		} else {
			ret = mem_try_set_graph_buf_gid(ctx, &node->buf.graph_buf, hb_gid);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Error buffer type, please check the information.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_UNKNOWN;
	}

	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> set buf gid failed.\n",
				MEM_TAG, __FUNCTION__, __LINE__);
	}
	(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_set_buf_gid(int32_t fd, gid_t hb_gid)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid fd %d.\n", MEM_TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (hb_gid < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid hb_gid %d.\n", MEM_TAG, __FUNCTION__, __LINE__, hb_gid);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_set_buf_gid(ctx, fd, hb_gid);
	if (ret != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Fail to get common buffer(ret=%d).\n",
			MEM_TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}
