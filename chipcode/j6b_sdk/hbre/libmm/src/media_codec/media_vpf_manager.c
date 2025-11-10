/*************************************************************************
*                     COPYRIGHT NOTICE
*            Copyright 2023 Horizon Robotics, Inc.
*                   All rights reserved.
*************************************************************************/
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include "inc/hb_media_codec.h"
#include "inc/hb_media_error.h"
#include "media_codec/component/media_codec_app.h"
#include "media_codec/component/media_codec_descriptor.h"
#include "media_codec/component/media_codec_video.h"
#include "ffmpeg_audio/include/ffmpeg_audio_interface.h"
#include "hb_mem_mgr.h"
#include "vdi.h"

#define FILE_TAG "[MEDIAVPF]"
#define DQTIMEOUT (3000)
#define QTIMEOUT (100)
#define ENCDQTIMEOUT (30)
#define ENCQTIMEOUT (-1)

typedef enum {
	VPF_STATE_NONE,
	VPF_STATE_INITED,
	VPF_STATE_EXECUTED,
	VPF_STATE_TERMINATED,
	VPF_STATE_MAX
} VpfState;

typedef struct vpf_buffer {
	hb_mem_graphic_buf_t buffer;
	struct vbuf_group_info buffer_info;
} vpf_buffer_t;

typedef struct vpf_context {
	hb_s32 vpf_fd;
	hb_s32 vpf_state;
	hb_ptr vpf_thread_handle;
	vpf_buffer_t *buffer;
	hb_s32 num_frames;
	media_VPF_fuffer_t *vpf_buf;
} vpf_context_t;

static hb_s32 codec_vpf_bind(hb_s32 fd, hb_s32 *channel_idx)
{
	return vdi_codec_vpf_bind(fd, channel_idx);
}

static hb_s32 codec_vpf_get_cfg(hb_s32 fd, hb_s32 *num_frames)
{
	return vdi_codec_vpf_get_cfg(fd, num_frames);
}

static hb_s32 codec_vpf_dqbuf(hb_s32 fd, frame_desc_t *frameinfo)
{
	return vdi_codec_vpf_dqbuf(fd, frameinfo);
}

static hb_s32 codec_vpf_qbuf(hb_s32 fd, frame_desc_t *frameinfo)
{
	return vdi_codec_vpf_qbuf(fd, frameinfo);
}

