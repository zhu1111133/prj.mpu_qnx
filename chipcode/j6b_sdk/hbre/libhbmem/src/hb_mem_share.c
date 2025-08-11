/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_share.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <string.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hb_mem_allocator.h"
#include "utils/mem_log.h"
#include "mem_allocator/mem_allocator_osal.h"

#define TAG "[MEM_SHARE]"
#define PAGE_SIZE 0x1000	/**< tha page size.*/

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the common buffer format.
 *
 * @param[in] buf: input common buffer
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
static int32_t mem_check_com_buf_valid(hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;

	ret = HB_MEM_ERR_INVALID_PARAMS;
#if 0
	if (buf->fd < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer fd %d. Should be [0, )\n",
			TAG, __FUNCTION__, __LINE__, buf->fd);
	} else if (buf->share_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer share id %lld. Should be (0, )\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id);
	} else if (buf->size == 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer size %llu. Should be (0, )\n",
			TAG, __FUNCTION__, __LINE__, buf->size);
	} else if (buf->virt_addr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer virtual address %p.\n",
			TAG, __FUNCTION__, __LINE__, buf->virt_addr);
	} else if (buf->phys_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer physical address %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr);
	} else {
		ret = 0;
	}
#endif
	if (buf->share_id <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer share id %d. Should be (0, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id);
	} else if (buf->size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer size %llu. Should be (0, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->size);
	} else if (buf->phys_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer physical address %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr);
	} else if (buf->offset >= buf->size) {
		MEMLOG(ERR, "%s <%s:%d> Invalid com buffer offset %llu. Should be [0, %llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->offset, buf->size);
	} else {
		ret = 0;
	}


	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the graph buffer rgb format.
 *
 * @param[in] buf: input graphic buffer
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
static int32_t mem_check_rgb_format_valid(hb_mem_graphic_buf_t * buf)
{
	int32_t ret, plane_cnt;
	size_t luma_size, total_size;

	if ((buf->format < (int32_t)MEM_PIX_FMT_RGB565) || (buf->format > (int32_t)MEM_PIX_FMT_BGRA)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer format %d. Should be [%d, %d].\n",
			TAG, __FUNCTION__, __LINE__,
			buf->format, MEM_PIX_FMT_RGB565, MEM_PIX_FMT_BGRA);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->is_contig != 1) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer contiguous flag %d. Should be 1.\n",
			TAG, __FUNCTION__, __LINE__, buf->is_contig);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	(void)mem_osal_get_rgb_info(buf->width, buf->height, buf->format,
				buf->stride, buf->vstride, &plane_cnt, &luma_size, &total_size);
	if ((plane_cnt == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->format, plane_cnt, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->plane_cnt != plane_cnt) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer plane count %d. Should be %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->plane_cnt, plane_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = HB_MEM_ERR_INVALID_PARAMS;
#if 0
	if (buf->virt_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer virtual address %p.\n",
			TAG, __FUNCTION__, __LINE__, buf->virt_addr[0]);
	} else if (buf->phys_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr[0]);
	} else if (buf->share_id[0] <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id %lld.\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id[0]);
	} else if (buf->fd[0] < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer fd %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->fd[0]);
	} else if (buf->size[0] != total_size) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->size[0], total_size);
	} else {
		ret = 0;
	}
#endif
	if (buf->share_id[0] <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id[0]);
	} else if (buf->phys_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr[0]);
	} else if (buf->size[0] != total_size) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->size[0], total_size);
	} else if (buf->offset[0] >= buf->size[0]) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer offset %llu. Should be [0, %llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->offset[0], buf->size[0]);
	} else {
		ret = 0;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the graph buffer yuv format.
 *
 * @param[in] buf: input graphic buffer
 * @param[in] i: planes index
 * @param[in] chroma_size: chroma size
 * @param[in] luma_size: luma size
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
static int32_t mem_check_yuv_buf_valid(hb_mem_graphic_buf_t * buf, int32_t i,
				size_t chroma_size, size_t luma_size)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS;

#if 0
	if ((buf->is_contig != 1) && (buf->share_id[i] <= 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id[%d] %lld.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->share_id[i]);
	} else if ((buf->is_contig == 1) && (i == 0) && (buf->share_id[i] <= 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id[%d] %lld.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->share_id[i]);
	} else if ((buf->is_contig != 1) && buf->fd[i] < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer fd[%d] %d.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->fd[i]);
	} else if ((buf->is_contig == 1) && (i == 0) && (buf->fd[0] < 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer fd[%d] %d.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->fd[i]);
	} else if (buf->size[i] != ((i == 0) ? luma_size : chroma_size)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size[%d] %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->size[i], ((i == 0) ? luma_size : chroma_size));
	} else if (buf->virt_addr[i] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer virtual address[%d] %p.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->virt_addr[i]);
	} else if (buf->phys_addr[i] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address[%d] 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->phys_addr[i]);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		break;
	}
