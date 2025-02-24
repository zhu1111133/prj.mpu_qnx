#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "dp_worker.h"
#include "gdc_json_parser.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "vpm_test.h"
#include "common_utils.h"
#include "iar_draw.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#define vio_test_pr_fmt(fmt) "[VIO TEST VIN API TC]:[%s][%d]" fmt, __func__, __LINE__

#define HW_TIMER 24000

using namespace ::testing;

class VinCaseTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VinCaseTest case" << std::endl;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VinCaseTest case" << std::endl;
	}

    public:
};

void embbed_buf_info_print(const embed_data_info_t *emb)
{
	if (emb != NULL) {
		vio_gtest_dbg("embbed pipe(%d)sensor%d(%s)frame(%u)time_stamp(%lums)count(%u)"
			      "line(%d,%d,%d,%d) w x h(%dx%d) exp(%u-%d:%u,%u,%u,%u) temp(%d-%d:%d,%d)\n",
			      emb->port, emb->dev_port, (emb->cust.name) ? emb->cust.name : "unknown", emb->frame_id,
			      emb->time_stamp / HW_TIMER, emb->frame_count, emb->line[0], emb->line[1], emb->line[2],
			      emb->line[3], emb->width, emb->height, emb->exposure, emb->num_exp, emb->exposures[0],
			      emb->exposures[1], emb->exposures[2], emb->exposures[3], emb->temperature, emb->num_temp,
			      emb->temperatures[0], emb->temperatures[1]);
	}
	return;
}

