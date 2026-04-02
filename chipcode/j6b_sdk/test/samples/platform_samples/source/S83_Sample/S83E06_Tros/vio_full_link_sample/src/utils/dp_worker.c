/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "hb_mem_mgr.h"
#include "hb_vpm_data_info.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <limits.h>
#include "list.h"
#include "dp_worker.h"
#include "utils.h"


#define vio_test_pr_fmt(fmt) "[VIO TEST DUMP]:[%s][%d]" fmt, __func__, __LINE__

#define DATA_CNT 256u

typedef struct {
	dp_info_t di;
	struct list_head node;
} dp_data_t;

typedef struct {
	struct list_head dp_pending;
	struct list_head dp_done;
	pthread_mutex_t mtx;
	pthread_cond_t cond;
} dp_list_t;

pthread_t pid_d;
static dp_list_t *dp = NULL;
static dp_data_t *g_dd[DATA_CNT];
static short run = 1;



void mkdirs(char *dirs)
{
	int i, len;
	char str[65];

	strncpy(str, dirs, 64);
	len = strlen(str);

	for (i = 0; i < len; i++) {
		if (str[i] == '/') {
			str[i] = '\0';
			if (access(str, F_OK | W_OK))
				(void)mkdir(str, 0644);
			str[i] = '/';
		}
	}

	if (len > 0 && access(str, F_OK | W_OK))
		(void)mkdir(str, 0644);

	return;
}

static void dp_addr_free(address_info_t *p_addr, uint32_t planeCount)
{
	if (p_addr != NULL && planeCount < HBN_VIO_BUFFER_MAX_PLANES) {
		for (uint32_t i = 0; i < planeCount; i++) {
			if (p_addr->addr[i]) {
				free(p_addr->addr[i]);
				p_addr->addr[i] = NULL;
			}
		}
	} else {
		vio_test_dbg("invaild param  planeCount %d", planeCount);
	}
}

static void dp_buf_free(hb_vio_buffer_t *buf)
{
	if (buf != NULL) {
		dp_addr_free(&(buf->img_addr), buf->img_info.planeCount);
	}
}

static void dp_pym_buf_free(pym_buffer_v3_t *pym_buf)
{
	if (pym_buf != NULL) {
		for (int32_t i = 0; i < 6; i++) {
			dp_addr_free(&(pym_buf->ds_out[i]), pym_buf->pym_img_info.planeCount);
		}
	}
}

static int32_t addr_copy_to_dump(address_info_t *dst_addr, address_info_t *src_addr, uint32_t planeCount,
				 int32_t *plane_size)
{
	int32_t ret = 0;

	if (planeCount > HBN_VIO_BUFFER_MAX_PLANES - 1 || dst_addr == NULL || src_addr == NULL) {
		vio_test_dbg("invaild param or planeCount %d \n", planeCount);
		return -1;
	}

	for (uint32_t i = 0; i < planeCount; i++) {
		dst_addr->addr[i] = (char *)calloc(plane_size[i], 1);
		if (dst_addr->addr[i] == NULL) {
			vio_test_dbg("alloc img_addr.addr[%d] failed", i);
			ret = -1;
			break;
		}
	}
	if (ret < 0) {
		dp_addr_free(dst_addr, planeCount);
		vio_test_dbg("alloc temp buf faid.\n");
		return ret;
	}

	for (uint32_t i = 0; i < planeCount; i++) {
		memcpy(dst_addr->addr[i], src_addr->addr[i], plane_size[i]);
	}

	vio_test_dbg(
		"Dp_worker:: addr copy done. plane(%d) w x h (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d plane_size[2]=%d\n",
		planeCount, src_addr->width, src_addr->height, src_addr->stride_size, plane_size[0], plane_size[1],
		plane_size[2]);

	return ret;
}

