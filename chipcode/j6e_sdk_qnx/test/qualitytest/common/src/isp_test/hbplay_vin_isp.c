/**
 * Copyright 2023 <Copyright hobot>
 * @brief Store isp image files
 * @date 12/09/2024
 * @author jieda.li
 */

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "../../source/S08_ISP/feature_test/include/test_isp_dump.h"
#include "hb_tool_server.h"


int raw_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const hb_vio_buffer_t *normal_buf)
{
	uint32_t pipe_id;
	char	*plane0_addr = NULL;
	int32_t	 format_index = 0;

	if (normal_buf == NULL) {
		test_vio_err("NULL param set, err.\n");
		return -1;
	}
	pipe_id = normal_buf->img_info.pipeline_id;
	int buf_index = normal_buf->img_info.buf_index;

	pic_info_t hbplayer_info;

	if (normal_buf->img_info.img_format >= HB_YUV420SP_RAW12 &&
	    normal_buf->img_info.img_format <= HB_YUV422_RAW16) {
		format_index = 2; // This type of raw is in index 2
	}
	plane0_addr = normal_buf->img_addr.addr[format_index];
	hbplayer_info.pipe_id = pipe_id;
	hbplayer_info.frame_id = normal_buf->img_info.frame_id;
	hbplayer_info.width = normal_buf->img_addr.width;
	hbplayer_info.height = normal_buf->img_addr.height;
	hbplayer_info.stride = normal_buf->img_addr.stride_size;
	hbplayer_info.chn_id = 0;


	uint32_t size = normal_buf->img_info.size[format_index];
	uint32_t plane_size[ISP_AXI_OUTPUT_MAX_PLANES] = { 0 };

	switch (normal_buf->img_info.img_format) {
	case HB_RGB:
		hbplayer_info.type = RGB888_DATA;
		hbplayer_info.format = RGB888;
		test_vio_info(
			"isp image format RGB888 buf plane0 size (%d)\n",
			normal_buf->img_info.size[format_index]);
		plane_size[0] = size;
		break;
	case HB_RAW12:
	case HB_YUV420SP_RAW12:
	case HB_YUV422_RAW12:
		hbplayer_info.type = RAW_DATA;
		hbplayer_info.format = RAW_COMP_12;
		test_vio_info(
			"isp image format RAW_COMP_12 buf plane0 size (%d)\n",
			normal_buf->img_info.size[format_index]);
		plane_size[0] = size;
		break;
	case HB_RAW16:
	case HB_YUV420SP_RAW16:
	case HB_YUV422_RAW16:
		hbplayer_info.type = RAW_DATA;
		hbplayer_info.format = RAW_16;
		test_vio_info(
			"isp image format RAW_16 buf plane0 size (%d)\n",
			normal_buf->img_info.size[format_index]);
		plane_size[0] = size;
		break;
	default:
		test_vio_info("invaild image format %d\n",
				(int32_t)normal_buf->img_info.img_format);
		return -1;
	}

	if (size == 0 || plane0_addr == NULL) {
		test_vio_err(
			"Pipe(%u) invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, hbplayer_info.frame_id, buf_index,
			hbplayer_info.width, hbplayer_info.height,
			hbplayer_info.stride);
		return -1;
	}
	test_vio_info(
		"Pipe(%u) raw Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		"plane size %d add0 %p size %u\n",
		pipe_id, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
		hbplayer_info.height, hbplayer_info.stride, size, plane0_addr,
		plane_size[0]);
	hb_tool_send_yuv_pic(vpm_isp_event, &hbplayer_info, (void *)plane0_addr,
			     plane_size[0], NULL, 0, 0, 0);
	return 0;
}