#endif

	if ((buf->is_contig != 1) && (buf->share_id[i] <= 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id[%d] %d.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->share_id[i]);
	} else if ((buf->is_contig == 1) && (i == 0) && (buf->share_id[i] <= 0)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id[%d] %d.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->share_id[i]);
	} else if (buf->size[i] != ((i == 0) ? luma_size : chroma_size)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size[%d] %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->size[i], ((i == 0) ? luma_size : chroma_size));
	} else if (buf->phys_addr[i] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address[%d] 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, i, buf->phys_addr[i]);
	} else if (buf->offset[i] >= buf->size[i]) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer offset[%d] %llu. Should be [0, %llu).\n",
			TAG, __FUNCTION__, __LINE__, i, buf->offset[i], buf->size[i]);
	} else {
		ret = 0;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the graph buffer yuv format.
 *
 * @param[in] buf: input graphic buffer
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
static int32_t mem_check_yuv_format_valid(hb_mem_graphic_buf_t * buf)
{
	int32_t ret = HB_MEM_ERR_INVALID_PARAMS, planes = 0, i;
	size_t luma_size = 0, chroma_size = 0, total_size = 0;

	if (((buf->format < (int32_t)MEM_PIX_FMT_YUV420P) || (buf->format > (int32_t)MEM_PIX_FMT_YUV400)) &&
		((buf->format < (int32_t)MEM_PIX_FMT_YUV420P_10_8_8) || (buf->format > (int32_t)MEM_PIX_FMT_NV16_12_8_8))){
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer format %d. Should be [%d, %d] or [%d, %d].\n",
			TAG, __FUNCTION__, __LINE__,
			buf->format, MEM_PIX_FMT_YUV420P, MEM_PIX_FMT_YUV400, MEM_PIX_FMT_YUV420P_10_8_8, MEM_PIX_FMT_NV16_12_8_8);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	(void)mem_osal_get_ycbcr_info(buf, &planes, &luma_size, &chroma_size, &total_size);
	if ((planes == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->format, planes, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf->plane_cnt != planes) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer plane count %d. Should be %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->plane_cnt, planes);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if ((buf->is_contig != 0) && (buf->is_contig != 1)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer contiguous flag %d. Should be 0 or 1.\n",
			TAG, __FUNCTION__, __LINE__, buf->is_contig);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if ((planes == 1) && (buf->is_contig != 1)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer contiguous flag %d. Should be 1.\n",
			TAG, __FUNCTION__, __LINE__, buf->is_contig);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	for (i = 0; i < planes; i++) {
		ret = mem_check_yuv_buf_valid(buf, i, chroma_size, luma_size);
		if (ret != 0) {
			break;
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the graph buffer raw format.
 *
 * @param[in] buf: input graphic buffer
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
static int32_t mem_check_raw_format_valid(hb_mem_graphic_buf_t * buf)
{
	int32_t ret, plane_cnt;
	size_t luma_size, total_size;

	if ((buf->format < (int32_t)MEM_PIX_FMT_RAW8) || (buf->format > (int32_t)MEM_PIX_FMT_RAW24)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer format %d. Should be [%d, %d].\n",
			TAG, __FUNCTION__, __LINE__,
			buf->format, MEM_PIX_FMT_RAW8, MEM_PIX_FMT_RAW24);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->is_contig != 1) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer contiguous flag %d. Should be 1.\n",
			TAG, __FUNCTION__, __LINE__, buf->is_contig);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	(void)mem_osal_get_raw_info(buf->width, buf->height, buf->format,
				buf->stride, buf->vstride, &plane_cnt, &luma_size, &total_size);
	if ((plane_cnt == 0) || (luma_size == 0ULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid format %d(planes=%d or luma_size=%llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->format, plane_cnt, luma_size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (buf->plane_cnt != plane_cnt) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer plane count %d. Should be %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->plane_cnt, plane_cnt);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = HB_MEM_ERR_INVALID_PARAMS;
#if 0
	if (buf->virt_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer virtual address %p.\n",
			TAG, __FUNCTION__, __LINE__, buf->virt_addr[0]);
	} else if (buf->phys_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr[0]);
	} else if (buf->share_id[0] <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id %lld.\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id[0]);
	} else if (buf->fd[0] < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer fd %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->fd[0]);
	} else if (buf->size[0] != total_size) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->size[0], total_size);
	} else {
		ret = 0;
	}