static int32_t buf_copy_to_dump(hb_vio_buffer_t *dst_buf, hb_vio_buffer_t *src_buf)
{
	int32_t ret = 0;
	int32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = { 0 };

	if (NULL == dst_buf || NULL == src_buf) {
		vio_test_dbg("err: Null buf set\n");
		return -1;
	}
	uint32_t planeCount = src_buf->img_info.planeCount;

	if (planeCount > HBN_VIO_BUFFER_MAX_PLANES) {
		vio_test_dbg("invaild param planeCount %u\n", planeCount);
		return -1;
	}
	memcpy(dst_buf, src_buf, sizeof(hb_vio_buffer_t));
	plane_size[0] = src_buf->img_addr.stride_size * src_buf->img_addr.height;

	if (src_buf->img_addr.addr[2] == NULL) {
		switch (src_buf->img_info.img_format) {
		case HB_RGB:
			break;
		case HB_YUV422:
			plane_size[1] = plane_size[0];
			break;
		case HB_YUV420SP:
			plane_size[1] = plane_size[0] / 2;
			break;
		case HB_YUV444:
			plane_size[1] = plane_size[0] * 2;
			break;
		case HB_RAW:
		case HB_RAW10:
		case HB_RAW12:
		case HB_RAW16:
		case HB_RAW24:
			if (src_buf->img_info.planeCount == 2) {
				plane_size[1] = plane_size[0];
			} else if (src_buf->img_info.planeCount == 3) {
				plane_size[1] = plane_size[0];
				plane_size[2] = plane_size[0];
			}
			break;
		default:
			vio_test_err("invaild image format %d\n", (int32_t)src_buf->img_info.img_format);
			return -1;
		}
	} else {
		plane_size[0] = src_buf->img_info.size[0];
		plane_size[1] = src_buf->img_info.size[1];
		plane_size[2] = src_buf->img_info.size[2];
	}
	ret = addr_copy_to_dump(&(dst_buf->img_addr), &(src_buf->img_addr), planeCount, plane_size);

	vio_test_dbg(
		"Dp_worker:: process copy frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d plane_size[2]=%d\n",
		src_buf->img_info.frame_id, src_buf->img_info.buf_index, src_buf->img_info.planeCount,
		src_buf->img_addr.width, src_buf->img_addr.height, src_buf->img_addr.stride_size, plane_size[0],
		plane_size[1], plane_size[2]);

	return ret;
}

static int32_t pymbuf_copy_to_dump(pym_buffer_v3_t *dst_buf, pym_buffer_v3_t *src_buf)
{
	int ret = 0;

	if (dst_buf == NULL || src_buf == NULL) {
		vio_test_dbg("invaild buf set null.\n");
		return -1;
	}

	memcpy(dst_buf, src_buf, sizeof(pym_buffer_v3_t));

	int size;
	int32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES];

	vio_test_dbg("Dp_worker:: process copy pym frame(%d)buf(%d)plane(%d)\n", src_buf->pym_img_info.frame_id,
		      src_buf->pym_img_info.buf_index, src_buf->pym_img_info.planeCount);

	for (int32_t i = 0; i < 6; i++) {
		size = src_buf->ds_out[i].height * src_buf->ds_out[i].stride_size;
		plane_size[0] = size;
		plane_size[1] = size / 2;
		if (src_buf->ds_out[i].addr[0] != NULL) {
			if (src_buf->ds_out[i].addr[1] != NULL) {
				ret = addr_copy_to_dump(&(dst_buf->ds_out[i]), &(src_buf->ds_out[i]), 2, plane_size);
			} else {
				ret = addr_copy_to_dump(&(dst_buf->ds_out[i]), &(src_buf->ds_out[i]), 1, plane_size);
			}
			if (ret < 0) {
				vio_test_dbg("ds%d prepare failed \n", i);
				return ret;
			}
			vio_test_dbg("Dp_worker::ds%d w%u x h%u stride_size %u plane_size[0]%d [1]%d\n", i,
				      src_buf->ds_out[i].stride_size, src_buf->ds_out[i].height,
				      src_buf->ds_out[i].stride_size, plane_size[0], plane_size[1]);
		}
	}

	vio_test_dbg("Dp_worker:: process copy pym done. frame(%d)buf(%d)plane(%d)\n", src_buf->pym_img_info.frame_id,
		      src_buf->pym_img_info.buf_index, src_buf->pym_img_info.planeCount);
	return 0;
}

