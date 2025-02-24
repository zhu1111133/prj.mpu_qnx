#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "common_utils.h"
#include "vpm_pym_case.h"
#include "vpm_gdc_case.h"
#include "gdc_json_parser.h"
#include "vpm_test.h"
#include "dp_worker.h"
#include "md5.h"
#include "iar_draw.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "hb_api_isp.h"
#include "hbn_api_isp.h"
#include "hbn_pym_cfg.h"
#include "hb_mem_mgr.h"
#include "vapi_isp_case.h"
#include "hb_isp_internal.h"
#include "hb_vpfhl_interface.h"

#ifdef ENABLE_BPU
#include "bpu_hack_process.h"
#include "bpu_process_with_model.h"
#include "bpu_dnn.h"
#endif
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *t_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST PYM TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmPymTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmPymTest case" << std::endl;
		pthread_mutex_init(&pym_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
#ifdef ENABLE_HBPLAYER
		t_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(t_event, NULL, NULL, NULL, NULL, NULL);
#endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmPymTest case" << std::endl;
		pthread_mutex_destroy(&pym_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(t_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t pym_lock;
};

static pthread_mutex_t g_pym_lock = PTHREAD_MUTEX_INITIALIZER;
static uint32_t stop_get_data_pym = 0;
static void dump_vnode_image_group(uint32_t pipe_id, uint32_t id, uint32_t index,
				   hbn_vnode_image_group_t *out_img_group)
{
	char file_name[64];
	int size;
	int i;

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((out_img_group->buf_group.bit_map & (1 << i)) == 0)
			continue;
		hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group->buf_group.graph_group[i].virt_addr[0],
						 out_img_group->buf_group.graph_group[i].size[0]);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group->buf_group.graph_group[i].virt_addr[1],
						 out_img_group->buf_group.graph_group[i].size[1]);

		snprintf(file_name, sizeof(file_name), "s%u_pym_n%d_ds%d_%dx%d_f%u.yuv", pipe_id, index, i,
			 out_img_group->buf_group.graph_group[i].stride,
			 out_img_group->buf_group.graph_group[i].vstride, out_img_group->info.frame_id);
		dumpToFile2plane(file_name, (char *)(out_img_group->buf_group.graph_group[i].virt_addr[0]),
				 (char *)(out_img_group->buf_group.graph_group[i].virt_addr[1]),
				 out_img_group->buf_group.graph_group[i].size[0],
				 out_img_group->buf_group.graph_group[i].size[1]);
	}
	vio_gtest_info("[S%d][N%d] out_img_group bitmap = %d\n", pipe_id, id, out_img_group->buf_group.bit_map);
}

int pym_feedback_cached_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	uint32_t pym_id = context->pym_id;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	pym_buf_info_print(&pym_buf);

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	if (context->md5_check) {
		uint8_t md5_value[HB_VIO_PYM_MAX_LAYER * MD5_LEN];
		memset(md5_value, 0, HB_VIO_PYM_MAX_LAYER * MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&pym_buf, pym_data_type, context->md5_data);
			vio_gtest_dbg("Pipe(%u)pym init md5.\n", info->pipe_id);
			print_hash(context->md5_data);
		} else {
			buf_md5_sum(&pym_buf, pym_data_type, md5_value);
			if (memcmp((char *)md5_value, (char *)context->md5_data, MD5_LEN)) {
				printf("md5 check error!\n");
				vio_gtest_err("Pipe(%u)md5 check error.\n", info->pipe_id);
				print_hash(md5_value);
				return 55555;
			}
		}
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret |= hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

static void pym_buffer_to_graph_buffer(pym_buffer_v3_t *vio_buf, hb_mem_graphic_buf_t *grap_buffer)
{
	int32_t format;
	switch (vio_buf->pym_img_info.img_format) {
	case HB_YUV420SP:
		format = MEM_PIX_FMT_NV12;
		break;
	default:
		vio_gtest_err("invaild format %d.\n", vio_buf->pym_img_info.img_format);
		format = MEM_PIX_FMT_NONE;
		break;
	}
	vio_gtest_info("vio format=%d, graph format = %d ", vio_buf->pym_img_info.img_format, format);

	for (int32_t i = 0; i < HB_VIO_PYM_DS_LAYER; i++) {
		if (vio_buf->ds_out[i].paddr[0] == 0)
			continue;

		grap_buffer[i].plane_cnt = vio_buf->pym_img_info.planeCount;
		grap_buffer[i].fd[0] = vio_buf->ds_out[i].fd[0];
		grap_buffer[i].fd[1] = vio_buf->ds_out[i].fd[1];
		grap_buffer[i].phys_addr[0] = vio_buf->ds_out[i].paddr[0];
		grap_buffer[i].phys_addr[1] = vio_buf->ds_out[i].paddr[1];
		grap_buffer[i].virt_addr[0] = (uint8_t *)vio_buf->ds_out[i].addr[0];
		grap_buffer[i].virt_addr[1] = (uint8_t *)vio_buf->ds_out[i].addr[1];
		grap_buffer[i].width = vio_buf->ds_out[i].width;
		grap_buffer[i].height = vio_buf->ds_out[i].height;
		grap_buffer[i].stride = vio_buf->ds_out[i].stride_size;
		grap_buffer[i].size[0] = grap_buffer[i].width * grap_buffer[i].height;
		grap_buffer[i].size[1] = grap_buffer[i].size[0] / 2;
		grap_buffer[i].format = format;
		vio_gtest_info(
			"graph %d,plane(%d)w x h(%dx%d) add0 %p,size0 %lu,add1 %p,size1 %lu,fd0 %d,fd1 %d,paddr0 =0x%lx\n",
			i, grap_buffer[i].plane_cnt, grap_buffer[i].width, grap_buffer[i].height,
			grap_buffer[i].virt_addr[0], grap_buffer[i].size[0], grap_buffer[i].virt_addr[1],
			grap_buffer[i].size[1], grap_buffer[i].fd[0], grap_buffer[i].fd[1],
			grap_buffer[i].phys_addr[0]);
	}
}

int pym_feedback_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];
	char file_name[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	uint32_t pym_id = context->pym_id;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	if ((context->read_file_once & 1 << src_vpm_buf.img_info.buf_index) == 0) {
		if (context->pym_src_pic == NULL) {
			if (src_vpm_buf.img_addr.width == 3840)
				snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/4k.yuv");
			else if (src_vpm_buf.img_addr.width == 1920)
				snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/1080p.yuv");
			else if (src_vpm_buf.img_addr.width == 1280)
				snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/720.yuv");
			else
				snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/32*32.yuv");
		}
		read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				src_vpm_buf.img_info.size[0]);
		context->read_file_once |= 1 << src_vpm_buf.img_info.buf_index;
		vio_gtest_info("buf[%d] read %s done\n", src_vpm_buf.img_info.buf_index, src_pic);
	}

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	hb_mem_graphic_buf_t grap_buffer[HB_VIO_PYM_DS_LAYER];
	pym_buffer_to_graph_buffer(&pym_buf, grap_buffer);

	pym_buf_info_print(&pym_buf);

	if (context->need_bpu_process == 1) {
		vio_gtest_info("pipe(%u)get data type(%d) need bpu !\n", info->pipe_id, info->data_type);
#ifdef ENABLE_BPU
		address_info_t img_info_bpu;
		memset(&img_info_bpu, 0, sizeof(address_info_t));
		int32_t ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info_bpu);
		uint32_t size = img_info_bpu.stride_size * img_info_bpu.height * 3 / 2;
		bpu_dnn_process(info->pipe_id, img_info_bpu.addr[0], img_info_bpu.width, img_info_bpu.height);
#endif
	}


#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		pym_img_hbplayer_show((void *)t_event, &pym_buf, pym_layer_type);
	}
#endif

#ifdef ENABLE_DISPLAY
	if (context->iar_display > 0 && context->pym_show_layer >= 0) {
		address_info_t img_info;
		int32_t r;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret == 0) {
			r = display_idu_frame_yuv_ctx((void *)img_info.addr[0], (void *)img_info.addr[1]);
			if (r == 0)
				vio_gtest_dbg("pym layer %d info for idu set done\n", (int)pym_layer_type);
			else if (r == -1)
				vio_gtest_dbg("pym layer %d info for idu set error\n", (int)pym_layer_type);
		} else {
			vio_gtest_dbg("pym layer %d info invaild for idu.\n", (int)pym_layer_type);
		}
	}
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t temp_buf;
		hb_vio_buffer_t dst_buf;
		pym_buf_info_print(&pym_buf);
		memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
		ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
		if (ret < 0) {
			vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
			ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
			return -1;
		}

		ret = hb_vio_run_gdc(info->pipe_id, &temp_buf, &dst_buf, context->need_gdc_process);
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
		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	}

	if (context->md5_check) {
		uint8_t md5_value[HB_VIO_PYM_MAX_LAYER * MD5_LEN];
		memset(md5_value, 0, HB_VIO_PYM_MAX_LAYER * MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&pym_buf, pym_data_type, context->md5_data);
		} else {
			buf_md5_sum(&pym_buf, pym_data_type, md5_value);
			if (memcmp(md5_value, context->md5_data, HB_VIO_PYM_MAX_LAYER * MD5_LEN)) {
				printf("md5 check error!\n");
				return 55555;
			}
		}
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret |= hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

int pym_feedback_mix_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];
	char file_name[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	const char *src_pic = src_input_file;

	if (info->pipe_id == 0) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	} else if (info->pipe_id == 1) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p.yuv";
	} else if (info->pipe_id == 2) {
		src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";
	} else {
		vio_gtest_err("wrong info->pipe_id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
		return -1;
	}

	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	uint32_t pym_id = context->pym_id;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d_pipe%d.yuv", info->work_count,
			 info->pipe_id);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	pym_buf_info_print(&pym_buf);

	if (context->need_bpu_process == 1) {
		ret = bpu_module_process(context, pym_data_type, &pym_buf, pym_layer_type, NULL); //Normal buf NULL
		if (ret < 0) {
			vio_gtest_dbg(" pipe(%u) bpu_module_process failed\n", info->pipe_id);
		}
	}

#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
		pym_img_hbplayer_show((void *)t_event, &pym_buf, pym_layer_type);
	}
#endif

#ifdef ENABLE_DISPLAY
	if (context->iar_display > 0 && context->pym_show_layer >= 0) {
		address_info_t img_info;
		int32_t r;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret == 0) {
			r = display_idu_frame_yuv_ctx((void *)img_info.addr[0], (void *)img_info.addr[1]);
			if (r == 0)
				vio_gtest_dbg("pym layer %d info for idu set done\n", (int)pym_layer_type);
			else if (r == -1)
				vio_gtest_dbg("pym layer %d info for idu set error\n", (int)pym_layer_type);
		} else {
			vio_gtest_dbg("pym layer %d info invaild for idu.\n", (int)pym_layer_type);
		}
	}
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t temp_buf;
		hb_vio_buffer_t dst_buf;
		pym_buf_info_print(&pym_buf);
		memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
		ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
		if (ret < 0) {
			vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
			ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
			return -1;
		}

		ret = hb_vio_run_gdc(info->pipe_id, &temp_buf, &dst_buf, context->need_gdc_process);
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
		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	}

	if (context->md5_check) {
		uint8_t md5_value[HB_VIO_PYM_MAX_LAYER * MD5_LEN];
		memset(md5_value, 0, HB_VIO_PYM_MAX_LAYER * MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&pym_buf, pym_data_type, context->md5_data);
		} else {
			buf_md5_sum(&pym_buf, pym_data_type, md5_value);
			if (memcmp(md5_value, context->md5_data, HB_VIO_PYM_MAX_LAYER * MD5_LEN)) {
				printf("md5 check error!\n");
				return 55555;
			}
		}
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret |= hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

int pym_feedback_service_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	uint32_t pym_id = context->pym_id;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return 0;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
				      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
		}

		if (ret == -24) {
			vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__, info->pipe_id,
				      ret);
			usleep(10 * 1000);
			return 0;
		} else {
			vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id, ret);
			EXPECT_EQ(ret, 0);
			return -1;
		}
	} else {
		pym_buf_info_print(&pym_buf);
	}

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret |= hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

int feedback_pym_gdc_bind_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];
	char file_name[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	hb_vio_buffer_t gdc_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;

	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_DATA, &gdc_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	normal_buf_info_print(&gdc_buf);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_out_pipe_%d_%d_%d_%d.yuv", info->pipe_id,
			 gdc_buf.img_addr.width, gdc_buf.img_addr.height, info->work_count);
		dumpToFile2plane(file_name, gdc_buf.img_addr.addr[0], gdc_buf.img_addr.addr[1],
				 gdc_buf.img_addr.width * gdc_buf.img_addr.height,
				 gdc_buf.img_addr.width * gdc_buf.img_addr.height / 2);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret = hb_vio_free_gdcbuf(info->pipe_id, &gdc_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, gdc_buf.img_info.frame_id,
			      gdc_buf.img_info.buf_index);
	}
	return ret;
}

