#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "vio_test_utilities.h"

#ifdef ENABLE_HBPLAYER
#include "viomontor.h"
#endif

int pym_img_hbplayer_show(const pym_buffer_v2_t *pym_buf, PYM_LAYER_TYPE enable_layer)
{
	uint32_t pipe_id;
	uint32_t img_width;
	uint32_t img_height;
	uint32_t img_stride_size;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	uint32_t type_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA) {
		test_vio_info("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

#ifdef ENABLE_HBPLAYER
	struct cmd_header hbplayer_info;

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.frame_plane = (pym_buf->pym_img_info.pipeline_id << 8) + enable_layer;

	if (enable_layer == PYM_SRC_DATA) {
		img_width = pym_buf->src_out.width;
		img_height = pym_buf->src_out.height;
		img_stride_size = pym_buf->src_out.stride_size;
		plane0_addr = pym_buf->src_out.addr[0];
		plane1_addr = pym_buf->src_out.addr[1];
	} else if (enable_layer == PYM_US_DATA) {
		img_width = pym_buf->us_roi.width;
		img_height = pym_buf->us_roi.height;
		img_stride_size = pym_buf->us_roi.stride_size;
		plane0_addr = pym_buf->us_roi.addr[0];
	} else if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		img_width = pym_buf->ds_roi[type_index].width;
		img_height = pym_buf->ds_roi[type_index].height;
		img_stride_size = pym_buf->ds_roi[type_index].stride_size;
		plane0_addr = pym_buf->ds_roi[type_index].addr[0];
		plane1_addr = pym_buf->ds_roi[type_index].addr[1];
	} else if (enable_layer >= PYM_GS0_DATA && enable_layer <= PYM_GS4_DATA) {
		type_index = (uint32_t)(enable_layer - GS_TYPE_OFFSET);
		img_width = pym_buf->gs[type_index].width;
		img_height = pym_buf->gs[type_index].height;
		img_stride_size = pym_buf->gs[type_index].stride_size;
		plane0_addr = pym_buf->gs[type_index].addr[0];
		plane1_addr = pym_buf->gs[type_index].addr[1];
	} else if (enable_layer >= PYM_BL0_DATA && enable_layer <= PYM_BL4_DATA) {
		type_index = (uint32_t)(enable_layer - BL_TYPE_OFFSET);
		img_width = pym_buf->bl[type_index].width;
		img_height = pym_buf->bl[type_index].height;
		img_stride_size = pym_buf->bl[type_index].stride_size;
		plane0_addr = pym_buf->bl[type_index].addr[0];
		plane1_addr = pym_buf->bl[type_index].addr[1];
	}

	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	hbplayer_info.length = size + size / 2;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_info(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	send_yuvdata(&hbplayer_info, (void *)plane0_addr, size, (void *)(plane1_addr), size / 2);
	test_vio_info("Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		      "plane size %d total length %d add0 %p add1 %p\n",
		      pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
		      hbplayer_info.height, hbplayer_info.stride, size, hbplayer_info.length, plane0_addr, plane1_addr);
#endif
	return 0;
}

int normal_img_hbplayer_show(const hb_vio_buffer_t *normal_buf)
{
	uint32_t pipe_id;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;

	if (normal_buf == NULL) {
		test_vio_info("NULL param set, err.");
		return -1;
	}
	pipe_id = normal_buf->img_info.pipeline_id;
	int buf_index = normal_buf->img_info.buf_index;
	int img_format = -1;

#ifdef ENABLE_HBPLAYER
	struct cmd_header hbplayer_info;

	hbplayer_info.type = YUV_DATA;
	//hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = normal_buf->img_info.frame_id;

	plane0_addr = normal_buf->img_addr.addr[0];
	plane1_addr = normal_buf->img_addr.addr[1];

	hbplayer_info.width = normal_buf->img_addr.width;
	hbplayer_info.height = normal_buf->img_addr.height;
	hbplayer_info.stride = normal_buf->img_addr.stride_size;

	uint32_t size = hbplayer_info.height * hbplayer_info.stride;
	uint32_t plane_size[HB_VIO_BUFFER_MAX_PLANES] = { 0 };

	switch (normal_buf->img_info.img_format) {
	case HB_YUV422:
		hbplayer_info.format = YUV422;
		test_vio_info("isp image format YUV422 buf plane0 size (%d)plane1 size(%d)\n",
			      normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
		hbplayer_info.length = 2 * size;
		plane_size[0] = size;
		plane_size[1] = size;
		test_vio_info("isp image format YUV422 hbplayer_info.length %u y plane size %u\n", hbplayer_info.length,
			      size);
		break;
	case HB_YUV420SP:
		hbplayer_info.format = YUVNV12;
		test_vio_info("isp image format NV12 buf plane0 size (%d)plane1 size(%d)\n",
			      normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
		hbplayer_info.length = size + size / 2;
		plane_size[0] = size;
		plane_size[1] = size / 2;
		test_vio_info("isp image format NV12 hbplayer_info.length %u y planesiz %u\n", hbplayer_info.length,
			      size);
		break;
	default:
		test_vio_info("invaild image format %d\n", (int32_t)normal_buf->img_info.img_format);
		return -1;
	}

	//hbplayer_info.length = size + size/2;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_info("Pipe(%u) invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			      pipe_id,

			      hbplayer_info.frame_id, buf_index, hbplayer_info.width, hbplayer_info.height,
			      hbplayer_info.stride);
		return -1;
	}

	test_vio_info("Pipe(%u) yuv Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		      "plane size %d total length %d add0 %p size %u add1 %p size %u\n",
		      pipe_id, hbplayer_info.frame_id, buf_index, hbplayer_info.width, hbplayer_info.height,
		      hbplayer_info.stride, size, hbplayer_info.length, plane0_addr, plane_size[0], plane1_addr,
		      plane_size[1]);
	send_yuvdata(&hbplayer_info, (void *)plane0_addr, plane_size[0], (void *)(plane1_addr), plane_size[1]);

#endif
	return 0;
}

int pym_layer_img_info_attach(const pym_buffer_v2_t *pym_buf, PYM_LAYER_TYPE enable_layer, address_info_t *info)

{
	if (pym_buf == NULL || info == NULL) {
		test_vio_info("invaild param in pym_layer_img_info_attach \n");
		return -1;
	}
	uint32_t type_index = 0;
	address_info_t pym_layer_info;
	uint32_t pipe_id = pym_buf->pym_img_info.pipeline_id;

	if (enable_layer == PYM_SRC_DATA) {
		pym_layer_info = pym_buf->src_out;
	} else if (enable_layer == PYM_US_DATA) {
		pym_layer_info = pym_buf->us_roi;
	} else if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		pym_layer_info = pym_buf->ds_roi[type_index];
	} else if (enable_layer >= PYM_GS0_DATA && enable_layer <= PYM_GS4_DATA) {
		type_index = (uint32_t)(enable_layer - GS_TYPE_OFFSET);
		pym_layer_info = pym_buf->gs[type_index];
	} else if (enable_layer >= PYM_BL0_DATA && enable_layer <= PYM_BL4_DATA) {
		type_index = (uint32_t)(enable_layer - BL_TYPE_OFFSET);
		pym_layer_info = pym_buf->bl[type_index];
	} else {
		test_vio_info("Pipe(%u)invaild PYM_LAYER_TYPE was set %d \n", pipe_id, (int)enable_layer);
		return -1;
	}
	test_vio_info(
		"Pipe(%u)pym_layer_img_info_attach layer %d info: size w x h = %d x %d stride %d add0 %p add1 %p paddr0 %lx paddr1 %lx \n",
		pipe_id, (int)enable_layer, pym_layer_info.width, pym_layer_info.height, pym_layer_info.stride_size,
		pym_layer_info.addr[0], pym_layer_info.addr[1], pym_layer_info.paddr[0], pym_layer_info.paddr[1]);

	memcpy(info, &pym_layer_info, sizeof(address_info_t));
	return 0;
}