int vapi_cim_data_feadback_worker_func(vpm_test_context *context)
{
	int32_t ret;
	hb_vio_buffer_t buf;
	hb_vio_buffer_t fb_buf;
	char file_name[64];
	embed_data_info_t emb = { 0 };
	void *pget;
	int32_t need_dump;

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type;
	info->work_count++;

	vio_gtest_info("vapi_cim_data_worker_func....\n");

	if (info->data_type != HB_VIO_CIM_RAW_DATA && info->data_type != HB_VIO_CIM_YUV_DATA &&
	    info->data_type != HB_VIO_EMBED_DATA && info->data_type != HB_VIO_EMBED_INFO &&
	    info->data_type != HB_VIO_CIM_ROI_DATA) {
		vio_gtest_err("err:pipe(%u)Not cim dma data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}

	if (info->data_type == HB_VIO_EMBED_INFO) {
		cim_type = HB_CAM_EMB_INFO;
		pget = &emb;
		need_dump = 0;
	} else {
		if (info->data_type == HB_VIO_CIM_RAW_DATA) {
			cim_type = HB_CAM_RAW_DATA;
		} else if (info->data_type == HB_VIO_CIM_ROI_DATA) {
			cim_type = HB_CAM_ROI_DATA;
		} else if (info->data_type == HB_VIO_CIM_YUV_DATA) {
			cim_type = HB_CAM_YUV_DATA;
			pget = &buf;
		} else if (info->data_type == HB_VIO_EMBED_DATA) {
			cim_type = HB_CAM_EMB_DATA;
			pget = &buf;
		} else {
			vio_gtest_dbg("Pipe(%u) invaild cim dma data type %d\n", info->pipe_id, info->data_type);
			return -1;
		}
		pget = &buf;
		need_dump = context->need_dump;
	}

	vio_gtest_dbg("Try to get Pipe(%u) HB_VIO_CIM_FEEDBACK_SRC_DATA\n", info->pipe_id);

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_CIM_FEEDBACK_SRC_DATA, &fb_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get raw feedback src failed!\n", info->pipe_id);
		return -1;
	} else {
		vio_gtest_dbg("Get pipe(%u) raw feedback src done !\n", info->pipe_id);
	}

	normal_buf_info_print(&fb_buf);
	uint32_t size = fb_buf.img_info.size[0];
	vio_gtest_dbg("Get pipe(%u) raw feedback size %d.\n", info->pipe_id, size);

	if (load_file_2_buff(context->cim_src_pic, fb_buf.img_addr.addr[0], size) < 0) {
		vio_gtest_dbg("pipe(%u) raw file read failed size %d !\n", info->pipe_id, size);
		return -1;
	}

	//time out now is invaild param
	ret = hb_vio_run_raw(info->pipe_id, &fb_buf, 1000);
	if (ret < 0) {
		vio_gtest_dbg("Get pipe(%u) raw feedback failed. !\n", info->pipe_id);
		return -1;
	}

	vio_gtest_info("Try to get Pipe(%u) data type %d\n", info->pipe_id, info->data_type);

	ret = hb_cam_get_data(info->pipe_id, cim_type, pget);
	if (ret < 0) {
		vio_gtest_dbg("err(%d):pipe(%u)Not hb_cam_get_data data type (%d)\n", ret, info->pipe_id, cim_type);
		return -1;
	}

	info->work_count++;
	if (info->data_type == HB_VIO_EMBED_INFO) {
		embbed_buf_info_print(&emb);
	} else {
		normal_buf_info_print(&buf);
	}

	if (need_dump > 0) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;

		if (HB_VIO_CIM_RAW_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_ROI_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_YUV_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.yuv420sp",
				 info->pipe_id, info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
					 buf.img_info.size[1]);
		} else if (HB_VIO_EMBED_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_emb_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		}

		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);

		vio_gtest_dbg("pipe(%u) dumpToFile cim dma image format %d cost time %d ms\n", info->pipe_id, info->data_type,
			      time_cost);
	}

	ret = hb_cam_free_data(info->pipe_id, cim_type, pget);
	if (ret < 0) {
		vio_gtest_dbg("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id, info->data_type);
		return -1;
	}
	vio_gtest_dbg("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);

	return 0;
}

int cim_data_worker_func(vpm_test_context *context)
{
	int32_t ret;
	hb_vio_buffer_t buf;
	char file_name[64];
	embed_data_info_t emb = { 0 };
	void *pget;
	int32_t need_dump;

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type;

	if (info->data_type != HB_VIO_CIM_RAW_DATA && info->data_type != HB_VIO_CIM_YUV_DATA &&
	    info->data_type != HB_VIO_EMBED_DATA && info->data_type != HB_VIO_EMBED_INFO &&
	    info->data_type != HB_VIO_CIM_ROI_DATA) {
		vio_gtest_err("err:pipe(%u)Not cim dma data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}

	if (info->data_type == HB_VIO_EMBED_INFO) {
		cim_type = HB_CAM_EMB_INFO;
		pget = &emb;
		need_dump = 0;
	} else {
		if (info->data_type == HB_VIO_CIM_RAW_DATA) {
			cim_type = HB_CAM_RAW_DATA;
		} else if (info->data_type == HB_VIO_CIM_ROI_DATA) {
			cim_type = HB_CAM_ROI_DATA;
		} else if (info->data_type == HB_VIO_CIM_YUV_DATA) {
			cim_type = HB_CAM_YUV_DATA;
			pget = &buf;
		} else if (info->data_type == HB_VIO_EMBED_DATA) {
			cim_type = HB_CAM_EMB_DATA;
			pget = &buf;
		} else {
			vio_gtest_dbg("Pipe(%u) invaild cim dma data type %d\n", info->pipe_id, info->data_type);
			return -1;
		}
		pget = &buf;
		need_dump = context->need_dump;
	}

	vio_gtest_dbg("Try to get Pipe(%u) data type %d\n", info->pipe_id, info->data_type);

	ret = hb_cam_get_data(info->pipe_id, cim_type, pget);
	if (ret < 0) {
		vio_gtest_err("err(%d):pipe(%u)Not hb_cam_get_data data type (%d)\n", ret, info->pipe_id, cim_type);
		return -1;
	}

	info->work_count++;
	if (info->data_type == HB_VIO_EMBED_INFO) {
		embbed_buf_info_print(&emb);
	} else {
		normal_buf_info_print(&buf);
	}

	if (need_dump > 0) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;

		if (HB_VIO_CIM_RAW_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_ROI_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_YUV_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.yuv420sp",
				 info->pipe_id, info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
					 buf.img_info.size[1]);
		} else if (HB_VIO_EMBED_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_emb_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		}

		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);

		vio_gtest_dbg("pipe(%u) dumpToFile cim dma image format %d cost time %d ms\n", info->pipe_id, info->data_type,
			      time_cost);
	}

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t dst_buf;

		buf.img_addr.stride_size = buf.img_addr.width;

		ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", info->pipe_id, ret);
		}
		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./gdc_out_pipe_%d_%d_%d_%d.yuv", info->pipe_id,
				 dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}