void dp_worker_data_dump(dp_info_t *di)
{
	char name[64] = { 0 };
	char name_raw[64] = { 0 };
	static int32_t round[HB_VIO_PIPELINE_MAX][HB_VIO_DATA_TYPE_MAX];
	struct timeval time_start = { 0 };
	struct timeval time_end = { 0 };
	int32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = { 0 };
	hb_vio_buffer_t *dump_buf = &(di->buf);
	pym_buffer_v3_t *pym_buf = &(di->pym_buf);

	VIO_DATA_TYPE_E date_type;
	uint32_t pipe_id = di->pipe_id;

	if (access((char *)DUMP_PATH, F_OK | W_OK)) {
		mkdirs((char *)DUMP_PATH);
	}
	gettimeofday(&time_start, NULL);

	vio_test_dbg("Dp_worker:: write file info: type %d normal index %d, pym index %d\n ", di->enable,
		      di->buf.img_info.buf_index, di->pym_buf.pym_img_info.buf_index);

	if (NORMAL_BUF_DUMP == di->enable && dump_buf->img_info.buf_index != -1) {
		date_type = dump_buf->img_info.data_type;
		round[pipe_id][date_type]++;
		plane_size[0] = dump_buf->img_addr.stride_size * dump_buf->img_addr.height;

		if (dump_buf->img_addr.addr[2] == NULL) {
			switch (di->buf.img_info.img_format) {
			case HB_YUV422:
				plane_size[1] = plane_size[0];
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_422.yuv", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				dumpToFile2plane(name, dump_buf->img_addr.addr[0], dump_buf->img_addr.addr[1],
						 plane_size[0], plane_size[1]);

				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d plane_size[2]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0],
					plane_size[1], plane_size[2]);
				break;
			case HB_YUV420SP:
				plane_size[1] = plane_size[0] / 2;
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_420sp.yuv", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile2plane(name, dump_buf->img_addr.addr[0], dump_buf->img_addr.addr[1],
						 plane_size[0], plane_size[1]);

				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d plane_size[2]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0],
					plane_size[1], plane_size[2]);
				break;
			case HB_YUV444:
				plane_size[1] = plane_size[0] * 2;
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_444.yuv", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);

				dumpToFile2plane(name, dump_buf->img_addr.addr[0], dump_buf->img_addr.addr[1],
						 plane_size[0], plane_size[1]);

				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d plane_size[2]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0],
					plane_size[1], plane_size[2]);
				break;
			case HB_RAW:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_raw8.raw", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			case HB_RAW10:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_raw10.raw", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			case HB_RAW12:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_raw12.raw", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			case HB_RAW16:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_raw16.raw", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			case HB_RAW24:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_raw24.raw", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			case HB_RGB:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_rgb888.yuv", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);

				dumpToFile(name, dump_buf->img_addr.addr[0], plane_size[0]);
				vio_test_dbg(
					"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d\n",
					name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
					dump_buf->img_info.planeCount, dump_buf->img_addr.width,
					dump_buf->img_addr.height, dump_buf->img_addr.stride_size, plane_size[0]);
				break;
			default:
				vio_test_err("invaild image format %d\n", (int32_t)dump_buf->img_info.img_format);
				break;
			}

		} else {
			switch (di->buf.img_info.img_format) {
			case HB_YUV422_RAW12:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_422.yuv", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);
				sprintf(name_raw, "%s/%ux%u_s%d_frame_%04d_%d_raw12.raw", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				break;
			case HB_YUV422_RAW16:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_422.yuv", DUMP_PATH,
					dump_buf->img_addr.width, dump_buf->img_addr.height, di->pipe_id,
					dump_buf->img_info.frame_id, round[pipe_id][date_type]);
				sprintf(name_raw, "%s/%ux%u_s%d_frame_%04d_%d_raw16.raw", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				break;
			case HB_YUV420SP_RAW12:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_420sp.yuv", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				sprintf(name_raw, "%s/%ux%u_s%d_frame_%04d_%d_raw12.raw", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				break;
			case HB_YUV420SP_RAW16:
				sprintf(name, "%s/%ux%u_s%d_frame_%04d_%d_420sp.yuv", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				sprintf(name_raw, "%s/%ux%u_s%d_frame_%04d_%d_raw16.raw", DUMP_PATH, dump_buf->img_addr.width,
					dump_buf->img_addr.height, di->pipe_id, dump_buf->img_info.frame_id,
					round[pipe_id][date_type]);
				break;
			default:
				vio_test_err("Illegal format %d", di->buf.img_info.img_format);
				break;
			}

			dumpToFile2plane(name, dump_buf->img_addr.addr[0], dump_buf->img_addr.addr[1],
					 dump_buf->img_info.size[0], dump_buf->img_info.size[1]);

			vio_test_dbg(
				"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u plane_size[0]=%d plane_size[1]=%d\n",
				name, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
				dump_buf->img_info.planeCount, dump_buf->img_addr.width, dump_buf->img_addr.height,
				dump_buf->img_addr.stride_size, plane_size[0], plane_size[1]);

			dumpToFile(name_raw, dump_buf->img_addr.addr[2], dump_buf->img_info.size[2]);

			vio_test_dbg(
				"Dp_worker:: normal dump to file(%s) frame(%d)buf(%d)plane(%d) wxh (%d x %d) plane_size[2]=%d\n",
				name_raw, dump_buf->img_info.frame_id, dump_buf->img_info.buf_index,
				dump_buf->img_info.planeCount, dump_buf->img_addr.width, dump_buf->img_addr.height,
				dump_buf->img_info.size[2]);
		}

		dp_buf_free(dump_buf);
	} else if (PYM_BUF_DUMP == di->enable && pym_buf->pym_img_info.buf_index != -1) {
		uint32_t pipe_id = di->pipe_id;
		uint32_t pym_id = di->pym_id;
		date_type = pym_buf->pym_img_info.data_type;
		round[pipe_id][date_type]++;
		vio_test_dbg("Dp_worker:: Pipe%u pym dump frame(%d)buf(%d)plane(%d)\n",
			      pym_buf->pym_img_info.pipeline_id, pym_buf->pym_img_info.frame_id,
			      pym_buf->pym_img_info.buf_index, pym_buf->pym_img_info.planeCount);

		dump_pym_buf(pipe_id, pym_id, pym_buf, round[pipe_id][date_type]);
		dp_pym_buf_free(pym_buf);
	}

	gettimeofday(&time_end, NULL);
	vio_test_dbg("Dp_worker:: run(%d) frame(%d)buf(%d) dump cost time(%ld)\n", run, pym_buf->pym_img_info.frame_id,
		      pym_buf->pym_img_info.buf_index, time_cost_ms(&time_start, &time_end));
}

