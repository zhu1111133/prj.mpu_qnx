//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_allocator_qnx.c 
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
#ifdef __linux__
#include "./mem_allocator/linux/ion.h"
#endif
#include "hb_mem_allocator.h"

#define MEM_TAG "[MEM_ALLOCATOR_QNX]"

static int32_t mem_get_graph_buffer_group_nolock(mem_manager_ctx_t *ctx, mem_tree_mem_node_t *group_node,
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
	ret = mem_get_graph_buffer_group_nolock(ctx, group_node, &buf_group);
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
	ret = mem_get_graph_buffer_group_nolock(ctx, group_node, &buf_group);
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

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int hb_mem_get_ion_fd(void)
{
	return mem_manager_get_ctx()->mem_alloc_fd;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief get the hbmem version
 *
 * @param[out] major: Major version number
 * @param[out] minor: Minor version number
 * @param[out] patch_version: Patch version number
 *
 * @retval "0": succeed
 * @retval "-1": failed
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hbmem_version(uint32_t *major, uint32_t *minor, uint32_t *patch_version)
{
	int32_t ret = -1;

	if (hb_mem_get_version(major, minor, patch_version) == 0) {
		ret = 0;
	}

	return ret;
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch_version)
{
	int32_t ret = 0;

	if ((major == NULL) || (minor == NULL) || (patch_version == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL ptr.\n", MEM_TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	*major = USER_API_VERSION_MAJOR;
	*minor = USER_API_VERSION_MINOR;
	*patch_version = USER_API_VERSION_PATCH;

	return ret;
}
