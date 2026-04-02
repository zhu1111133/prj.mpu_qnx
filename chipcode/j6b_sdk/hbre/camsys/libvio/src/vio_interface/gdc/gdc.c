//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include <errno.h>
#include "j6_gdc.h"
#include "hbn_vpf_interface.h"
#include "vpf_inter_interface.h"
#include "gdc_vnode.h"

/**
 * @file gdc.c
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief print hb memory buffer information
 *
 * @param[in] hb_mem_graphic_buf_t *buf: hb memory buffer
 * @param[in] uint32_t line: function line
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void print_com_buf(hb_mem_graphic_buf_t *buf, uint32_t line)
{
	vio_log("line:%d fd:%d sfd:%d flag:%ld size:%lu vaddr:%p paddr:%lx\n", line, buf->fd[0], buf->share_id[0],
		buf->flags, buf->size[0], buf->virt_addr[0], buf->phys_addr[0]);
	vio_log("line:%d width:%d height:%d stride:%d vstride:%d plane_cnt:%d \n", line, buf->width, buf->height,
		buf->stride, buf->vstride, buf->plane_cnt);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release gdc buffer to driver
 *
 * @param[in] const gdc_entity_t *handle: gdc entity handle
 * @param[in] const hb_vio_buffer_t * buf: gdc buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t gdc_vnode_release_image(const gdc_entity_t *handle, const hb_vio_buffer_t *buf)
{
	vnode_entity_t *vnode;
	uint32_t ochn_id = 0;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_t *vnode_image_tmp;
	int32_t buf_index;
	int32_t ret;

	vnode = magic_fd_trans_vnode(handle->gdc_vnode_fd);
	if (vnode != NULL) {
		vio_dbg("vnode != NULL\n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			if (buf_mgr->image == NULL) {
				/*! <explain> gdc buffer release failed*/
				vio_err("buf_mgr image is NULL");
				return -HB_VIO_GDC_FREE_BUF_FAIL;
			}
			buf_index = buf->img_info.buf_index;
			if (buf_index >= (int32_t)buf_mgr->num_buffers) {
				vio_err("buffer index = %d, invaid, num_buffers =%d\n", buf_index, buf_mgr->num_buffers);
				return -HB_VIO_GDC_FREE_BUF_FAIL;
			}
			vio_dbg("buf_mgr != NULL,bufferindex = %d\n", buf_index);
			vnode_image_tmp = &(buf_mgr->image[buf_index]);

			ret = hbn_vnode_releaseframe(handle->gdc_vnode_fd, 0, vnode_image_tmp);
			if (ret < 0) {
				/*! <explain> gdc buffer release failed*/
				vio_err("hbn vnode release frame failed [ret=%d]", ret);
				return -HB_VIO_GDC_FREE_BUF_FAIL;
			}
		} else {
			/*! <explain> get gdc vnode buffer manager is null*/
			vio_err("buf_mgr == NULL\n");
			return -HB_VIO_GDC_GET_VNODE_MGR_NULL;
		}
	} else {
		/*! <explain> get gdc vnode is null*/
		vio_err("vnode == NULL\n");
		return -HB_VIO_GDC_GET_VNODE_NULL;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief align up 16 for input value
 *
 * @param[in] uint32_t value_for_align: value for align
 * @param[out] None
 *
 * @retval aligned up 16 value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static uint32_t align_up16(uint32_t value_for_align)
{
	uint32_t tmp;
	tmp = (((value_for_align) + (ALIGN_WIDTH_16)-1u) & (~((ALIGN_WIDTH_16)-1u)));
	return tmp;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief update gdc binary to gdc entity and gdc vnode
 *
 * @param[in] gdc_entity_t *handle: gdc entity handle
 * @param[in] const char *cfg_buf: gdc binary config buffer
 * @param[in] uint64_t cfg_size: gdc binary config buffer size 
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t gdc_update_binary(gdc_entity_t *handle, const char *cfg_buf, uint64_t cfg_size)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	gdc_settings_t gdc_set;
	hbn_vnode_handle_t gdc_vnode_fd;
	hb_mem_common_buf_t gdc_cfg_buf;

	if ((handle == NULL) || (cfg_buf == NULL)) {
		/*! <explain> gdc cfg_buf or handle was null*/
		vio_err("gdc cfg_buf or handle was null\n");
		hb_utils_send_sfmu_msg(EventIdGdcBinaryErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (cfg_buf == NULL) {
			return -HB_VIO_GDC_SET_CFG_NULL;
		}
		return -HB_VIO_GDC_NULL_POINTER;
	}

	if ((cfg_size == 0u) || (cfg_size > BINARY_ALLOC_SIZE)) {
		/*! <explain> gdc cfg bin size was invaild*/
		vio_err("gdc cfg bin size %lu was invaild, limit:%lu .\n", cfg_size, BINARY_ALLOC_SIZE);
		handle->gdc_bin.config_size = 0;
		hb_utils_send_sfmu_msg(EventIdGdcBinaryErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_GDC_SET_CFG_SIZE_INVALID;
	}
	pipe_id = handle->pipeline_id;

	if (handle->gdc_bin.vaddr == NULL) {
		/*! <explain> gdc bin buf was null:not alloc*/
		vio_err("Pipe %u gdc bin buf was null, update failed.\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcBinaryErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_GDC_CFG_BIN_NULL;
	}

	(void)memset((void *)handle->gdc_bin.vaddr, 0, BINARY_ALLOC_SIZE);
	(void)memcpy((void *)handle->gdc_bin.vaddr, (const void *)cfg_buf, cfg_size);
	handle->gdc_bin.config_size = cfg_size;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = buffer_mgr_ion_buffer_cache_invalid((uint64_t)handle->gdc_bin.vaddr, BINARY_ALLOC_SIZE);
	if (ret < 0) {
		ret = -HB_VIO_GDC_UPDATE_FAIL;
		/*! <explain> gdc bin buf cache invaild failed: size error or not cached buffer */
		vio_err("Pipe %u gdc bin buf cache invaild failed.\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcBinaryErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1, VPMC);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = buffer_mgr_ion_buffer_cache_flush((uint64_t)handle->gdc_bin.vaddr, BINARY_ALLOC_SIZE);
	if (ret < 0) {
		ret = -HB_VIO_GDC_UPDATE_FAIL;
		/*! <explain> gdc bin buf cache flush failed: size error or not cached buffer */
		vio_err("Pipe %u gdc bin buf flush failed.\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcBinaryErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1, VPMC);
		return ret;
	}

	gdc_vnode_fd = handle->gdc_vnode_fd;
	vio_log("Pipe %u gdc_vnode_fd = 0x%lx\n", pipe_id, gdc_vnode_fd);
	memset(&gdc_set, 0, sizeof(gdc_settings_t));
	ret = hbn_vnode_get_attr(gdc_vnode_fd, &gdc_set);
	if (ret < 0) {
		/*! <explain> hbn_vnode_get_attr failed*/
		vio_err("hbn vnode get attr failed [ret=%d]", ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = hb_mem_get_com_buf_with_vaddr((uint64_t)handle->gdc_bin.vaddr, &gdc_cfg_buf);
	if (ret < 0) {
		vio_err("Pipe %u, get common buf fail,vaddr=%p\n", pipe_id, handle->gdc_bin.vaddr);
		return -HB_VIO_GET_HBMEM_BUFFER_FAIL;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	gdc_set.gdc_config.config_addr = (uint64_t)handle->gdc_bin.vaddr;
	gdc_set.gdc_config.config_size = (uint32_t)handle->gdc_bin.config_size;
	gdc_set.binary_ion_id = gdc_cfg_buf.share_id;
	gdc_set.binary_offset = gdc_cfg_buf.offset;
	vio_log("Pipe %u cfg virt addr=%p,share id =%d,offset= %lu, magicNumer =0x%d\n", pipe_id, handle->gdc_bin.vaddr,
		gdc_set.binary_ion_id, gdc_set.binary_offset, gdc_set.magicNumber);
	vio_log("pipe:%u GDC Input wxh=%ux%u,stride=%u,Plane=%u "
		" GDC output wxh=%ux%u, stride=%u,cfg addr %lx,cfg size:%u .\n",
		pipe_id, gdc_set.gdc_config.input_width, gdc_set.gdc_config.input_height,
		gdc_set.gdc_config.input_stride, gdc_set.gdc_config.total_planes, gdc_set.gdc_config.output_width,
		gdc_set.gdc_config.output_height, gdc_set.gdc_config.output_stride, gdc_set.gdc_config.config_addr,
		gdc_set.gdc_config.config_size);

	ret = hbn_vnode_set_attr_ex(gdc_vnode_fd, &gdc_set);
	if (ret < 0) {
		/*! <explain> hbn_vnode_set_attr failed*/
		vio_err("hbn vnode set attr failed [ret=%d]", ret);
		return ret;
	}
	vio_log("Pipe %u gdc bin size(%lu) update done.\n", pipe_id, cfg_size);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief alloc gdc binary
 *
 * @param[in] gdc_binary_t *bin: gdc binary pointer
 * @param[out] gdc_binary_t *bin: allocated gdc binary
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static int32_t gdc_alloc_binary(gdc_binary_t *bin)
{
	int32_t ret;

	ret = vpm_hb_mem_alloc_phy((uint32_t)BINARY_ALLOC_SIZE, &bin->fd, GDC_FB_BUFFER_MASK, &bin->vaddr, &bin->config_paddr, (BOOL)0);
	if (ret < 0) {
		/*! <explain> gdc cfg bin alloc was failed:no memory or other */
		vio_err("gdc cfg bin alloc was failed\n");
		return -HB_VIO_GDC_ALLOC_BIN_FAIL;
	}
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief create gdc entity
 *
 * @param[in] uint32_t pipeline_id: pipeline id 
 * @param[out] None
 *
 * @retval handle of gdc entity: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

gdc_entity_t *gdc_entity_create(uint32_t pipeline_id)
{
	gdc_entity_t *me;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	me = (gdc_entity_t *)osal_malloc(sizeof(gdc_entity_t)); /*PRQA S 5118 */
	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(gdc_entity_t));
		me->pipeline_id = pipeline_id;
	} else {
		/*! <explain> gdc entity create failed:no memory*/
		vio_err("gdc_public_entity_create failed\n");
	}

	return me;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief destroy gdc entity
 *
 * @param[in] gdc_entity_t *handle: gdc entity handle
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void gdc_entity_destroy(gdc_entity_t *handle)
{
	uint32_t pipeline_id;
	if (handle == NULL) {
		vio_log("gdc_entity_destroy in but null\n");
		return;
	}
	pipeline_id = handle->pipeline_id;
	buffer_mgr_destroy(handle->fb_buffer_mgr);
	handle->fb_buffer_mgr = NULL;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)handle); /*PRQA S 5118*/
	vio_log("pipe:%u gdc_entity_destroy.\n", pipeline_id);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief parse gdc config from json file
 *
 * @param[in] const void *root: json root node
 * @param[out] gdc_cfg_t *cfg: gdc config
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t gdc_entity_parser_config(const cJSON *root, gdc_cfg_t *cfg)
{
	int32_t ret;
	if ((NULL == root) || (NULL == cfg)) {
		/*! <explain> */
		vio_err("Null cfg set in gdc_entity_parser_config");
		hb_utils_send_sfmu_msg(EventIdGdcParseErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (NULL == cfg)
			return -HB_VIO_GDC_CFG_NULL_POINTER;
		else
			return -HB_VIO_GDC_JSON_ROOT_NULL_POINTER;
	}
	ret = gdc_node_parser_config(root, cfg);
	if (ret < 0) {
		return -HB_VIO_GDC_INVALID_CONFIG;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief calculate gdc buffer size
 *
 * @param[in] const gdc_cfg_t * cfg: gdc config
 * @param[in] BOOL align_enable: need align or not
 * @param[out] buf_offset_t * buf_offset: buffer offset
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static uint32_t gdc_calc_buf_size(const gdc_cfg_t *cfg, buf_offset_t *buf_offset)
{
	uint32_t w, h;
	uint32_t size;
	uint32_t base_addr = 0;

	if ((cfg == NULL) || (buf_offset == NULL)) {
		/*! <explain> cfg is null or buffer offset is null*/
		vio_warn("sgdc_calc invaild param\n");
		hb_utils_send_sfmu_msg(EventIdGdcCaluateSizeErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return 0;
	}

	//out put size can be small than input in customer mode
	//buf alloc as input size

	w = cfg->input_width;
	h = cfg->input_height;

	//GDC request output width 16 align
	//Eg:
	//In 1920x1080 -0 rotate-> Out 1920x1080
	//In 1920x1080 -90 rotate->Out 1088x1920
	//In 1080x1920 -0 rotate-> Out 1088x1920
	//In 1080x1920 -90 rotate->Out 1920x1080
	//here the init alloc we don't know the rotate info
	//alloc w,h both 16 align

	buf_offset->width = w;
	buf_offset->height = h;
	//there no stride setting request in Gdc register
	buf_offset->stride_size = buf_offset->width *
		((cfg->format == GDC_SIGIB_Y10_UV88_FORMAT || cfg->format == GDC_SIGIB_Y12_UV88_FORMAT) ? 2u : 1u);
	size = buf_offset->stride_size * buf_offset->height;

	buf_offset->offset[0] = base_addr;
	base_addr = size;
	buf_offset->offset[1] = base_addr;
	base_addr += size >> 1;
	vio_dbg("Gdc cfg In(%dx%d)buf alloc adjust(%dx%d)size: y:%u total:%u \n", w, h, buf_offset->width,
		buf_offset->height, buf_offset->offset[1], base_addr);
	return base_addr;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init cache config for gdc buffer manager
 *
 * @param[in] const gdc_entity_t * handle:gdc entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: gdc buffer type
 * @param[out] buffer_mgr_t *buf_mgr: gdc buffer manager
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static void gdc_buf_mgr_init_cache_config(const gdc_entity_t *handle, buffer_mgr_t *buf_mgr, VIO_DATA_TYPE_E data_type)
{
	if (handle->cfg.in_buf_noncached == 1u && data_type == HB_VIO_GDC_FEEDBACK_SRC_DATA) {
		buf_mgr->buffer_no_cached = (BOOL)1;
	}
	if (handle->cfg.out_buf_noncached == 1u && data_type == HB_VIO_GDC_DATA) {
		buf_mgr->buffer_no_cached = (BOOL)1;
	}
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init gdc buffer manager
 *
 * @param[in] const gdc_entity_t * handle: gdc entity handle
 * @param[in] VIO_DATA_TYPE_E type: manage buffer type
 * @param[out] None
 *
 * @retval handle of buffer manager: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static buffer_mgr_t *gdc_buf_mgr_init(const gdc_entity_t *handle, VIO_DATA_TYPE_E type)
{
	int32_t ret = 0;
	int32_t format = -1;
	uint32_t buf_size;
	buf_offset_t buf_offset = { 0 };
	uint32_t buf_num;
	buffer_mgr_t *buf_mgr;
	const gdc_cfg_t *cfg;
	VIO_DATA_TYPE_E data_type;

	if (handle == NULL) {
		/*! <explain> Gdc handle was not created*/
		vio_err("Gdc handle was not created \n");
		hb_utils_send_sfmu_msg(EventIdGdcBufManagerInitErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}
	cfg = &handle->cfg;

	if (cfg->fb_buf_num > (uint32_t)HB_VIO_GDC_FB_BUFF_MAX_NUM || cfg->buf_num > (uint32_t)HB_VIO_GDC_BUFF_MAX_NUM) {
		/*! <explain> invalid input out buffer number*/
		
		vio_err("gdc input out buffer number %d, %d is invalid \n", cfg->fb_buf_num, cfg->buf_num);
		return NULL;
	}

	switch (type) {
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
		buf_num = cfg->fb_buf_num;
		break;
	default:
		/*! <explain> invalid gdc data type*/
		vio_err("invalid gdc data type %d \n", (int32_t)type);
		ret = -1;
		break;
	}

	if (ret < 0) {
		/*! <explain> invalid gdc data type*/
		vio_err("invalid gdc data type %d \n", (int32_t)type);
		hb_utils_send_sfmu_msg(EventIdGdcBufManagerInitErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}

	buf_size = gdc_calc_buf_size(cfg, &buf_offset);
	if (buf_size == 0u) {
		/*! <explain> calculate gdc buf size error*/
		vio_err("Gdc buf size err, w x h= (%u x %u).\n", buf_offset.width, buf_offset.height);
		return NULL;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if(cfg->format == GDC_SIGIB_Y8_UV88_FORMAT)
		format = (int32_t)MEM_PIX_FMT_NV12;
	else if (cfg->format == GDC_SIGIB_Y10_UV88_FORMAT)
		format = (int32_t)MEM_PIX_FMT_NV12_10_8_8;
	else if (cfg->format == GDC_SIGIB_Y12_UV88_FORMAT)
		format = (int32_t)MEM_PIX_FMT_NV12_12_8_8;
	else {
		vio_err("Invalid format %d.\n", cfg->format);
		return NULL;
	}
#else
	format = (int32_t)MEM_PIX_FMT_NV12;
#endif

	buf_mgr = buffer_mgr_create(handle->pipeline_id, data_type);
	if (buf_mgr != NULL) {
		gdc_buf_mgr_init_cache_config(handle, buf_mgr, data_type);
		ret = buffer_mgr_init(buf_mgr, buf_num);
		if (ret == 0) {
			ret = buffer_mgr_ion_alloc(buf_mgr, (void *)&buf_offset, format);
			if (ret < 0) {
				/*! <explain> Gdc buffer_mgr_alloc failed*/
				vio_err("Gdc buffer_mgr_alloc failed , Do deinit\n");
				//buffer_mgr_ion_free(buf_mgr); NEED FREE IN ION ALLOC FAILED
				buffer_mgr_deinit(buf_mgr);
				buffer_mgr_destroy(buf_mgr);
				buf_mgr = NULL;
			}
		} else {
			buffer_mgr_destroy(buf_mgr);
			buf_mgr = NULL;
		}
	} else {
		/*! <explain> Gdc buf mgr create failed:no memory or invalid data type*/
		vio_err("pipe:%u Gdc buf mgr %d create failed.\n", handle->pipeline_id, (int32_t)type);
		hb_utils_send_sfmu_msg(EventIdGdcBufManagerInitErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return NULL;
	}

	return buf_mgr;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init gdc entity
 *
 * @param[in] gdc_entity_t *handle: gdc entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t gdc_entity_init(gdc_entity_t *handle)
{
	int32_t ret;

	if (handle == NULL) {
		/*! <explain> Gdc handle was not created*/
		vio_err("Gdc handle was not created \n");
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GDC_NULL_POINTER;
	}

	uint32_t pipe_id = handle->pipeline_id;

	/*mutex will destroy in entity deinit*/
	(void)pthread_mutex_init(&handle->mutex, NULL);

	if (handle->cfg.fb_buf_num != 0u) {
		handle->fb_buffer_mgr = gdc_buf_mgr_init(handle, HB_VIO_GDC_FEEDBACK_SRC_DATA);
		if (handle->fb_buffer_mgr == NULL) {
			vio_log("Pipe:%u gdc buf mgr init fail\n", pipe_id);
			hbn_vnode_close(handle->gdc_vnode_fd);
			hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_4,
					       EVENT_ERROR_LEVEL_1, VPMC);
			return -HB_VIO_GDC_ALLOC_FEEDBACK_BUF_FAIL;
		}
	} else {
		handle->fb_buffer_mgr = NULL;
	}
	ret = gdc_alloc_binary(&handle->gdc_bin);
	if (ret < 0) {
		/*! <explain> gdc alloc binary failed*/
		vio_err("Pipe:%u Gdc alloc binary failed\n", pipe_id);
		return -HB_VIO_GDC_ALLOC_BINARY_FAIL;
	}
	ret = hbn_vnode_get_attr(handle->gdc_vnode_fd, &handle->gdc_set);
	if (ret < 0) {
		/*! <explain> hbn_vnode_get_attr failed*/
		vio_err("hbn vnode get attr failed [ret=%d]", ret);
		return -HB_VIO_GDC_GET_VNODE_NULL;
	}
	vio_log("Pipe:%u Gdc entity init done.\n", pipe_id);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief deinit gdc entity
 *
 * @param[in] gdc_entity_t *handle: gdc entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t gdc_entity_deinit(gdc_entity_t *handle)
{
	int32_t ret = 0;
	gdc_binary_t *bin;
	uint32_t pipe_id;
	if (handle == NULL) {
		/*! <explain> gdc handle was invaild*/
		vio_err("gdc handle was invaild\n");
		hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GDC_NULL_POINTER;
	}

	pipe_id = handle->pipeline_id;

	bin = &handle->gdc_bin;
	if (bin->fd > 0) {
		ret = vpm_hb_mem_buf_free(&bin->fd, (uint32_t)BINARY_ALLOC_SIZE, &bin->vaddr);
		if (ret < 0) {
			/*! <explain> gdc cfg bin buf free failed:fd is invalid or other*/
			vio_err("Pipe:%u  gdc cfg bin buf free failed\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_6,
					       EVENT_ERROR_LEVEL_1, VPMC);
			ret = -HB_VIO_GDC_FREE_BUF_FAIL;
		}
	} else {
		/*! <explain> gdc cfg bin buf free skip:fd is 0*/
		vio_warn("Pipe:%u  gdc cfg bin buf free skip\n", pipe_id);
	}
	vio_log("Pipe:%u  free gdc cfg bin done.\n", pipe_id);

	if (handle->fb_buffer_mgr != NULL) {
		ret = buffer_mgr_ion_free(handle->fb_buffer_mgr);
		if (ret < 0) {
			/*! <explain> gdc fb buf mgr free failed*/
			vio_err("Pipe:%u  gdc fb buf mgr free failed\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdGdcEntityInitDeinitErr, __LINE__, SUB_EVENT_NUMBER_8,
					       EVENT_ERROR_LEVEL_1, VPMC);
			ret = -HB_VIO_GDC_FREE_BUF_FAIL;
		}
		buffer_mgr_deinit(handle->fb_buffer_mgr);
		buffer_mgr_destroy(handle->fb_buffer_mgr);
		handle->fb_buffer_mgr = NULL;
	}
	vio_log("Pipe:%u  free gdc fb buf done.\n", pipe_id);

	(void)pthread_mutex_destroy(&handle->mutex);
	vio_log("Pipe:%u  Gdc deinit done.\n", pipe_id);
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief release gdc buffer
 *
 * @param[in] const gdc_entity_t *handle: gdc entity handle
 * @param[in] const hb_vio_buffer_t * buf: gdc buffer
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t gdc_entity_put_buf(const gdc_entity_t *handle, const hb_vio_buffer_t *buf)
{
	int32_t ret = 0;
	buffer_mgr_t *buf_mgr;
	uint32_t pipe_id;
	VIO_DATA_TYPE_E data_type;
	hbn_vnode_image_t free_img;

	if ((handle == NULL) || (buf == NULL)) {
		/*! <explain> handle was null or buffer is null*/
		vio_err("input parameter was null \n");
		hb_utils_send_sfmu_msg(EventIdGdcPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_GDC_NULL_POINTER;
		else
			return -HB_VIO_GDC_BUF_NULL;
	}

	memset(&free_img, 0, sizeof(hbn_vnode_image_t));
	pipe_id = handle->pipeline_id;
	data_type = buf->img_info.data_type;

	switch (data_type) {
	case HB_VIO_GDC_DATA:
		ret = gdc_vnode_release_image(handle, buf);
		if (ret < 0) {
			/*! <explain> gdc_vnode_release_image failed*/
			vio_err("gdc vnode release image failed [ret=%d]", ret);
			return ret;
		}
		break;
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		buf_mgr = handle->fb_buffer_mgr;
		ret = buffer_mgr_put_done_buf(buf_mgr, buf);
		if (ret < 0) {
			ret = -HB_VIO_GDC_FREE_BUF_FAIL;
			/*! <explain> gdc put done buffer failed*/
			vio_err("pipe:%u  gdc put done buf failed.\n", pipe_id);
		}
		break;
	default:
		/*! <explain> invalid gdc buf type*/
		vio_err("invalid gdc buf type:%d \n", (int32_t)data_type);
		ret = -HB_VIO_GDC_INVALID_DATATYPE;
		break;
	}

	if (ret < 0) {
		hb_utils_send_sfmu_msg(EventIdGdcPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
		return ret;
	}

	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get gdc buffer
 *
 * @param[in] const gdc_entity_t *handle: gdc entity handle
 * @param[in] VIO_DATA_TYPE_E data_type: gdc buffer type
 * @param[out] void *data: gdc buffer pointer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t gdc_entity_get_buf(const gdc_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data)
{
	int32_t ret = 0;
	uint32_t pipe_id;
	buf_node_t *buf_node;
	buffer_mgr_t *buf_mgr;
	hb_vio_buffer_t *buf;
	hbn_vnode_image_t out_img;

	if ((handle == NULL) || (data == NULL)) {
		/*! <explain> gdc handle or data is null*/
		vio_err("gdc param was null.\n");
		hb_utils_send_sfmu_msg(EventIdGdcPutGetBufErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1, VPMC);
		if (handle == NULL)
			return -HB_VIO_GDC_NULL_POINTER;
		else
			return -HB_VIO_GDC_BUF_NULL;
	}
	pipe_id = handle->pipeline_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	buf = (hb_vio_buffer_t *)data;
	vio_dbg("Pipe:%u gdc get buf type:%d \n", pipe_id, (int32_t)data_type);
	switch (data_type) {
	case HB_VIO_GDC_FEEDBACK_SRC_DATA:
		buf_mgr = handle->fb_buffer_mgr;
		if (buf_mgr != NULL) {
			(void)pthread_mutex_lock(&buf_mgr->lock);
			/*Cast pointer queue_node(First member of buf_node_t) as buf_node_t*/
			buf_node = (buf_node_t *)buffer_mgr_buf_dequeue(buf_mgr, BUFFER_AVAILABLE, MGR_NO_LOCK);
			if (buf_node != NULL) {
				ret = buffer_mgr_buf_enqueue(buf_mgr, &buf_node->node, BUFFER_USER, MGR_NO_LOCK);
				if (ret < 0) {
					/*! <explain> buffer enqueue fail*/
					vio_warn("pipe:%u gdc queue buf missing", pipe_id);
				}
				(void)pthread_mutex_unlock(&buf_mgr->lock);
				(void)memcpy((void *)buf, (const void *)&buf_node->vio_buf, sizeof(hb_vio_buffer_t));
			} else {
				(void)pthread_mutex_unlock(&buf_mgr->lock);
				ret = -HB_VIO_GDC_GET_BUF_FAIL;
				/*! <explain> can not get GDC avalible buffer*/
				vio_err("pipe:%u can not get GDC avali buf", pipe_id);
			}
		} else {
			ret = -HB_VIO_GDC_BUF_MANAGER_NULL_POINTER;
			/*! <explain> gdc fb buf mgr NULL*/
			vio_err("pipe:%u  gdc fb buf mgr NULL\n", pipe_id);
		}
		break;
	case HB_VIO_GDC_DATA:
		ret = hbn_vnode_getframe(handle->gdc_vnode_fd, 0, HBN_GETFRAME_TIMEOUT, &out_img);
		if (ret == HBN_STATUS_SUCESS) {
			ret = hb_utils_vnode_image_to_vio_buffer(buf, &out_img, pipe_id, data_type);
			if (ret < 0) {
				vio_err("pipe:%u transfer buffer fail ret=%d\n", pipe_id, ret);
			}

		} else {
			ret = -HB_VIO_GDC_GET_BUF_FAIL;
			/*! <explain> get buffer failed*/
			vio_err("get buffer failed,pipe:%u ,ret=%d\n", pipe_id, ret);
		}
		break;
	default:
		/*! <explain> gdc wrong data type*/
		vio_err("pipe:%u  wrong data type:%d \n", pipe_id, (int32_t)data_type);
		ret = -HB_VIO_GDC_INVALID_DATATYPE;
		break;
	}
	return ret;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process gdc buffer 
 *
 * @param[in] uint32_t pipeline_id: pipeline id
 * @param[in] hbn_vnode_handle_t gdc_vnode_fd: gdc vnode magic fd
 * @param[in] const hb_vio_buffer_t *src_buf: input buffer
 * @param[in] int32_t adv_user: advance user use dst buffer flag
 * @param[out] hb_vio_buffer_t * dst_buf: output buffer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t gdc_usr_process(gdc_entity_t *gdc_handle, hbn_vnode_handle_t gdc_vnode_fd, const hb_vio_buffer_t *src_buf,
			       hb_vio_buffer_t *dst_buf, int32_t adv_user)
{
	int32_t ret = 0;
	struct timeval time_start;
	struct timeval time_end;
	(void)gettimeofday(&time_start, NULL);

	hbn_vnode_image_t src_img;
	hbn_vnode_image_t out_img;
	hbn_vnode_image_t t_img;
	uint32_t pipeline_id = gdc_handle->pipeline_id;

	vio_dbg("gdc_usr_process start, pipeline_id =%d", pipeline_id);
	ret = hb_utils_vio_buffer_to_vnode_image(&src_img, src_buf);
	if (ret < 0) {
		/*! <explain> gdc process failed*/	
		vio_err("vio buffer to vnode image failed [ret=%d]", ret);
		return ret;
	}

	if (adv_user == 1) {
		vio_dbg("pipeline_id =%d, start tranfer dst buffer to vnode image", pipeline_id);
		ret = hb_utils_vio_buffer_to_vnode_image(&out_img, dst_buf);
		if (ret < 0) {
			/*! <explain> gdc process failed*/		
			vio_err("vio buffer to vnode image failed [ret=%d]", ret);
			return ret;
		}
		ret = hbn_vnode_set_output_frame(gdc_vnode_fd, 0, &out_img);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("hbn vnode send output frame failed [ret=%d]", ret);
			return ret;
		}
		ret = hbn_vnode_sendframe(gdc_vnode_fd, 0, &src_img);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("hbn vnode sendframe failed [ret=%d]", ret);
			return ret;
		}
		ret = hbn_vnode_get_output_frame(gdc_vnode_fd, 0, &t_img);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("hbn vnode getframe failed [ret=%d]", ret);
			return ret;
		}

	} else {
		ret = hbn_vnode_sendframe(gdc_vnode_fd, 0, &src_img);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("hbn vnode sendframe failed [ret=%d]", ret);
			return ret;
		}

		ret = hbn_vnode_getframe(gdc_vnode_fd, 0, gdc_handle->cfg.time_out, &out_img);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("gdc process failed [ret=%d]", ret);
			return ret;
		}
		ret = hb_utils_vnode_image_to_vio_buffer(dst_buf, &out_img, pipeline_id, HB_VIO_GDC_DATA);
		if (ret < 0) {
			/*! <explain> gdc process failed*/
			vio_err("vnode image to vio buffer failed [ret=%d]", ret);
			return ret;
		}
	}

	(void)gettimeofday(&time_end, NULL);
	vio_dbg("pipe:%u  GDC process done.Time cost(%ld)ms.\n", pipeline_id,
		hb_utils_get_cost_time_ms(&time_start, &time_end));
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check gdc parameters
 *
 * @param[in] const gdc_cfg_t *gdc_cfg: gdc config
 * @param[in] const gdc_settings_t *gdc_user_set: gdc user setting
 * @param[in] const hb_vio_buffer_t *src_buf: input buffer
 * @param[in] const hb_vio_buffer_t *dst_buf: output buffer
 * @param[in] const int32_t rotate: gdc process rotation
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
osal_static int32_t gdc_param_check(const gdc_cfg_t *gdc_cfg, const gdc_settings_t *gdc_user_set,
			       const gdc_config_t *user_gdc_cfg, const hb_vio_buffer_t *src_buf,
			       const hb_vio_buffer_t *dst_buf, const int32_t rotate, int32_t adv_user)
{
	uint32_t output_config_size, output_buffer_stride;
	const char* gdc_check_ignore = NULL;
	bool y_10_12_bit_enabled = false;

	gdc_check_ignore = (char*)getenv("GDC_BIN_IGNORE_ERROR_CHECK");
	if (NULL != gdc_check_ignore) {
		vio_dbg("gdc param check ignore\n");
		return 0;
	}

	if ((gdc_cfg == NULL) || (gdc_user_set == NULL) || (src_buf == NULL) || (dst_buf == NULL)) {
		/*! <explain> (gdc_cfg == NULL) || (gdc_user_set == NULL) || (src_buf == NULL) || (dst_buf == NULL)*/
		vio_err("null param in gdc_param_check.\n");
		hb_utils_send_sfmu_msg(EventIdGdcParameterCheckErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GDC_INVALID_CONFIG;
	}
	y_10_12_bit_enabled = gdc_user_set->gdc_config.sequential_mode == 0u ? false : true;
	if ((uint32_t)src_buf->img_addr.height * (uint32_t)src_buf->img_addr.stride_size != src_buf->img_info.size[0] ||
	    src_buf->img_info.size[0] != (y_10_12_bit_enabled ? 4u : 2u) * src_buf->img_info.size[1]) {
		/*! <explain> invalid source buffer */
		vio_err("invalid source buffer,size0=%d,size1=%d,stride,height=%dx%d, ybitsize:%u", src_buf->img_info.size[0],
			src_buf->img_info.size[1], src_buf->img_addr.stride_size, src_buf->img_addr.height,
			gdc_user_set->gdc_config.sequential_mode);
		return -HB_VIO_GDC_INVALID_CONFIG;
	}
	if ((rotate != (int32_t)GDC_ROTATE_0) && (rotate != (int32_t)GDC_ROTATE_90) &&
	    (rotate != (int32_t)GDC_ROTATE_180) && (rotate != (int32_t)GDC_ROTATE_270)) {
		/*! <explain> invaild rotate*/
		vio_err("invaild rotate %d in gdc_param_check.\n", rotate);
		hb_utils_send_sfmu_msg(EventIdGdcParameterCheckErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GDC_INVALID_CONFIG;
	}
	if ((gdc_user_set->gdc_config.total_planes != GDC_NV_INPUT_PLANE) ||
	    (gdc_user_set->gdc_config.input_height > src_buf->img_addr.height) ||
	    (gdc_user_set->gdc_config.input_width > src_buf->img_addr.width) ||
	    (gdc_user_set->gdc_config.input_stride > src_buf->img_addr.stride_size) ||
	    (gdc_user_set->gdc_config.input_height <= 0u) ||
	    (gdc_user_set->gdc_config.input_width <= 0u) ||
	    (gdc_user_set->gdc_config.input_stride <= 0u) ||
	    (gdc_user_set->gdc_config.input_height > 3840u) ||
	    (gdc_user_set->gdc_config.input_width > 3840u) ||
	    (gdc_user_set->gdc_config.input_stride > (uint32_t)(y_10_12_bit_enabled ? 2u : 1u) * 3840u) ||
	    (gdc_user_set->gdc_config.sequential_mode != 0u &&
	     gdc_user_set->gdc_config.sequential_mode != 1u &&
	     gdc_user_set->gdc_config.sequential_mode != 2u)) {
		/*! <explain> gdc invalid cfg*/
		vio_err("gdc invalid cfg plane%u.set input:wxh = %ux%u stride %u src buf:wxh = %ux%u stride %u format %u\n",
			gdc_user_set->gdc_config.total_planes, gdc_user_set->gdc_config.input_width,
			gdc_user_set->gdc_config.input_height, gdc_user_set->gdc_config.input_stride,
			src_buf->img_addr.width, src_buf->img_addr.height, src_buf->img_addr.stride_size,
			gdc_user_set->gdc_config.sequential_mode);
		hb_utils_send_sfmu_msg(EventIdGdcParameterCheckErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
				       VPMC);
		return -HB_VIO_GDC_INVALID_CONFIG;
	}
	if ((rotate == (int32_t)GDC_ROTATE_90) || (rotate == (int32_t)GDC_ROTATE_270)) {
		if ((gdc_user_set->gdc_config.output_height > 3840u) ||
		    (gdc_user_set->gdc_config.output_width > 3840u) ||
		    (gdc_user_set->gdc_config.output_stride > (uint32_t)(y_10_12_bit_enabled ? 2u : 1u) * 3840u) ||
		    (gdc_user_set->gdc_config.output_height <= 0u) ||
		    (gdc_user_set->gdc_config.output_stride <= 0u) ||
		    (gdc_user_set->gdc_config.output_width <= 0u) ||
		    (gdc_user_set->gdc_config.output_stride > align_up16(gdc_user_set->gdc_config.input_stride)) ||
		    (gdc_user_set->gdc_config.output_height > gdc_user_set->gdc_config.input_width) ||
		    (gdc_user_set->gdc_config.output_width > gdc_user_set->gdc_config.input_height)) {
			/*! <explain> gdc switch invalid cfg set output*/
			vio_err("switch invalid set, input:%dx%d,stride=%u,output:wxh=%ux%u,stride=%u,json cfg out:wxh=%ux%u\n",
				gdc_user_set->gdc_config.input_width, gdc_user_set->gdc_config.input_height,
				gdc_user_set->gdc_config.input_stride, gdc_user_set->gdc_config.output_width,
				gdc_user_set->gdc_config.output_height, gdc_user_set->gdc_config.output_stride,
				gdc_cfg->output_width, gdc_cfg->output_height);
			hb_utils_send_sfmu_msg(EventIdGdcParameterCheckErr, __LINE__, SUB_EVENT_NUMBER_4,
					       EVENT_ERROR_LEVEL_1, VPMC);
			return -HB_VIO_GDC_INVALID_CONFIG;
		}

		if (user_gdc_cfg == NULL) {
			if (gdc_cfg->output_width > gdc_cfg->input_height ||
			    gdc_cfg->output_height > gdc_cfg->input_width) {
				/*! <explain> gdc switch invalid cfg set output*/
				vio_err("switch invalid set, not use user config,use default json cfg input:wxh=%ux%u,out:wxh=%ux%u\n",
					gdc_cfg->input_width, gdc_cfg->input_height, gdc_cfg->output_width,
					gdc_cfg->output_height);
				return -HB_VIO_GDC_INVALID_CONFIG;
			}
		}

	} else {
		if ((gdc_user_set->gdc_config.output_height > 3840u) ||
		    (gdc_user_set->gdc_config.output_width > 3840u) ||
		    (gdc_user_set->gdc_config.output_stride > (uint32_t)(y_10_12_bit_enabled ? 2u : 1u) * 3840u) ||
		    (gdc_user_set->gdc_config.output_height <= 0u) ||
		    (gdc_user_set->gdc_config.output_stride <= 0u) ||
		    (gdc_user_set->gdc_config.output_width <= 0u) ||
		    (gdc_user_set->gdc_config.output_stride > gdc_user_set->gdc_config.input_stride) ||
		    (gdc_user_set->gdc_config.output_height > gdc_user_set->gdc_config.input_height) ||
		    (gdc_user_set->gdc_config.output_width > gdc_user_set->gdc_config.input_width)) {
			/*! <explain> gdc invalid config set output*/
			/*! <explain> gdc switch invalid cfg set output*/		
			vio_err("invalid set, input:%dx%d,stride=%u,output:wxh=%ux%u,stride=%u,json cfg out:wxh=%ux%u\n",
				gdc_user_set->gdc_config.input_width, gdc_user_set->gdc_config.input_height,
				gdc_user_set->gdc_config.input_stride, gdc_user_set->gdc_config.output_width,
				gdc_user_set->gdc_config.output_height, gdc_user_set->gdc_config.output_stride,
				gdc_cfg->output_width, gdc_cfg->output_height);

			hb_utils_send_sfmu_msg(EventIdGdcParameterCheckErr, __LINE__, SUB_EVENT_NUMBER_5,
					       EVENT_ERROR_LEVEL_1, VPMC);
			return -HB_VIO_GDC_INVALID_CONFIG;
		}

		if (user_gdc_cfg == NULL) {
			if (gdc_cfg->output_width > gdc_cfg->input_width ||
			    gdc_cfg->output_height > gdc_cfg->input_height) {
				/*! <explain> gdc switch invalid cfg set output*/
				vio_err("switch invalid set, not use user config,use default json cfg input:wxh=%ux%u,out:wxh=%ux%u",
					gdc_cfg->input_width, gdc_cfg->input_height, gdc_cfg->output_width,
					gdc_cfg->output_height);
				return -HB_VIO_GDC_INVALID_CONFIG;
			}
		}
	}

	if ((gdc_user_set->gdc_config.output_stride < align_up16(gdc_user_set->gdc_config.output_width)) ||
	    (gdc_user_set->gdc_config.input_stride < align_up16(gdc_user_set->gdc_config.input_width))) {
		/*! <explain> gdc switch invalid cfg set output*/
		vio_err("invalid set, input width=%d,stride=%u,output width=%u,stride=%u",
			gdc_user_set->gdc_config.input_width, gdc_user_set->gdc_config.input_stride,
			gdc_user_set->gdc_config.output_width, gdc_user_set->gdc_config.output_stride);
		return -HB_VIO_GDC_INVALID_CONFIG;
	}

	output_config_size = gdc_user_set->gdc_config.output_stride * gdc_user_set->gdc_config.output_height;
	if (adv_user == 1) {
		if (output_config_size > (uint32_t)dst_buf->img_addr.stride_size * (uint32_t)dst_buf->img_addr.height ||
		    output_config_size > dst_buf->img_info.size[0]) {
			vio_err("invalid set, config output size=%u ,dst buffer stride=%u,height=%u,size0=%d\n",
				output_config_size, dst_buf->img_addr.stride_size, dst_buf->img_addr.height,
				dst_buf->img_info.size[0]);
			return -HB_VIO_GDC_INVALID_CONFIG;
		}
	} else {
		output_buffer_stride = align_up16(gdc_cfg->output_width) * (y_10_12_bit_enabled ? 2u : 1u);
		if (output_config_size > output_buffer_stride * gdc_cfg->output_height) {
			/*! <explain> gdc switch invalid cfg set output*/
			vio_err("invalid set, config output size=%u,json stride=%u,height=%u", output_config_size,
				output_buffer_stride, gdc_cfg->output_height);
			return -HB_VIO_GDC_INVALID_CONFIG;
		}
	}

	vio_dbg("gdc param check sucess.\n");
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief adjust gdc destination buffer parameters
 *
 * @param[in] const gdc_cfg_t *gdc_cfg: gdc config
 * @param[in] const gdc_config_t *user_gdc_cfg: gdc user config
 * @param[in] const int32_t rotate: gdc process rotation
 * @param[out] hb_vio_buffer_t *dst_buf: gdc destination buffer
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
osal_static void gdc_process_wrapper_adjust_dst_param(const gdc_config_t *user_gdc_cfg, hb_vio_buffer_t *dst_buf,
						 const gdc_cfg_t *gdc_cfg)
{
	if (user_gdc_cfg == NULL) {
		dst_buf->img_addr.width = (uint16_t)gdc_cfg->output_width;
		dst_buf->img_addr.height = (uint16_t)gdc_cfg->output_height;
		vio_dbg("gdc buf whs =%d,%d,%d\n", dst_buf->img_addr.width, dst_buf->img_addr.height,
			dst_buf->img_addr.stride_size);
	} else {
		dst_buf->img_addr.width = (uint16_t)user_gdc_cfg->output_width;
		dst_buf->img_addr.height = (uint16_t)user_gdc_cfg->output_height;
		dst_buf->img_addr.stride_size = (uint16_t)user_gdc_cfg->output_stride;
	}
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check gdc process parameters 
 *
 * @param[in] gdc_entity_t *gdc_handle: gdc entity handle
 * @param[in] const hb_vio_buffer_t *src_buf: input buffer
 * @param[out] hb_vio_buffer_t * dst_buf: output buffer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static int32_t gdc_process_wrapper_check(gdc_entity_t *gdc_handle, const hb_vio_buffer_t *src_buf,
					 hb_vio_buffer_t *dst_buf)

{
	if ((gdc_handle == NULL) || (src_buf == NULL) || (dst_buf == NULL)) {
		/*! <explain> (gdc_handle == NULL) || (src_buf == NULL) || (dst_buf == NULL)*/
		vio_err("gdc param was null \n");
		hb_utils_send_sfmu_msg(EventIdGdcProcessErr, __LINE__, SUB_EVENT_NUMBER_2, EVENT_ERROR_LEVEL_1, VPMC);
		if (gdc_handle == NULL)
			return -HB_VIO_GDC_NULL_POINTER;
		else if (src_buf == NULL)
			return -HB_VIO_GDC_RUN_SRC_BUF_NULL;
		else
			return -HB_VIO_GDC_RUN_DST_BUF_NULL;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief process gdc buffer 
 *
 * @param[in] gdc_entity_t *gdc_handle:gdc entity handle
 * @param[in] const gdc_config_t *user_gdc_cfg: gdc user config
 * @param[in] const hb_vio_buffer_t *src_buf: input buffer
 * @param[in] int32_t rotate: gdc process degree
 * @param[in] int32_t adv_user: advance user use dst buffer flag
 * @param[out] hb_vio_buffer_t * dst_buf: output buffer
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t gdc_process_wrapper(gdc_entity_t *gdc_handle, const gdc_config_t *user_gdc_cfg, const hb_vio_buffer_t *src_buf,
			    hb_vio_buffer_t *dst_buf, int32_t rotate, int32_t adv_user)
{
	int32_t ret;
	hbn_vnode_handle_t gdc_vnode_fd;
	uint32_t pipe_id;
	gdc_cfg_t *gdc_cfg;
	gdc_settings_t gdc_set;
	hb_mem_common_buf_t gdc_cfg_buf;

	ret = gdc_process_wrapper_check(gdc_handle, src_buf, dst_buf);
	if (ret < 0) {
		return ret;
	}
	gdc_vnode_fd = gdc_handle->gdc_vnode_fd;
	gdc_cfg = &gdc_handle->cfg;
	pipe_id = gdc_handle->pipeline_id;

	(void)pthread_mutex_lock(&gdc_handle->mutex);
	(void)memset((void *)&gdc_set, 0, sizeof(gdc_settings_t));

	if (user_gdc_cfg == NULL) {
		(void)memcpy((void *)&gdc_set, (const void *)&gdc_handle->gdc_set, sizeof(gdc_settings_t));
	} else {
		vio_dbg("pipe:%u  gdc process using user config.\n", pipe_id);
		(void)memcpy((void *)&gdc_set.gdc_config, (const void *)user_gdc_cfg, sizeof(gdc_config_t));

		ret = hb_mem_get_com_buf_with_vaddr((uint64_t)user_gdc_cfg->config_addr, &gdc_cfg_buf);
		if (ret < 0) {
			vio_err("Pipe %u, get common buf fail,vaddr=%lu\n", pipe_id, user_gdc_cfg->config_addr);
			return -HB_VIO_GET_HBMEM_BUFFER_FAIL;
		}
		gdc_set.gdc_config.config_addr = (uint64_t)user_gdc_cfg->config_addr;
		gdc_set.gdc_config.config_size = (uint32_t)user_gdc_cfg->config_size;
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		gdc_set.binary_ion_id = gdc_cfg_buf.share_id;
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		gdc_set.binary_offset = gdc_cfg_buf.offset;
		gdc_set.gdc_config.total_planes = user_gdc_cfg->total_planes;
		gdc_set.magicNumber = MAGIC_NUMBER;
		vio_dbg("Pipe %u cfg vaddr=0x%lx,size =%d, share id=%d\n", pipe_id, gdc_set.gdc_config.config_addr,
			gdc_set.gdc_config.config_size, gdc_set.binary_ion_id);
		vio_dbg("pipe:%u GDC Input wxh=%ux%u,stride=%u,Plane=%u "
			" GDC output wxh=%ux%u, stride=%u,cfg addr %lx,cfg size:%u .\n",
			pipe_id, gdc_set.gdc_config.input_width, gdc_set.gdc_config.input_height,
			gdc_set.gdc_config.input_stride, gdc_set.gdc_config.total_planes,
			gdc_set.gdc_config.output_width, gdc_set.gdc_config.output_height,
			gdc_set.gdc_config.output_stride, gdc_set.gdc_config.config_addr,
			gdc_set.gdc_config.config_size);
		ret = hbn_vnode_set_attr_ex(gdc_vnode_fd, &gdc_set);
		if (ret < 0) {
			/*! <explain> hbn_vnode_set_attr failed*/
			(void)pthread_mutex_unlock(&gdc_handle->mutex);
			vio_err("hbn vnode set attr failed [ret=%d]", ret);
			return -HB_VIO_GDC_PROCESS_FAIL;
		}
	}

	ret = gdc_param_check(gdc_cfg, &gdc_set, user_gdc_cfg, src_buf, dst_buf, rotate, adv_user);
	if (ret < 0) {
		(void)pthread_mutex_unlock(&gdc_handle->mutex);
		/*! <explain> gdc param check failed*/
		vio_err("pipe:%u  gdc param check failed.\n", pipe_id);
		return ret;
	}

	if (gdc_handle->cfg.in_buf_noclean == 0u && gdc_handle->cfg.in_buf_noncached == 0u) {
		ret = hb_utils_buf_cache_flush(src_buf);
		if (ret < 0) {
			(void)pthread_mutex_unlock(&gdc_handle->mutex);
			/*! <explain> gdc src buf_cache_flush failed*/
			vio_err("pipe:%u gdc src buf_cache_flush failed\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdGdcProcessErr, __LINE__, SUB_EVENT_NUMBER_3, EVENT_ERROR_LEVEL_1,
					       VPMC);
			return ret;
		}
	}

	ret = gdc_usr_process(gdc_handle, gdc_vnode_fd, src_buf, dst_buf, adv_user);
	if (ret < 0) {
		(void)pthread_mutex_unlock(&gdc_handle->mutex);
		vio_dbg("pipe:%u  GDC process failed.\n", pipe_id);
		hb_utils_send_sfmu_msg(EventIdGdcProcessErr, __LINE__, SUB_EVENT_NUMBER_4, EVENT_ERROR_LEVEL_1, VPMC);
		return -HB_VIO_GDC_PROCESS_FAIL;
	}

	if (gdc_handle->cfg.out_buf_noinvalid == 0u && gdc_handle->cfg.out_buf_noncached == 0u) {
		ret = hb_utils_buf_cache_invalid(dst_buf);
		if (ret < 0) {
			(void)pthread_mutex_unlock(&gdc_handle->mutex);
			/*! <explain> gdc dst buf_cache_invalid failed*/
			vio_err("pipe:%u gdc dst buf_cache_invalid failed\n", pipe_id);
			hb_utils_send_sfmu_msg(EventIdGdcProcessErr, __LINE__, SUB_EVENT_NUMBER_5, EVENT_ERROR_LEVEL_1,
					       VPMC);
			return ret;
		}
	}

	if (adv_user == 0) {
		gdc_process_wrapper_adjust_dst_param(user_gdc_cfg, dst_buf, gdc_cfg);
	}

	(void)pthread_mutex_unlock(&gdc_handle->mutex);
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get gdc buffer information
 *
 * @param[in] const gdc_entity_t *gdc_handle: gdc entity handle
 * @param[out] vcs_gdc_info_t *gdc_buf_info: gdc buffer information
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t gdc_buf_info_attach(const gdc_entity_t *gdc_handle, vcs_gdc_info_t *gdc_buf_info)
{
	uint32_t pipe_id;
	buffer_mgr_t *fb_buf_mgr;
	buf_node_t *buf_node;
	vnode_entity_t *vnode;
	uint32_t ochn_id = 0;
	vnode_buffer_mgr_t *buf_mgr = NULL;
	hbn_vnode_image_t *vnode_tmp;
	int32_t buf_index;
	int32_t i;

	int32_t ret = 0;

	if ((gdc_handle == NULL) || (gdc_buf_info == NULL)) {
		vio_dbg("GDC invaild param.\n");
		hb_utils_send_sfmu_msg(EventIdGdcBufAttachErr, __LINE__, SUB_EVENT_NUMBER_1, EVENT_ERROR_LEVEL_1, VPMC);
		if (gdc_handle == NULL)
			return -HB_VIO_GDC_NULL_POINTER;
		else
			return -HB_VIO_GDC_BUF_NULL;
	}
	pipe_id = gdc_handle->pipeline_id;

	fb_buf_mgr = gdc_handle->fb_buffer_mgr;
	if (fb_buf_mgr != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		buf_node = (buf_node_t *)fb_buf_mgr->buf_nodes;
		gdc_buf_info->gdc_fbbuf_num = (int32_t)fb_buf_mgr->num_buffers;

		if ((gdc_buf_info->gdc_fbbuf_num == 0) || (gdc_buf_info->gdc_fbbuf_num > HB_VIO_GDC_BUFF_MAX_NUM)) {
			/*! <explain> GDC fb buf num invaild*/
			vio_err("Pipe:%u  GDC fb buf num invaild\n", pipe_id);
			return -HB_VIO_GDC_GET_BUF_FAIL;
		} else {
			for (i = 0; i < gdc_buf_info->gdc_fbbuf_num; i++) {
				gdc_buf_info->gdc_fb[i] = buf_node[i].vio_buf.img_addr;
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				ret = hb_mem_get_graph_buf_with_vaddr((uint64_t)gdc_buf_info->gdc_fb[i].addr[0],
								      &gdc_buf_info->fb_gdc_paddr[i]);
				if (ret < 0) {
					vio_err("get gdc fb graph buffer fail\n");
					return -HB_VIO_GDC_GET_BUF_FAIL;
				}
				print_com_buf(&gdc_buf_info->fb_gdc_paddr[i], __LINE__);
			}
		}
	} else {
		/*! <explain> gdc feedback buffer manager is null*/
		vio_warn("Pipe:%u  GDC fb buf not alloc.\n", pipe_id);
	}

	vnode = magic_fd_trans_vnode(gdc_handle->gdc_vnode_fd);
	if (vnode != NULL && gdc_handle->cfg.buf_num > 0u) {
		vio_log("vnode != NULL and gdc output buffer number is valid \n");
		buf_mgr = vnode->out_buf_mgr[ochn_id];
		if (buf_mgr != NULL) {
			gdc_buf_info->gdc_buf_num = (int32_t)buf_mgr->num_buffers;
			for (i = 0; i < gdc_buf_info->gdc_buf_num; i++) {
				buf_index = i;
				vnode_tmp = &(buf_mgr->image[buf_index]);
				//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
				ret = hb_mem_get_graph_buf_with_vaddr((uint64_t)vnode_tmp->buffer.virt_addr[0],
								      &gdc_buf_info->gdc_paddr[i]);
				if (ret < 0) {
					vio_err("get gdc output graph buffer fail\n");
					return -HB_VIO_GDC_GET_BUF_FAIL;
				}
				print_com_buf(&gdc_buf_info->gdc_paddr[i], __LINE__);
				gdc_buf_info->gdc[i].height = (uint16_t)vnode_tmp->buffer.height;
				gdc_buf_info->gdc[i].stride_size = (uint16_t)(vnode_tmp->buffer.size[0] / (uint32_t)vnode_tmp->buffer.height);
				gdc_buf_info->gdc[i].width = gdc_buf_info->gdc[i].stride_size;
			}
		} else {
			/*! <explain> get pym vnode buffer manager is null*/
			vio_err("buf_mgr == NULL \n");
			return -HB_VIO_PYM_GET_VNODE_MGR_NULL;
		}
	} else {
		/*! <explain> get pym vnode is null*/
		vio_err("vnode == NULL or gdc output buffer number is invalid\n");
		return -HB_VIO_PYM_GET_VNODE_NULL;
	}

	vio_dbg("Pipe:%u  gdc_buf_info_attach done.\n", pipe_id);

	return 0;
}