static hb_s32 codec_vpf_querybuf(hb_s32 fd, struct vbuf_group_info *buffer)
{
	return vdi_codec_vpf_querybuf(fd, buffer);
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 vpf_buf_map(hb_mem_graphic_buf_t *this, struct vbuf_group_info *buffer)
{
	hb_s32 ret = 0;
	hb_u32 i, j;
	hb_mem_graphic_buf_t hb_mem = {0};
	vbuf_attr_t *buf_attr;
	struct vbuf_info *info;

	if (this == NULL || buffer == NULL) {
		VLOG(ERR, "input image(%p) or buffer group(%p) is null", this, buffer);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	for (i = 0; i < (uint32_t)HB_LAYER_MAXIMUM; i++) {
		if (((uint32_t)1U << i & buffer->bit_map) == 0U)
			continue;
		info = &buffer->info[i];
		buf_attr = &info->buf_attr;
		for (j = 0; j < buf_attr->planecount; j++) {
			hb_mem.share_id[j] = info->share_id[j];
			hb_mem.phys_addr[j] = info->paddr[j];
			hb_mem.size[j] = info->planeSize[j];
		}
		hb_mem.flags = buffer->flags;
		hb_mem.format = buf_attr->format;
		hb_mem.width = (int32_t)buf_attr->width;
		hb_mem.stride = (int32_t)buf_attr->wstride;
		hb_mem.height = (int32_t)buf_attr->height;
		hb_mem.vstride = (int32_t)buf_attr->vstride;
		hb_mem.is_contig = (int32_t)buffer->is_contig;
		hb_mem.plane_cnt = (int32_t)buf_attr->planecount;
		hb_mem.is_contig = (int32_t)buffer->is_contig;
		if (hb_mem.phys_addr[1] == 0U && hb_mem.is_contig == 1) {
			hb_mem.phys_addr[1] = hb_mem.phys_addr[0] + (uint64_t)hb_mem.stride * (uint64_t)hb_mem.vstride;
		}

		ret = hb_mem_import_graph_buf(&hb_mem, this);
		if (ret < 0) {
			VLOG(ERR, "hb_mem_import_graph_buf %u phys_addr %lx failed ret%d",
					i, hb_mem.phys_addr[0], ret);
			return HB_MEDIA_ERR_INVALID_PARAMS;
		}
	}

	return ret;
}

static hb_s32 vpf_buf_unmap(vpf_context_t *vpf_ctx)
{
	hb_s32 ret = 0;
	hb_u32 i;

	if (vpf_ctx == NULL) {
		VLOG(ERR, "vpf_ctx is null");
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	for (i = 0; i < (uint32_t)vpf_ctx->num_frames; i++) {
		if (vpf_ctx->buffer[i].buffer.fd[0] >= 0) {
			ret = hb_mem_free_buf(vpf_ctx->buffer[i].buffer.fd[0]);
		}
	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 vpf_write_video_frame(media_codec_context_t *context)
{
	hb_s32 ret = 0, i = 0;
	vpf_context_t *vpf_ctx;
	frame_desc_t frameinfo;
	media_codec_buffer_t outputBuffer;
	media_codec_output_buffer_info_t info;
	hb_mem_common_buf_t buf;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;

	while (ret == 0) {
		ret = codec_vpf_dqbuf(vpf_ctx->vpf_fd, &frameinfo);
		if (ret < 0) {
			if (ret != HB_MEDIA_ERR_WAIT_TIMEOUT) {
				VLOG(ERR, "%s decode %02d Fail to codec_vpf_dqbuf.\n", FILE_TAG, ret);
			}
			break;
		}

		for (i = 0; i < vpf_ctx->num_frames; i++) {
			//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
			if (vpf_ctx->vpf_buf[i].valid && vpf_ctx->vpf_buf[i].bufferindex == frameinfo.bufferindex) {
				ret = hb_mm_mc_queue_output_buffer(context, &vpf_ctx->vpf_buf[i].outputBuffer, QTIMEOUT);
				vpf_ctx->vpf_buf[i].valid = FALSE;
				vpf_ctx->vpf_buf[i].src_idx = -1;
				vpf_ctx->vpf_buf[i].bufferindex = -1;
				break;
			}
		}
	}

	memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
	memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
	ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, &info, DQTIMEOUT);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (ret == 0) {
		//
		memset(&frameinfo, 0, sizeof(frame_desc_t));
		frameinfo.bufferindex = outputBuffer.vframe_buf.src_idx;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		(void)hb_mem_get_com_buf_with_vaddr((uint64_t)outputBuffer.vframe_buf.vir_ptr[0], &buf);
		frameinfo.ion_id[HB_LAYER_0][0] = buf.share_id;
		frameinfo.num_planes = 2;
		frameinfo.is_contig = 1;
		// todo @zhaojun.li set vdec phyaddr to tv_usec when vdec-bind-venc
		frameinfo.frameid.tv_usec = (uint64_t)outputBuffer.vframe_buf.phy_ptr[0];
		frameinfo.frameid.tv_sec  = (uint64_t)buf.flags;
		ret = codec_vpf_qbuf(vpf_ctx->vpf_fd, &frameinfo);
		if (ret < 0) {
			ret = 0;
			VLOG(ERR, "%s decode %02d Fail to codec_vpf_qbuf.\n", FILE_TAG, outputBuffer.vframe_buf.src_idx);
		}

		for (i = 0; i < vpf_ctx->num_frames; i++) {
			if (vpf_ctx->vpf_buf[i].valid == FALSE) {
				vpf_ctx->vpf_buf[i].src_idx = outputBuffer.vframe_buf.src_idx;
				vpf_ctx->vpf_buf[i].bufferindex = outputBuffer.vframe_buf.src_idx;
				vpf_ctx->vpf_buf[i].outputBuffer = outputBuffer;
				vpf_ctx->vpf_buf[i].valid = TRUE;
				break;
			}
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		ret = 0;
	}

	return ret;
}

static void vpf_decoder_thread(void *arg)
{
	hb_s32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	media_codec_context_t *context = (media_codec_context_t *)arg;
	vpf_context_t *vpf_ctx;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;
	while ((ret == 0) && (vpf_ctx->vpf_state != (int32_t)VPF_STATE_TERMINATED)) {
		ret = vpf_write_video_frame(context);
		if (ret != 0) {
			VLOG(ERR, "%s Fail to decode video frame:%d.\n", FILE_TAG, ret);
			break;
		}
		osal_msleep(1);	// To yield schedule
	}

	VLOG(INFO, "%s <%s:%d> vpf_decoder_thread quit.\n", FILE_TAG, __FUNCTION__, __LINE__);

	return;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static hb_s32 vpf_read_video_frame(media_codec_context_t *context)
{
	hb_s32 ret = 0;
	hb_s32 i;
	media_codec_buffer_t inputBuffer;
	vpf_context_t *vpf_ctx;
	frame_desc_t frameinfo;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;
	ret = codec_vpf_dqbuf(vpf_ctx->vpf_fd, &frameinfo);
	if (ret < 0) {
		if (ret != HB_MEDIA_ERR_WAIT_TIMEOUT) {
			VLOG(ERR, "%s encode %02d Fail to codec_vpf_dqbuf.\n", FILE_TAG, ret);
		}
		return 0;
	}

	memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));
	ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, ENCDQTIMEOUT);
	if (ret == 0) {
		if (context->video_enc_params.external_frame_buf == TRUE) {
			// Free source buffer
			for (i = 0; i < vpf_ctx->num_frames; i++) {
				if (vpf_ctx->vpf_buf[i].valid &&
					vpf_ctx->vpf_buf[i].src_idx == inputBuffer.vframe_buf.src_idx) {
					frame_desc_t tmp_frameinfo;
					tmp_frameinfo.bufferindex = vpf_ctx->vpf_buf[i].bufferindex;
					tmp_frameinfo.ion_id[HB_LAYER_0][0] = vpf_ctx->buffer[tmp_frameinfo.bufferindex].buffer.share_id[0];
					tmp_frameinfo.ion_id[HB_LAYER_0][1] = vpf_ctx->buffer[tmp_frameinfo.bufferindex].buffer.share_id[1];
					tmp_frameinfo.is_contig = (uint32_t)vpf_ctx->buffer[tmp_frameinfo.bufferindex].buffer.is_contig;
					(void)codec_vpf_qbuf(vpf_ctx->vpf_fd, &tmp_frameinfo);
					vpf_ctx->vpf_buf[i].valid = FALSE;
					vpf_ctx->vpf_buf[i].src_idx = -1;
					break;
				}
			}
		}

		if (vpf_ctx->buffer[frameinfo.bufferindex].buffer.fd[0] > 0 &&
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->share_id[0] != frameinfo.ion_id[HB_LAYER_0][0]) {
			(void)hb_mem_free_buf(vpf_ctx->buffer[frameinfo.bufferindex].buffer.fd[0]);
			vpf_ctx->buffer[frameinfo.bufferindex].buffer.fd[0] = -1;
		}

		if (vpf_ctx->buffer[frameinfo.bufferindex].buffer.fd[0] < 0) {
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->share_id[0] = frameinfo.ion_id[HB_LAYER_0][0];
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->share_id[1] = frameinfo.ion_id[HB_LAYER_0][1];
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->share_id[2] = frameinfo.ion_id[HB_LAYER_0][2];
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->paddr[0] =
				(uint64_t)frameinfo.frameid.tv_usec; // todo @zhaojun.li get vdec phyaddr from tv_usec when vdec-bind-venc
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.flags =
				(int64_t)frameinfo.frameid.tv_sec;  // todo @zhaojun.li get vdec buf.flags from tv_usec when vdec-bind-venc
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info->paddr[1] =
				(uint64_t)frameinfo.frameid.tv_usec + vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.info[0].planeSize[0];
			vpf_ctx->buffer[frameinfo.bufferindex].buffer_info.is_contig = frameinfo.is_contig;
			ret = vpf_buf_map(&vpf_ctx->buffer[frameinfo.bufferindex].buffer,
				&vpf_ctx->buffer[frameinfo.bufferindex].buffer_info);
			if (ret < 0) {
				VLOG(ERR, " %s fail to vpf buf map error, ret: %d.\n",
					FILE_TAG, ret);
			}
		}

		if (context->video_enc_params.external_frame_buf == FALSE) {
			for (i = 0; i < vpf_ctx->buffer[frameinfo.bufferindex].buffer.plane_cnt; i++) {
				memcpy(inputBuffer.vframe_buf.vir_ptr[i],
					vpf_ctx->buffer[frameinfo.bufferindex].buffer.virt_addr[i],
					vpf_ctx->buffer[frameinfo.bufferindex].buffer.size[i]);
			}
			(void)codec_vpf_qbuf(vpf_ctx->vpf_fd, &frameinfo);
		} else {
			for (i = 0; i < vpf_ctx->buffer[frameinfo.bufferindex].buffer.plane_cnt; i++) {
				inputBuffer.vframe_buf.vir_ptr[i] = vpf_ctx->buffer[frameinfo.bufferindex].buffer.virt_addr[i];
				inputBuffer.vframe_buf.phy_ptr[i] = vpf_ctx->buffer[frameinfo.bufferindex].buffer.phys_addr[i];
				inputBuffer.vframe_buf.fd[i] = vpf_ctx->buffer[frameinfo.bufferindex].buffer.fd[i];
			}
			inputBuffer.vframe_buf.size = 0;
			for (i=0; i < vpf_ctx->buffer[frameinfo.bufferindex].buffer.plane_cnt; i++) {
				inputBuffer.vframe_buf.size += (uint32_t)(vpf_ctx->buffer[frameinfo.bufferindex].buffer.size[i] & 0xffffffff);
			}

			// store the input buffer info
			for (i = 0; i < vpf_ctx->num_frames; i++) {
				if (vpf_ctx->vpf_buf[i].valid == FALSE) {
					vpf_ctx->vpf_buf[i].src_idx = inputBuffer.vframe_buf.src_idx;
					vpf_ctx->vpf_buf[i].bufferindex = frameinfo.bufferindex;
					vpf_ctx->vpf_buf[i].valid = TRUE;
					break;
				}
			}
		}

		ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, ENCQTIMEOUT);
		if (ret != 0) {
			VLOG(WARN, "%s Fail to queue video input frame buffer: %d.\n",
				FILE_TAG, ret);
		}
	} else if (ret == HB_MEDIA_ERR_WAIT_TIMEOUT) {
		(void)codec_vpf_qbuf(vpf_ctx->vpf_fd, &frameinfo);
		ret = 0;
	} else {
		(void)codec_vpf_qbuf(vpf_ctx->vpf_fd, &frameinfo);
		VLOG(ERR, "%s Fail to dequeue video input frame buffer: %d.\n", FILE_TAG, ret);
	}

	return ret;
}

static void vpf_encoder_thread(void *arg)
{
	hb_s32 ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	media_codec_context_t *context = (media_codec_context_t *)arg;
	vpf_context_t *vpf_ctx;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;
	while ((ret == 0) && (vpf_ctx->vpf_state != (int32_t)VPF_STATE_TERMINATED)) {
		ret = vpf_read_video_frame(context);
		if (ret != 0) {
			VLOG(ERR, "%s Fail to encode video frame:%d.\n", FILE_TAG, ret);
			break;
		}
		osal_msleep(1);	// To yield schedule
	}

	VLOG(INFO, "%s <%s:%d> vpf_encoder_thread quit.\n", FILE_TAG, __FUNCTION__, __LINE__);
	return;
}

hb_s32 codec_vpf_task_start(media_codec_context_t *context, MCTaskContext *task)
{
	hb_s32 ret = 0;
	vpf_context_t *vpf_ctx;

	if (context == NULL || task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;
	if (vpf_ctx != NULL && vpf_ctx->vpf_state == (int32_t)VPF_STATE_INITED) {
		if (context->encoder) {
			vpf_ctx->vpf_thread_handle = osal_thread_create(vpf_encoder_thread, (void *)context);
		} else {
			vpf_ctx->vpf_thread_handle = osal_thread_create(vpf_decoder_thread, (void *)context);
		}

		if (vpf_ctx->vpf_thread_handle == NULL) {
			VLOG(ERR, "%s <%s:%d> create vpf thread failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
			ret = HB_MEDIA_ERR_INSUFFICIENT_RES;
		} else {
			vpf_ctx->vpf_state = (int32_t)VPF_STATE_EXECUTED;
		}
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

hb_s32 codec_vpf_task_stop(media_codec_context_t *context, MCTaskContext *task)
{
	hb_s32 ret = 0;
	vpf_context_t *vpf_ctx;

	if (context == NULL || task == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL task context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	osal_mutex_lock(task->mutexLock);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	vpf_ctx = (vpf_context_t *)context->vpf_context;
	if (vpf_ctx != NULL && vpf_ctx->vpf_state >= (int32_t)VPF_STATE_INITED) {
		vpf_ctx->vpf_state = (int32_t)VPF_STATE_TERMINATED;
		osal_mutex_unlock(task->mutexLock);
		osal_thread_join(vpf_ctx->vpf_thread_handle, NULL);
		osal_mutex_lock(task->mutexLock);
		if (context->encoder) {
			vpf_buf_unmap(vpf_ctx);
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx->buffer);
		vpf_ctx->buffer = NULL;
		close(vpf_ctx->vpf_fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx);
		context->vpf_context = NULL;
	}
	osal_mutex_unlock(task->mutexLock);

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
hb_s32 hb_mm_mc_vpf_init(media_codec_context_t * context, hb_s32 channel_idx)
{
	hb_s32 ret = 0, i = 0;
	hb_s32 num_frames = 0;
	vpf_context_t *vpf_ctx;
	struct vbuf_group_info buffer;
	MCTaskContext *task = NULL;
	MCTaskQueryError queryErr;

	if (context == NULL) {
		VLOG(ERR, "%s <%s:%d> Invalid NULL context.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INVALID_PARAMS;
	}

	queryErr = MCAPPGetTaskLocked(context, &task);
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (queryErr != MC_TASK_EXIST) {
		VLOG(ERR, "%s <%s:%d> Err taskstate.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	} else if ((task->releasing != FALSE) ||
			(task->taskState != MEDIA_CODEC_STATE_INITIALIZED)) {
		VLOG(ERR, "%s <%s:%d> Err taskstate.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}

	osal_mutex_lock(task->mutexLock);
	if (context->vpf_context != NULL) {
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> Err vpf ctx state.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_OPERATION_NOT_ALLOWED;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	vpf_ctx = (vpf_context_t*)malloc(sizeof(vpf_context_t));
	if (vpf_ctx == NULL) {
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> alloc vpf context failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	memset(vpf_ctx, 0, sizeof(vpf_context_t));

	if (context->encoder) {
		vpf_ctx->vpf_fd = vdi_open_codec_node(VPF_CODEC_SRC);
	} else {
		vpf_ctx->vpf_fd = vdi_open_codec_node(VPF_CODEC_CAP);
	}

	if (vpf_ctx->vpf_fd < 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx);
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> open vpf node failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_UNKNOWN;
	}

	ret = codec_vpf_bind(vpf_ctx->vpf_fd, &channel_idx);
	if (ret != 0) {
		close(vpf_ctx->vpf_fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx);
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> vpf node bind flow id(%d) failed.\n", FILE_TAG, __FUNCTION__, __LINE__, channel_idx);
		return HB_MEDIA_ERR_UNKNOWN;
	}

	ret = codec_vpf_get_cfg(vpf_ctx->vpf_fd, &num_frames);
	if (ret != 0) {
		close(vpf_ctx->vpf_fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx);
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> vpf node get cfg failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_UNKNOWN;
	}

	vpf_ctx->num_frames = num_frames;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	vpf_ctx->vpf_buf = (media_VPF_fuffer_t *)malloc(sizeof(media_VPF_fuffer_t)*(uint64_t)num_frames);
	if (vpf_ctx->vpf_buf == NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx->buffer);
		close(vpf_ctx->vpf_fd);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(vpf_ctx);
		osal_mutex_unlock(task->mutexLock);
		VLOG(ERR, "%s <%s:%d> alloc vpf_ctx->vpf_buf failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
		return HB_MEDIA_ERR_INSUFFICIENT_RES;
	}
	if (num_frames > 0) {
		memset(vpf_ctx->vpf_buf, 0, sizeof(media_VPF_fuffer_t)*(uint64_t)num_frames);	
	}

	if (context->encoder) {
		if (context->video_enc_params.bitstream_buf_count > (uint32_t)num_frames) {
			context->video_enc_params.bitstream_buf_count = (uint32_t)num_frames;
		}
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		vpf_ctx->buffer = (struct vpf_buffer *)malloc(sizeof(struct vpf_buffer)*(uint64_t)num_frames);
		if (vpf_ctx->buffer == NULL) {
			close(vpf_ctx->vpf_fd);
			//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
			free(vpf_ctx);
			osal_mutex_unlock(task->mutexLock);
			VLOG(ERR, "%s <%s:%d> alloc vpf_ctx->buffer failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
			return HB_MEDIA_ERR_INSUFFICIENT_RES;
		}
		if (num_frames > 0) {
			(void)memset(vpf_ctx->buffer, 0, sizeof(struct vpf_buffer)*(uint64_t)num_frames);
		}

		for (i = 0; i < num_frames; i++) {
			(void)memset(&buffer, 0, sizeof(struct vbuf_group_info));
			buffer.index = (uint32_t)i;
			ret = codec_vpf_querybuf(vpf_ctx->vpf_fd, &buffer);
			if (ret != 0) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(vpf_ctx->vpf_buf);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(vpf_ctx->buffer);
				close(vpf_ctx->vpf_fd);
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
				free(vpf_ctx);
				osal_mutex_unlock(task->mutexLock);
				VLOG(ERR, "%s <%s:%d> codec_vpf_querybuf failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
				return HB_MEDIA_ERR_INSUFFICIENT_RES;
			}
			if (buffer.is_alloc != 0U) {
				ret = vpf_buf_map(&vpf_ctx->buffer[i].buffer, &buffer);
				if (ret != 0) {
					vpf_buf_unmap(vpf_ctx);
					//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(vpf_ctx->vpf_buf);
					//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(vpf_ctx->buffer);
					close(vpf_ctx->vpf_fd);
					//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
					free(vpf_ctx);
					osal_mutex_unlock(task->mutexLock);
					VLOG(ERR, "%s <%s:%d> vpf_buf_map failed.\n", FILE_TAG, __FUNCTION__, __LINE__);
					return HB_MEDIA_ERR_INSUFFICIENT_RES;
				}
				memcpy(&vpf_ctx->buffer[i].buffer_info, &buffer, sizeof(buffer));
			} else {
				memcpy(&vpf_ctx->buffer[i].buffer_info, &buffer, sizeof(buffer));
				vpf_ctx->buffer[i].buffer.fd[0] = -1;
			}
		}
	} else {
		context->video_dec_params.frame_buf_count = (uint32_t)num_frames;
	}

	vpf_ctx->vpf_state = (int32_t)VPF_STATE_INITED;
	context->vpf_context = vpf_ctx;
	osal_mutex_unlock(task->mutexLock);

	return 0;
}
