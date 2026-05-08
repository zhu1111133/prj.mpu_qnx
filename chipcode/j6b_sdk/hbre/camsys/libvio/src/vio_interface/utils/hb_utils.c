//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "hb_utils.h"
#include "hb_vpm_buffer_mgr.h"
#include "hb_camsys_osal.h"

/**
 * @file hb_utils.c 
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert format for vps
 *
 * @param[in] int32_t *img_format: input format
 * @param[out] int32_t *img_format: converted format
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

int32_t hb_utils_format_convert_to_vps(int32_t *img_format)
{
	if (img_format == NULL) {
		vio_err("img_format is null.\n");
		return -HB_VIO_NULL_POINTER;
	}
	switch (*img_format) {
	case (int32_t)MEM_PIX_FMT_RGB24:
	case (int32_t)MEM_PIX_FMT_BGR24:
		*img_format = (int32_t)HB_RGB;
		break;
	case (int32_t)MEM_PIX_FMT_YUV422P:
		*img_format = (int32_t)HB_YUV422;
		break;
	case (int32_t)MEM_PIX_FMT_NV12:
		*img_format = (int32_t)HB_YUV420SP;
		break;
	case (int32_t)MEM_PIX_FMT_YUV444:
		*img_format = (int32_t)HB_YUV444;
		break;
	case (int32_t)MEM_PIX_FMT_RAW8:
		*img_format = (int32_t)HB_RAW;
		break;
	case (int32_t)MEM_PIX_FMT_RAW10:
		*img_format = (int32_t)HB_RAW10;
		break;
	case (int32_t)MEM_PIX_FMT_RAW12:
		*img_format = (int32_t)HB_RAW12;
		break;
	case (int32_t)MEM_PIX_FMT_RAW16:
		*img_format = (int32_t)HB_RAW16;
		break;
	case (int32_t)MEM_PIX_FMT_RAW24:
		*img_format = (int32_t)HB_RAW24;
		break;
	case (int32_t)MEM_PIX_FMT_NV12_10_8_8:
		*img_format = (int32_t)HB_YUV420SP_10_8_8;
		break;
	case (int32_t)MEM_PIX_FMT_NV12_12_8_8:
		*img_format = (int32_t)HB_YUV420SP_12_8_8;
		break;
	default:
		vio_dbg("no need convert image format %d.\n", *img_format);
		break;
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert buffer type from vio buffer to vnode image
 *
 * @param[in] const hb_vio_buffer_t * src_buf: vio buffer
 * @param[out] hbn_vnode_image_t * dst_img: vnode image
 *
 * @retval zero: Success
 * @retval Less than zero: Fail，return error code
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
int32_t hb_utils_vio_buffer_to_vnode_image(hbn_vnode_image_t *dst_img, const hb_vio_buffer_t *src_buf)
{
	int32_t ret = 0;
	hb_mem_graphic_buf_t buffer;
	hb_mem_common_buf_t com_buf = { 0 };
	hb_mem_buffer_type_t type;
	if ((dst_img == NULL) || (src_buf == NULL)) {
		/*! <explain> vio convert buffer null:src buffer or dst image is null*/
		vio_err("src buffer or dst image is null.\n");
		return -HB_VIO_BUF_NULL;
	}
	memset(dst_img, 0, sizeof(hbn_vnode_image_t));
	memset(&buffer, 0, sizeof(hb_mem_graphic_buf_t));
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ##  reason SYSSW_V_11.4_01
	ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_buf->img_addr.addr[0], &type, NULL, &buffer);
	if (ret < 0 || type == HB_MEM_BUFFER_TYPE_MAX) {
		vio_err("hb mem get buf failed, addr0=%p, ret = %d", src_buf->img_addr.addr[0], ret);
		return -HB_VIO_GET_HBMEM_BUFFER_FAIL;
	}

	if (type == HB_MEM_BUFFER_TYPE_COMMON && src_buf->img_addr.addr[1] != NULL) {
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		ret = hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_buf->img_addr.addr[1], &type, &com_buf,
							     NULL);
		if (ret != 0 || type != HB_MEM_BUFFER_TYPE_COMMON) {
			vio_err("covert frame to com buf faild, virt_u_add = %p", src_buf->img_addr.addr[1]);
			return -1;
		}

		if (buffer.share_id[0] != com_buf.share_id) {
			buffer.share_id[1] = com_buf.share_id;
			buffer.size[1] = com_buf.size;
			buffer.fd[1] = com_buf.fd;
			buffer.virt_addr[1] = com_buf.virt_addr;
			buffer.offset[1] = com_buf.offset;
			buffer.is_contig = 0;
			vio_dbg("using combuf, but is not contig\n");
		} else {
			buffer.offset[1] = buffer.offset[0];
		}
	}

	if (src_buf->img_addr.paddr[0] != buffer.phys_addr[0]) {
		vio_err("hb mem get buf failed, paddr0 invalid =%lld, graph = %lld", src_buf->img_addr.paddr[0],
			buffer.phys_addr[0]);
		return -HB_VIO_GET_HBMEM_BUFFER_FAIL;
	}

	dst_img->buffer.share_id[0] = buffer.share_id[0];
	dst_img->buffer.share_id[1] = buffer.share_id[1];
	dst_img->buffer.is_contig = buffer.is_contig;
	dst_img->buffer.size[0] = buffer.size[0];
	dst_img->buffer.size[1] = buffer.size[1];
	dst_img->buffer.offset[0] = buffer.offset[0];
	dst_img->buffer.offset[1] = buffer.offset[1];
	dst_img->buffer.phys_addr[0] = src_buf->img_addr.paddr[0];
	dst_img->buffer.phys_addr[1] = src_buf->img_addr.paddr[1];
	dst_img->buffer.virt_addr[0] = (uint8_t *)src_buf->img_addr.addr[0];
	dst_img->buffer.virt_addr[1] = (uint8_t *)src_buf->img_addr.addr[1];
	dst_img->buffer.plane_cnt = (int32_t)src_buf->img_info.planeCount;
	dst_img->info.bufferindex = src_buf->img_info.buf_index;
	dst_img->info.frame_id = src_buf->img_info.frame_id;
	dst_img->info.timestamps = src_buf->img_info.time_stamp;
	dst_img->info.tv = src_buf->img_info.tv;
	dst_img->info.trig_tv = src_buf->img_info.trig_tv;
	vio_dbg("dst share id0=%d,share id1=%d,vaddr0=%p,vaddr1=%p, size0=%lld,size1=%lld, offset0=0x%llx, offset1=0x%llx\n",
		dst_img->buffer.share_id[0], dst_img->buffer.share_id[1],
		dst_img->buffer.virt_addr[0], dst_img->buffer.virt_addr[1],
		buffer.size[0], buffer.size[1], buffer.offset[0], buffer.offset[1]);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief convert buffer type from vnode image to vio buffer
 *
 * @param[in] const hbn_vnode_image_t * src_img: vnode image
 * @param[out] hb_vio_buffer_t * dst_buf: vio buffer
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
int32_t hb_utils_vnode_image_to_vio_buffer(hb_vio_buffer_t *dst_buf, const hbn_vnode_image_t *src_img, uint32_t pipe_id,
					   VIO_DATA_TYPE_E data_type)
{
	int32_t ret = 0;
	if ((dst_buf == NULL) || (src_img == NULL)) {
		/*! <explain> convert buffer, dst buffer or src image is null*/
		vio_err("dst buffer or src image is null.\n");
		return -HB_VIO_BUF_NULL;
	}
	if (src_img->buffer.fd[0] <= 0) {
		/*! <explain> invalid src fd*/
		vio_err("invalid src fd0.\n");
		return -HB_VIO_BUF_INVALID;
	}
	memset(dst_buf, 0, sizeof(hb_vio_buffer_t));
	dst_buf->img_info.pipeline_id = pipe_id;
	dst_buf->img_addr.paddr[0] = src_img->buffer.phys_addr[0];
	dst_buf->img_addr.paddr[1] = src_img->buffer.phys_addr[1];
	dst_buf->img_addr.addr[0] = (char *)src_img->buffer.virt_addr[0];
	dst_buf->img_addr.addr[1] = (char *)src_img->buffer.virt_addr[1];
	dst_buf->img_addr.width = (uint16_t)src_img->buffer.width;
	dst_buf->img_addr.height = (uint16_t)src_img->buffer.height;
	dst_buf->img_addr.stride_size = (uint16_t)src_img->buffer.stride;
	dst_buf->img_addr.fd[0] = src_img->buffer.fd[0];
	dst_buf->img_addr.fd[1] = src_img->buffer.fd[1];
	dst_buf->img_info.size[0] = (uint32_t)src_img->buffer.size[0];
	dst_buf->img_info.size[1] = (uint32_t)src_img->buffer.size[1];
	dst_buf->img_info.fd[0] = src_img->buffer.fd[0];
	dst_buf->img_info.fd[1] = src_img->buffer.fd[1];
	dst_buf->img_info.planeCount = (uint32_t)src_img->buffer.plane_cnt;
	dst_buf->img_info.time_stamp = src_img->info.timestamps;
	dst_buf->img_info.tv = src_img->info.tv;
	dst_buf->img_info.trig_tv = src_img->info.trig_tv;
	dst_buf->img_info.frame_id = src_img->info.frame_id;
	dst_buf->img_info.buf_index = src_img->info.bufferindex;
	dst_buf->img_info.data_type = data_type;
	dst_buf->img_info.img_format = src_img->buffer.format;
	ret = hb_utils_format_convert_to_vps(&dst_buf->img_info.img_format);
	if (ret < 0) {
		return ret;
	}

	vio_dbg("pipe%d,type=%d,dst,fd0=%d,fd1=%d,paddr0=0x%lx,paddr1=0x%lx,size0=%u,size1=%u,stride=%d,width=%d,height=%d,planes=%d.\n",
		pipe_id, data_type, dst_buf->img_addr.fd[0], dst_buf->img_addr.fd[1], dst_buf->img_addr.paddr[0],
		dst_buf->img_addr.paddr[1], dst_buf->img_info.size[0], dst_buf->img_info.size[1],
		dst_buf->img_addr.stride_size, dst_buf->img_addr.width, dst_buf->img_addr.height,
		dst_buf->img_info.planeCount);

	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief flush  buffer
 *
 * @param[in] const hb_vio_buffer_t *buf: buffer to be flushed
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
int32_t hb_utils_buf_cache_flush(const hb_vio_buffer_t *buf)
{
	int32_t ret;
	uint32_t planeCount;

	if (buf == NULL) {
		/*! <explain>  buf is null*/
		vio_err(" buf is null.\n");
		return -HB_VIO_BUF_NULL;
	}
	planeCount = buf->img_info.planeCount;
	if (planeCount >= HB_VIO_BUFFER_MAX_PLANES) {
		/*! <explain> invaild buf plane count */
		vio_err("invaild buf plane count %u\n", planeCount);
		return -HB_VIO_BUF_PLANE_COUNT_INVALID;
	}

	for (uint32_t i = 0; i < planeCount; i++) {
		if (buf->img_info.size[i] != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			ret = buffer_mgr_ion_buffer_cache_flush((uint64_t)buf->img_addr.addr[i], buf->img_info.size[i]);
			vio_dbg("buf plane %u vaddr %p paddr %lx size %ld cache flush ret:%d\n", i,
				buf->img_addr.addr[i], buf->img_addr.paddr[i], (uint64_t)buf->img_info.size[i], ret);
			if (ret < 0) {
				/*! <explain> cache flush failed*/
				vio_err("buf plane %u vaddr %p paddr %lx size %ld cache flush failed.ret:%d\n", i,
					buf->img_addr.addr[i], buf->img_addr.paddr[i], (uint64_t)buf->img_info.size[i],
					ret);
				return ret;
			}
		}
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief invalid  buffer
 *
 * @param[in] const hb_vio_buffer_t *buf:  buffer to be invalid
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
int32_t hb_utils_buf_cache_invalid(const hb_vio_buffer_t *buf)
{
	int32_t ret;
	uint32_t planeCount;

	if (buf == NULL) {
		/*! <explain>  buf is null*/
		vio_err(" buf is null.\n");
		return -HB_VIO_BUF_NULL;
	}
	planeCount = buf->img_info.planeCount;
	if (planeCount > HB_VIO_BUFFER_MAX_PLANES) {
		/*! <explain> invaild buf plane count */
		vio_err("invaild buf plane count %u\n", planeCount);
		return -HB_VIO_BUF_PLANE_COUNT_INVALID;
	}

	for (uint32_t i = 0; i < planeCount; i++) {
		if (buf->img_info.size[i] != 0u) {
			//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
			ret = buffer_mgr_ion_buffer_cache_invalid((uint64_t)buf->img_addr.addr[i],
								  buf->img_info.size[i]);
			vio_dbg("buf plane %u vaddr %p paddr %lx size %ld cache_invalid ret:%d\n", i,
				buf->img_addr.addr[i], buf->img_addr.paddr[i], (uint64_t)buf->img_info.size[i], ret);
			if (ret < 0) {
				/*! <explain> cache flush failed*/
				vio_err("buf plane %u vaddr %p paddr %lx size %ld cache_invalid failed.ret:%d\n", i,
					buf->img_addr.addr[i], buf->img_addr.paddr[i], (uint64_t)buf->img_info.size[i],
					ret);
				return ret;
			}
		}
	}
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get system time
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval uint64_t timeTmp:system time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static uint64_t vpm_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * (uint64_t)HB_TIME_CALCULATE_UNIT_1000000) +
		   ((uint64_t)tp.tv_nsec / (uint64_t)HB_TIME_CALCULATE_UNIT_1000));

	return timeTmp;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get cost time
 *
 * @param[in] const struct timeval *start: start time
 * @param[in] const struct timeval *end: end time
 * @param[out] None
 *
 * @retval int64_t time_ms:cost time
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int64_t hb_utils_get_cost_time_ms(const struct timeval *start, const struct timeval *end)
{
	int64_t time_ms;
	time_ms =
		(int64_t)(((end->tv_sec * HB_TIME_CALCULATE_UNIT_1000) + (end->tv_usec / HB_TIME_CALCULATE_UNIT_1000)) -
			  ((start->tv_sec * HB_TIME_CALCULATE_UNIT_1000) +
			   (start->tv_usec / HB_TIME_CALCULATE_UNIT_1000)));
	return time_ms;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get json value
 *
 * @param[in] const cJSON *node: json node
 * @param[in] const char *json_string: json string
 * @param[out] None
 *
 * @retval int valueint:json value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t hb_utils_get_json_value(const cJSON *node, const char *json_string)
{
	cJSON *p_node;
	if ((node == NULL) || (json_string == NULL)) {
		vio_log("node or string is null");
		return 0;
	}
	p_node = cJSON_GetObjectItem(node, json_string);
	if (p_node == NULL) {
		/*! <explain> node has empty json value*/
		vio_warn("%s has empty json value", json_string);
		return 0;
	}
	return p_node->valueint;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief copy string value
 *
 * @param[in] const char *src_string: source string
 * @param[in] uint32_t dst_size: copy size
 * @param[out] char *dst_string: destination string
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

int32_t cjson_string_cpy(char *dst_string, const char *src_string, uint32_t dst_size)
{
	if ((dst_string == NULL) || (src_string == NULL)) {
		/*! <explain> st_string == NULL or src_string == NULL*/
		vio_err("dst_string == NULL or src_string == NULL");
		return -1;
	}

	size_t length = strnlen(src_string, MAX_FILE_NAME + 1u);

	if (dst_size < length) {
		/*! <explain> copy size error*/
		vio_err("json file path size %lu > limit %u.\n", length, dst_size);
		return -1;
	}
	vio_dbg("json file path %s length %lu limit %u\n", src_string, length, dst_size);
	(void)memcpy((void *)dst_string, (const void *)src_string, length);
	return 0;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief send diagnose to system
 *
 * @param[in] vpm_err_event_id_e eventId:event id 
 * @param[in] uint32_t line_number:line number
 * @param[in] uint8_t sub_event_number:sub event number
 * @param[in] uint8_t err_level:error level
 * @param[in] uint32_t pipeID:occured pipeline id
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

void hb_utils_send_sfmu_msg(vpm_err_event_id_e eventId, uint32_t line_number, uint8_t sub_event_number,
			    uint8_t err_level, uint32_t pipeID)
{
#if 0
	int32_t ret;
	diaglib_err_msg_t err_msg;

	if (pipeID < HB_VIO_PIPELINE_MAX) {
		if (EventIdVpmClearEventCount == eventId) {
			for(uint32_t i = 0; i < EVENT_MAX_ID; i++) {
				eventCount[pipeID][i] = 0;
			}
			vio_dbg("pipeID = %d,clear event count", pipeID);
			return;
		}
		if (eventCount[pipeID][eventId] > MAX_EVENT_NUMBER) {
			/*! <explain> */
			vio_err("eventcount[%d][%d] = %d,too many,no send", pipeID, eventId, eventCount[pipeID][eventId]);
			return;
		}
		eventCount[pipeID][eventId]++;
	}

	(void)memset((void *)&err_msg, 0, sizeof(diaglib_err_msg_t));

	err_msg.msg_type = MSG_WITH_ENV;
	err_msg.err.env_len = EVENT_ENV_LEN;
	err_msg.err.module_id = EVENT_MODULE_ID;
	err_msg.err.err_flag = (uint8_t)DIAG_ERR_STATUS_FAILED;
	err_msg.err.err_id = (uint8_t)eventId;
	err_msg.err.err_level = (uint8_t)err_level;
	err_msg.err.sys_err_level = 1;

	err_msg.err.err_data[0] = sub_event_number;
	err_msg.err.err_data[1] = (uint8_t)pipeID;
	err_msg.err.err_data[2] = (uint8_t)(line_number & (uint32_t)EVENT_LOW_8_BIT_MASK);
	err_msg.err.err_data[3] = (uint8_t)(line_number >> (uint32_t)EVENT_SHIFT_8_BIT);
	/*! <explain> */
	vio_err("hb_send_sfmu_msg,eventId=%d,sub_event_number=%d", eventId, sub_event_number);
	ret = hb_send_sfmu_msg(&err_msg, 0);
	/*! <explain> */
	vio_err("hb_send_sfmu_msg, return = %d\n", ret);
#endif
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief get log level for debug
 *
 * @param[in] None
 * @param[out] None
 *
 * @retval int32_t loglevel_value:log level
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static osal_inline int32_t vpm_get_loglevel(void)
{
	const char *loglevel_env = NULL;
	int32_t loglevel_value = ALOG_INFO_LEVEL;

	loglevel_env = getenv(LOGLEVEL_ENV);

	if (loglevel_env != NULL) {
		errno = 0;
		loglevel_value = (int32_t)strtol(loglevel_env, NULL, 0);
		if (errno != 0) {
			return -1;
		}
		/* loglevel value should in the configuration area */
		if (((loglevel_value >= ALOG_ERROR_LEVEL) && (loglevel_value <= ALOG_DEBUG_LEVEL)))
			return loglevel_value;
	}

	/* default log level */
	loglevel_value = ALOG_INFO_LEVEL;

	return loglevel_value;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief check the input log level is in the range or not
 *
 * @param[in] vpm_log_level_e level:log level value
 * @param[out] None
 *
 * @retval 0:log level is in the range that could print
 * @retval -1:log level is not the range that could print
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static osal_inline int32_t loglevel_check(vpm_log_level_e level)
{
	int32_t loglevel = vpm_get_loglevel();

	//print only in alog rang
	if (((int32_t)level <= loglevel) && (loglevel >= (int32_t)VPM_ERR) && (loglevel <= (int32_t)VPM_DEBUG)) {
		return 0;
	} else {
		return -1;
	}
}

void hb_utils_log_warpper(vpm_log_level_e level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char logBuf[MAX_VPM_LARGE_PRINT_LENGTH] = { 0 };
	char secPrefix[MAX_VPM_PRINT_LENGTH] = { 0 };

	if (level >= MAX_VPM_LOG_LEVEL || (loglevel_check(level) == -1))
		return;

	(void)snprintf(secPrefix, MAX_VPM_PRINT_LENGTH, "[%.6lf]",
		       (float)vpm_gettime_us() / HB_TIME_CALCULATE_UNIT_FLOAT_1000000);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format); /*PRQA S 5140*/
	(void)vsnprintf(logBuf, MAX_VPM_LARGE_PRINT_LENGTH, format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

	switch (level) {
	case VPM_INFO:
		(void)android_printLog_info("%s%s", secPrefix, logBuf);
		break;
	case VPM_ERR:
		(void)android_printLog_err("%s%s", secPrefix, logBuf);
		break;
	case VPM_DEBUG:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	case VPM_WARN:
		(void)android_printLog_warn("%s%s", secPrefix, logBuf);
		break;
	default:
		(void)android_printLog_dbg("%s%s", secPrefix, logBuf);
		break;
	}
}