void *dp_worker_dump_thread(void *arg)
{
	dp_data_t *d;
	int32_t pthreadRet = 0;
	vio_test_dbg("Test dp_worker_dump_thread start\n");

	while (run || (!vio_test_list_empty(&dp->dp_done))) {
		pthread_mutex_lock(&dp->mtx);
		if (vio_test_list_empty(&dp->dp_done)) {
			vio_test_dbg("done list is empty.");
			pthreadRet = pthread_cond_wait(&dp->cond, &dp->mtx);
			if (pthreadRet != 0) {
				pthread_mutex_unlock(&dp->mtx);
				break;
			}
		}

		//when used for deinit
		if (vio_test_list_empty(&dp->dp_done)) {
			pthread_mutex_unlock(&dp->mtx);
			continue;
		}

		d = list_entry(dp->dp_done.next, dp_data_t, node);
		vio_test_list_del(&d->node);
		pthread_mutex_unlock(&dp->mtx);

		dp_worker_data_dump(&d->di);

		d->di.buf.img_info.buf_index = -1;
		d->di.pym_buf.pym_img_info.buf_index = -1;

		pthread_mutex_lock(&dp->mtx);
		vio_test_list_add_tail(&d->node, &dp->dp_pending);
		pthread_mutex_unlock(&dp->mtx);
	}

	vio_test_dbg("Test dp_worker_dump_thread exit.\n");
	return NULL;
}

static void dp_worker_list_view(void)
{
	int p = 0, d = 0;
	struct list_head *this_list, *next;

	list_for_each_safe(this_list, next, &dp->dp_pending)
		p++;

	list_for_each_safe(this_list, next, &dp->dp_done)
		d++;

	vio_test_dbg("Dp_worker:: dp_worker pending list count %d\n", p);
	vio_test_dbg("Dp_worker:: dp_worker done list count %d\n", d);
}