#endif
	if (buf->share_id[0] <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer share id %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->share_id[0]);
	} else if (buf->phys_addr[0] == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer physical address 0x%llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->phys_addr[0]);
	} else if (buf->size[0] != total_size) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer size %llu. Should be %llu.\n",
			TAG, __FUNCTION__, __LINE__, buf->size[0], total_size);
	} else if (buf->offset[0] >= buf->size[0]) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer offset %llu. Should be [0, %llu).\n",
			TAG, __FUNCTION__, __LINE__, buf->offset[0], buf->size[0]);
	} else {
		ret = 0;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the graph buffer format.
 *
 * @param[in] buf: input graphic buffer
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t mem_check_graph_buf_valid(hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (buf->width <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer width %d. Should be (0, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->width);
	} else if (buf->height <= 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer height %d. Should be (0, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->height);
	} else if ((buf->format <= (int32_t)MEM_PIX_FMT_NONE) || (buf->format >= (int32_t)MEM_PIX_FMT_TOTAL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer format %d. Should be (%d, %d).\n",
			TAG, __FUNCTION__, __LINE__,
			buf->format, MEM_PIX_FMT_NONE, MEM_PIX_FMT_TOTAL);
	} else if ((buf->stride != 0) && (buf->stride < buf->width)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer stride %d. Should be 0 or [%d, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->stride, buf->width);
	} else if ((buf->vstride != 0) && (buf->vstride < buf->height)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer stride %d. Should be 0 or [%d, ).\n",
			TAG, __FUNCTION__, __LINE__, buf->vstride, buf->height);
#ifdef __linux__
	} else if ((((uint64_t)buf->flags & (uint64_t)HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF) != 0UL)
				&& (((uint64_t)buf->flags & (uint64_t)HB_MEM_USAGE_SG) != 0UL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer flags(0x%lx), HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF can't use with HB_MEM_USAGE_SG.\n",
			TAG, __FUNCTION__, __LINE__, buf->flags);
#endif
	} else {
		ret = 0;
	}

	if (ret != 0) {
		return ret;
	}

	if (buf->format <= (int32_t)MEM_PIX_FMT_BGRA) {
		ret = mem_check_rgb_format_valid(buf);
	} else if ((buf->format > (int32_t)MEM_PIX_FMT_BGRA) && (buf->format <= (int32_t)MEM_PIX_FMT_YUV400)){
		ret = mem_check_yuv_format_valid(buf);
	} else if ((buf->format > (int32_t)MEM_PIX_FMT_YUV400) && (buf->format <= (int32_t)MEM_PIX_FMT_RAW24)) {
		ret = mem_check_raw_format_valid(buf);
	} else {
		ret = mem_check_yuv_format_valid(buf);
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the shared memory of the common buffer and get the new common buffer information.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] buf: input common buffer
 * @param[out] out_buf: output common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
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
static int32_t mem_try_import_com_buf_locked(mem_manager_ctx_t * ctx,
				hb_mem_common_buf_t * buf, hb_mem_common_buf_t * out_buf)
{
	int32_t ret;
	size_t size_phy;
	mem_tree_mem_node_t *fd_node = NULL, *vaddr_node = NULL, *mmap_node = NULL;
	mem_osal_alloc_handle_t priv_handle;
	hb_mem_common_buf_t return_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;
	int32_t alloc_fd;

	alloc_fd = ctx->mem_alloc_fd;
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	ret = mem_osal_import_com_buf(alloc_fd, buf,
			&return_buf, &priv_handle, &size_phy);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return ret;
	}

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_com_buf_fd_tree(ctx, &return_buf, priv_handle, &fd_node);
	if (ret != 0) {
		(void)mem_osal_free_com_buf(alloc_fd, &return_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	ret = mem_insert_com_buf_vaddr_tree(ctx, &return_buf, priv_handle, &vaddr_node);
	if (ret != 0) {
		(void)mem_erase_tree_node(&ctx->mem_node_fd_tree, fd_node);
		(void)mem_osal_free_com_buf(alloc_fd, &return_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	ret = mem_insert_com_buf_mmap_tree(ctx, &return_buf, priv_handle, &mmap_node);
	if (ret != 0) {
		(void)mem_erase_tree_node(&ctx->mem_node_fd_tree, fd_node);
		(void)mem_erase_tree_node(&ctx->mem_node_vaddr_tree, vaddr_node);
		(void)mem_osal_free_com_buf(alloc_fd, &return_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)memcpy(out_buf, &return_buf, sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(alloc_mutex);

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Success to import common buffer"
			"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx).\n",
			TAG, __FUNCTION__, __LINE__,
			return_buf.virt_addr, return_buf.phys_addr, return_buf.fd,
			return_buf.share_id, return_buf.size, return_buf.flags);
	}
#endif

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Import the shared memory of the common buffer and get the new common buffer information.
 *
 * @param[in] buf: input common buffer
 * @param[out] out_buf: output common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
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
int32_t hb_mem_import_com_buf(hb_mem_common_buf_t * buf, hb_mem_common_buf_t * out_buf)
{
	int32_t ret = 0;
	hb_mem_common_buf_t in_buf = { 0, };
	mem_manager_ctx_t * ctx;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (out_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL out_buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	ret = mem_check_com_buf_valid(buf);
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	in_buf = *buf;
	// Don't use the memory pool flag
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	in_buf.flags = (uint64_t)in_buf.flags & (~(uint64_t)
		((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
	ret = mem_try_import_com_buf_locked(ctx, &in_buf, out_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import common buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the shared memory of the graphic buffer and get the new graphic buffer information.
 *
 * @param[in] ctx: input graphic buffer
 * @param[in] buf: input graphic buffer
 * @param[out] out_buf: output graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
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
static int32_t mem_try_import_graph_buf_locked(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_t * buf, hb_mem_graphic_buf_t * out_buf)
{
	int32_t ret;
	size_t size_phy = 0;
	mem_osal_alloc_handle_t priv_handle[MAX_GRAPHIC_BUF_COMP] = {0ULL, };
	hb_mem_graphic_buf_t return_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_osal_import_graph_buf(ctx->mem_alloc_fd, buf, &return_buf,
			&priv_handle[0], &priv_handle[1], &priv_handle[2], &size_phy);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return ret;
	}

	ret = mem_try_insert_graph_buf_node(ctx, &return_buf, priv_handle[0], priv_handle[1], priv_handle[2]);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graph buffer node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		(void)mem_osal_free_graph_buf(ctx->mem_alloc_fd, &return_buf,
			&priv_handle[0], &priv_handle[1], &priv_handle[2]);
		return ret;
	}

	*out_buf = return_buf;

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		for (i = 0; i < return_buf.plane_cnt; i++) {
			MEMLOG(TRACE, "%s <%s:%d> Success to import graphic buffer"
				"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx).\n",
				TAG, __FUNCTION__, __LINE__,
				return_buf.virt_addr[i], return_buf.phys_addr[i], return_buf.fd[i],
				return_buf.share_id[i], return_buf.size[i], return_buf.flags);
		}
	}
#endif

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Import the shared memory of the graphic buffer and get the new graphic buffer information.
 *
 * @param[in] buf: input graphic buffer
 * @param[out] out_buf: output graphic buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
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
int32_t hb_mem_import_graph_buf(hb_mem_graphic_buf_t * buf, hb_mem_graphic_buf_t * out_buf)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (out_buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL out_buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	ret = mem_check_graph_buf_valid(buf);
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_import_graph_buf_locked(ctx, buf, out_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import graphic buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the shared memory of the common buffer and get the new common buffer information with paddr.
 *
 * @param[in] ctx: the module manager struct 
 * @param[in] phys_addr: physical address
 * @param[in] size: buffer size
 * @param[in] flag: memory flags
 * @param[out] out_buf: output common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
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
static int32_t mem_try_import_com_buf_with_paddr_locked(mem_manager_ctx_t * ctx, uint64_t phys_addr,
				uint64_t size, uint64_t flag, hb_mem_common_buf_t *out_buf)
{
	int32_t ret = 0;
	mem_osal_alloc_handle_t priv_handle;
	mem_tree_mem_node_t *vaddr_node = NULL;
	hb_mem_common_buf_t in_buf = { 0, };
	hb_mem_common_buf_t return_buf = { 0, };
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;

	in_buf.phys_addr = phys_addr;
	in_buf.size = size;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	in_buf.flags = flag;
	ret = mem_osal_import_com_buf_without_shareid(ctx->mem_alloc_fd, &in_buf,
			&return_buf, &priv_handle);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_com_buf_vaddr_tree(ctx, &return_buf, priv_handle, &vaddr_node);
	if (ret != 0) {
		(void)mem_osal_free_com_buf(ctx->mem_alloc_fd, &return_buf, &priv_handle);
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to update memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)memcpy(out_buf, &return_buf, sizeof(hb_mem_common_buf_t));
	(void)pthread_mutex_unlock(alloc_mutex);

#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Success to import common buffer"
			"(vaddr=%p, paddr=0x%llx, fd=%d, share_id=%d, size=%llu, flags=0x%llx).\n",
			TAG, __FUNCTION__, __LINE__,
			return_buf.virt_addr, return_buf.phys_addr, return_buf.fd,
			return_buf.share_id, return_buf.size, return_buf.flags);
	}
#endif

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Import the shared memory of the common buffer and get the new common buffer information with paddr.
 *
 * @param[in] phys_addr: physical address
 * @param[in] size: buffer size
 * @param[in] flags: memory flags
 * @param[out] buf: output common buffer
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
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
int32_t hb_mem_import_com_buf_with_paddr(uint64_t phys_addr,
			uint64_t size, int64_t flags, hb_mem_common_buf_t *buf)
{
	int32_t ret = 0;
	int64_t new_flags;
	mem_manager_ctx_t * ctx;

	if (phys_addr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL phys_addr.\n", TAG, __FUNCTION__, __LINE__);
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

	// Don't use the memory pool flag
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	new_flags = (uint64_t)flags & (~((uint64_t)HB_MEM_USAGE_MEM_POOL | (uint64_t)HB_MEM_USAGE_MEM_SHARE_POOL));
	ret = mem_try_import_com_buf_with_paddr_locked(ctx, phys_addr, size, (uint64_t)new_flags, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import common buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Use the system's dma to complete the copy operation of data in two hbmem memory spaces
 *
 * @param[in] ctx: the module manager struct
 * @param[in] dst_vaddr: Start address of target hbmem space
 * @param[in] src_vaddr: Start address of source hbmem space
 * @param[in] size: Memory space size to be copied
 *
 * @retval "=0": succeed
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
static int32_t mem_try_dma_copy_locked(mem_manager_ctx_t * ctx,
				uint64_t dst_vaddr, uint64_t src_vaddr, uint64_t size)
{
	int32_t ret;
	uint64_t dst_offset, src_offset, dst_buf_size, src_buf_size;
	int64_t flags;
	mem_osal_alloc_handle_t dst_buf_handle, src_buf_handle;
	uint8_t *dst_start_virt_addr, *src_start_virt_addr;
	uint64_t dst_start_phys_addr, src_start_phys_addr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;
	int32_t alloc_fd;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_get_vaddr_info(ctx, dst_vaddr, &dst_buf_size, &dst_buf_handle, &dst_start_virt_addr,
			&dst_start_phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr informaion(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INVALID_VADDR;
	}
#ifdef __linux__
	if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_SG) != 0UL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> HB_MEM_USAGE_SG buffer don't support dma.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
#endif

	ret = mem_get_vaddr_info(ctx, src_vaddr, &src_buf_size, &src_buf_handle, &src_start_virt_addr,
			&src_start_phys_addr, &flags);
	if (ret != 0) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to get vaddr informaion(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return HB_MEM_ERR_INVALID_VADDR;
	}
#ifdef __linux__
	if (((uint64_t)flags & (uint64_t)HB_MEM_USAGE_SG) != 0UL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> HB_MEM_USAGE_SG buffer don't support dma.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
#endif
	alloc_fd = ctx->mem_alloc_fd;
	mem_osal_allocator_inc_ref(alloc_fd, &dst_buf_handle);
	mem_osal_allocator_inc_ref(alloc_fd, &src_buf_handle);
	(void)pthread_mutex_unlock(alloc_mutex);

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	dst_offset = dst_vaddr - (uint64_t)dst_start_virt_addr;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	src_offset = src_vaddr - (uint64_t)src_start_virt_addr;

	if ((size > (dst_buf_size - dst_offset))
			|| (size > (src_buf_size - src_offset))) {
		(void)mem_osal_allocator_dec_ref(alloc_fd, &dst_buf_handle);
		(void)mem_osal_allocator_dec_ref(alloc_fd, &src_buf_handle);
		MEMLOG(ERR, "%s <%s:%d> Memcpy size too large!!\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_VADDR;
	}
	if (size < (uint64_t)PAGE_SIZE) {
		(void)hb_mem_invalidate_buf_with_vaddr(src_vaddr, size);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)memcpy((void *)dst_vaddr, (void *)src_vaddr, size);
		(void)hb_mem_flush_buf_with_vaddr(dst_vaddr, size);
		(void)mem_osal_allocator_dec_ref(alloc_fd, &dst_buf_handle);
		(void)mem_osal_allocator_dec_ref(alloc_fd, &src_buf_handle);
		return 0;
	}
	ret = mem_osal_dma_copy(alloc_fd, dst_start_phys_addr + dst_offset,
			src_start_phys_addr + src_offset, size, &dst_buf_handle, &src_buf_handle);
	if (ret != 0) {
		MEMLOG(WARN, "%s <%s:%d> Fail to do dma copy(%s). Using memcpy instead\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		(void)hb_mem_invalidate_buf_with_vaddr(src_vaddr, size);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		(void)memcpy((void *)dst_vaddr, (void *)src_vaddr, size);
		(void)hb_mem_flush_buf_with_vaddr(dst_vaddr, size);
	}
	(void)mem_osal_allocator_dec_ref(alloc_fd, &dst_buf_handle);
	(void)mem_osal_allocator_dec_ref(alloc_fd, &src_buf_handle);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Use the system's dma to complete the copy operation of data in two hbmem memory spaces
 *
 * @param[in] dst_vaddr: Start address of target hbmem space
						 range: (0, ); default: 0
 * @param[in] src_vaddr: Start address of source hbmem space
						 range: (0, ); default: 0
 * @param[in] size: Memory space size to be copied
					range: (0, ); default: 0
 *
 * @retval "=0": succeed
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
int32_t hb_mem_dma_copy(uint64_t dst_vaddr, uint64_t src_vaddr, uint64_t size)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (dst_vaddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL dst_vaddr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (src_vaddr == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL src_vaddr.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (size == 0ULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid buf size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_try_dma_copy_locked(ctx, dst_vaddr, src_vaddr, size);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dma copy buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_inc_com_buf_consume_cnt_locked(mem_manager_ctx_t * ctx,
				hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *node = NULL;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, buf->fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->fd);
		return HB_MEM_ERR_INVALID_FD;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	ret = mem_osal_inc_com_buf_consume_cnt(ctx->mem_alloc_fd, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_inc_com_buf_consume_cnt(hb_mem_common_buf_t * buf)
{
	int32_t ret = 0;
	hb_mem_common_buf_t in_buf = { 0, };
	mem_manager_ctx_t * ctx;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	ret = mem_check_com_buf_valid(buf);
	if (ret != 0) {
		return ret;
	}

	if (((uint64_t)buf->flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
		MEMLOG(ERR, "%s <%s:%d> this interface don't support for pool and share pool.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	in_buf = *buf;
	ret = mem_try_inc_com_buf_consume_cnt_locked(ctx, &in_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import common buffer consume cnt(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_dec_graph_buf_group_consume_cnt_lock(mem_manager_ctx_t * ctx,
							hb_mem_graphic_buf_group_t * buf_group, int32_t max_index)
{
	int32_t ret = 0;
	uint32_t i, j;
	uint32_t bitmap = buf_group->bit_map;
	hb_mem_graphic_buf_t graph_buf[HB_MEM_MAXIMUM_GRAPH_BUF] = {0};
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	for (i = 0; i < (uint32_t)max_index; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			mem_tree_mem_node_t * node;
			int32_t fd = buf_group->graph_group[i].fd[0];

			node = mem_search_mem_node_with_fd(&ctx->mem_node_fd_tree, fd);
			if (node == NULL) {
				(void)pthread_mutex_unlock(alloc_mutex);
				MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
					TAG, __FUNCTION__, __LINE__, fd);
				return HB_MEM_ERR_INVALID_FD;
			}
			graph_buf[i] = node->buf.graph_buf;
			ret = mem_osal_dec_graph_buf_consume_cnt(ctx->mem_alloc_fd, &graph_buf[i]);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to free memory consume cnt %d(%s).\n",
					TAG, __FUNCTION__, __LINE__, i,
					hb_mem_make_error_string(ret, mem_err_str,
					sizeof(mem_err_str)/sizeof(mem_err_str[0])));
				for (j = 0; j < i; j++) {
					if ((bitmap & ((uint32_t)1U << j)) != 0U) {
						(void)mem_osal_inc_graph_buf_consume_cnt(ctx->mem_alloc_fd,
											&graph_buf[j]);
					}
				}
				(void)pthread_mutex_unlock(alloc_mutex);
				return ret;
			}
		}
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	return ret;
}

static int32_t mem_dec_graph_buf_group_consume_cnt(mem_manager_ctx_t * ctx, int32_t fd)
{
	int32_t ret = 0;
	hb_mem_graphic_buf_group_t buf_group;

	ret = mem_try_get_graph_buf_group_locked(ctx, fd, &buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf group with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	ret = mem_dec_graph_buf_group_consume_cnt_lock(ctx, &buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dec graph buf group consume cnt with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

static int32_t mem_dec_graph_buf_group_consume_cnt_with_vaddr(mem_manager_ctx_t * ctx, uint64_t virt_addr)
{
	int32_t ret = 0;
	hb_mem_graphic_buf_group_t buf_group;

	ret = mem_try_get_graph_buf_group_with_vaddr_locked(ctx, virt_addr, &buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find graph buf group with vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	ret = mem_dec_graph_buf_group_consume_cnt_lock(ctx, &buf_group, HB_MEM_MAXIMUM_GRAPH_BUF);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dec graph buf group consume cnt with vaddr 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	return ret;
}

static int32_t mem_try_dec_consume_cnt_locked(mem_manager_ctx_t * ctx, int32_t fd)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_dec_graph_buf_group_consume_cnt(ctx, fd);
		} else {
			graph_buf = node->buf.graph_buf;
			(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
			ret = mem_osal_dec_graph_buf_consume_cnt(ctx->mem_alloc_fd, &graph_buf);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free memory consume cnt(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			return ret;
		}
	} else if (node->type == HB_MEM_BUF_TYPE_COMMON){
		com_buf = node->buf.com_buf;
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			MEMLOG(ERR, "%s <%s:%d> this interface don't support for pool and share pool.\n",
				TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_PARAMS;
		}

		ret = mem_osal_dec_com_buf_consume_cnt(ctx->mem_alloc_fd, &com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free memory consume cnt(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				sizeof(mem_err_str)/sizeof(mem_err_str[0])));
			return ret;
		}
	} else {
		(void)pthread_mutex_unlock(&ctx->mem_alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to check buffer type.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_dec_consume_cnt(int32_t fd)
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

	ret = mem_try_dec_consume_cnt_locked(ctx, fd);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to dec common buffer consume cnt(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_dec_consume_cnt_with_vaddr_locked(mem_manager_ctx_t * ctx, uint64_t virt_addr)
{
	int32_t ret = 0;
	mem_tree_mem_node_t * vaddr_node, *node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	hb_mem_common_buf_t com_buf;
	hb_mem_graphic_buf_t graph_buf;
	int32_t fd;
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	vaddr_node = mem_search_mem_node_with_vaddr(&ctx->mem_node_vaddr_tree, virt_addr);
	if (vaddr_node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with vaddr %llx.\n",
			TAG, __FUNCTION__, __LINE__, virt_addr);
		return HB_MEM_ERR_INVALID_VADDR;
	}

	fd = vaddr_node->buf.com_buf.fd;
	node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, fd);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, fd);
		return HB_MEM_ERR_INVALID_FD;
	}

	if (node->type == HB_MEM_BUF_TYPE_GRAPHIC) {
		if (node->group_id > 0) {
			(void)pthread_mutex_unlock(alloc_mutex);
			ret = mem_dec_graph_buf_group_consume_cnt_with_vaddr(ctx, virt_addr);
		} else {
			graph_buf = node->buf.graph_buf;
			(void)pthread_mutex_unlock(alloc_mutex);
			ret = mem_osal_dec_graph_buf_consume_cnt(ctx->mem_alloc_fd, &graph_buf);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free memory consume cnt(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
	} else if (node->type == HB_MEM_BUF_TYPE_COMMON){
		com_buf = node->buf.com_buf;
		(void)pthread_mutex_unlock(alloc_mutex);
		if (((uint64_t)com_buf.flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
			MEMLOG(ERR, "%s <%s:%d> this interface don't support for pool and share pool.\n",
				TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INVALID_PARAMS;
		}

		ret = mem_osal_dec_com_buf_consume_cnt(ctx->mem_alloc_fd, &com_buf);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to free memory consume cnt(%s).\n",
				TAG, __FUNCTION__, __LINE__,
				hb_mem_make_error_string(ret, mem_err_str,
				(size_t)HB_MEM_ERR_MAX_STR_SIZE));
			return ret;
		}
	} else {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to check buffer type.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_FD;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_dec_consume_cnt_with_vaddr(uint64_t virt_addr)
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

	ret = mem_try_dec_consume_cnt_with_vaddr_locked(ctx, virt_addr);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import common buffer consume cnt(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

static int32_t mem_try_inc_graph_buf_consume_cnt_locked(mem_manager_ctx_t * ctx,
				hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	mem_tree_mem_node_t *node = NULL;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];
	pthread_mutex_t *alloc_mutex;

	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(alloc_mutex);
	node = mem_search_mem_node_with_fd(&ctx->mem_node_mmap_tree, buf->fd[0]);
	if (node == NULL) {
		(void)pthread_mutex_unlock(alloc_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find buf with fd %d.\n",
			TAG, __FUNCTION__, __LINE__, buf->fd[0]);
		return HB_MEM_ERR_INVALID_FD;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	ret = mem_osal_inc_graph_buf_consume_cnt(ctx->mem_alloc_fd, buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import memory(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return ret;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_inc_graph_buf_consume_cnt(hb_mem_graphic_buf_t * buf)
{
	int32_t ret = 0;
	hb_mem_graphic_buf_t in_buf = { 0, };
	mem_manager_ctx_t * ctx;

	if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	ret = mem_check_graph_buf_valid(buf);
	if (ret != 0) {
		return ret;
	}

	if (((uint64_t)buf->flags & (uint64_t)HB_MEM_USAGE_MEM_POOL) != 0UL) {
		MEMLOG(ERR, "%s <%s:%d> this interface don't support for pool and share pool.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	in_buf = *buf;
	ret = mem_try_inc_graph_buf_consume_cnt_locked(ctx, &in_buf);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import graph buffer consume cnt(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check graphic buffer group information
 *
 * @param[in] buf_group: the in graphic buffer group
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
static int32_t mem_check_graph_buf_group_valid(hb_mem_graphic_buf_group_t *buf_group)
{
	int32_t ret = 0;
	uint32_t bitmap, i;

	if (buf_group->bit_map == 0U) {
		MEMLOG(ERR, "%s <%s:%d> bitmap in graphic buffer group can be %d.\n",
					TAG, __FUNCTION__, __LINE__, buf_group->bit_map);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf_group->group_id < 0) {
		MEMLOG(ERR, "%s <%s:%d> group id in graphic buffer group can be %d.\n",
					TAG, __FUNCTION__, __LINE__, buf_group->group_id);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	bitmap = buf_group->bit_map;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			ret = mem_check_graph_buf_valid(&buf_group->graph_group[i]);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to check graphic buffer %d(%d).\n",
					TAG, __FUNCTION__, __LINE__, i, ret);
				return ret;
			}
		}
	}

	return ret;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mem_import_and_register_graph_buf_group(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t *in_group,
							hb_mem_graphic_buf_group_t *out_group, int32_t group_id)
{
	int32_t ret = 0, tmp_group_id = group_id;
	pthread_mutex_t *alloc_mutex;
	uint32_t i;
	uint32_t bitmap;
	hb_mem_graphic_buf_group_t tmp_group = {0};
	mem_tree_mem_node_t *node = NULL;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	alloc_mutex = &ctx->mem_alloc_mutex;
	bitmap = in_group->bit_map;
	tmp_group.bit_map = bitmap;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			ret = mem_try_import_graph_buf_locked(ctx, &in_group->graph_group[i],
					&tmp_group.graph_group[i]);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to allocate graphic buffer(ret=%d), index:%d.\n",
					TAG, __FUNCTION__, __LINE__, ret, i);
				(void)mem_try_free_graph_buf_group_lock(ctx, &tmp_group, i);

				return ret;
			}
		}
	}

	//register graphic buffer group ，get group id
	ret = mem_osal_register_graph_buf(ctx->mem_alloc_fd, &tmp_group, &tmp_group_id);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to register graphic buffer group(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		(void)mem_try_free_graph_buf_group_lock(ctx, &tmp_group, HB_MEM_MAXIMUM_GRAPH_BUF);

		return HB_MEM_ERR_REGISTER_FAIL;
	}
	tmp_group.group_id = tmp_group_id;

	//insert graph buffer group into rb-tree with key group id
	(void)pthread_mutex_lock(alloc_mutex);
	ret = mem_insert_graph_buf_groupid_tree(ctx, &tmp_group, &node);
	if (ret != 0) {
		(void)pthread_mutex_unlock(alloc_mutex);
		(void)mem_osal_unregister_graph_buf(ctx->mem_alloc_fd, tmp_group_id);
		(void)mem_try_free_graph_buf_group_lock(ctx, &tmp_group, HB_MEM_MAXIMUM_GRAPH_BUF);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic buffer group (%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return ret;
	}
	__sync_fetch_and_add(&node->group_data->ref_cnt, 1);

	//insert group id into graphic buffer tree node
	ret = mem_insert_groupid_to_graph_buf_node(ctx, &tmp_group);
	if (ret != 0) {
		(void)mem_erase_tree_node(&ctx->mem_node_groupid_tree, node);
		(void)pthread_mutex_unlock(alloc_mutex);
		(void)mem_osal_unregister_graph_buf(ctx->mem_alloc_fd, tmp_group_id);
		(void)mem_try_free_graph_buf_group_lock(ctx, &tmp_group, HB_MEM_MAXIMUM_GRAPH_BUF);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert graphic buffer group (%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			(size_t)HB_MEM_ERR_MAX_STR_SIZE));
		return ret;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	*out_group = tmp_group;

	return ret;
}

static void mem_set_graphic_buf_group_offset(hb_mem_graphic_buf_group_t *in_group,
							hb_mem_graphic_buf_group_t *out_group)
{
	int32_t j;
	uint32_t i;
	uint32_t bitmap;

	bitmap = out_group->bit_map;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			for (j = 0; j < out_group->graph_group[i].plane_cnt; j++) {
				out_group->graph_group[i].offset[j] = in_group->graph_group[i].offset[j];
			}
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief import graphic buffer group
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion, fd red-black tree node
 * @param[in] in_group: the in graphic buffer group
 * @param[out] out_group: the import out graphic buffer group
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_try_import_graph_buf_group_locked(mem_manager_ctx_t * ctx, hb_mem_graphic_buf_group_t *in_group,
							hb_mem_graphic_buf_group_t *out_group)
{
	int32_t ret = 0, group_id, hb_fd = -1;
	hb_mem_graphic_buf_group_t tmp_group = {0};
	mem_tree_mem_node_t *group_node = NULL;
	pthread_mutex_t *alloc_mutex;
	uint32_t bitmap_mask;

	//whether group id in group id tree
	group_id = in_group->group_id;
	alloc_mutex = &ctx->mem_alloc_mutex;
	(void)pthread_mutex_lock(&ctx->mem_group_mutex);
	(void)pthread_mutex_lock(alloc_mutex);
	group_node = mem_search_mem_node_with_groupid(&ctx->mem_node_groupid_tree, group_id);
	if (group_node != NULL) {
		bitmap_mask = (1U << HB_MEM_MAXIMUM_GRAPH_BUF) - 1U;

		if ((group_node->group_data->bitmap & bitmap_mask) != 
			(in_group->bit_map & bitmap_mask)) {
			MEMLOG(ERR, "%s <%s:%d> invalid input bitmap 0x%x, should be 0x%x.\n",
				TAG, __FUNCTION__, __LINE__, in_group->bit_map, group_node->group_data->bitmap);
			(void)pthread_mutex_unlock(alloc_mutex);
			(void)pthread_mutex_unlock(&ctx->mem_group_mutex);
			return HB_MEM_ERR_INVALID_PARAMS;
		}

		//add graphic buffer group node ref
		ret = mem_get_graph_buf_group_nolock(ctx, group_node, &tmp_group);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Get graph buf group failed.\n",
				TAG, __FUNCTION__, __LINE__, hb_fd);
			(void)pthread_mutex_unlock(alloc_mutex);
			(void)pthread_mutex_unlock(&ctx->mem_group_mutex);
			return ret;
		}
		tmp_group.bit_map = in_group->bit_map;
		tmp_group.group_id = group_id;

		ret = mem_osal_import_graph_buf_group(ctx->mem_alloc_fd, in_group);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Import graph buf group with groupid %d.\n",
				TAG, __FUNCTION__, __LINE__, group_id);
			(void)pthread_mutex_unlock(alloc_mutex);
			(void)pthread_mutex_unlock(&ctx->mem_group_mutex);
			return ret;
		}
		(void)__sync_fetch_and_add(&group_node->group_data->ref_cnt, 1);
		(void)pthread_mutex_unlock(alloc_mutex);
		(void)pthread_mutex_unlock(&ctx->mem_group_mutex);

		mem_set_graphic_buf_group_offset(in_group, &tmp_group);

		*out_group = tmp_group;
		return ret;
	}
	(void)pthread_mutex_unlock(alloc_mutex);

	ret = mem_import_and_register_graph_buf_group(ctx, in_group, out_group, group_id);
	if (ret < 0) {
		MEMLOG(ERR, "%s <%s:%d> Import and register graph buf group failed.\n",
				TAG, __FUNCTION__, __LINE__);
	}
	(void)pthread_mutex_unlock(&ctx->mem_group_mutex);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_import_graph_buf_group(hb_mem_graphic_buf_group_t *in_group, hb_mem_graphic_buf_group_t *out_group)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (in_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL in group.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (out_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL out group.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_check_graph_buf_group_valid(in_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer parameters.\n", TAG, __FUNCTION__, __LINE__);
		mem_manager_dec_ref(ctx);
		return ret;
	}

	ret = mem_try_import_graph_buf_group_locked(ctx, in_group, out_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to import graphic buffer(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase graphic buffer group consume count
 *
 * @param[in] ctx: Contains the handle obtained by opening/dev/ion, fd red-black tree node
 * @param[in] buf_group: the graphic buffer group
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
static int32_t mem_inc_graph_buf_group_consume_cnt_lock(mem_manager_ctx_t *ctx, hb_mem_graphic_buf_group_t * buf_group)
{
	int32_t ret = 0;
	uint32_t i, j;
	uint32_t bitmap;

	bitmap = buf_group->bit_map;
	for (i = 0; i < (uint32_t)HB_MEM_MAXIMUM_GRAPH_BUF; i++) {
		if ((bitmap & ((uint32_t)1U << i)) != 0U) {
			ret = mem_try_inc_graph_buf_consume_cnt_locked(ctx, &buf_group->graph_group[i]);
			if (ret != 0) {
				MEMLOG(ERR, "%s <%s:%d> Fail to inc memory consume cnt %d(%d).\n",
					TAG, __FUNCTION__, __LINE__, i, ret);
				for (j = 0; j < i; j++) {
					if ((bitmap & ((uint32_t)1U << j)) != 0U) {
						(void)mem_osal_dec_graph_buf_consume_cnt(ctx->mem_alloc_fd,
											&buf_group->graph_group[j]);
					}
				}
				return ret;
			}
		}
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_inc_graph_buf_group_consume_cnt(hb_mem_graphic_buf_group_t * buf_group)
{
	int32_t ret = 0;
	mem_manager_ctx_t * ctx;

	if (buf_group == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	if (buf_group->bit_map == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid bitmap %x.\n",
			TAG, __FUNCTION__, __LINE__, buf_group->bit_map);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ret = mem_check_graph_buf_group_valid(buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid graphic buffer parameters.\n", TAG, __FUNCTION__, __LINE__);

		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	ret = mem_inc_graph_buf_group_consume_cnt_lock(ctx, buf_group);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Inc graphic buffer group consume count failed.\n",
			TAG, __FUNCTION__, __LINE__);
	}
	mem_manager_dec_ref(ctx);

	return ret;
}