#ifdef ENABLE_DISPLAY
		if (context->iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)dst_buf.img_addr.addr[0],
						      (void *)dst_buf.img_addr.addr[1]);
		}
#endif

		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	} else {
#ifdef ENABLE_DISPLAY
		if (context->iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)buf.img_addr.addr[0], (void *)buf.img_addr.addr[1]);
		}
#endif
	}

	ret = hb_cam_free_data(info->pipe_id, cim_type, pget);

	if (ret < 0) {
		vio_gtest_err("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id, info->data_type);
		return -1;
	}
	vio_gtest_dbg("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);

	return 0;
}

int cim_dma_data_worker_func(vpm_test_context *context)
{
	int32_t ret;
	hb_vio_buffer_t buf;
	char file_name[64];
	embed_data_info_t emb = { 0 };
	void *pget;
	int32_t need_dump;

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type;

	if (info->data_type != HB_VIO_CIM_RAW_DATA && info->data_type != HB_VIO_CIM_YUV_DATA &&
	    info->data_type != HB_VIO_EMBED_DATA && info->data_type != HB_VIO_EMBED_INFO) {
		vio_gtest_dbg("err:pipe(%u)Not cim dma data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}

	if (info->data_type == HB_VIO_EMBED_INFO) {
		cim_type = HB_CAM_EMB_INFO;
		pget = &emb;
		need_dump = 0;
	} else {
		if (info->data_type == HB_VIO_CIM_RAW_DATA) {
			cim_type = HB_CAM_RAW_DATA;
		} else if (info->data_type == HB_VIO_CIM_YUV_DATA) {
			cim_type = HB_CAM_YUV_DATA;
			pget = &buf;
		} else if (info->data_type == HB_VIO_EMBED_DATA) {
			cim_type = HB_CAM_EMB_DATA;
			pget = &buf;
		} else {
			vio_gtest_dbg("Pipe(%u) invaild cim dma data type %d\n", info->pipe_id, info->data_type);
			return -1;
		}
		pget = &buf;
		need_dump = context->need_dump;
	}

	vio_gtest_dbg("Try to get Pipe(%u) data type %d\n", info->pipe_id, info->data_type);

	ret = hb_cam_get_data(info->pipe_id, cim_type, pget);
	if (ret < 0) {
		vio_gtest_dbg("err(%d):pipe(%u)Not hb_cam_get_data data type (%d)\n", ret, info->pipe_id, cim_type);
		return -1;
	}

	info->work_count++;
	if (info->data_type == HB_VIO_EMBED_INFO) {
		embbed_buf_info_print(&emb);
	} else {
		normal_buf_info_print(&buf);
	}

	if (need_dump > 0) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;

		if (HB_VIO_CIM_RAW_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_YUV_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.yuv420sp",
				 info->pipe_id, info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
					 buf.img_info.size[1]);
		} else if (HB_VIO_EMBED_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_emb_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, buf.img_info.frame_id);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		}

		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);

		vio_gtest_dbg("pipe(%u) dumpToFile cim dma image format %d cost time %d ms\n", info->pipe_id, info->data_type,
			      time_cost);
	}

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t dst_buf;

		buf.img_addr.stride_size = buf.img_addr.width;

		ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", info->pipe_id, ret);
		}
		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./gdc_out_pipe_%d_%d_%d_%d.yuv", info->pipe_id,
				 dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}
#ifdef ENABLE_DISPLAY
		if (context->iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)dst_buf.img_addr.addr[0],
						      (void *)dst_buf.img_addr.addr[1]);
		}