int feedback_pym_idu_bind_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];
	char file_name[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;

	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	return ret;
}

int isp_data_gdc_pym2_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	hb_vio_buffer_t isp_buf;
	pym_buffer_v3_t pym_buf;

	info = &context->work_info;
	info->work_count++;
	//coverity[overrun-buffer-val:SUPPRESS]
	ret = hb_vio_get_data(info->pipe_id, (VIO_DATA_TYPE_E)context->isp_show, &isp_buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, context->isp_show);
		return ret;
	}
	normal_buf_info_print(&isp_buf);

	if (context->need_gdc_process >= 0) {
		hb_vio_buffer_t dst_buf;
		isp_buf.img_info.size[1] = isp_buf.img_info.size[0] / 2;

		ret = hb_vio_run_gdc(4, &isp_buf, &dst_buf, context->need_gdc_process);
		if (ret < 0) {
			vio_gtest_err("hb_vio_run_gdc pipe: %d failed: %d\n", info->pipe_id, ret);
			return ret;
		}

		ret = hb_vio_free_gdcbuf(4, &dst_buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}

		ret = hb_vio_get_data(4, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_err("pipe(%u)get data type(%d) failed!\n", 4, info->data_type);
			return ret;
		}
		pym_buf_info_print(&pym_buf);

		if (context->use_gpu > 0 && info->pipe_id == 0) {
			vio_gtest_info("context->use_gpu !!\n");
		}

		ret = hb_vio_free_pymbuf(4, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpm pym free failed.\n");
		}
	}

	ret = hb_vio_free_ispbuf(info->pipe_id, &isp_buf);
	vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id, context->isp_show,
		      buf_name[context->isp_show], isp_buf.img_info.frame_id, isp_buf.img_info.buf_index);
	return ret;
}

int isp_data_condition_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	hb_vio_buffer_t buf;
	int cond_time = context->condition_time;
	info = &context->work_info;
	info->work_count++;
	if (context->isp_show > 0) {
		//coverity[overrun-buffer-val:SUPPRESS]
		ret = hb_vio_get_data_conditional(info->pipe_id, (VIO_DATA_TYPE_E)context->isp_show, &buf, cond_time);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, context->isp_show);
			return ret;
		} else {
			normal_buf_info_print(&buf);
		}
		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info;
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = NORMAL_BUF_DUMP;
			memcpy(&dump_info.buf, &buf, sizeof(hb_vio_buffer_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			char file_name[100];
			struct timeval time_now;
			struct timeval time_next;
			int size = -1;
			size = buf.img_addr.stride_size * buf.img_addr.height;
			vio_gtest_dbg("yuv stride_size(%u) w x h%u x %u, size %d\n", buf.img_addr.stride_size,
					  buf.img_addr.width, buf.img_addr.height, size);
			if (HB_YUV422 == buf.img_info.img_format) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv422", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size);
			} else if (HB_YUV420SP == buf.img_info.img_format) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.yuv420sp", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], size, size / 2);
			} else if (buf.img_info.img_format >= HB_RAW &&
				   buf.img_info.img_format <= HB_RAW24) {
				snprintf(file_name, sizeof(file_name), "s%d_isp_type%d_index%d_%03d.raw", info->pipe_id,
					 info->data_type, buf.img_info.buf_index, info->work_count);
				gettimeofday(&time_now, NULL);
				dumpToFile(file_name, buf.img_addr.addr[0], size);
			} else {
				vio_gtest_err(" Pipe(%u) Wrong ISP type(%d) image format(%d)\n", info->pipe_id, info->data_type,
						  buf.img_info.img_format);
				hb_vio_free_ispbuf(info->pipe_id, &buf);
				vio_gtest_dbg("Pipe(%u)isp free data type(%d) (%s) done.\n", info->pipe_id, info->data_type,
						  buf_name[info->data_type]);
				return -1;
			}
			gettimeofday(&time_next, NULL);
			int time_cost = time_cost_ms(&time_now, &time_next);
			vio_gtest_dbg("pipe(%u)dumpToFile isp image format %s cost time %d ms\n", info->pipe_id,
					  buf_format[buf.img_info.img_format], time_cost);
		}
		ret = hb_vio_free_ispbuf(info->pipe_id, &buf);
	}

	return ret;

}

int pym_data_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;
	char file_name[64];
	hb_vio_buffer_t isp_buf;

	info = &context->work_info;
	info->work_count++;
	uint32_t pym_id = context->pym_id;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_err("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return ret;
	} else {
		//pym_buf.pym_img_info.data_type =  info->data_type;
		pym_buf_info_print(&pym_buf);
	}

	if(context->sleep_time > 0 ){
		usleep(context->sleep_time);
		vio_gtest_info("pipe(%u)get data sleep(%d)\n", info->pipe_id, context->sleep_time);
	}
	vpm_test_calculate_fps(0, 0, info->pipe_id);
	ret = vpm_frame_info_check(info->pipe_id, &pym_buf.pym_img_info, HB_VIO_PYM_DATA_V3, FRAME_MEASURE_ONLY_MODE);
	if (context->need_bpu_process == 1) {
		vio_gtest_info("pipe(%u)get data type(%d) need bpu !\n", info->pipe_id, info->data_type);
#ifdef ENABLE_BPU
		address_info_t img_info_bpu;
		memset(&img_info_bpu, 0, sizeof(address_info_t));
		int32_t ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info_bpu);
		uint32_t size = img_info_bpu.stride_size * img_info_bpu.height * 3 / 2;

		pthread_mutex_lock(&g_pym_lock);
		bpu_dnn_process(info->pipe_id, img_info_bpu.addr[0], img_info_bpu.width, img_info_bpu.height);
		pthread_mutex_unlock(&g_pym_lock);
#endif
	}

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.ds_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
	}
#endif
#ifdef ENABLE_HBPLAYER
	if (context->pym_show_layer >= PYM_DS0_DATA && context->pym_show_layer < PYM_INVAILD_DATA &&
	    context->isp_show != HBPLAYER_ISP_DATA_ENABLE && (context->hbplayer_show)) {
	    if(context->hb_event != NULL)
			pym_img_hbplayer_show((void *)context->hb_event, &pym_buf, pym_layer_type);
		else
			pym_img_hbplayer_show((void *)t_event, &pym_buf, pym_layer_type);
	}
#endif

#ifdef ENABLE_DISPLAY
	if (context->iar_display > 0 && context->pym_show_layer >= 0 && context->need_gdc_process < 0) {
		address_info_t img_info;
		int32_t r;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret == 0) {
			r = display_idu_frame_yuv_ctx((void *)img_info.addr[0], (void *)img_info.addr[1]);
			if (r == 0)
				vio_gtest_dbg("pym layer %d info for idu set done\n", (int)pym_layer_type);
			else if (r == -1)
				vio_gtest_dbg("pym layer %d info for idu set error\n", (int)pym_layer_type);
		} else {
			vio_gtest_dbg("pym layer %d info invaild for idu.\n", (int)pym_layer_type);
		}
	}
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	if (context->md5_check) {
		uint8_t md5_value[MD5_LEN];
		char md5_str[MD5_LEN * 2 + 2];
		address_info_t img_info;
		memset(&img_info, 0, sizeof(address_info_t));
		int ret = pym_layer_img_info_attach(&pym_buf, pym_layer_type, &img_info);
		if (ret != 0) {
			vio_gtest_dbg("pym layer %d info invaild for md5.\n", (int)pym_layer_type);
		}
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			memset(context->md5_data, 0, HB_VIO_PYM_MAX_LAYER * MD5_LEN);
			img_md5_sum(&img_info, context->md5_data);
			format_hash(context->md5_data, md5_str, sizeof(md5_str));
			vio_gtest_info("Pipe(%u) layer %d md5 first: %s\n", info->pipe_id, pym_layer_type, md5_str);
		} else {
			memset(md5_value, 0, MD5_LEN);
			img_md5_sum(&img_info, md5_value);
			format_hash(md5_value, md5_str, sizeof(md5_str));
			if (memcmp(md5_value, context->md5_data, MD5_LEN)) {
				vio_gtest_err("Pipe(%u) layer %d frame %d md5 %s check error\n", info->pipe_id,
					      pym_layer_type, info->work_count, md5_str);
				if (context->md5_check > 1) {
					printf("Pipe(%u) layer %d frame %d md5 %s check error\n", info->pipe_id,
					       pym_layer_type, info->work_count, md5_str);
				}
				return -55555;
			} else {
				vio_gtest_dbg("Pipe(%u) layer %d frame %d md5 %s check ok\n", info->pipe_id,
					      pym_layer_type, info->work_count, md5_str);
				if ((context->md5_check > 1) && ((info->work_count % context->md5_check) == 0)) {
					printf("Pipe(%u) layer %d frame %d md5 %s check ok\n", info->pipe_id,
					       pym_layer_type, info->work_count, md5_str);
				}
			}
		}
	}

	if (context->need_gdc_process >= 0 && context->isp_show == 0 && context->need_gdc_process != 1000) {
		hb_vio_buffer_t temp_buf;
		hb_vio_buffer_t dst_buf;
		pym_buf_info_print(&pym_buf);
		memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
		ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
		if (ret < 0) {
			vio_gtest_err("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
			ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
			return -1;
		}

		ret = hb_vio_run_gdc(info->pipe_id, &temp_buf, &dst_buf, context->need_gdc_process);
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

#if 0
#ifdef ENABLE_DISPLAY
		if (context->iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)dst_buf.img_addr.addr[0],
						      (void *)dst_buf.img_addr.addr[1]);
		}
#endif
#endif
		if (context->iar_display > 0) {
			vio_gtest_info("pym layer %d after gdc for gpu and idu.\n", (int)pym_layer_type);
		}

		ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
		if (ret < 0) {
			vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
				      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
		}
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("vpp pym free failed.\n");
		return ret;
	}

	if (context->need_pause) {
		usleep(1000 * 2000);
		usleep((rand() % 80) * 1000); // call pause in every point between fs and next fs
		ret = hb_vio_pause_pipeline(info->pipe_id);
		if (ret != 0) {
			vio_gtest_err("pipe(%u) pause fail\n", info->pipe_id);
		} else {
			usleep(1000 * 2000);
			ret = hb_vio_resume_pipeline(info->pipe_id);
			if (ret != 0)
				vio_gtest_err("pipe(%u) resume fail\n", info->pipe_id);
		}
	}

	vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type], pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.buf_index);
	return ret;
}

int pym_data_service_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;

	info = &context->work_info;
	info->work_count++;
	uint32_t pym_id = context->pym_id;

	vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	if (stop_get_data_pym == 1) {
		int loop = 0;
		while (1) {
			vio_gtest_warn("endless loop%d...", loop);
			loop++;
			sleep(10);
		}
	}

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		if (stop_get_data == 1) {
			printf("info->pipe_id =%d,Enter endless loop because of errror!!!", info->pipe_id);
			stop_get_data_pym = 1;
		}
		if (ret == -24 && info->get_data_retry_count < 50) {
			info->get_data_retry_count++;
			vio_gtest_warn("==== hb_vio_get_data(%d) no available buf ret %d, get_data_retry_count %d\n", info->pipe_id, ret, 
			info->get_data_retry_count);
			usleep(10 * 1000);
			return 0;
		} else {
			vio_gtest_err("==== hb_vio_get_data(%d) fail ret %d\n", info->pipe_id, ret);
			EXPECT_EQ(ret, 0);
			return -1;
		}
	} else {
		info->get_data_retry_count = 0;
		pym_buf_info_print(&pym_buf);
	}

	vpm_test_calculate_fps(0, 0, info->pipe_id);

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.ds_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
	}
#endif

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("vpp pym free failed.\n");
		return ret;
	}
	vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type], pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.buf_index);
	return ret;
}

int pym_data_2a_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;

	while (context->work_info.work_count < context->loop_cnt) {
		info = &context->work_info;

		uint32_t pym_id = context->pym_id;

		vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);

		info->work_count++;

		ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			if (ret == -24) {
				vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
					      info->pipe_id, ret);
				usleep(10 * 1000);
				continue;
			} else {
				vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id,
					      ret);
				EXPECT_EQ(ret, 0);
				break;
			}
		} else {
			pym_buf_info_print(&pym_buf);
		}

#if 0
		uint64_t vaddr = (uint64_t)pym_buf.ds_out.addr[0];
		uint64_t size = pym_buf.pym_img_info.size[0];

		ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
		if (ret < 0) {
			vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
		} else {
			vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
		}
#endif

		// get 2a
		EXPECT_EQ(hb_isp_get_ae_info(info->pipe_id, &get_ae_info), 0);
		vio_gtest_info("ae_info.ae_exposure = %d,ae_info.again=%d,ae_info.dgain = %d,%d,%d,%d,%d\n",
			       get_ae_info.ae_exposure, get_ae_info.again, get_ae_info.dgain, get_ae_info.ispgain,
			       get_ae_info.sys_exposure, get_ae_info.status_info_exp_log2, get_ae_info.cur_lux);
		EXPECT_EQ(hb_isp_get_awb_info(info->pipe_id, &get_awb_info), 0);
		vio_gtest_info("awb_info.bgain = %d,awb_info.rgain=%d\n", get_awb_info.bgain, get_awb_info.rgain);

		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info = {0};
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = PYM_BUF_DUMP;
			memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			return ret;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