int pym_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const pym_buffer_v3_t *pym_buf,
			  PYM_LAYER_TYPE_E	 enable_layer)
{
	uint32_t pipe_id;
	uint32_t img_width = 0;
	uint32_t img_height = 0;
	uint32_t img_stride_size = 0;
	char	*plane0_addr = NULL;
	char	*plane1_addr = NULL;
	uint32_t type_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA) {
		test_vio_info("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

	pic_info_t hbplayer_info;

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.pipe_id = pym_buf->pym_img_info.pipeline_id << 8;
	hbplayer_info.chn_id = enable_layer;

	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		img_width = pym_buf->ds_out[type_index].width;
		img_height = pym_buf->ds_out[type_index].height;
		img_stride_size = pym_buf->ds_out[type_index].stride_size;
		plane0_addr = pym_buf->ds_out[type_index].addr[0];
		plane1_addr = pym_buf->ds_out[type_index].addr[1];
	}

	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_err(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, enable_layer, type_index,
			hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_yuv_pic(vpm_isp_event, &hbplayer_info, (void *)plane0_addr,
			     size, (void *)(plane1_addr), size / 2, 0, 0);
	test_vio_info(
		"Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		"plane size %d add0 %p add1 %p\n",
		pipe_id, enable_layer, type_index, hbplayer_info.frame_id,
		buf_index, hbplayer_info.width, hbplayer_info.height,
		hbplayer_info.stride, size, plane0_addr, plane1_addr);
	return 0;
}

int yuv_img_hbplayer_show(tool_event_t		*vpm_isp_event,
			  const hb_vio_buffer_t *normal_buf)
{
	uint32_t pipe_id;
	char	*plane0_addr = NULL;
	char	*plane1_addr = NULL;

	if (normal_buf == NULL) {
		test_vio_err("NULL param set.\n");
		return -1;
	}
	pipe_id = normal_buf->img_info.pipeline_id;
	int buf_index = normal_buf->img_info.buf_index;

	pic_info_t hbplayer_info;

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.frame_id = normal_buf->img_info.frame_id;

	plane0_addr = normal_buf->img_addr.addr[0];
	plane1_addr = normal_buf->img_addr.addr[1];

	hbplayer_info.width = normal_buf->img_addr.width;
	hbplayer_info.height = normal_buf->img_addr.height;
	hbplayer_info.stride = normal_buf->img_addr.stride_size;
	hbplayer_info.chn_id = 0;
	hbplayer_info.pipe_id = pipe_id;
	uint32_t size = normal_buf->img_info.size[0];
	uint32_t plane_size[ISP_AXI_OUTPUT_MAX_PLANES] = { 0 };

	switch (normal_buf->img_info.img_format) {
	case HB_YUV444:
		hbplayer_info.format = YUV444;
		test_vio_info(
			"isp image format YUV444 buf plane0 size (%d)plane1 size(%d)\n",
			normal_buf->img_info.size[0],
			normal_buf->img_info.size[1]);
		plane_size[0] = size;
		plane_size[1] = size * 2;
		break;
	case HB_YUV422:
	case HB_YUV422_RAW12:
	case HB_YUV422_RAW16:
		hbplayer_info.format = YUV422;
		test_vio_info(
			"isp image format YUV422 buf plane0 size (%d)plane1 size(%d)\n",
			normal_buf->img_info.size[0],
			normal_buf->img_info.size[1]);
		plane_size[0] = size;
		plane_size[1] = size;
		break;
	case HB_YUV420SP:
	case HB_YUV420SP_RAW12:
	case HB_YUV420SP_RAW16:
		hbplayer_info.format = YUVNV12;
		test_vio_info(
			"isp image format NV12 buf plane0 size (%d)plane1 size(%d)\n",
			normal_buf->img_info.size[0],
			normal_buf->img_info.size[1]);
		plane_size[0] = size;
		plane_size[1] = normal_buf->img_info.size[1];
		break;
	default:
		test_vio_info("invaild image format %d\n",
				(int32_t)normal_buf->img_info.img_format);
		return -1;
	}

	if (size == 0 || (plane0_addr == NULL && plane1_addr == NULL)) {
		test_vio_err(
			"Pipe(%u) invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, hbplayer_info.frame_id, buf_index,
			hbplayer_info.width, hbplayer_info.height,
			hbplayer_info.stride);
		return -1;
	}

	test_vio_info(
		"Pipe(%u) yuv Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		"plane size %d add0 %p size %u add1 %p size %u\n",
		pipe_id, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
		hbplayer_info.height, hbplayer_info.stride, size, plane0_addr,
		plane_size[0], plane1_addr, plane_size[1]);
	hb_tool_send_yuv_pic(vpm_isp_event, &hbplayer_info, (void *)plane0_addr,
			     plane_size[0], (void *)(plane1_addr),
			     plane_size[1], 0, 0);

	return 0;
}

void exec_shell(const char *command, char *output, size_t output_size) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        test_vio_err("popen failed");
        return;
    }

    if (output != NULL) {
        memset(output, 0, output_size);
        size_t total_read = 0;
        while (fgets(output + total_read, output_size - total_read, fp) != NULL) {
            total_read = strlen(output);
            if (total_read >= output_size - 1) {
                break;
            }
        }
    }

    int status = pclose(fp);
    if (status == -1) {
        test_vio_err("pclose failed");
        return;
    }
    
}

void endless_loop(){
    test_vio_warn("Enter endless loop because of error!!!");
    int loop = 0;
    while (1){
        test_vio_info("endless loop%d...", loop);
        loop++;
        sleep(10);
    }
}

int rename_trace_file() {
    const char *filename = "trace.dat";
    if (access(filename, F_OK) == -1) {
        return 1;
    }

    char new_filename[256];
    int index = 1;
    do {
        snprintf(new_filename, sizeof(new_filename), "trace.dat.%d", index);
        index++;
    } while (access(new_filename, F_OK) == 0);

    if (rename(filename, new_filename) == 0) {
        return 0;
    } else {
        test_vio_err("rename failed");
        return -1;
    }
}

void start_vio_trace(){
    char output[1024];
    exec_shell("stat=$(trace-cmd stat);if echo ${stat} |grep -q \"vio_trace\" && echo ${stat} |grep -q \"Tracing is enabled\"; then echo true;else echo false;fi",
        output, sizeof(output));
    if(strcmp("true\n", output) == 0){
        test_vio_info("no need to start vio_trace");
    } else {
        test_vio_info("starting vio_trace");
        exec_shell("trace-cmd reset -b 20480", NULL, 0);
        exec_shell("trace-cmd start -e  vio_trace", NULL, 0);
        test_vio_info("vio_trace start done");
    }
}

void extract_trace(){
    test_vio_keyinfo("Extracting trace.dat...");
    (void)rename_trace_file();
    exec_shell("trace-cmd extract", NULL, 0);
    test_vio_keyinfo("Extract finished");
}

void preheat_trace_cmd(){
    exec_shell("trace-cmd stat", NULL, 0);  // trace-cmd
}