#endif

		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	} else {
#ifdef ENABLE_DISPLAY
		if (context->iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)buf.img_addr.addr[0], (void *)buf.img_addr.addr[1]);
		}
#endif
	}

	ret = hb_cam_free_data(info->pipe_id, cim_type, pget);
	if (ret < 0) {
		vio_gtest_dbg("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id, info->data_type);
		return -1;
	}
	vio_gtest_dbg("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);

	return 0;
}

int cim_dma_data_cond_worker_func(vpm_test_context *context)
{
	int32_t ret;
	hb_vio_buffer_t buf;
	char file_name[64];

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type;

	if (info->data_type != HB_VIO_CIM_RAW_DATA && info->data_type != HB_VIO_CIM_YUV_DATA) {
		vio_gtest_dbg("err:pipe(%u)Not cim dma data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}

	if (info->data_type == HB_VIO_CIM_RAW_DATA) {
		cim_type = HB_CAM_RAW_DATA;
	} else if (info->data_type == HB_VIO_CIM_YUV_DATA) {
		cim_type = HB_CAM_YUV_DATA;
	} else {
		vio_gtest_dbg("Pipe(%u) invaild cim dma data type %d\n", info->pipe_id, info->data_type);
		return -1;
	}

	vio_gtest_dbg("Try to get Pipe(%u) data type %d\n", info->pipe_id, info->data_type);

	ret = hb_cam_get_data(info->pipe_id, cim_type, &buf);
	if (ret < 0) {
		vio_gtest_dbg("err:pipe(%u)Not cim dma data type (%d)\n", info->pipe_id, info->data_type);
		return -1;
	}

	info->work_count++;
	normal_buf_info_print(&buf);

	if (context->need_dump > 0) {
		//local dump
		char file_name[100];
		struct timeval time_now;
		struct timeval time_next;

		if (HB_VIO_CIM_RAW_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.raw", info->pipe_id,
				 info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);
		} else if (HB_VIO_CIM_YUV_DATA == info->data_type) {
			snprintf(file_name, sizeof(file_name), "s%d_cim_dma_type%d_index%d_%03d.yuv420sp",
				 info->pipe_id, info->data_type, buf.img_info.buf_index, info->work_count);
			gettimeofday(&time_now, NULL);
			dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
					 buf.img_info.size[1]);
		}

		gettimeofday(&time_next, NULL);
		int time_cost = time_cost_ms(&time_now, &time_next);

		vio_gtest_dbg("pipe(%u) dumpToFile cim dma image format %d cost time %d ms\n", info->pipe_id, info->data_type,
			      time_cost);
	}

	uint32_t water_mark_line = buf.img_info.water_mark_line;
	//pre interrupt buf should not put back to driver
	if (water_mark_line < PYM_FULL_DATA_WATER_LINE) {
		vio_gtest_dbg(
			"SKIP Free ! We get pre-done buf water_mark_line (%u) !!! pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) \n",
			water_mark_line, info->pipe_id, info->data_type, buf_name[info->data_type],
			buf.img_info.frame_id, buf.img_info.buf_index);
	} else {
		ret = hb_cam_free_data(info->pipe_id, cim_type, &buf);
		if (ret < 0) {
			vio_gtest_dbg("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id,
				      info->data_type);
			return -1;
		}
	}
	vio_gtest_dbg("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);

	return 0;
}

void *cim_data_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u) cim_data_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = cim_dma_data_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test cim_dma_data_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(20000);
	}

	vio_gtest_dbg("pipe(%u)cim_data_worker_thread quit !\n", info->pipe_id);
	return NULL;
}

void *vapi_cim_data_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u) cim_data_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = cim_data_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_err("pipe(%u)Test cim_dma_data_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
		usleep(20000);
	}

	vio_gtest_dbg("pipe(%u)cim_data_worker_thread quit !\n", info->pipe_id);
	return NULL;
}