int pym_data_cond_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_v3_t pym_buf;

	info = &context->work_info;
	info->work_count++;
	uint32_t pym_id = context->pym_id;
	int cond_time = context->condition_time;

	vio_gtest_dbg("Try to get Pipe(%u) data type(%d) (%s) condition time %d\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type], cond_time);

	ret = hb_vio_get_data_conditional(info->pipe_id, info->data_type, &pym_buf, cond_time);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return -1;
	} else {
		pym_buf_info_print(&pym_buf);
	}

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.src_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_invalidate_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_invalid_cache_debug  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_invalid_cache_debug  sucess\n", info->pipe_id);
	}
#endif

	uint32_t water_mark_line = pym_buf.pym_img_info.water_mark_line;

	if (1 == context->need_dump) {
		//worker thread dump
		dp_info_t dump_info = {0};
		dump_info.pipe_id = info->pipe_id;
		dump_info.enable = PYM_BUF_DUMP;
		memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
		dp_worker_data_process(&dump_info);
	} else if (2 == context->need_dump) {
		//local dump
		dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
	}

	//pre interrupt buf should not put back to driver
	if (water_mark_line < PYM_FULL_DATA_WATER_LINE) {
		vio_gtest_dbg(
			"SKIP Free ! We get pre-done buf water_mark_line (%u) !!! pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) \n",
			pym_buf.pym_img_info.water_mark_line, info->pipe_id, info->data_type, buf_name[info->data_type],
			pym_buf.pym_img_info.frame_id, pym_buf.pym_img_info.buf_index);

	} else {
		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			return -1;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return 0;
}

int pym_common_feedback_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_common_t pym_common_buf;

	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_COMMON_DATA;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s)\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	normal_buf_info_print(&src_vpm_buf);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}

	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_common_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return ret;
	}

	pym_common_buf_info_print(&pym_common_buf);

	if (context->need_dump > 0) {
		dump_pym_common_buf(info->pipe_id, &pym_common_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
		hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_common_buf);
		return -1;
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_common_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id,
			      pym_common_buf.pym_img_info.frame_id, pym_common_buf.pym_img_info.buf_index);
	}
	vio_gtest_dbg("Put pipe(%u)pym common data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
		      info->data_type, buf_name[info->data_type], pym_common_buf.pym_img_info.frame_id,
		      pym_common_buf.pym_img_info.buf_index);

	return ret;
}

int pym_common_data_worker_func(vpm_test_context *context)
{
	int32_t ret = 0;
	work_info_t *info;
	pym_buffer_common_t pym_common_buf;

	info = &context->work_info;
	info->work_count++;

	vio_gtest_dbg("Try to get Pipe(%u) pym common data type(%d)(%s)\n", info->pipe_id, info->data_type,
		      buf_name[info->data_type]);

	if (info->data_type != HB_VIO_PYM_COMMON_DATA) {
		vio_gtest_dbg("ERR: Not pym common data type.  Pipe(%u) data type(%d)(%s)\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type]);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_common_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)get data type(%d) failed!\n", info->pipe_id, info->data_type);
		return ret;
	} else {
		pym_common_buf_info_print(&pym_common_buf);
	}

	if (context->need_dump > 0) {
		dump_pym_common_buf(info->pipe_id, &pym_common_buf, info->work_count);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_common_buf);
	if (ret < 0) {
		vio_gtest_dbg("vpp pym free failed.\n");
		return ret;
	}
	vio_gtest_dbg("Put pipe(%u)pym common data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
		      info->data_type, buf_name[info->data_type], pym_common_buf.pym_img_info.frame_id,
		      pym_common_buf.pym_img_info.buf_index);
	return ret;
}

void *pym_common_data_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_worker_thread Ready !\n", info->pipe_id,
		      buf_name[info->data_type]);

	while (info->running) {
		ret = pym_common_data_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_worker_thread faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_worker_thread quit !\n", info->pipe_id,
		      buf_name[info->data_type]);

	return NULL;
}

void *pym_common_data_feedback_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_feedback_worker_thread Ready !\n", info->pipe_id,
		      buf_name[info->data_type]);

	while (info->running) {
		ret = pym_common_feedback_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_feedback_worker_thread faild, total %u \n",
				      info->pipe_id, buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	vio_gtest_dbg("pipe(%u)Test(%s)pym_common_data_feedback_worker_thread quit !\n", info->pipe_id,
		      buf_name[info->data_type]);

	return NULL;
}

void *pym_gdc_data_differ_size_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_buffer_v3_t pym_buf;
	gdc_config_t gdc_user_cfg;
	int32_t gdc_pipe_id = 4;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;

	if (info->pipe_id == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context->need_gdc_process = 0;
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;

	} else if (info->pipe_id == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json";
		context->need_gdc_process = 0;
		gdc_user_cfg.input_width = 1280;
		gdc_user_cfg.input_height = 720;
		gdc_user_cfg.input_stride = 1280;
		gdc_user_cfg.output_width = 1280;
		gdc_user_cfg.output_height = 720;
		gdc_user_cfg.output_stride = 1280;

	} else if (info->pipe_id == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/540p_0_affine.json";
		context->need_gdc_process = 0;

		gdc_user_cfg.input_width = 960;
		gdc_user_cfg.input_height = 540;
		gdc_user_cfg.input_stride = 960;
		gdc_user_cfg.output_width = 960;
		gdc_user_cfg.output_height = 540;
		gdc_user_cfg.output_stride = 960;

	} else if (info->pipe_id == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json";
		context->need_gdc_process = 90;

		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1080; //swap gdc output w & h and make sure width was 16 align
		gdc_user_cfg.output_height = 1920;
		gdc_user_cfg.output_stride = 1088;

	} else {
		vio_gtest_err("wrong pipe id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
	}

	vio_gtest_info("Test pipe %d using gdc_cfg %s \n", info->pipe_id, gdc_cfg);

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;
	EXPECT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_info("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", gdc_pipe_id, hb_common_buf.fd,
		       (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
	EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (context->work_info.work_count < context->loop_cnt) {
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			if (ret == -24) {
				vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
					      info->pipe_id, ret);
				usleep(10 * 1000);
				continue;
			} else {
				vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id,
					      ret);
				EXPECT_EQ(ret, 0);
				return NULL;
			}
		} else {
			pym_buf_info_print(&pym_buf);
		}

#if 0

			vaddr = (uint64_t)pym_buf.src_out.addr[0];
			size = pym_buf.pym_img_info.size[0];

			ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
			if (ret < 0) {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
			} else {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
			}
#endif

		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info = {0};
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = PYM_BUF_DUMP;
			memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}

		if (context->need_gdc_process >= 0) {
			hb_vio_buffer_t temp_buf;
			hb_vio_buffer_t dst_buf;
			memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
			ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
			if (ret < 0) {
				vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
				ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
				EXPECT_EQ(ret, 0);
				break;
			}
			ret = hb_vio_run_gdc_adv(gdc_pipe_id, 0, &gdc_user_cfg, &temp_buf, &dst_buf,
						 context->need_gdc_process);
			if (ret < 0) {
				vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", gdc_pipe_id, ret);
				EXPECT_EQ(ret, 0);
				return NULL;
			}
			if (context->need_dump == 3) {
				char file_name[100];
				snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipein%d.yuv",
					 dst_buf.img_addr.stride_size, dst_buf.img_addr.height,
					 context->work_info.work_count, info->pipe_id);
				dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
						 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
						 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
			}
			ret = hb_vio_free_gdcbuf(gdc_pipe_id, &dst_buf);
			if (ret < 0) {
				vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", gdc_pipe_id,
					      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
			}
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			EXPECT_EQ(ret, 0);
			return NULL;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
		vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id, context->work_info.work_count);
	}
	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	return NULL;
}

void *pym_gdc_data_rotate_worker_thread(void *arg)
{
	int32_t ret;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_buffer_v3_t pym_buf;
	gdc_config_t gdc_user_cfg;
	int32_t gdc_pipe_id = 4;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json";
	const char *gdc_cfg = gdc_cfg_file;

	if (info->pipe_id == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context->need_gdc_process = 0;
	} else if (info->pipe_id == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json";
		context->need_gdc_process = 90;
	} else if (info->pipe_id == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_180_affine.json";
		context->need_gdc_process = 180;
	} else if (info->pipe_id == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_270_affine.json";
		context->need_gdc_process = 270;
	} else {
		vio_gtest_err("wrong pipe id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
	}

	vio_gtest_info("Test pipe %d using gdc_cfg %s \n", info->pipe_id, gdc_cfg);

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1080; //swap gdc output w & h and make sure width was 16 align
		gdc_user_cfg.output_height = 1920;
		gdc_user_cfg.output_stride = 1088;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
		EXPECT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;
	EXPECT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_info("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", gdc_pipe_id, hb_common_buf.fd,
		       (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
	EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (context->work_info.work_count < context->loop_cnt) {
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			if (ret == -24) {
				vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
					      info->pipe_id, ret);
				usleep(10 * 1000);
				continue;
			} else {
				vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id,
					      ret);
				EXPECT_EQ(ret, 0);
				return NULL;
			}
		} else {
			pym_buf_info_print(&pym_buf);
		}

#if 0

			vaddr = (uint64_t)pym_buf.src_out.addr[0];
			size = pym_buf.pym_img_info.size[0];

			ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
			if (ret < 0) {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
			} else {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
			}
#endif

		// get 2a
		EXPECT_EQ(hb_isp_get_ae_info(info->pipe_id, &get_ae_info), 0);
		vio_gtest_info("pipe%d, ae_info.ae_exposure = %d,ae_info.again=%d,ae_info.dgain = %d,%d,%d,%d,%d\n",
			       info->pipe_id, get_ae_info.ae_exposure, get_ae_info.again, get_ae_info.dgain,
			       get_ae_info.ispgain, get_ae_info.sys_exposure, get_ae_info.status_info_exp_log2,
			       get_ae_info.cur_lux);
		EXPECT_EQ(hb_isp_get_awb_info(info->pipe_id, &get_awb_info), 0);
		vio_gtest_info("pipe%d, awb_info.bgain = %d,awb_info.rgain=%d\n", info->pipe_id, get_awb_info.bgain,
			       get_awb_info.rgain);

		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info = {0};
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = PYM_BUF_DUMP;
			memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}

		if (context->need_gdc_process >= 0) {
			hb_vio_buffer_t temp_buf;
			hb_vio_buffer_t dst_buf;
			memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
			ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
			if (ret < 0) {
				vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
				ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
				EXPECT_EQ(ret, 0);
				break;
			}
			ret = hb_vio_run_gdc_adv(gdc_pipe_id, 0, &gdc_user_cfg, &temp_buf, &dst_buf,
						 context->need_gdc_process);
			if (ret < 0) {
				vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", gdc_pipe_id, ret);
				EXPECT_EQ(ret, 0);
				return NULL;
			}
			if (context->need_dump == 3) {
				char file_name[100];
				snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipein%d.yuv",
					 dst_buf.img_addr.stride_size, dst_buf.img_addr.height,
					 context->work_info.work_count, info->pipe_id);
				dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
						 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
						 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
			}
			ret = hb_vio_free_gdcbuf(gdc_pipe_id, &dst_buf);
			if (ret < 0) {
				vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", gdc_pipe_id,
					      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
			}
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			EXPECT_EQ(ret, 0);
			return NULL;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
		vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id, context->work_info.work_count);
	}
	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	return NULL;
}