int get_img_info_from_pym(PYM_LAYER_TYPE pym_layer, const pym_buffer_v2_t *pym_data, hb_vio_buffer_t *data)
{
	if (data == NULL || pym_data == NULL || pym_layer >= PYM_INVAILD_DATA || pym_layer < PYM_SRC_DATA) {
		test_vio_info("get_img_info_from_pym -> invaild param set\n");
		return -1;
	}
	uint32_t pipe_id = pym_data->pym_img_info.pipeline_id;
	data->img_info = pym_data->pym_img_info;

	switch (pym_layer) {
	case PYM_SRC_DATA:
		data->img_addr = pym_data->src_out;
		break;
	case PYM_US_DATA:
		data->img_addr = pym_data->us_roi;
		break;
	case PYM_DS0_DATA:
	case PYM_DS1_DATA:
	case PYM_DS2_DATA:
	case PYM_DS3_DATA:
	case PYM_DS4_DATA:
	case PYM_DS5_DATA:
		data->img_addr = pym_data->ds_roi[pym_layer - DS_TYPE_OFFSET];
		break;
	case PYM_GS0_DATA:
	case PYM_GS1_DATA:
	case PYM_GS2_DATA:
	case PYM_GS3_DATA:
	case PYM_GS4_DATA:
		data->img_addr = pym_data->gs[pym_layer - GS_TYPE_OFFSET];
		break;
	case PYM_BL0_DATA:
	case PYM_BL1_DATA:
	case PYM_BL2_DATA:
	case PYM_BL3_DATA:
	case PYM_BL4_DATA:
		data->img_addr = pym_data->bl[pym_layer - BL_TYPE_OFFSET];
		break;
	default:
		test_vio_info("Pipe(%u) get_img_info_from_pym not support pym layer type%d.\n", pipe_id,
			      (int)pym_layer);
		return -1;
	}

	data->img_info.size[0] = data->img_addr.width * data->img_addr.height;
	data->img_info.size[1] = data->img_info.size[0] / 2;

	test_vio_info(
		"Pipe(%u)Pym layer %d info: frame %d buf %d w x h = %d x %d addr0 %p, addr1 %p pddr0 0x%llx pddr1 0x%llx size0 %u size1 %u\n",
		pipe_id, pym_layer, data->img_info.frame_id, data->img_info.buf_index, data->img_addr.width,
		data->img_addr.height, data->img_addr.addr[0], data->img_addr.addr[1], data->img_addr.paddr[0],
		data->img_addr.paddr[1], data->img_info.size[0], data->img_info.size[1]);
	return 0;
}