int32_t dp_worker_data_process(dp_info_t *const in)
{
	int32_t ret = 0;
	dp_data_t *d;

	if (dp == NULL) {
		vio_test_dbg("Dp_worker not init, skip.\n");
		return 0;
	}

	pthread_mutex_lock(&dp->mtx);
	if (vio_test_list_empty(&dp->dp_pending)) {
		vio_test_dbg("Dp_worker:: dp_worker pending list is empty. skip dump!");
		dp_worker_list_view();
		pthread_mutex_unlock(&dp->mtx);
		return 0;
	}

	d = list_entry(dp->dp_pending.next, dp_data_t, node);
	d->di.enable = in->enable;

	if (NORMAL_BUF_DUMP == in->enable && in->buf.img_info.buf_index != -1) {
		d->di.enable = in->enable;
		d->di.pipe_id = in->pipe_id;
		ret = buf_copy_to_dump(&(d->di.buf), &(in->buf));
		if (ret < 0) {
			pthread_mutex_unlock(&dp->mtx);
			vio_test_err(
				"Dp_worker:: dp_worker prepare copy failed ==> frame(%d)buf(%d)plane(%d) wxh (%d x %d) stride = %u\n",
				in->buf.img_info.frame_id, in->buf.img_info.buf_index, in->buf.img_info.planeCount,
				in->buf.img_addr.width, in->buf.img_addr.height, in->buf.img_addr.stride_size);
			dp_buf_free(&(d->di.buf));
			return -1;
		}
	} else if (PYM_BUF_DUMP == in->enable && in->pym_buf.pym_img_info.buf_index != -1) {
		d->di.enable = in->enable;
		d->di.pipe_id = in->pipe_id;
		d->di.pym_id = in->pym_id;
		ret = pymbuf_copy_to_dump(&(d->di.pym_buf), &(in->pym_buf));
		if (ret < 0) {
			pthread_mutex_unlock(&dp->mtx);
			vio_test_err("Dp_worker:: dp_worker prepare pym copy failed ==> frame(%d)buf(%d)plane(%d)\n",
				      in->pym_buf.pym_img_info.frame_id, in->pym_buf.pym_img_info.buf_index,
				      in->pym_buf.pym_img_info.planeCount);
			dp_pym_buf_free(&(d->di.pym_buf));
			return -1;
		}
	}

	vio_test_list_move_tail(&d->node, &dp->dp_done);
	pthread_mutex_unlock(&dp->mtx);
	pthread_cond_signal(&dp->cond);
	return ret;
}

void dp_worker_data_construct()
{
	for (uint32_t i = 0; i < DATA_CNT; i++) {
		g_dd[i] = (dp_data_t *)calloc(sizeof(dp_data_t), 1);
		if (g_dd[i] != NULL) {
			g_dd[i]->di.buf.img_info.buf_index = -1;
			g_dd[i]->di.pym_buf.pym_img_info.buf_index = -1;
			vio_test_list_add_tail(&g_dd[i]->node, &dp->dp_pending);
		} else {
			vio_test_dbg("Dp_worker:: dp_worker_data_construct g_dd[%u]  alloc failed\n", i);
		}
	}
}

void dp_worker_data_deconstruct()
{
	for (uint32_t i = 0; i < DATA_CNT; i++) {
		if (g_dd[i] != NULL) {
			//vio_test_dbg("Dp_worker:: free g_dd[%u] = %p ===\n", i, g_dd[i]);
			free(g_dd[i]);
			g_dd[i] = NULL;
		}
	}
	vio_test_dbg("Dp_worker:: dp_worker_data_deconstruct done.\n");
}

void dp_worker_init()
{
	int ret;
	dp = (dp_list_t *)calloc(sizeof(dp_list_t), 1);

	pthread_mutex_init(&dp->mtx, NULL);
	pthread_cond_init(&dp->cond, NULL);

	INIT_LIST_HEAD(&dp->dp_pending);
	INIT_LIST_HEAD(&dp->dp_done);

	dp_worker_data_construct();

	ret = pthread_create(&pid_d, NULL, (void* (*)(void*))dp_worker_dump_thread, NULL);
	if (ret) {
		vio_test_dbg("Dp_worker:: dp_dump_thread thread create failed\n");
		return;
	}
	vio_test_dbg("Dp_worker:: dp_worker_init done.\n");
}

void dp_worker_deinit()
{
	vio_test_dbg("Dp_worker:: dp_worker_deinit start.\n");
	pthread_mutex_lock(&dp->mtx);
	dp_worker_list_view();
	pthread_mutex_unlock(&dp->mtx);
	run = 0;
	pthread_cond_signal(&dp->cond);
	pthread_join(pid_d, NULL);
	dp_worker_data_deconstruct();
	pthread_mutex_destroy(&dp->mtx);
	pthread_cond_destroy(&dp->cond);
	free(dp);
	dp = NULL;
	vio_test_dbg("Dp_worker::dp_worker_deinit done.\n");
}