void *pym_gdc_data_worker_thread(void *arg)
{
	int32_t ret = 0;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_buffer_v3_t pym_buf;
	gdc_config_t gdc_user_cfg;
	int32_t gdc_pipe_id = 4;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
		if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
			gdc_user_cfg.input_width = 640;
			gdc_user_cfg.input_height = 480;
			gdc_user_cfg.input_stride = 640;
			gdc_user_cfg.output_width = 640;
			gdc_user_cfg.output_height = 480;
			gdc_user_cfg.output_stride = 640;
		} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
			gdc_user_cfg.input_width = 640;
			gdc_user_cfg.input_height = 480;
			gdc_user_cfg.input_stride = 640;
			gdc_user_cfg.output_width = 480; //swap gdc output w & h and make sure width was 16 align
			gdc_user_cfg.output_height = 640;
			gdc_user_cfg.output_stride = 480;
		} else {
			vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
			EXPECT_EQ(1, 0);
		}

	} else {
		if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
			gdc_user_cfg.input_width = 1920;
			gdc_user_cfg.input_height = 1080;
			gdc_user_cfg.input_stride = 1920;
			gdc_user_cfg.output_width = 1920;
			gdc_user_cfg.output_height = 1080;
			gdc_user_cfg.output_stride = 1920;
		} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
			gdc_user_cfg.input_width = 1920;
			gdc_user_cfg.input_height = 1080;
			gdc_user_cfg.input_stride = 1920;
			gdc_user_cfg.output_width = 1080; //swap gdc output w & h and make sure width was 16 align
			gdc_user_cfg.output_height = 1920;
			gdc_user_cfg.output_stride = 1088;
		} else {
			vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
			EXPECT_EQ(1, 0);
		}
	}
	vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", pipe_id, gdc_cfg);

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;
	EXPECT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_dbg("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", gdc_pipe_id, hb_common_buf.fd,
		      (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
	EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (context->work_info.work_count < context->loop_cnt) {
		info = &context->work_info;
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
			if (((pipe_mask >> id) & 0x0001) == 0)
				continue;

			info->pipe_id = id;
			vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
			if (ret < 0) {
				if (ret == -24) {
					vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
						      info->pipe_id, ret);
					usleep(10 * 1000);
					continue;
				} else {
					vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__,
						      info->pipe_id, ret);
					EXPECT_EQ(ret, 0);
					break;
				}
			} else {
				pym_buf_info_print(&pym_buf);
			}

#if 0

			vaddr = (uint64_t)pym_buf.src_out.addr[0];
			size = pym_buf.pym_img_info.size[0];

			ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
			if (ret < 0) {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
			} else {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
			}
#endif

			// get 2a
			ret = hb_isp_get_ae_info(info->pipe_id, &get_ae_info);
			if (ret < 0) {
				vio_gtest_err("pipe%d,hb_isp_get_ae_info failed.\n", info->pipe_id);
				EXPECT_EQ(ret, 0);
				break;
			}

			vio_gtest_info(
				"pipe%d, ae_info.ae_exposure = %d,ae_info.again=%d,ae_info.dgain = %d,%d,%d,%d,%d\n",
				info->pipe_id, get_ae_info.ae_exposure, get_ae_info.again, get_ae_info.dgain,
				get_ae_info.ispgain, get_ae_info.sys_exposure, get_ae_info.status_info_exp_log2,
				get_ae_info.cur_lux);

			ret = hb_isp_get_awb_info(info->pipe_id, &get_awb_info);
			if (ret < 0) {
				vio_gtest_err("pipe%d,hb_isp_get_awb_info failed.\n", info->pipe_id);
				EXPECT_EQ(ret, 0);
				break;
			}
			vio_gtest_info("pipe%d, awb_info.bgain = %d,awb_info.rgain=%d\n", info->pipe_id,
				       get_awb_info.bgain, get_awb_info.rgain);

			if (1 == context->need_dump) {
				//worker thread dump
				dp_info_t dump_info = {0};
				dump_info.pipe_id = info->pipe_id;
				dump_info.enable = PYM_BUF_DUMP;
				memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
				dp_worker_data_process(&dump_info);
			} else if (2 == context->need_dump) {
				//local dump
				dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
			}

			if (context->need_gdc_process >= 0) {
				hb_vio_buffer_t temp_buf;
				hb_vio_buffer_t dst_buf;
				memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
				ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
				if (ret < 0) {
					vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
					ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
					EXPECT_EQ(ret, 0);
					break;
				}
				ret = hb_vio_run_gdc_adv(gdc_pipe_id, 0, &gdc_user_cfg, &temp_buf, &dst_buf,
							 context->need_gdc_process);
				if (ret < 0) {
					vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", gdc_pipe_id, ret);
					EXPECT_EQ(ret, 0);
					break;
				}
				if (context->need_dump) {
					char file_name[100];
					snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipein%d.yuv",
						 dst_buf.img_addr.width, dst_buf.img_addr.height,
						 context->work_info.work_count, info->pipe_id);
					dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
							 dst_buf.img_addr.width * dst_buf.img_addr.height,
							 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
				}
				ret = hb_vio_free_gdcbuf(gdc_pipe_id, &dst_buf);
				if (ret < 0) {
					vio_gtest_err("pipe(%u)gdc frame%d buf%d free failed.\n", gdc_pipe_id,
						      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
				}
			}

			ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
			if (ret < 0) {
				vio_gtest_err("vpp pym free failed.\n");
				EXPECT_EQ(ret, 0);
				break;
			}
			vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
				      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
				      pym_buf.pym_img_info.buf_index);
			vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id, context->work_info.work_count);
		}

		if (ret < 0) {
			if (ret != -24) {
				break;
			}
		}
	}

	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	return NULL;
}

void *pym_gdc_diff_data_worker_thread(void *arg)
{
	int32_t ret = 0;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_buffer_v3_t pym_buf;
	gdc_config_t gdc_user_cfg;
	int32_t gdc_pipe_id = 5;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
		if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
			gdc_user_cfg.input_width = 640;
			gdc_user_cfg.input_height = 480;
			gdc_user_cfg.input_stride = 640;
			gdc_user_cfg.output_width = 640;
			gdc_user_cfg.output_height = 480;
			gdc_user_cfg.output_stride = 640;
		} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
			gdc_user_cfg.input_width = 640;
			gdc_user_cfg.input_height = 480;
			gdc_user_cfg.input_stride = 640;
			gdc_user_cfg.output_width = 480; //swap gdc output w & h and make sure width was 16 align
			gdc_user_cfg.output_height = 640;
			gdc_user_cfg.output_stride = 480;
		} else {
			vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
			EXPECT_EQ(1, 0);
		}

	} else {
		if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
			gdc_user_cfg.input_width = 1280;
			gdc_user_cfg.input_height = 720;
			gdc_user_cfg.input_stride = 1280;
			gdc_user_cfg.output_width = 1280;
			gdc_user_cfg.output_height = 720;
			gdc_user_cfg.output_stride = 1280;
		} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
			gdc_user_cfg.input_width = 1280;
			gdc_user_cfg.input_height = 720;
			gdc_user_cfg.input_stride = 1280;
			gdc_user_cfg.output_width = 720; //swap gdc output w & h and make sure width was 16 align
			gdc_user_cfg.output_height = 1280;
			gdc_user_cfg.output_stride = 720;
		} else {
			vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
			EXPECT_EQ(1, 0);
		}
	}

	vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", pipe_id, gdc_cfg);

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;
	EXPECT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_dbg("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", gdc_pipe_id, hb_common_buf.fd,
		      (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
	EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (context->work_info.work_count < context->loop_cnt) {
		info = &context->work_info;
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
			if (((pipe_mask >> id) & 0x0001) == 0)
				continue;

			info->pipe_id = id;
			vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
				      buf_name[info->data_type]);
			ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
			if (ret < 0) {
				if (ret == -24) {
					vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
						      info->pipe_id, ret);
					usleep(10 * 1000);
					continue;
				} else {
					vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__,
						      info->pipe_id, ret);
					EXPECT_EQ(ret, 0);
					break;
				}
			} else {
				pym_buf_info_print(&pym_buf);
			}

#if 0
			vaddr = (uint64_t)pym_buf.src_out.addr[0];
			size = pym_buf.pym_img_info.size[0];

			ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
			if (ret < 0) {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
			} else {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
			}
#endif
			// get 2a
			ret = hb_isp_get_ae_info(info->pipe_id, &get_ae_info);
			if (ret < 0) {
				vio_gtest_err("pipe%d,hb_isp_get_ae_info failed.\n", info->pipe_id);
				EXPECT_EQ(ret, 0);
				break;
			}

			vio_gtest_info(
				"pipe%d, ae_info.ae_exposure = %d,ae_info.again=%d,ae_info.dgain = %d,%d,%d,%d,%d\n",
				info->pipe_id, get_ae_info.ae_exposure, get_ae_info.again, get_ae_info.dgain,
				get_ae_info.ispgain, get_ae_info.sys_exposure, get_ae_info.status_info_exp_log2,
				get_ae_info.cur_lux);

			ret = hb_isp_get_awb_info(info->pipe_id, &get_awb_info);
			if (ret < 0) {
				vio_gtest_err("pipe%d,hb_isp_get_awb_info failed.\n", info->pipe_id);
				EXPECT_EQ(ret, 0);
				break;
			}
			vio_gtest_info("pipe%d, awb_info.bgain = %d,awb_info.rgain=%d\n", info->pipe_id,
				       get_awb_info.bgain, get_awb_info.rgain);

			if (1 == context->need_dump) {
				//worker thread dump
				dp_info_t dump_info = {0};
				dump_info.pipe_id = info->pipe_id;
				dump_info.enable = PYM_BUF_DUMP;
				memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
				dp_worker_data_process(&dump_info);
			} else if (2 == context->need_dump) {
				//local dump
				dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
			}

			if (context->need_gdc_process >= 0) {
				hb_vio_buffer_t temp_buf;
				hb_vio_buffer_t dst_buf;
				memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
				ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
				if (ret < 0) {
					vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
					ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
					EXPECT_EQ(ret, 0);
					break;
				}
				ret = hb_vio_run_gdc_adv(gdc_pipe_id, 0, &gdc_user_cfg, &temp_buf, &dst_buf,
							 context->need_gdc_process);
				if (ret < 0) {
					vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", gdc_pipe_id, ret);
					EXPECT_EQ(ret, 0);
					break;
				}
				if (context->need_dump) {
					char file_name[100];
					snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipein%d.yuv",
						 dst_buf.img_addr.width, dst_buf.img_addr.height,
						 context->work_info.work_count, info->pipe_id);
					dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
							 dst_buf.img_addr.width * dst_buf.img_addr.height,
							 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
				}
				ret = hb_vio_free_gdcbuf(gdc_pipe_id, &dst_buf);
				if (ret < 0) {
					vio_gtest_err("pipe(%u)gdc frame%d buf%d free failed.\n", gdc_pipe_id,
						      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
				}
			}

			ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
			if (ret < 0) {
				vio_gtest_err("vpp pym free failed.\n");
				EXPECT_EQ(ret, 0);
				break;
			}
			vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
				      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
				      pym_buf.pym_img_info.buf_index);
			vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id, context->work_info.work_count);
		}

		if (ret < 0) {
			if (ret != -24) {
				break;
			}
		}
	}

	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	return NULL;
}

void *pym_gdc_custom_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_buffer_v3_t pym_buf;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;

	if (info->pipe_id == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_0_layout.json";
		context->need_gdc_process = 0;

	} else if (info->pipe_id == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_1_layout.json";
		context->need_gdc_process = 180;

	} else if (info->pipe_id == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_2_layout.json";
		context->need_gdc_process = 90;

	} else if (info->pipe_id == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_3_layout.json";
		context->need_gdc_process = 270;

	} else {
		vio_gtest_err("wrong info->pipe_id  %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
	ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
	if (ret < 0) {
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	while (context->work_info.work_count < context->loop_cnt) {
		info = &context->work_info;
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

		vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n", info->pipe_id, info->data_type,
			      buf_name[info->data_type]);
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			if (ret == -24) {
				vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__,
					      info->pipe_id, ret);
				usleep(10 * 1000);
				continue;
			} else {
				vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id,
					      ret);
				EXPECT_EQ(ret, 0);
				break;
			}
		} else {
			pym_buf_info_print(&pym_buf);
		}

#if 0

			vaddr = (uint64_t)pym_buf.src_out.addr[0];
			size = pym_buf.pym_img_info.size[0];

			ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
			if (ret < 0) {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
			} else {
				vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
			}
#endif

		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info = {0};
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = PYM_BUF_DUMP;
			memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump) {
			//local dump
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}

		if (context->need_gdc_process >= 0) {
			hb_vio_buffer_t temp_buf;
			hb_vio_buffer_t dst_buf;
			memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
			ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
			if (ret < 0) {
				vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
				ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
				EXPECT_EQ(ret, 0);
				break;
			}
			ret = hb_vio_run_gdc(info->pipe_id, &temp_buf, &dst_buf, context->need_gdc_process);
			if (ret < 0) {
				vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", info->pipe_id, ret);
				EXPECT_EQ(ret, 0);
				break;
			}
			if (context->need_dump == 3) {
				char file_name[100];
				snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipein%d.yuv",
					 dst_buf.img_addr.width, dst_buf.img_addr.height, context->work_info.work_count,
					 info->pipe_id);
				dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
						 dst_buf.img_addr.width * dst_buf.img_addr.height,
						 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
			}
			ret = hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			if (ret < 0) {
				vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id,
					      dst_buf.img_info.frame_id, dst_buf.img_info.buf_index);
				EXPECT_EQ(ret, 0);
				break;
			}
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			EXPECT_EQ(ret, 0);
			break;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n", info->pipe_id,
			      info->data_type, buf_name[info->data_type], pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
		vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id, context->work_info.work_count);
	}

	return NULL;
}