void *cim_data_cond_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)cim_data_worker_thread Ready !\n", info->pipe_id);

	while (info->running) {
		ret = cim_dma_data_cond_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test cim_dma_data_worker_func faild, total %u \n", info->pipe_id,
				      context->error[info->data_type]);
		}
	}

	vio_gtest_dbg("pipe(%u)cim_data_worker_thread quit !\n", info->pipe_id);
	return NULL;
}

TEST_F(VinCaseTest, vin_cim_data_raw)
{
	vio_gtest_dbg("------- Test case VinCaseTest vin_cim_data raw -----\n");
	int ret;

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(cim_dma_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test cimdma work loop %d.\n", pipe_id, TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, cim_data_worker_thread, (void *)(&TestContext));
		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
}

TEST_F(VinCaseTest, vin_cim_data_cond_yuv)
{
	vio_gtest_dbg("------- Test case vin_cim_data_cond_yuv yuv  -----\n");
	int ret;

	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cim_data_cond_worker_thread,
				     (void *)(&TestContext[id]));

		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", id, TestContext[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}
}

TEST_F(VinCaseTest, vin_cim_data_yuv)
{
	vio_gtest_dbg("------- Test case vin_cim_data yuv  -----\n");
	int ret;

	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cim_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", id, TestContext[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}
}

TEST_F(VinCaseTest, evm_vin_cim_data_yuv_gdc_stitch)
{
	vio_gtest_dbg("------- Test case vin_cim_data yuv  -----\n");
	int ret;
	uint32_t *cfg_buf[HB_VIO_PIPELINE_MAX];
	uint64_t config_size[HB_VIO_PIPELINE_MAX];

	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_YUV_DATA;
		TestContext[id].work_info.running = 1;

		TestContext[id].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";

		context_info_check(&TestContext[id]);

		if (TestContext[id].need_gdc_process >= 0) {
			ASSERT_EQ(gdc_cfg_bin_gen(TestContext[id].gdc_cfg, NULL, (void **)&cfg_buf[id],
						  &config_size[id]),
				  0);
			ASSERT_EQ(hb_vio_set_gdc_cfg(id, cfg_buf[id], config_size[id]), 0);
			hb_vio_free_gdc_cfg(cfg_buf[id]);
		}
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(start_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cim_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", id, TestContext[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(stop_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}
}

TEST_F(VinCaseTest, vin_fps_ctl_api)
{
	vio_gtest_dbg("------- Test case vin_cim_data yuv  -----\n");
	int ret;

	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cim_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_set_fps_ctrl(id, 1, 30, 15), 0);
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", id, TestContext[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_stop(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}
}

TEST_F(VinCaseTest, vin_get_sns_info)
{
	vio_gtest_dbg("------- Test case VinCaseTest vin_get_sns_info -----\n");
	int ret;
	cam_parameter_t sp;

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);
	ASSERT_EQ(hb_cam_get_sns_info(pipe_id, &sp, 0), 0);
	ASSERT_EQ(hb_cam_get_sns_info(pipe_id, &sp, 1), 0);
	ASSERT_EQ(hb_cam_get_sns_info(pipe_id, &sp, 3), 0);
	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
}

TEST_F(VinCaseTest, vapi_cim_data_feedback_raw)
{
	vio_gtest_dbg("------- Test case VinCaseTest vapi_cim_data_feedback_raw -----\n");
	int ret;

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(vapi_cim_data_feadback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test vapi_cim_data_worker_func work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VinCaseTest, vapi_cim_test_pattern)
{
	vio_gtest_dbg("------- Test case vapi_cim_test_pattern  -----\n");
	int ret;

	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	//ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	//pipe_id = 0;
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		//ASSERT_EQ(hb_cam_start(id), 0);
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test cim dma  work thread%lu---running.\n", id, TestContext[id].work_info.thid);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test cim dma work thread%lu---try stop.\n", id, TestContext[id].work_info.thid);
		pthread_join(TestContext[id].work_info.thid, NULL);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	//ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		vio_gtest_info("pipe(%d) error number =%d.\n", id,
			       TestContext[id].error[TestContext[id].work_info.data_type]);

		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}
}