void *pym_gdc_2a_data_worker_thread(void *arg)
{
#if 0
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *) arg;
	work_info_t *info = &context->work_info;
	ae_info_t get_ae_info;
	awb_info_t get_awb_info;
	pym_buffer_v3_t pym_buf;
	char file_name[64];
	uint64_t vaddr;
	uint64_t size;
	gdc_config_t gdc_user_cfg;
	int32_t gdc_pipe_id = 4;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags =	HB_MEM_USAGE_PRIV_HEAP_2_RESERVED |
					HB_MEM_USAGE_CPU_READ_OFTEN |
					HB_MEM_USAGE_CPU_WRITE_OFTEN |
					HB_MEM_USAGE_CACHED;

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char * gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
		vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", pipe_id, gdc_cfg);
	}

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	if (context->need_gdc_process == 0 || context->need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else if (context->need_gdc_process == 90 || context->need_gdc_process == 270) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1088;//swap gdc output w & h and make sure width was 16 align
		gdc_user_cfg.output_height = 1920;
		gdc_user_cfg.output_stride = 1088;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", context->need_gdc_process);
		EXPECT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;
	EXPECT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_dbg("pipe(%d)Test gdc cfg fd %d vaddr 0x%x paddr 0x%lx  size %u.\n",
		gdc_pipe_id, hb_common_buf.fd, gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);
	EXPECT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (context->work_info.work_count < context->loop_cnt) {

		info = &context->work_info;
		info->work_count++;
		uint32_t pym_id = context->pym_id;
		PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;
		vio_gtest_dbg("Try to get Pipe(%u) data type(%d)(%s)\n",info->pipe_id, info->data_type, buf_name[info->data_type]);
		ret = hb_vio_get_data(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			if (ret == -24) {
				vio_gtest_dbg("==== %d hb_vio_get_data(%d) no available buf ret %d\n", __LINE__, info->pipe_id, ret);
				usleep(10 * 1000);
				continue;
			} else {
				vio_gtest_err("==== %d hb_vio_get_data(%d) fail ret %d\n", __LINE__, info->pipe_id, ret);
				EXPECT_EQ(ret, 0);
				break;
			}
		} else {
			pym_buf_info_print(&pym_buf);
		}

#if 0
		vaddr = (uint64_t)pym_buf.src_out.addr[0];
		size = pym_buf.pym_img_info.size[0];

		ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
		if (ret < 0) {
			vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
		} else {
			vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
		}
#endif
		//get ae info
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(pipe_id, &get_ae_info);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_ae_info failed ret = %d !\n", info->pipe_id, ret);
		}
		//get awb info
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(pipe_id, &get_awb_info);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_awb_info failed ret = %d !\n", info->pipe_id, ret);
		}
		if (1 == context->need_dump) {
			//worker thread dump
			dp_info_t dump_info = {0};
			dump_info.pipe_id = info->pipe_id;
			dump_info.enable = PYM_BUF_DUMP;
			memcpy(&dump_info.pym_buf, &pym_buf, sizeof(pym_buffer_v3_t));
			dp_worker_data_process(&dump_info);
		} else if (2 == context->need_dump){
			//local dump
			dump_pym_buf(info->pipe_id, pym_id, &pym_buf, info->work_count);
		}
		if(context->need_gdc_process >= 0) {
			hb_vio_buffer_t temp_buf;
			hb_vio_buffer_t dst_buf;
			pym_buf_info_print(&pym_buf);
			memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
			ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
			if (ret < 0) {
				vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
				ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
				EXPECT_EQ(ret, 0);
				break;
			}
			ret = hb_vio_run_gdc_adv(gdc_pipe_id, 0, &gdc_user_cfg, &temp_buf, &dst_buf, context->need_gdc_process);
			if (ret < 0) {
				vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", gdc_pipe_id, ret);
				EXPECT_EQ(ret, 0);
				break;
			}
			if (context->need_dump) {
				char file_name[100];
				snprintf(file_name, sizeof(file_name),"./gdc_out_%d_%d_%d_pipein%d.yuv",
				dst_buf.img_addr.width,dst_buf.img_addr.height,context->work_info.work_count,info->pipe_id);
				dumpToFile2plane(file_name,dst_buf.img_addr.addr[0],dst_buf.img_addr.addr[1],
							dst_buf.img_addr.width * dst_buf.img_addr.height,dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
			}
			ret = hb_vio_free_gdcbuf(gdc_pipe_id, &dst_buf);
			if(ret < 0) {
				vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n",gdc_pipe_id,
					dst_buf.img_info.frame_id,dst_buf.img_info.buf_index);
			}
		}

		ret = hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
		if (ret < 0) {
			vio_gtest_dbg("vpp pym free failed.\n");
			EXPECT_EQ(ret, 0);
			break;
		}
		vio_gtest_dbg("Put pipe(%u) data type(%d)(%s) frame(%d) buf_idx(%d) done.\n",
			info->pipe_id,info->data_type,buf_name[info->data_type],pym_buf.pym_img_info.frame_id,
			pym_buf.pym_img_info.buf_index);
		vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n",
				pipe_id, context->work_info.work_count);

	}

	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	if (measure_fps_start[info->pipe_id] == 1) {
			vpm_test_calculate_fps(0, 1, info->pipe_id);/*PRQA S 1035,1036*/
			measure_fps_start[info->pipe_id] = 0;
	}
#endif
	return NULL;
}

void *pym_data_service_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}
	stop_get_data_pym = 0;
	while (info->running) {
		ret = pym_data_service_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *pym_data_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}
	stop_get_data_pym = 0;
	while (info->running) {
		ret = pym_data_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
			if(stop_get_data == 1){
				stop_get_data_pym = 1;
				info->running = 0;
				vio_gtest_info("pipe(%u) stop get data after get data error!\n", info->pipe_id);
				break;
			}
		}
		if (stop_get_data_pym == 1) {
			info->running = 0;
			vio_gtest_info("pipe(%u) stop get data\n");
			break;
		}
		usleep(TEST_SLEEP_TIME);
	}
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *isp_data_gdc_pym2_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)isp_data_gdc_pym2_worker_thread Ready !\n", info->pipe_id,
		      buf_name[context->isp_show]);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}
	while (info->running) {
		ret = isp_data_gdc_pym2_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	vio_gtest_dbg("pipe(%u)Test(%s)isp_data_gdc_pym2_worker_thread quit !\n", info->pipe_id,
		      buf_name[context->isp_show]);

	return NULL;
}

void *isp_data_condition_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)isp_data_condition_worker_thread Ready !\n", info->pipe_id,
		      buf_name[context->isp_show]);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}
	while (info->running) {
		ret = isp_data_condition_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}
	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}
	vio_gtest_dbg("pipe(%u)Test(%s)isp_data_condition_worker_thread quit !\n", info->pipe_id,
		      buf_name[context->isp_show]);

	return NULL;
}


void *pym_data_cond_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym data cond worker thread Ready.\n", info->pipe_id, buf_name[info->data_type]);

	while (info->running) {
		ret = pym_data_cond_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_data_cond_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym data cond worker thread quit.\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *pym_feedback_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	while (info->running) {
		ret = pym_feedback_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_feedback_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *pym_feedback_mix_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	while (info->running) {
		ret = pym_feedback_mix_worker_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_feedback_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

TEST_F(VpmPymTest, pym_common_feedback)
{
	vio_gtest_dbg("------- Test case VpmPymTest pym_common_feedback -----\n");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 300;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_COMMON_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	//run loop count
	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_common_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym_common feedback data  func loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_common_data_feedback_worker_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym common feedback work thread%lu---running.\n", pipe_id,
			      TestContext.work_info.thid);
		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym common work feddback thread%lu---try stop.\n", pipe_id,
			      TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, vin_pym)
{
	vio_gtest_dbg("------- Test case VpmPymTest vin_pym -----\n");
	int32_t ret;
	cam_parameter_t l_cam_param = { 0 };

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);

	if (cam_cfg_file != NULL)
		vio_gtest_info("------- Test case VpmPymTest cam_cfg_file =%s", cam_cfg_file);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), 0);
	}

	if (cam_cfg_file != NULL) {
		ret = hb_cam_get_sns_info(pipe_id, &l_cam_param, CAMERA_SENSOR_PARAM);
		if (ret < 0) {
			vio_gtest_err("vin hbn_camera_get_sns_info failed!\n");
			ASSERT_EQ(ret, 0);
		}
		vio_gtest_info("width: %d, height: %d, fps: %f", l_cam_param.sns_param.width,
			       l_cam_param.sns_param.height, l_cam_param.sns_param.fps);
	}

	//run loop count
	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			//vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_data_worker_thread, (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		//vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		//vin_handle_deinit();

		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);

	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmPymTest, vin_pym_2a)
{
	vio_gtest_info("------- Test case VpmPymTest vin_pym_2a -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("------- Test case VpmPymTest cam_cfg_file =%s", cam_cfg_file);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), 0);
	}
	//run loop count
	if (TestContext.loop_cnt > 0) {
		//while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		pym_data_2a_worker_func(&TestContext);
		//vin_handle_loop_do(0x1 << pipe_id);
		//}
	}

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);

	if (1 == frame_info_check_enable) {
		vpm_frame_check_show(pipe_id, pipe_mask);
		ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
	}
}

TEST_F(VpmPymTest, vin_pym_cond)
{
	vio_gtest_dbg("------- Test case VpmPymTest vin_pym_cond -----\n");
	int32_t ret;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	TestContext.condition_time = 0; //ms
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), 0);
	}

	//run loop count
	if (TestContext.loop_cnt > 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_data_cond_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym_data cond func loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		//run work thread for seconds
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_data_cond_worker_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		//vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		//vin_handle_deinit();

		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, feedback_pym)
{
	vio_gtest_info("------- Test case VpmPymTest feedback_pym start -----\n");
	int32_t ret;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	if (((bpu_enable_mask) & 0x0001) == 1) {
		TestContext.need_bpu_process = 1;
	} else {
		TestContext.need_bpu_process = 0;
	}

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

#ifdef ENABLE_BPU
	if (TestContext.need_bpu_process == 1) {
		vio_gtest_info("------- Test case bpu_init_with_model-----\n");
		ASSERT_EQ(bpu_dnn_init(bpu_hbm_file), 0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (TestContext.gdc_cfg != NULL) {
		gdc_cfg = TestContext.gdc_cfg;
		vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", pipe_id, gdc_cfg);
	}

	if (TestContext.need_gdc_process >= 0) {
		ASSERT_EQ(gdc_cfg_bin_update(TestContext.work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext.work_info.pipe_id,
			      gdc_cfg);
	}

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
		ret = pthread_create(&TestContext.work_info.thid, NULL, pym_feedback_worker_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym work thread(%lu)---running.\n", pipe_id, TestContext.work_info.thid);

		sleep(TestContext.run_time);
		TestContext.work_info.running = 0;

		vio_gtest_dbg("pipe(%d)Test pym work thread(%lu)---try stop.\n", pipe_id, TestContext.work_info.thid);
		pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);

#ifdef ENABLE_BPU
	if (TestContext.need_bpu_process == 1) {
		bpu_dnn_deinit();
	}
#endif

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif

}

TEST_F(VpmPymTest, feedback_pym_no_cache)
{
	vio_gtest_dbg("------- Test case VpmPymTest feedback_pym_no_cache -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(pym_feedback_cached_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, feedback_pym_service)
{
	vio_gtest_dbg("------- Test case VpmPymTest feedback_pym_service -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			ASSERT_EQ(pym_feedback_service_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, feedback_pym_gdc_bind)
{
	vio_gtest_dbg("------- Test case VpmPymTest feedback_pym_gdc_bind -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (TestContext.gdc_cfg != NULL) {
		gdc_cfg = TestContext.gdc_cfg;
		vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", pipe_id, gdc_cfg);
	}

	ASSERT_EQ(gdc_cfg_bin_update(TestContext.work_info.pipe_id, gdc_cfg), 0);
	vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext.work_info.pipe_id, gdc_cfg);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(feedback_pym_gdc_bind_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym gdc bind feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, feedback_pym_idu_bind)
{
	vio_gtest_dbg("------- Test case VpmPymTest feedback_pym_gdc_bind -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			EXPECT_EQ(feedback_pym_idu_bind_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym gdc bind feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	} else {
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, multi_pym_feedback)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_pym_feedback -----\n");
	int32_t ret = 0;
	uint32_t run_time = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	int32_t need_bpu = 0;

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
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		run_time = TestContext[id].run_time;
		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
			need_bpu = TestContext[id].need_bpu_process;
			vio_gtest_dbg("bpu_enable_mask = %d pipe %d bpu process enable.\n", bpu_enable_mask, id);
		} else {
			TestContext[id].need_bpu_process = 0;
		}
	}

#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		vio_gtest_info("------- Test case bpu_init_with_model-----\n");
		ASSERT_EQ(bpu_dnn_init(bpu_hbm_file), 0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;

		if (TestContext[id].need_gdc_process >= 0) {
			if (TestContext[id].gdc_cfg != NULL) {
				gdc_cfg = TestContext[id].gdc_cfg;
				vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", id, gdc_cfg);
			}

			if (TestContext[id].need_gdc_process >= 0) {
				ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
				vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n",
					      TestContext[id].work_info.pipe_id, gdc_cfg);
			}
		}
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_feedback_worker_thread,
				     (void *)(&TestContext[id]));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
#ifdef ENABLE_BPU
	if (need_bpu == 1) {
		bpu_dnn_deinit();
	}
#endif

}

TEST_F(VpmPymTest, multi_pym_mix_feedback)
{
	vio_gtest_dbg("------- Test case VpmPymTest multi_pym_mix_feedback -----\n");
	int32_t ret;
	uint32_t run_time = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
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
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
		run_time = TestContext[id].run_time;
	}
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;

		if (TestContext[id].need_gdc_process >= 0) {
			if (TestContext[id].gdc_cfg != NULL) {
				gdc_cfg = TestContext[id].gdc_cfg;
				vio_gtest_dbg("Test pipe %d using gdc_cfg %s \n", id, gdc_cfg);
			}

			if (TestContext[id].need_gdc_process >= 0) {
				ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
				vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n",
					      TestContext[id].work_info.pipe_id, gdc_cfg);
			}
		}
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_feedback_mix_worker_thread,
				     (void *)(&TestContext[id]));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmPymTest, open_close)
{
	vio_gtest_dbg("------- Test case VpmPymTest open_close -----\n");
	uint32_t pipe_id = m_pipeid;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	while (TestContext.run_time) {
		ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
		TestContext.run_time--;
	}
	sleep(10);
}

TEST_F(VpmPymTest, node_open_close)
{
	vio_gtest_dbg("------- Test case VpmPymTest node_open_close -----\n");
	uint32_t pipe_id = m_pipeid;
	int fd = 0;
	int fd1 = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	while (TestContext.run_time) {
		fd = open("/dev/pym0_src", O_RDWR);
		fd1 = open("/dev/pym0_cap", O_RDWR);
		if(fd >= 0)
			close(fd);
		if(fd1 >= 0)
			close(fd1);
		TestContext.run_time--;
	}
	sleep(10);
}

int j6_pym_feedback_worker_func(vpm_test_context *context)
{
	int ret = 0;
	work_info_t *info = &context->work_info;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char fb_src_file[MAX_VIO_FILE_NAME];
	char fb_dst_file[MAX_VIO_FILE_NAME];

	hb_vio_buffer_t src_vpm_buf;
	pym_buffer_v3_t pym_buf;
	memset(&pym_buf, 0, sizeof(pym_buffer_v3_t));
	const char *src_pic = src_input_file;
	if (context->pym_src_pic != NULL) {
		src_pic = context->pym_src_pic;
	}
	VIO_DATA_TYPE_E fb_data_type;
	VIO_DATA_TYPE_E pym_data_type;
	info->work_count++;

	fb_data_type = HB_VIO_PYM_FEEDBACK_SRC_DATA;
	pym_data_type = HB_VIO_PYM_DATA_V3;

	ret = hb_vio_get_data(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u)can't get fd src buf(%s), retry...\n", info->pipe_id, buf_name[info->data_type]);
		return -1;
	}

	vio_gtest_dbg("SRC buf info paddr 0x%llx, vaddr 0x%lx,0x%lx, size %u\n", src_vpm_buf.img_addr.paddr[0],
		      (uintptr_t)src_vpm_buf.img_addr.addr[0], (uintptr_t)src_vpm_buf.img_addr.addr[1], src_vpm_buf.img_info.size[0]);

	read_yuv420_file(src_pic, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
			 src_vpm_buf.img_info.size[0]);

	if (context->need_dump) {
		snprintf(fb_src_file, sizeof(fb_src_file), "pym_fb_src_loop%d.yuv", info->work_count);
		dumpToFile2plane(fb_src_file, src_vpm_buf.img_addr.addr[0], src_vpm_buf.img_addr.addr[1],
				 src_vpm_buf.img_info.size[0], src_vpm_buf.img_info.size[1]);
	}
	ret = hb_vio_run_pym(info->pipe_id, &src_vpm_buf);

	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("pipe(%u)hb_vio_run_pym failed\n", info->pipe_id);
		return -1;
	}
	ret = hb_vio_get_data(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
		vio_gtest_dbg("Pipe(%u) HB_VIO_PYM_ADV_DATA get failed\n", info->pipe_id);
		return -1;
	}

	//pym_buf_info_print(&pym_buf);

	uint32_t size;
	size = pym_buf.ds_out[0].stride_size * pym_buf.ds_out[0].height;

	if (context->need_dump) {
		snprintf(fb_dst_file, sizeof(fb_dst_file), "pym_fb_dst_loop_%dx%d_%d.yuv",
			 pym_buf.ds_out[0].stride_size, pym_buf.ds_out[0].height, info->work_count);
		dumpToFile2plane(fb_dst_file, pym_buf.ds_out[0].addr[0], pym_buf.ds_out[0].addr[1], size, size / 2);
	}

	ret = hb_vio_free_pymbuf(info->pipe_id, fb_data_type, &src_vpm_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d src buf%d free failed.\n", info->pipe_id,
			      src_vpm_buf.img_info.frame_id, src_vpm_buf.img_info.buf_index);
	}
	ret |= hb_vio_free_pymbuf(info->pipe_id, pym_data_type, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	return ret;
}

TEST_F(VpmPymTest, j6_pym_feedback_test)
{
	vio_gtest_info("------- Test case VpmPymTest j6_pym_feedback_test  -----\n");

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (TestContext.loop_cnt != 0) {
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			ASSERT_EQ(j6_pym_feedback_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym feedback work loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
		}
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

void *pym_vnode_feedback_thread(void *arg)
{
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_group_t out_img_group;
	pym_cfg_t pym_cfg;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_PYM, 0);
	if (vnode_fd == 0)
		return NULL;

	hbn_vnode_get_attr(vnode_fd, &pym_cfg);
	alloc_graphic_buffer(&src_img, pym_cfg.chn_ctrl.src_in_stride_y, pym_cfg.chn_ctrl.src_in_height, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(context->pym_src_pic, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	hbn_vflow_start(vflow_fd);

	//while (info->running) {
	for (i = 0; i < context->loop_cnt; i++) {
		hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		hbn_vnode_getframe_group(vnode_fd, 0, 1000, &out_img_group);
		hbn_vnode_releaseframe_group(vnode_fd, 0, &out_img_group);
	}
	usleep(TEST_SLEEP_TIME);
	//}
	hbn_vflow_stop(vflow_fd);
	hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[0].virt_addr[0],
					 out_img_group.buf_group.graph_group[0].size[0]);
	hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[0].virt_addr[1],
					 out_img_group.buf_group.graph_group[0].size[1]);
	dumpToFile2plane("dst_1080p.yuv", (char *)(out_img_group.buf_group.graph_group[0].virt_addr[0]),
			 (char *)(out_img_group.buf_group.graph_group[0].virt_addr[1]),
			 out_img_group.buf_group.graph_group[0].size[0],
			 out_img_group.buf_group.graph_group[0].size[1]);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	hbn_vflow_destroy(vflow_fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n", info->pipe_id,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

void *pym_vnode_feedback_ex_graph_buf_thread(void *arg)
{
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t dts_img[6] = { 0 };
	hbn_vnode_image_group_t out_img_group = { 0 };
	pym_cfg_t pym_cfg;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->priv_fd;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_PYM, 0);
	if (vnode_fd == 0)
		return NULL;

	hbn_vnode_get_attr(vnode_fd, &pym_cfg);
	alloc_graphic_buffer(&src_img, pym_cfg.chn_ctrl.src_in_stride_y, pym_cfg.chn_ctrl.src_in_height, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(context->pym_src_pic, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pym_cfg.chn_ctrl.ds_roi_en & 1 << i) == 0)
			continue;
		alloc_graphic_buffer(&dts_img[i], pym_cfg.chn_ctrl.ds_roi_info[i].wstride_y,
				     pym_cfg.chn_ctrl.ds_roi_info[i].out_height, 1, MEM_PIX_FMT_NV12);
		out_img_group.buf_group.bit_map = pym_cfg.chn_ctrl.ds_roi_en;
		memcpy(&out_img_group.buf_group.graph_group[i], &dts_img[i].buffer, sizeof(hb_mem_graphic_buf_t));
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[0],
					    out_img_group.buf_group.graph_group[i].size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[1],
					    out_img_group.buf_group.graph_group[i].size[1]);
	}

	hbn_vflow_start(vflow_fd);

	//while (info->running) {
	for (i = 0; i < context->loop_cnt; i++) {
		hbn_vnode_set_output_groupframe(vnode_fd, 0, &out_img_group);
		hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		hbn_vnode_get_output_groupframe(vnode_fd, 0, &out_img_group);
	}
	usleep(TEST_SLEEP_TIME);
	//}
	hbn_vflow_stop(vflow_fd);
	dump_vnode_image_group(info->pipe_id, 3, 0, &out_img_group);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pym_cfg.chn_ctrl.ds_roi_en & 1 << i) == 0)
			continue;
		hb_mem_free_buf(out_img_group.buf_group.graph_group[i].fd[0]);
	}
	hbn_vflow_destroy(vflow_fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n", info->pipe_id,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

void *pym_vnode_feedback_ex_com_buf_thread(void *arg)
{
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	uint32_t size;
	hb_mem_buffer_type_t type;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t dts_img[6] = { 0 };
	hb_mem_common_buf_t com_buf[6] = { 0 };
	hb_mem_common_buf_t src_com_buf = {0};
	hbn_vnode_image_group_t out_img_group = { 0 };
	pym_cfg_t pym_cfg;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->priv_fd;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_PYM, 0);
	if (vnode_fd == 0)
		return NULL;

	hbn_vnode_get_attr(vnode_fd, &pym_cfg);
	size = pym_cfg.chn_ctrl.src_in_stride_y * pym_cfg.chn_ctrl.src_in_height;
	//alloc_graphic_buffer(&src_img, pym_cfg.chn_ctrl.src_in_stride_y, pym_cfg.chn_ctrl.src_in_height, 1,
			     //MEM_PIX_FMT_NV12);
	alloc_com_buffer(&src_com_buf, size * 3 / 2, 1);
	hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)src_com_buf.virt_addr, &type, NULL, &src_img.buffer);
	read_yuv420_file(context->pym_src_pic, (char *)(src_com_buf.virt_addr),
			 (char *)(src_com_buf.virt_addr + size), size);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pym_cfg.chn_ctrl.ds_roi_en & 1 << i) == 0)
			continue;
		size = pym_cfg.chn_ctrl.ds_roi_info[i].wstride_y * pym_cfg.chn_ctrl.ds_roi_info[i].out_height * 3 / 2;
		alloc_com_buffer(&com_buf[i], size, 1);
		hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)com_buf[i].virt_addr, &type, NULL, &out_img_group.buf_group.graph_group[i]);
		out_img_group.buf_group.bit_map = pym_cfg.chn_ctrl.ds_roi_en;
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[0],
					    out_img_group.buf_group.graph_group[i].size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[1],
					    out_img_group.buf_group.graph_group[i].size[1]);
	}

	hbn_vflow_start(vflow_fd);

	//while (info->running) {
	for (i = 0; i < context->loop_cnt; i++) {
		hbn_vnode_set_output_groupframe(vnode_fd, 0, &out_img_group);
		hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		hbn_vnode_get_output_groupframe(vnode_fd, 0, &out_img_group);
	}
	usleep(TEST_SLEEP_TIME);
	//}
	hbn_vflow_stop(vflow_fd);
	dump_vnode_image_group(info->pipe_id, 3, 0, &out_img_group);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pym_cfg.chn_ctrl.ds_roi_en & 1 << i) == 0)
			continue;
		hb_mem_free_buf(out_img_group.buf_group.graph_group[i].fd[0]);
	}
	hbn_vflow_destroy(vflow_fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n", info->pipe_id,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

TEST_F(VpmPymTest, vpf_pym_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_pym_test -----\n");
	int32_t i;
	int32_t ret;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	memset(vflow_fd, 0, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, pym_vnode_feedback_thread,
					     (void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

void *gdc_vnode_feedback_thread(void *arg)
{
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	gdc_settings_t gdc_setting;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_GDC, 0);
	if (vnode_fd == 0)
		return NULL;

	hbn_vflow_start(vflow_fd);

	hbn_vnode_get_attr(vnode_fd, &gdc_setting);
	gdc_setting.gdc_config.config_addr = config_bin.phys_addr;
	gdc_setting.gdc_config.config_size = config_bin.size;
	gdc_setting.binary_ion_id = config_bin.share_id;
	gdc_setting.binary_offset = config_bin.offset;
	hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);

	alloc_graphic_buffer(&src_img, gdc_setting.gdc_config.input_stride, gdc_setting.gdc_config.input_height, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(context->gdc_src_pic, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	//while (info->running) {
	for (i = 0; i < context->loop_cnt; i++) {
		hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img);
		hbn_vnode_releaseframe(vnode_fd, 0, &out_img);
	}
	usleep(TEST_SLEEP_TIME);
	//}

	dumpToFile2plane("dst_1080p.yuv", (char *)(out_img.buffer.virt_addr[0]), (char *)(out_img.buffer.virt_addr[1]),
			 out_img.buffer.size[0], out_img.buffer.size[1]);

	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	hb_mem_free_buf(config_bin.fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n", info->pipe_id,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

TEST_F(VpmPymTest, vpf_gdc_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_pym_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, gdc_vnode_feedback_thread,
					     (void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

TEST_F(VpmPymTest, vpf_pym_gdc_bind_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_pym_gdc_bind_test -----\n");
	uint32_t pipe_id = m_pipeid;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t pym_vnode_fd, gdc_vnode_fd;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img;
	int32_t i;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	gdc_settings_t gdc_setting;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	context_info_check(&TestContext);

	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size), 0);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);

	pym_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_PYM, 0);
	gdc_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_GDC, 0);

	hbn_vnode_get_attr(gdc_vnode_fd, &gdc_setting);
	gdc_setting.gdc_config.config_addr = config_bin.phys_addr;
	gdc_setting.gdc_config.config_size = config_bin.size;
	gdc_setting.binary_ion_id = config_bin.share_id;
	gdc_setting.binary_offset = config_bin.offset;
	hbn_vnode_set_attr_ex(gdc_vnode_fd, &gdc_setting);

	alloc_graphic_buffer(&src_img, gdc_setting.gdc_config.input_stride, gdc_setting.gdc_config.input_height, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(TestContext.gdc_src_pic, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	hbn_vflow_start(vflow_fd[0]);

	vio_gtest_info("-------config_addr 0x%llx  -----\n", gdc_setting.gdc_config.config_addr);

	for (i = 0; i < TestContext.loop_cnt; i++) {
		hbn_vnode_sendframe(pym_vnode_fd, 0, &src_img);
		hbn_vnode_getframe(pym_vnode_fd, 0, 1000, &out_img);
		hbn_vnode_releaseframe(pym_vnode_fd, 0, &out_img);
		hbn_vnode_getframe(gdc_vnode_fd, 0, 1000, &out_img);
		hbn_vnode_releaseframe(gdc_vnode_fd, 0, &out_img);
	}

	dumpToFile2plane("dst_1080p_1.yuv", (char *)(out_img.buffer.virt_addr[0]),
			 (char *)(out_img.buffer.virt_addr[1]), out_img.buffer.size[0], out_img.buffer.size[1]);

	hbn_vflow_stop(vflow_fd[0]);
	hbn_vflow_destroy(vflow_fd[0]);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	hb_mem_free_buf(config_bin.fd);
	vpm_hb_mem_deinit();

	TestContext.run_time--;

	sleep(1);
}

TEST_F(VpmPymTest, vpf_pym_ex_buf)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_pym_test -----\n");
	int32_t i;
	int32_t ret;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	memset(vflow_fd, 0, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = i;
			TestContext[i].work_info.priv_fd = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, pym_vnode_feedback_ex_graph_buf_thread,
					     (void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

TEST_F(VpmPymTest, vpf_pym_ex_com_buf)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_pym_test -----\n");
	int32_t i;
	int32_t ret;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	memset(vflow_fd, 0, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = i;
			TestContext[i].work_info.priv_fd = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, pym_vnode_feedback_ex_com_buf_thread,
					     (void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

void pymrosattr_init_attr(pymRosAttr *pymRosAttr)
{
	pymRosAttr->srcInWidth = 1920;
	pymRosAttr->srcInHeight = 1080;
	pymRosAttr->srcInStrideY = 1920;
}

void pym_init_attr(pymAttr *pymattr)
{
	pymattr->chnCtrl.blMaxLayerEn = 5;
	pymattr->chnCtrl.dsRoiEn = 52;
	pymattr->chnCtrl.srcInHeight = 1080;
	pymattr->chnCtrl.srcInWidth = 1920;
	pymattr->chnCtrl.srcInStrideY = 1920;
	pymattr->chnCtrl.srcInStrideUv = 1920;
	pymattr->chnCtrl.dsRoiUvBypass = 0;

	pymattr->chnCtrl.dsRoiSel[0] = 0;
	pymattr->chnCtrl.dsRoiLayer[0] = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[0].outWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].outHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[0].regionWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].regionHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideY = 1920;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideUv = 1920;


	pymattr->chnCtrl.dsRoiSel[1] = 1;
	pymattr->chnCtrl.dsRoiLayer[1] = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[1].outWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[1].outHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[1].regionWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[1].regionHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideY = 960;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideUv = 960;


	pymattr->chnCtrl.dsRoiSel[2] = 1;
	pymattr->chnCtrl.dsRoiLayer[2] = 1;
	pymattr->chnCtrl.dsRoiInfo[2].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[2].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[2].outWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[2].outHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[2].regionWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[2].regionHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideY = 480;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideUv = 480;


	pymattr->chnCtrl.dsRoiSel[3] = 1;
	pymattr->chnCtrl.dsRoiLayer[3] = 2;
	pymattr->chnCtrl.dsRoiInfo[3].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[3].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[3].outWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[3].outHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[3].regionWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[3].regionHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideY = 240;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideUv = 240;


	pymattr->chnCtrl.dsRoiSel[4] = 1;
	pymattr->chnCtrl.dsRoiLayer[4] = 3;
	pymattr->chnCtrl.dsRoiInfo[4].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[4].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[4].outWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[4].outHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[4].regionWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[4].regionHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideY = 128;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideUv = 128;


	pymattr->chnCtrl.dsRoiSel[5] = 1;
	pymattr->chnCtrl.dsRoiLayer[5] = 4;
	pymattr->chnCtrl.dsRoiInfo[5].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[5].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[5].outWidth = 60;
	pymattr->chnCtrl.dsRoiInfo[5].outHeight = 32;
	pymattr->chnCtrl.dsRoiInfo[5].regionWidth = 60;
	pymattr->chnCtrl.dsRoiInfo[5].regionHeight = 32;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideY = 64;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideUv = 64;

	return;
}

void pym_init_attr_4k(pymAttr *pymattr)
{
	pymattr->chnCtrl.blMaxLayerEn = 5;
	pymattr->chnCtrl.dsRoiEn = 63;
	pymattr->chnCtrl.srcInHeight = 2160;
	pymattr->chnCtrl.srcInWidth = 3840;
	pymattr->chnCtrl.srcInStrideY = 3840;
	pymattr->chnCtrl.srcInStrideUv = 3840;
	pymattr->chnCtrl.dsRoiUvBypass = 0;

	pymattr->chnCtrl.dsRoiSel[0] = 0;
	pymattr->chnCtrl.dsRoiLayer[0] = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[0].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[0].outWidth = 3840;
	pymattr->chnCtrl.dsRoiInfo[0].outHeight = 2160;
	pymattr->chnCtrl.dsRoiInfo[0].regionWidth = 3840;
	pymattr->chnCtrl.dsRoiInfo[0].regionHeight = 2160;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideY = 3840;
	pymattr->chnCtrl.dsRoiInfo[0].wstrideUv = 3840;


	pymattr->chnCtrl.dsRoiSel[1] = 1;
	pymattr->chnCtrl.dsRoiLayer[1] = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[1].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[1].outWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[1].outHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[1].regionWidth = 1920;
	pymattr->chnCtrl.dsRoiInfo[1].regionHeight = 1080;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideY = 1920;
	pymattr->chnCtrl.dsRoiInfo[1].wstrideUv = 1920;


	pymattr->chnCtrl.dsRoiSel[2] = 1;
	pymattr->chnCtrl.dsRoiLayer[2] = 1;
	pymattr->chnCtrl.dsRoiInfo[2].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[2].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[2].outWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[2].outHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[2].regionWidth = 960;
	pymattr->chnCtrl.dsRoiInfo[2].regionHeight = 540;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideY = 960;
	pymattr->chnCtrl.dsRoiInfo[2].wstrideUv = 960;


	pymattr->chnCtrl.dsRoiSel[3] = 1;
	pymattr->chnCtrl.dsRoiLayer[3] = 2;
	pymattr->chnCtrl.dsRoiInfo[3].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[3].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[3].outWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[3].outHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[3].regionWidth = 480;
	pymattr->chnCtrl.dsRoiInfo[3].regionHeight = 270;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideY = 480;
	pymattr->chnCtrl.dsRoiInfo[3].wstrideUv = 480;


	pymattr->chnCtrl.dsRoiSel[4] = 1;
	pymattr->chnCtrl.dsRoiLayer[4] = 3;
	pymattr->chnCtrl.dsRoiInfo[4].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[4].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[4].outWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[4].outHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[4].regionWidth = 240;
	pymattr->chnCtrl.dsRoiInfo[4].regionHeight = 134;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideY = 240;
	pymattr->chnCtrl.dsRoiInfo[4].wstrideUv = 240;


	pymattr->chnCtrl.dsRoiSel[5] = 1;
	pymattr->chnCtrl.dsRoiLayer[5] = 4;
	pymattr->chnCtrl.dsRoiInfo[5].startTop = 0;
	pymattr->chnCtrl.dsRoiInfo[5].startLeft = 0;
	pymattr->chnCtrl.dsRoiInfo[5].outWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[5].outHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[5].regionWidth = 120;
	pymattr->chnCtrl.dsRoiInfo[5].regionHeight = 66;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideY = 128;
	pymattr->chnCtrl.dsRoiInfo[5].wstrideUv = 128;

	return;
}

void *pym_feedback_ex_common_buf_thread(void *arg)
{
	int32_t i, loop;
	int32_t pym_handle, size, process_time;
	int32_t temp_total_size, tempy_size, tempuv_size;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t dts_img[HB_PYM_MAX_DS_NUM] = { 0 };
	hbn_vnode_image_group_t out_img_group = { 0 };
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf[HB_PYM_MAX_DS_NUM] = {0};

	char src_4k_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";
	char src_1080p_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	pymAttr pymattr;
	char dump_file_name[256];
	char *src_file;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_handle = info->pipe_id;
	memset(&pymattr, 0, sizeof(pymAttr));

	if (info->priv_fd == 1) {
		pym_init_attr_4k(&pymattr);
		src_file = src_4k_file;
	} else {
		pym_init_attr(&pymattr);
		src_file = src_1080p_file;
	}
	vio_gtest_info("pym_handle(%d)Test(%s)pym_feedback_ex_common_continue_buf_thread Ready !\n", pym_handle, buf_name[info->data_type]);

	size = pymattr.chnCtrl.srcInStrideY * pymattr.chnCtrl.srcInHeight;
	alloc_com_buffer(&src_common_buf, size * 3/2, 1);
	read_yuv420_file(src_file, (char *)(src_common_buf.virt_addr),
			 (char *)(src_common_buf.virt_addr + size), size);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
	vio_gtest_info("common buffer src_common_buf 0x%lx  \n", (uintptr_t)src_common_buf.virt_addr);

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		temp_total_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight * 3/2;
		alloc_com_buffer(&dst_common_buf[i], temp_total_size , 1);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, temp_total_size);
		outbufferY[i] = dst_common_buf[i].virt_addr;
		outbufferUv[i] = dst_common_buf[i].virt_addr + tempy_size;
		vio_gtest_info("common buffer i %d outbufferY[i] 0x%lx outbufferUv[i] 0x%lx dsRoiEn %d\n",
			i,(uintptr_t)outbufferY[i],(uintptr_t)outbufferUv[i],pymattr.chnCtrl.dsRoiEn);
	}

	for (loop = 0; loop < context->loop_cnt; loop++)
		pymProcessImage(pym_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size,
			&pymattr, outbufferY, outbufferUv);

	for(i =0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;

		tempy_size = pymattr.chnCtrl.dsRoiInfo[i].wstrideY *pymattr.chnCtrl.dsRoiInfo[i].outHeight;
		tempuv_size = tempy_size / 2;
		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_common_buf[i].virt_addr, dst_common_buf[i].size);
		usleep(TEST_SLEEP_TIME);
		snprintf(dump_file_name, sizeof(dump_file_name), "pym_output_ds%d_%dx%d_id%d.yuv", i,
			pymattr.chnCtrl.dsRoiInfo[i].wstrideY, pymattr.chnCtrl.dsRoiInfo[i].outHeight, info->priv_fd);
		dumpToFile2plane(dump_file_name, (char *)(dst_common_buf[i].virt_addr),
			(char *)(dst_common_buf[i].virt_addr + tempy_size),
			 tempy_size, tempuv_size);
	}

	hb_mem_free_buf(src_common_buf.fd);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dst_common_buf[i].fd);
	}
	vpm_hb_mem_deinit();

	vio_gtest_info("handle(%u)Test(%s)pym feedback worker thread quit %d %d!\n", pym_handle,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

TEST_F(VpmPymTest, pym_ex_common_api_process)
{
	vio_gtest_info("------- Test case VpmPymTest pym_ex_common_api_process -----\n");
	int32_t ret;
	int32_t i;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t pym_handle;
	uint32_t hw_id = 0;

	vio_gtest_dbg("Test prepare pipe TestContext.\n");
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 20;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = 0;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	pym_handle = pymInit(hw_id);
	if (pym_handle != 0) {
		for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
			TestContext[i].work_info.pipe_id = pym_handle;
			TestContext[i].work_info.priv_fd = i;
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, pym_feedback_ex_common_buf_thread,
						(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("hw_id %d Test pym work thread %lu---join done.\n", hw_id, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	ASSERT_EQ(pymDeinit(pym_handle), 0);
	vio_gtest_dbg("pymDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}

void *pym_feedback_ex_graphic_buf_thread(void *arg)
{
	int32_t i;
	int32_t pym_handle, y_size, uv_size;
	int32_t tempy_size, tempuv_size;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t dts_img[HB_PYM_MAX_DS_NUM] = { 0 };
	void *outbufferY[HB_PYM_MAX_DS_NUM] = {NULL};
	void *outbufferUv[HB_PYM_MAX_DS_NUM] = {NULL};
	hbn_vnode_image_group_t out_img_group = { 0 };
	pymAttr pymattr;
	char src_4k_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";
	char src_1080p_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	char *src_file;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	pym_handle = info->pipe_id;

	memset(&pymattr, 0, sizeof(pymAttr));
	if (info->priv_fd == 1) {
		pym_init_attr_4k(&pymattr);
		src_file = src_4k_file;
	} else {
		pym_init_attr(&pymattr);
		src_file = src_1080p_file;
	}
	vio_gtest_info("pym_handle(%d)Test(%s)pym_feedback_ex_graphic_buf_thread !\n", pym_handle, buf_name[info->data_type]);

	alloc_graphic_buffer(&src_img, pymattr.chnCtrl.srcInStrideY, pymattr.chnCtrl.srcInHeight, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(src_file, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);
	vio_gtest_info("graphic buffer virt_addr[0] 0x%lx virt_addr[1] 0x%lx\n",
		(uintptr_t)src_img.buffer.virt_addr[0], (uintptr_t)src_img.buffer.virt_addr[1]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		alloc_graphic_buffer(&dts_img[i], pymattr.chnCtrl.dsRoiInfo[i].wstrideY,
			pymattr.chnCtrl.dsRoiInfo[i].outHeight, 1,
			     MEM_PIX_FMT_NV12);
		out_img_group.buf_group.bit_map = pymattr.chnCtrl.dsRoiEn;
		memcpy(&out_img_group.buf_group.graph_group[i], &dts_img[i].buffer, sizeof(hb_mem_graphic_buf_t));
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[0],
			out_img_group.buf_group.graph_group[i].size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img_group.buf_group.graph_group[i].virt_addr[1],
			out_img_group.buf_group.graph_group[i].size[1]);
		outbufferY[i] = out_img_group.buf_group.graph_group[i].virt_addr[0];
		outbufferUv[i] = out_img_group.buf_group.graph_group[i].virt_addr[1];
		vio_gtest_info("graphic buffer i %d outbufferY[i] 0x%lx outbufferUv[i] 0x%lx dsRoiEn %d\n", i,
			(uintptr_t)outbufferY[i], (uintptr_t)outbufferUv[i], pymattr.chnCtrl.dsRoiEn);

	}

	for (loop = 0; loop < context->loop_cnt; loop++)
		pymProcessImage(pym_handle, src_img.buffer.virt_addr[0], src_img.buffer.virt_addr[1],
				&pymattr, outbufferY, outbufferUv);
	usleep(TEST_SLEEP_TIME);
	dump_vnode_image_group(pym_handle, 3, info->priv_fd, &out_img_group);

	hb_mem_free_buf(src_img.buffer.fd[0]);
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((pymattr.chnCtrl.dsRoiEn & 1 << i) == 0)
			continue;
		hb_mem_free_buf(dts_img[i].buffer.fd[0]);
	}
	vpm_hb_mem_deinit();
	vio_gtest_info("handle(%u)Test(%s)pym feedback worker thread quit %d %d!\n", pym_handle,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

TEST_F(VpmPymTest, pym_ex_graphic_api_process)
{
	vio_gtest_info("------- Test case pym_ex_graphic_api_process vpf_pym_test -----\n");
	int32_t ret;
	int32_t i;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t pym_handle;
	uint32_t hw_id = 0;

	vio_gtest_dbg("Test prepare pipe TestContext.\n");
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 20;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = 0;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	pym_handle = pymInit(hw_id);
	if (pym_handle != 0) {
		for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
			if (((pipe_mask >> i) & 0x0001) == 0)
				continue;
			TestContext[i].work_info.pipe_id = pym_handle;
			TestContext[i].work_info.priv_fd = i;
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, pym_feedback_ex_graphic_buf_thread,
						(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (((pipe_mask >> i) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("hw_id %d Test pym work thread %lu---join done.\n", hw_id, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	ASSERT_EQ(pymDeinit(pym_handle), 0);
	vio_gtest_dbg("pymDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}

#define MAGIC_NUMBER 0x12345678
void pym_init_4k_cfg(pym_cfg_t *pym_cfg)
{
	memset(pym_cfg, 0, sizeof(pym_cfg_t));
	pym_cfg->magicNumber = MAGIC_NUMBER;
	pym_cfg->pym_mode = 3;

	pym_cfg->chn_ctrl.pixel_num_before_sol = 2;
	pym_cfg->chn_ctrl.src_in_width = 3840;
	pym_cfg->chn_ctrl.src_in_height = 2160;
	pym_cfg->chn_ctrl.src_in_stride_y = 3840;
	pym_cfg->chn_ctrl.src_in_stride_uv = 3840;
	pym_cfg->chn_ctrl.suffix_hb_val = 100;
	pym_cfg->chn_ctrl.prefix_hb_val = 2;
	pym_cfg->chn_ctrl.suffix_vb_val = 10;
	pym_cfg->chn_ctrl.prefix_vb_val = 0;

	pym_cfg->chn_ctrl.ds_roi_en = (uint8_t)1;
	pym_cfg->chn_ctrl.bl_max_layer_en = (uint8_t)5;
	pym_cfg->chn_ctrl.ds_roi_uv_bypass = (uint8_t)0;
	uint32_t nloop = 0;
	pym_cfg->chn_ctrl.ds_roi_sel[nloop] = (uint8_t)0;
	pym_cfg->chn_ctrl.ds_roi_layer[nloop] = (uint8_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].start_left = (uint32_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].start_top = (uint32_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].region_width = (uint32_t)3840;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].region_height = (uint32_t)2160;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].wstride_uv = (uint32_t)3840;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].wstride_y = (uint32_t)3840;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].out_width = (uint32_t)3840;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].out_height = (uint32_t)2160;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].vstride = (int32_t)pym_cfg->chn_ctrl.ds_roi_info[nloop].out_height;
}

void pym_init_1080p_cfg(pym_cfg_t *pym_cfg)
{
	memset(pym_cfg, 0, sizeof(pym_cfg_t));
	pym_cfg->magicNumber = MAGIC_NUMBER;
	pym_cfg->pym_mode = 3;

	pym_cfg->chn_ctrl.pixel_num_before_sol = 2;
	pym_cfg->chn_ctrl.src_in_width = 1920;
	pym_cfg->chn_ctrl.src_in_height = 2160;
	pym_cfg->chn_ctrl.src_in_stride_y = 1920;
	pym_cfg->chn_ctrl.src_in_stride_uv = 1920;
	pym_cfg->chn_ctrl.suffix_hb_val = 100;
	pym_cfg->chn_ctrl.prefix_hb_val = 2;
	pym_cfg->chn_ctrl.suffix_vb_val = 10;
	pym_cfg->chn_ctrl.prefix_vb_val = 0;

	pym_cfg->chn_ctrl.ds_roi_en = (uint8_t)1;
	pym_cfg->chn_ctrl.bl_max_layer_en = (uint8_t)5;
	pym_cfg->chn_ctrl.ds_roi_uv_bypass = (uint8_t)0;
	uint32_t nloop = 0;
	pym_cfg->chn_ctrl.ds_roi_sel[nloop] = (uint8_t)0;
	pym_cfg->chn_ctrl.ds_roi_layer[nloop] = (uint8_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].start_left = (uint32_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].start_top = (uint32_t)0;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].region_width = (uint32_t)1920;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].region_height = (uint32_t)1080;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].wstride_uv = (uint32_t)1920;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].wstride_y = (uint32_t)1920;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].out_width = (uint32_t)1920;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].out_height = (uint32_t)1080;
	pym_cfg->chn_ctrl.ds_roi_info[nloop].vstride = (int32_t)pym_cfg->chn_ctrl.ds_roi_info[nloop].out_height;
}

static void gdc_init(hbn_vnode_handle_t *gdc_handle)
{
	int32_t ret;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	hbn_buf_alloc_attr_t alloc_attr;
	char *gdc_cfg_name = "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json";


	gdc_cfg_bin_gen(gdc_cfg_name, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);

	gdc_settings_t gdc_setting;
	hbn_vnode_handle_t vnode_magic_id;
	memset(&gdc_setting, 0, sizeof(gdc_settings_t));

	gdc_setting.magicNumber = MAGIC_NUMBER;
	gdc_setting.gdc_config.input_width = 3840;
	gdc_setting.gdc_config.input_height = 2160;
	gdc_setting.gdc_config.input_stride = 3840;
	gdc_setting.gdc_config.output_width = 3840;
	gdc_setting.gdc_config.output_stride = 3840;
	gdc_setting.gdc_config.output_height = 2160;
	gdc_setting.gdc_config.total_planes = 2;
	gdc_setting.binary_ion_id = config_bin.share_id;
	gdc_setting.gdc_config.config_size = config_size;

	ret = hbn_vnode_open(HB_GDC, 0, -1, &vnode_magic_id);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}

	ret = hbn_vnode_set_attr(vnode_magic_id, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &gdc_setting);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}
	memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
	alloc_attr.buffers_num = 6;
	alloc_attr.is_contig = 1;
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, 0, &alloc_attr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}
	*gdc_handle = vnode_magic_id;
}

static void pym_init(hbn_vnode_handle_t *pym_handle)
{
	int32_t ret;
	pym_cfg_t pym_cfg;
	hbn_buf_alloc_attr_t alloc_attr;
	hbn_vnode_handle_t vnode_magic_id;

	ret = hbn_vnode_open(HB_PYM, 0, -1, &vnode_magic_id);
	pym_init_4k_cfg(&pym_cfg);

	ret = hbn_vnode_set_attr(vnode_magic_id, &pym_cfg);
	if (ret < 0) {
		/*! <explain> pym set attr failed*/
		vio_gtest_err("hbn_vnode_set_attr failed [ret=%d]", ret);
		return;
	}
	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &pym_cfg);
	if (ret < 0) {
		/*! <explain> pym set ichn attr failed*/
		vio_gtest_err("hbn_vnode_set_ichn_attr failed [ret=%d]", ret);
		return;
	}
	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &pym_cfg);
	if (ret < 0) {
		/*! <explain> pym set ochn attr sfailed*/
		vio_gtest_err("hbn_vnode_set_ochn_attr failed [ret=%d]", ret);
		return;
	}

	memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
	alloc_attr.buffers_num = 6;
	alloc_attr.is_contig = 1;
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, 0, &alloc_attr);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		return;
	}
	*pym_handle = vnode_magic_id;
}
TEST_F(VpmPymTest, pym_unbind_test)
{
	hbn_vnode_handle_t pym_handle = 0;
	hbn_vnode_handle_t gdc_handle = 0;
	hbn_vflow_handle_t flow_handle;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t dst_img = { 0 };
	hbn_vnode_image_group_t dst_img_group = { 0 };
	char src_4k_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";

	alloc_graphic_buffer(&src_img, 3840, 2160, 1, MEM_PIX_FMT_NV12);
	read_yuv420_file(src_4k_file, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);

	pym_init(&pym_handle);
	gdc_init(&gdc_handle);
	hbn_vflow_create(&flow_handle);
	hbn_vflow_add_vnode(flow_handle, pym_handle);
	hbn_vflow_add_vnode(flow_handle, gdc_handle);
	hbn_vflow_bind_vnode(flow_handle, pym_handle, 0, gdc_handle, 0);
	hbn_vflow_start(flow_handle);

	hbn_vnode_sendframe(pym_handle, 0, &src_img);
	hbn_vnode_getframe(gdc_handle, 0, 1000, &dst_img);
	hbn_vflow_stop(flow_handle);
	hbn_vflow_unbind_vnode(flow_handle, pym_handle, 0, gdc_handle, 0);
	hbn_vflow_del_vnode(flow_handle, pym_handle);
	hbn_vflow_del_vnode(flow_handle, gdc_handle);
	hbn_vflow_destroy(flow_handle);
	hbn_vnode_start(pym_handle);

	hbn_vnode_sendframe(pym_handle, 0, &src_img);
	hbn_vnode_getframe_group(pym_handle, 0, 1000, &dst_img_group);
	dump_vnode_image_group(0, 3, 0, &dst_img_group);

	hbn_vnode_stop(pym_handle);
}
