#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>

#include "gtest/gtest.h"
#include "dp_worker.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "vapi_isp_case.h"
#include "vpm_gdc_case.h"
#include "vpm_pym_case.h"
#include "common_utils.h"
#include "bpu_process.h"
#include "iar_draw.h"
#include "yuv_draw_rect.h"
#include "vpm_test.h"
#include "buf_queue.h"
#include "vpm_stitch_case.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#ifdef ENABLE_BPU
#include "bpu_hack_process.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
static tool_event_t *t_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST STITCH TC]:[%s][%d]" fmt, __func__, __LINE__

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

using namespace ::testing;

pthread_mutex_t StitchTest_lock;

class VpmStitchTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmStitchTest case" << std::endl;
		hb_mem_module_open();
		pthread_mutex_init(&StitchTest_lock, NULL);
		dp_worker_init();
		vpm_frame_check_init();
#ifdef ENABLE_HBPLAYER
		hb_tool_event_setcb(t_event, NULL, NULL, NULL, NULL, NULL);
#endif
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmStitchTest case" << std::endl;
		pthread_mutex_destroy(&StitchTest_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(t_event);
#endif
		hb_mem_module_close();
	}

    public:
	pthread_mutex_t gdc_lock;
};

static int ddr_gdc_process_4Stitch(vpm_test_context *context, hb_vio_buffer_t *data_buf)
{
	int ret = 0;
	if (context == NULL || data_buf == NULL) {
		vio_gtest_dbg("invaild param in gdc_process_4Stitch.");
		return -1;
	}

	work_info_t *info = &context->work_info;

	hb_vio_buffer_t *buf = data_buf;
	hb_vio_buffer_t dst_buf;

	buf_trans_controler *buf_ctl = context->buf_ctl[HB_VIO_GDC_DATA];
	if (buf_ctl == NULL) {
		vio_gtest_dbg("gdc trans ctl was null, check.\n");
		return -1;
	}

	vio_gtest_dbg("STITCH: pipe(%u)file read done, gdc_process start, rotate %d\n", info->pipe_id,
		      context->need_gdc_process);

	//if there done buf after stitch, free it
	//free -> gdc process -> ready -> stitch -> Done -> free
	buf_ctl_en_lock(buf_ctl);
	if (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
		if (buf_node != NULL) {
			dst_buf = buf_node->normal_buf;
			hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			push_queue(buf_ctl, &(buf_node->node), FREE);

			vio_gtest_dbg(
				"STITCH: GDC DONE trans to FREE Pipe(%d)type(%d)frame(%d)"
				"buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 %lx (FREE_Q %d READY_Q %d DONE_Q %d)\n",
				dst_buf.img_info.pipeline_id, dst_buf.img_info.data_type, dst_buf.img_info.frame_id,
				dst_buf.img_info.buf_index, dst_buf.img_addr.width, dst_buf.img_addr.height,
				dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1], dst_buf.img_addr.paddr[0],
				dst_buf.img_addr.paddr[1], buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[DONE]);
		}
	}
	buf_ctl_un_lock(buf_ctl);

	struct timeval before_run_time;
	gettimeofday(&before_run_time, NULL);

	pthread_mutex_lock(&StitchTest_lock);
	vio_gtest_dbg("Pipe(%u) Try to run :: hb_vio_run_gdc.\n", info->pipe_id);
	ret = hb_vio_run_gdc(info->pipe_id, buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&StitchTest_lock);

	vpm_test_calculate_fps(0, 0, info->pipe_id);

	struct timeval after_run_time;
	gettimeofday(&after_run_time, NULL);

	vio_gtest_dbg("STITCH: Pipe%u hb_vio_run_gdc Cost %lu ms\n", info->pipe_id,
		      time_cost_ms(&before_run_time, &after_run_time));

	if (ret < 0) {
		buf_ctl_en_lock(buf_ctl);
		vio_gtest_dbg(
			"STITCH: hb_vio_gdc_process failed. Free src buf.gdc ctl(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY], buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(buf_ctl);
		return -1;
	}
	normal_buf_info_print(&dst_buf);
#if 0
	char file_name[MAX_VIO_FILE_NAME];
	if(context->need_dump >= 2) {
	snprintf(file_name, sizeof(file_name),
		"./s%d_gdc_out_%d_%d_%d.yuv",
		info->pipe_id, dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);

	dumpToFile2plane(file_name,
					dst_buf.img_addr.addr[0],
					dst_buf.img_addr.addr[1],
					dst_buf.img_addr.width * dst_buf.img_addr.height,
					dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}
#endif
	buf_ctl_en_lock(buf_ctl);
	if (buf_ctl->queued_count[READY] < 2) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
		if (buf_node != NULL) {
			buf_node->normal_buf = dst_buf;
			push_queue(buf_ctl, &(buf_node->node), READY);
			vio_gtest_dbg(
				"STITCH: GDC FREE trans to READY pipe(%d)type(%d)frame(%d)"
				"buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
				info->pipe_id, dst_buf.img_info.data_type, dst_buf.img_info.frame_id,
				dst_buf.img_info.buf_index, dst_buf.img_addr.width, dst_buf.img_addr.height,
				dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1], dst_buf.img_addr.paddr[0],
				dst_buf.img_addr.paddr[1], buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[DONE]);
		} else {
			buf_ctl_un_lock(buf_ctl);
			vio_gtest_dbg("STITCH: gdc trans free node was null, release dst buf. retry !!!\n");
			hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			return 0;
		}
	} else {
		vio_gtest_dbg(
			"STITCH: Pipe(%u)Gdc READY buf >= 2, release the new buf.(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			info->pipe_id, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
			buf_ctl->queued_count[DONE]);
		hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	}
	buf_ctl_un_lock(buf_ctl);
	vio_gtest_dbg("STITCH: pipe(%d) Gdc process and push to stitch done %d.\n", info->pipe_id,
		      context->need_gdc_process);
	return 0;
}

static int gdc_process_4Stitch(vpm_test_context *context, hb_vio_buffer_t *data_buf)
{
	int ret = 0;
	if (context == NULL || data_buf == NULL) {
		vio_gtest_dbg("invaild param in gdc_process_4Stitch.");
		return -1;
	}

	work_info_t *info = &context->work_info;

	hb_vio_buffer_t *buf = data_buf;
	hb_vio_buffer_t dst_buf;

	buf_trans_controler *buf_ctl = context->buf_ctl[HB_VIO_GDC_DATA];
	if (buf_ctl == NULL) {
		vio_gtest_dbg("gdc trans ctl was null, check.\n");
		return -1;
	}

	vio_gtest_dbg("STITCH: pipe(%u)file read done, gdc_process start, rotate %d\n", info->pipe_id,
		      context->need_gdc_process);

	//if there done buf after stitch, free it
	//free -> gdc process -> ready -> stitch -> Done -> free
	buf_ctl_en_lock(buf_ctl);
	if (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
		if (buf_node != NULL) {
			dst_buf = buf_node->normal_buf;
			hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			push_queue(buf_ctl, &(buf_node->node), FREE);

			vio_gtest_dbg(
				"STITCH: GDC DONE trans to FREE Pipe(%d)type(%d)frame(%d)"
				"buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 %lx (FREE_Q %d READY_Q %d DONE_Q %d)\n",
				dst_buf.img_info.pipeline_id, dst_buf.img_info.data_type, dst_buf.img_info.frame_id,
				dst_buf.img_info.buf_index, dst_buf.img_addr.width, dst_buf.img_addr.height,
				dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1], dst_buf.img_addr.paddr[0],
				dst_buf.img_addr.paddr[1], buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[DONE]);
		}
	}
	buf_ctl_un_lock(buf_ctl);

	struct timeval before_run_time;
	gettimeofday(&before_run_time, NULL);

	pthread_mutex_lock(&StitchTest_lock);
	vio_gtest_dbg("Pipe(%u) Try to run :: hb_vio_run_gdc.\n", info->pipe_id);
	ret = hb_vio_run_gdc(info->pipe_id, buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&StitchTest_lock);

	vpm_test_calculate_fps(0, 0, info->pipe_id);

	struct timeval after_run_time;
	gettimeofday(&after_run_time, NULL);

	vio_gtest_dbg("STITCH: Pipe%u hb_vio_run_gdc Cost %lu ms\n", info->pipe_id,
		      time_cost_ms(&before_run_time, &after_run_time));

	if (ret < 0) {
		buf_ctl_en_lock(buf_ctl);
		vio_gtest_dbg(
			"STITCH: hb_vio_gdc_process failed. Free src buf.gdc ctl(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY], buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(buf_ctl);
		return -1;
	}
	normal_buf_info_print(&dst_buf);
#if 0
	char file_name[MAX_VIO_FILE_NAME];
	if(context->need_dump >= 2) {
	snprintf(file_name, sizeof(file_name),
		"./s%d_gdc_out_%d_%d_%d.yuv",
		info->pipe_id, dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);

	dumpToFile2plane(file_name,
					dst_buf.img_addr.addr[0],
					dst_buf.img_addr.addr[1],
					dst_buf.img_addr.width * dst_buf.img_addr.height,
					dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}
#endif
	buf_ctl_en_lock(buf_ctl);
	if (buf_ctl->queued_count[READY] < 2) {
		queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
		if (buf_node != NULL) {
			buf_node->normal_buf = dst_buf;
			push_queue(buf_ctl, &(buf_node->node), READY);
			vio_gtest_dbg(
				"STITCH: GDC FREE trans to READY pipe(%d)type(%d)frame(%d)"
				"buf_idx(%d) w x h(%dx%d) addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
				info->pipe_id, dst_buf.img_info.data_type, dst_buf.img_info.frame_id,
				dst_buf.img_info.buf_index, dst_buf.img_addr.width, dst_buf.img_addr.height,
				dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1], dst_buf.img_addr.paddr[0],
				dst_buf.img_addr.paddr[1], buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
				buf_ctl->queued_count[DONE]);
		} else {
			buf_ctl_un_lock(buf_ctl);
			vio_gtest_dbg("STITCH: gdc trans free node was null, release dst buf. retry !!!\n");
			hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
			return 0;
		}
	} else {
		vio_gtest_dbg(
			"STITCH: Pipe(%u)Gdc READY buf >= 2, release the new buf.(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			info->pipe_id, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
			buf_ctl->queued_count[DONE]);
		hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	}
	buf_ctl_un_lock(buf_ctl);
	vio_gtest_dbg("STITCH: pipe(%d) Gdc process and push to stitch done %d.\n", info->pipe_id,
		      context->need_gdc_process);
	return 0;
}

int gdc_feebback_4Stitch(vpm_test_context *context)
{
	int ret = 0;
	static hb_vio_buffer_t buf;

	work_info_t *info = &context->work_info;

	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;

	if (context->gdc_src_pic != NULL) {
		src_pic = context->gdc_src_pic;
	}

	if (context->read_file_once == 1 || context->read_file_once == 0) {
		ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
		if (ret < 0) {
			vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
			return -1;
		}
		vio_gtest_dbg("STITCH: pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
			      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height,
			      buf.img_addr.stride_size);

		int size = buf.img_addr.stride_size * buf.img_addr.height;

		struct timeval before_run_time;
		gettimeofday(&before_run_time, NULL);

		read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

		struct timeval after_run_time;
		gettimeofday(&after_run_time, NULL);
		vio_gtest_dbg("GDC: read_file_once %d read_yuv420_file Cost %lu ms\n", context->read_file_once,
			      time_cost_ms(&before_run_time, &after_run_time));
		context->read_file_once++;
	}

	ret = ddr_gdc_process_4Stitch(context, &buf);

	//free fb src buf
	if (context->read_file_once == 0) {
		hb_vio_free_gdcbuf(info->pipe_id, &buf);
	}
	if (ret < 0) {
		vio_gtest_dbg("gdc_process_4Stitch in gdc_feebback_4Stitch failed\n");
		return -1;
	}
	info->work_count++;

	return 0;
}

int isp_gdc_4Stitch(vpm_test_context *context)
{
	int ret;
	hb_vio_buffer_t buf;

	work_info_t *info = &context->work_info;

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)isp buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	buf.img_info.size[1] = buf.img_info.size[0] / 2;

	ret = gdc_process_4Stitch(context, &buf);
	if (ret < 0) {
		vio_gtest_dbg("gdc_process_4Stitch in isp_gdc_4Stitch failed\n");
	}
	//free fb src buf
	hb_vio_free_ispbuf(info->pipe_id, &buf);
	info->work_count++;
	return ret;
}

int pym_gdc_4Stitch(vpm_test_context *context)
{
	int ret;
	pym_buffer_v3_t pym_buf;
	hb_vio_buffer_t temp_buf;

	work_info_t *info = &context->work_info;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)context->pym_show_layer;

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data HB_VIO_PYM_DATA_V3 error!\n");
		return -1;
	}

	if (context->need_bpu_process == 1) {
		ret = bpu_module_process(context, info->data_type, &pym_buf, pym_layer_type, NULL);
		if (ret < 0) {
			vio_gtest_dbg(" pipe(%u) bpu_module_process failed\n", info->pipe_id);
			hb_vio_free_pymbuf(info->pipe_id, info->data_type, &pym_buf);
			return ret;
		}
	}

#if 0
	uint64_t vaddr = (uint64_t)pym_buf.src_out.addr[0];
	uint64_t size = pym_buf.pym_img_info.size[0];

	ret = hb_mem_flush_buf_with_vaddr(vaddr, size);
	if (ret < 0) {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  failed\n", info->pipe_id);
	} else {
		vio_gtest_dbg("Pipe(%u) hb_vpm_pym_flush  sucess\n", info->pipe_id);
	}
#endif
	//trans pym to noralm buf for processing
	memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));

	ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
	if (ret < 0) {
		vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
		ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
		return -1;
	}

	normal_buf_info_print(&temp_buf);

	ret = gdc_process_4Stitch(context, &temp_buf);
	if (ret < 0) {
		vio_gtest_dbg("gdc_process_4Stitch in pym_gdc_4Stitch failed\n");
	}

	//free src buf
	ret |= hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	info->work_count++;
	return ret;
}

int cimdma_gdc_4Stitch(vpm_test_context *context)
{
	int ret;
	hb_vio_buffer_t temp_buf;
	work_info_t *info = &context->work_info;

	ret = hb_cam_get_data(info->pipe_id, HB_CAM_YUV_DATA, &temp_buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data HB_VIO_PYM_DATA_V3 error!\n");
		return -1;
	}
	temp_buf.img_addr.stride_size = temp_buf.img_addr.width;

	ret = gdc_process_4Stitch(context, &temp_buf);
	if (ret < 0) {
		vio_gtest_dbg("gdc_process_4Stitch in pym_gdc_4Stitch failed\n");
	}

	info->work_count++;
	ret = hb_cam_free_data(info->pipe_id, HB_CAM_YUV_DATA, &temp_buf);

	if (ret < 0) {
		vio_gtest_dbg("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id, info->data_type);
		return -1;
	}
	vio_gtest_dbg("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);

	return ret;
}

int stitch_inner_process(stitch_resource_t *stitch_res)
{
	int ret;

	if (stitch_res == NULL) {
		vio_gtest_dbg("stitch_inner_process stitch_res NULL.\n");
		return -1;
	}

	if (stitch_res->dst_buf_ctl == NULL) {
		vio_gtest_dbg("stitch_inner_process dst_buf_ctl NULL.\n");
		return -1;
	}

	uint32_t stitch_out_w = stitch_res->out_w;
	uint32_t stitch_out_h = stitch_res->out_h;

	if (stitch_out_w > 3840 || stitch_out_h > 2160 || stitch_out_w == 0 || stitch_out_h == 0) {
		vio_gtest_dbg("stitch_inner_process invaild stitch out size %d x %d\n", stitch_out_w, stitch_out_h);
		return -1;
	}

	uint32_t roinum = stitch_res->roi_num;
	roi_cfg_t *roi_cfg = stitch_res->roi_cfg;

	cgp_addr_t *cgp_addr = &(stitch_res->cgp_addr);
	lut_table_t *lut_table = &(stitch_res->lut_table);
	vio_gtest_dbg("STITCH: stitch_inner_process roinum %d cgp_addr %lx, lut_table %lx\n", roinum, (uintptr_t)cgp_addr,
		      (uintptr_t)lut_table);

	result_addr_t *result_addr = NULL;
	queue_node_t *stitch_src_node[STITCH_SRC_IMAGE_CH] = { NULL, NULL, NULL, NULL };
	frameinfo_t frameinfo;

	//dst buf
	buf_ctl_en_lock(stitch_res->dst_buf_ctl);
	queue_node_t *stitch_dst_node = (queue_node_t *)pop_queue(stitch_res->dst_buf_ctl, FREE);

	if (stitch_dst_node != NULL) {
		result_addr = &(stitch_dst_node->result_addr);
		vio_gtest_dbg(
			"STITCH: stitch_dst_node get done -> buf %d vaddr0 %p vaddr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			stitch_dst_node->node_id, result_addr->virt_img[0], result_addr->virt_img[1],
			result_addr->pa_img[0], result_addr->pa_img[1], stitch_res->dst_buf_ctl->queued_count[FREE],
			stitch_res->dst_buf_ctl->queued_count[READY], stitch_res->dst_buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(stitch_res->dst_buf_ctl);
	} else {
		vio_gtest_dbg("stitch_dst_node null failed.\n");
		buf_ctl_un_lock(stitch_res->dst_buf_ctl);
		return -1;
	}

	//try to get src buf in a limit time
	struct timeval time_now;
	struct timeval time_update;

	int64_t time_start_ms;
	int64_t time_update_ms;
	int64_t timeout = 500;

	uint32_t frame_all_ready = 0;
	uint32_t frame_state[STITCH_SRC_IMAGE_CH] = { 0, 0, 0, 0 };

	//select FRAME
	//wait every channle in same time out
#if 0
	for(uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
		gettimeofday(&time_now, NULL);
		time_start_ms = time_now.tv_sec * 1000 + time_now.tv_usec /1000;
		gettimeofday(&time_update, NULL);
		time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec /1000;

		vio_gtest_dbg("STITCH: stitch_src_node %d. try to get !\n", i);

		while((time_update_ms - time_start_ms < timeout) && stitch_src_node[i] == NULL) {
			buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
			stitch_src_node[i] = (queue_node_t *)pop_queue(stitch_res->src_buf_ctl[i], READY);
			buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
			gettimeofday(&time_update, NULL);
			time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec /1000;
			if(stitch_src_node[i] != NULL) {
				frame_state[i] = 1;
				frame_all_ready++;
				vio_gtest_dbg("STITCH: Total ready %d stitch_src %d. buf %d addr0 %p addr1 %p pddr0 %lx pddr1 %lx\n",
				frame_all_ready,
				i,
				stitch_src_node[i]->normal_buf.img_info.buf_index,
				stitch_src_node[i]->normal_buf.img_addr.addr[0],
				stitch_src_node[i]->normal_buf.img_addr.addr[1],
				stitch_src_node[i]->normal_buf.img_addr.paddr[0],
				stitch_src_node[i]->normal_buf.img_addr.paddr[1]);
			}
		}
		if(stitch_src_node[i] == NULL) {
			vio_gtest_dbg("STITCH: Stitch wait src_node %d Time out in limit time(%d).\n", i, timeout);
		}
		vio_gtest_dbg("STITCH: Ready state Total %u SRC Frame[0] = %d Frame[1] = %d Frame[2] = %d Frame[3] = %d\n",
					frame_all_ready,
					frame_state[0],
					frame_state[1],
					frame_state[2],
					frame_state[3]);
}
#endif

	//select FRAME
	//wait total channle in one time out
#if 1
	gettimeofday(&time_now, NULL);
	time_start_ms = time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
	gettimeofday(&time_update, NULL);
	time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;

	while ((time_update_ms - time_start_ms < timeout)) {
		for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
			if (stitch_src_node[i] == NULL) {
				buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
				stitch_src_node[i] = (queue_node_t *)pop_queue(stitch_res->src_buf_ctl[i], READY);
				buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
			}
			if (stitch_src_node[i] != NULL && frame_state[i] == 0) {
				frame_state[i] = 1;
				frame_all_ready++;
				vio_gtest_dbg(
					"STITCH: check Total %d  Ready SRC chn %d. buf %d addr0 %p addr1 %p pddr0 %lx pddr1 %lx\n",
					frame_all_ready, i, stitch_src_node[i]->normal_buf.img_info.buf_index,
					stitch_src_node[i]->normal_buf.img_addr.addr[0],
					stitch_src_node[i]->normal_buf.img_addr.addr[1],
					stitch_src_node[i]->normal_buf.img_addr.paddr[0],
					stitch_src_node[i]->normal_buf.img_addr.paddr[1]);
			}
			usleep(TEST_SLEEP_TIME);
			gettimeofday(&time_update, NULL);
			time_update_ms = time_update.tv_sec * 1000 + time_update.tv_usec / 1000;
		}
		if (frame_all_ready == STITCH_SRC_IMAGE_CH && frame_state[0] == 1 && frame_state[1] == 1 &&
		    frame_state[2] == 1 && frame_state[3] == 1) {
			vio_gtest_dbg(
				"STITCH: Total %u Ready SRC chn[0] = %d chn[1] = %d chn[2] = %d chn[3] = %d in %llu ms\n",
				frame_all_ready, frame_state[0], frame_state[1], frame_state[2], frame_state[3],
				time_update_ms - time_start_ms);
			break;
		}
	}
#endif

	//frame missing, push back
	if (frame_all_ready != STITCH_SRC_IMAGE_CH) {
		for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
			if (stitch_src_node[i] != NULL) {
				buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
				push_queue(stitch_res->src_buf_ctl[i], &(stitch_src_node[i]->node),
					   DONE); //Push to done for free real gdc buf
				vio_gtest_dbg(
					"STITCH: Frame missing -> stitch_src_node %d push buf_index %d  back to FREE. addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
					i, stitch_src_node[i]->normal_buf.img_info.buf_index,
					stitch_src_node[i]->normal_buf.img_addr.addr[0],
					stitch_src_node[i]->normal_buf.img_addr.addr[1],
					stitch_src_node[i]->normal_buf.img_addr.paddr[0],
					stitch_src_node[i]->normal_buf.img_addr.paddr[1],
					stitch_res->dst_buf_ctl->queued_count[FREE],
					stitch_res->dst_buf_ctl->queued_count[READY],
					stitch_res->dst_buf_ctl->queued_count[DONE]);
				buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
			}
		}

		buf_ctl_en_lock(stitch_res->dst_buf_ctl);
		push_queue(stitch_res->dst_buf_ctl, &(stitch_dst_node->node),
			   FREE); //stitch dst node include the real buf, just push to free
		vio_gtest_dbg(
			"STITCH: Frame missing -> stitch_dst push buf_index %d back to FREE.addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			stitch_dst_node->node_id, stitch_dst_node->result_addr.virt_img[0],
			stitch_dst_node->result_addr.virt_img[1], stitch_dst_node->result_addr.pa_img[0],
			stitch_dst_node->result_addr.pa_img[1], stitch_res->dst_buf_ctl->queued_count[FREE],
			stitch_res->dst_buf_ctl->queued_count[READY], stitch_res->dst_buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(stitch_res->dst_buf_ctl);
		return -1;
	}
	//TODO judge the relate buf time

	frameinfo.frame_num = PIC_ID_ALL;
	frameinfo.frame_ready = PIC_ID_ALL;
	for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
		frameinfo.frame[i].pic_id = stitch_src_node[i]->normal_buf.img_info.frame_id;
		frameinfo.frame[i].buf_index = stitch_src_node[i]->normal_buf.img_info.buf_index;
		frameinfo.frame[i].height = stitch_src_node[i]->normal_buf.img_addr.height;
		frameinfo.frame[i].width = stitch_src_node[i]->normal_buf.img_addr.width;
		frameinfo.frame[i].y_stride = stitch_src_node[i]->normal_buf.img_addr.stride_size;
		frameinfo.frame[i].y_size = stitch_src_node[i]->normal_buf.img_info.size[0];
		frameinfo.frame[i].uv_stride = stitch_src_node[i]->normal_buf.img_addr.stride_size;
		frameinfo.frame[i].uv_size = stitch_src_node[i]->normal_buf.img_info.size[1];
		frameinfo.frame[i].phy_y_addr = stitch_src_node[i]->normal_buf.img_addr.paddr[0];
		frameinfo.frame[i].phy_uv_addr = stitch_src_node[i]->normal_buf.img_addr.paddr[1];
		frameinfo.frame[i].virt_y_addr = stitch_src_node[i]->normal_buf.img_addr.addr[0];
		frameinfo.frame[i].virt_uv_addr = stitch_src_node[i]->normal_buf.img_addr.addr[1];
		vio_gtest_dbg(
			"STITCH: Stitch src node %d buf%d w x h = %d x %d stride %d, vaddr0 %p vaddr1 %p paddr0 %lx paddr1 %lx\n",
			i, stitch_src_node[i]->normal_buf.img_info.buf_index,
			stitch_src_node[i]->normal_buf.img_addr.width, stitch_src_node[i]->normal_buf.img_addr.height,
			stitch_src_node[i]->normal_buf.img_addr.stride_size,
			stitch_src_node[i]->normal_buf.img_addr.addr[0],
			stitch_src_node[i]->normal_buf.img_addr.addr[1],
			stitch_src_node[i]->normal_buf.img_addr.paddr[0],
			stitch_src_node[i]->normal_buf.img_addr.paddr[1]);
	}

	struct timeval before_stitch_run_time;
	gettimeofday(&before_stitch_run_time, NULL);

	frame_t dst_frame;
	sth_mode_ctrl_t mode_ctrl;
	mode_ctrl.working_mode = 0;
	mode_ctrl.obuf_num = 0;

	dst_frame.buf_index = 0;
	dst_frame.virt_y_addr = result_addr->virt_img[0];
	dst_frame.virt_uv_addr = result_addr->virt_img[1];

	ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL);
	if (ret < 0) {
		printf("set_cfg error: ret = %d\n", ret);
	} else {
		ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame, &dst_frame);
		if (ret < 0) {
			printf("process error: ret = %d\n", ret);
		}
	}
	// ret = hb_videostitch_process(roinum, roi_cfg, &frameinfo, result_addr, cgp_addr, lut_table);

	struct timeval after_stitch_run_time;
	gettimeofday(&after_stitch_run_time, NULL);

	vio_gtest_info("STITCH: hb_videostitch_process Cost %lu ms\n",
		       time_cost_ms(&before_stitch_run_time, &after_stitch_run_time));

	static int loop_stitch = 0;
	if (ret == 0) {
		vio_gtest_dbg(
			"STITCH: stitch process sucess. Dst buf %d out w x h %d x %d add0 %p size0 %d addr1 %p size1 %d\n",
			stitch_dst_node->node_id, stitch_out_w, stitch_out_h, result_addr->virt_img[0],
			result_addr->size[0], result_addr->virt_img[1], result_addr->size[1]);

		hb_vio_buffer_t normal_buf;

		normal_buf.img_addr.width = stitch_out_w;
		normal_buf.img_addr.height = stitch_out_h;
		normal_buf.img_addr.stride_size = stitch_out_w;
		normal_buf.img_addr.addr[0] = result_addr->virt_img[0];
		normal_buf.img_addr.addr[1] = result_addr->virt_img[1];
		normal_buf.img_info.img_format = MEM_PIX_FMT_NV12;

		uint64_t vaddr = (uint64_t)result_addr->virt_img[0];
		uint64_t size = result_addr->size[0];

		ret = hb_mem_invalidate_buf_with_vaddr(vaddr, size);
		if (ret < 0) {
			vio_gtest_err("stitch invalid dst 0 failed\n");
		}

		vaddr = (uint64_t)result_addr->virt_img[1];
		size = result_addr->size[1];

		ret = hb_mem_invalidate_buf_with_vaddr(vaddr, size);
		if (ret < 0) {
			vio_gtest_err("stitch invalid dst 1 failed\n");
		}

		vpm_test_calculate_fps(0, 0, STITCH_PIPE);

#ifdef ENABLE_HBPLAYER
		vio_gtest_dbg("==========send stitch buf to hbplayer=================\n");
		if (hbplayer_show) {
			normal_img_hbplayer_show((void *)t_event, &normal_buf);
		}
#endif

		char file_name[MAX_VIO_FILE_NAME];

		if (need_dump > 1) {
			for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
				snprintf(file_name, sizeof(file_name), "./stitch_src%d_gdc_%d_%d_loop%d.yuv", i,
					 stitch_src_node[i]->normal_buf.img_addr.width,
					 stitch_src_node[i]->normal_buf.img_addr.height, loop_stitch);
				dumpToFile2plane(file_name, stitch_src_node[i]->normal_buf.img_addr.addr[0],
						 stitch_src_node[i]->normal_buf.img_addr.addr[1],
						 stitch_src_node[i]->normal_buf.img_addr.width *
							 stitch_src_node[i]->normal_buf.img_addr.height,
						 stitch_src_node[i]->normal_buf.img_addr.width *
							 stitch_src_node[i]->normal_buf.img_addr.height / 2);
			}
		}
		if (need_dump > 0) {
			snprintf(file_name, sizeof(file_name), "./videostitch_loop%d.yuv", loop_stitch);
			dumpToFile2plane(file_name, result_addr->virt_img[0], result_addr->virt_img[1],
					 result_addr->size[0], result_addr->size[1]);
		}

#ifdef ENABLE_DISPLAY
		if (iar_display > 0) {
			int32_t r;
			r = display_idu_frame_yuv_ctx((void *)result_addr->virt_img[0],
						      (void *)result_addr->virt_img[1]);
		}
#endif
	} else {
		vio_gtest_dbg("STITCH: stitch hb_videostitch_process failed.\n");
	}
	loop_stitch++;

	for (uint32_t i = 0; i < STITCH_SRC_IMAGE_CH; i++) {
		buf_ctl_en_lock(stitch_res->src_buf_ctl[i]);
		push_queue(stitch_res->src_buf_ctl[i], &(stitch_src_node[i]->node), DONE);
		vio_gtest_dbg(
			"STITCH: stitch_src_node %d push buf_index %d  back to DONE. addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
			i, stitch_src_node[i]->normal_buf.img_info.buf_index,
			stitch_src_node[i]->normal_buf.img_addr.addr[0],
			stitch_src_node[i]->normal_buf.img_addr.addr[1],
			stitch_src_node[i]->normal_buf.img_addr.paddr[0],
			stitch_src_node[i]->normal_buf.img_addr.paddr[1], stitch_res->dst_buf_ctl->queued_count[FREE],
			stitch_res->dst_buf_ctl->queued_count[READY], stitch_res->dst_buf_ctl->queued_count[DONE]);
		buf_ctl_un_lock(stitch_res->src_buf_ctl[i]);
	}

	buf_ctl_en_lock(stitch_res->dst_buf_ctl);
	push_queue(stitch_res->dst_buf_ctl, &(stitch_dst_node->node), FREE);
	vio_gtest_dbg(
		"STITCH: stitch_dst push buf_index %d back to FREE. addr0 %p addr1 %p pddr0 %lx pddr1 %lx(FREE_Q %d READY_Q %d DONE_Q %d)\n",
		stitch_dst_node->node_id, stitch_dst_node->result_addr.virt_img[0],
		stitch_dst_node->result_addr.virt_img[1], stitch_dst_node->result_addr.pa_img[0],
		stitch_dst_node->result_addr.pa_img[1], stitch_res->dst_buf_ctl->queued_count[FREE],
		stitch_res->dst_buf_ctl->queued_count[READY], stitch_res->dst_buf_ctl->queued_count[DONE]);
	buf_ctl_un_lock(stitch_res->dst_buf_ctl);

	if (ret) {
		vio_gtest_dbg("STITCH: hb_videostitch_process failed.\n");
		return -1;
	}
	return 0;
}

void *gdc_feebback_4Stitch_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Gdc_feebback_4Stitch Ready !\n", info->pipe_id);

	if (measure_fps_start[info->pipe_id] == 0) {
		vpm_test_calculate_fps(1, 0, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 1;
	}

	hb_vio_buffer_t src_buf;
	char src_input_file[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;

	if (context->gdc_src_pic != NULL) {
		src_pic = context->gdc_src_pic;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		context->error[info->data_type]++;
		return NULL;
	}
	vio_gtest_dbg("STITCH: pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      src_buf.img_info.buf_index, src_buf.img_addr.width, src_buf.img_addr.height,
		      src_buf.img_addr.stride_size);

	int size = src_buf.img_addr.stride_size * src_buf.img_addr.height;

	read_yuv420_file(src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], size);

	while (info->running) {
		ret = ddr_gdc_process_4Stitch(context, &src_buf);
		if (ret < 0) {
			vio_gtest_dbg("gdc_process_4Stitch in gdc_feebback_4Stitch failed\n");
		}
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)gdc_feebback_4Stitch faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME * 50);
	}

	hb_vio_free_gdcbuf(info->pipe_id, &src_buf);

	if (measure_fps_start[info->pipe_id] == 1) {
		vpm_test_calculate_fps(0, 1, info->pipe_id); /*PRQA S 1035,1036*/
		measure_fps_start[info->pipe_id] = 0;
	}

	vio_gtest_dbg("pipe(%u)Test(%s)Gdc_feebback_4Stitch quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *isp_gdc_4Stitch_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)isp_gdc_4Stitch Ready !\n", info->pipe_id);

	while (info->running) {
		ret = isp_gdc_4Stitch(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)isp_gdc_4Stitch faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)isp_gdc_4Stitch quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *pym_gdc_4Stitch_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Pym_gdc_4Stitch Ready !\n", info->pipe_id);

	while (info->running) {
		ret = pym_gdc_4Stitch(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_gdc_4Stitch faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)Gdc_feebback_4Stitch quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *cimdma_gdc_4Stitch_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Pym_gdc_4Stitch Ready !\n", info->pipe_id);

	while (info->running) {
		ret = cimdma_gdc_4Stitch(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)pym_gdc_4Stitch faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)Gdc_feebback_4Stitch quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

void *stitch_inner_process_worker_thread(void *arg)
{
	int32_t ret;
	int32_t err_num = 0;
	stitch_resource_t *resource = (stitch_resource_t *)arg;

	vio_gtest_dbg("Stitch_inner_process Ready !\n");
	if (measure_fps_start[STITCH_PIPE] == 0) {
		vpm_test_calculate_fps(1, 0, STITCH_PIPE); /*PRQA S 1035,1036*/
		measure_fps_start[STITCH_PIPE] = 1;
	}

	while (resource->running) {
		ret = stitch_inner_process(resource);
		if (ret < 0) {
			err_num++;
			vio_gtest_dbg("Test stitch_inner_process faild, total err %d \n", err_num);
		}
	}

	if (measure_fps_start[STITCH_PIPE] == 1) {
		vpm_test_calculate_fps(0, 1, STITCH_PIPE); /*PRQA S 1035,1036*/
		measure_fps_start[STITCH_PIPE] = 0;
	}

	vio_gtest_dbg("stitch_inner_process quit !\n");

	return NULL;
}

TEST_F(VpmStitchTest, gdc_stitch_4in1_process)
{
	vio_gtest_dbg("------- Test case VpmStitchTest gdc_stitch_4in1_process -----\n");

	int32_t ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	pthread_t stitch_worker_thid;
	stitch_resource_t stitch_res;

	//TEST INFO CHECK
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_GDC_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] =
			buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8); //Fixed type in Stitch worker
		context_info_check(&TestContext[id]);
		TestContext[id].read_file_once = 1;
	}
#if 0

	//BPU INIT
	if (TestContext[0].need_bpu_process == 1) {
		if (TestContext[0].hbm_type == HBM_DETECT) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/detection.hbm");
			snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
			snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
		} else {
			vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
			ret = -1;
		}

		int feature_num = -1;

		ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
		ASSERT_EQ(ret, (int32_t)0);
		ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
		ASSERT_EQ(ret, (int32_t)0);
		ASSERT_NE(feature_num, -1);

		g_bpu_region = bpu_mem_attach(g_bpu_total_size);

		//Attach the context with bpu handle for stitch process
		stitch_res.context_with_bpu = &TestContext[0];
		stitch_res.using_bpu_process = 1;
	}
#endif
	//VPM INIT
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		if (TestContext[id].work_info.work_count == 0) {
			ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
			vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n",
				      TestContext[id].work_info.pipe_id, gdc_cfg);
		}
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	const char *alpha_file = "/app/testcase/S09_VPS/testsuite/res/alpha_2000_2000.bin";
	const char *beta_file = "/app/testcase/S09_VPS/testsuite/res/beta_2000_2000.bin";
	const char *stitch_roi_file;

	if (stitch_cfg == NULL) {
		stitch_roi_file =
			"/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json";
	} else {
		stitch_roi_file = stitch_cfg;
	}
	vio_gtest_dbg("Test Stitch cfg is %s \n", stitch_roi_file);

	ASSERT_EQ(stitch_cfg_parser(stitch_roi_file, &stitch_res), 0);
	ASSERT_EQ(stitch_init(alpha_file, beta_file, &stitch_res), 0);

	uint32_t stitch_src_ctl_id = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		//Limit Max 4 src chn for stitch
		ASSERT_LT(stitch_src_ctl_id, STITCH_SRC_IMAGE_CH);
		stitch_res.src_buf_ctl[stitch_src_ctl_id] = TestContext[id].buf_ctl[HB_VIO_GDC_DATA];
		ASSERT_NE(stitch_res.src_buf_ctl[stitch_src_ctl_id], (buf_trans_controler *)NULL);
		stitch_src_ctl_id++;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (TestContext[0].work_info.data_type == HB_VIO_GDC_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, gdc_feebback_4Stitch_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test gdc_feebback_4Stitch_worker_thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
		} else {
			vio_gtest_dbg("Err: Stitch_worker Invaild src data type was set !\n");
			ret = -1;
		}
	}

	ASSERT_EQ(ret, 0);

	stitch_res.running = 1;
	ret = pthread_create(&stitch_worker_thid, NULL, stitch_inner_process_worker_thread, (void *)(&stitch_res));
	printf("Test stitch_inner_process wosrk thread %lu---running.\n", stitch_worker_thid);

	sleep(TestContext[0].run_time);
	stitch_res.running = 0; //stop stitch worker

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	//request stitch thread quit
	pthread_join(stitch_worker_thid, NULL);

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
		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_GDC_DATA]);
	}
#if 0
	if (TestContext[0].need_bpu_process == 1) {
		bpu_mem_unattach(g_bpu_region);
	}
#endif
	stitch_deinit(&stitch_res);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmStitchTest, pym_bpu_gdc_stitch_4in1_process)
{
	vio_gtest_dbg("------- Test case VpmStitchTest pym_bpu_gdc_stitch_4in1_process -----\n");

	int32_t ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	pthread_t stitch_worker_thid;
	stitch_resource_t stitch_res;

	//TEST INFO CHECK
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] =
			buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8); //Fixed type in Stitch worker
		context_info_check(&TestContext[id]);
		TestContext[id].need_bpu_process = 1;
	}

#if 0
	//BPU INIT
	if (TestContext[0].need_bpu_process == 1) {
		if (TestContext[0].hbm_type == HBM_DETECT) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/detection.hbm");
			snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
			snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
		} else {
			vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
			ret = -1;
		}

		int feature_num = -1;

		ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
		ASSERT_EQ(ret, (int32_t)0);
		ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
		ASSERT_EQ(ret, (int32_t)0);
		ASSERT_NE(feature_num, -1);

		g_bpu_region = bpu_mem_attach(g_bpu_total_size);
	}
#endif
	//VPM INIT
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
			      gdc_cfg);
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	const char *alpha_file = "/app/testcase/S09_VPS/testsuite/res/alpha_2000_2000.bin";
	const char *beta_file = "/app/testcase/S09_VPS/testsuite/res/beta_2000_2000.bin";
	const char *stitch_roi_file =
		"/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_4k.json";

	ASSERT_EQ(stitch_cfg_parser(stitch_roi_file, &stitch_res), 0);
	ASSERT_EQ(stitch_init(alpha_file, beta_file, &stitch_res), 0);

	uint32_t stitch_src_ctl_id = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		//Limit Max 4 src chn for stitch
		ASSERT_LT(stitch_src_ctl_id, STITCH_SRC_IMAGE_CH);
		stitch_res.src_buf_ctl[stitch_src_ctl_id] = TestContext[id].buf_ctl[HB_VIO_GDC_DATA];
		ASSERT_NE(stitch_res.src_buf_ctl[stitch_src_ctl_id], (buf_trans_controler *)NULL);
		stitch_src_ctl_id++;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (TestContext[0].work_info.data_type == HB_VIO_ISP_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, isp_gdc_4Stitch_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test isp_gdc_4Stitch_worker_thread thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
		} else if (TestContext[0].work_info.data_type == HB_VIO_PYM_DATA_V3) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_4Stitch_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test pym_gdc_4Stitch_worker_thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
		} else {
			vio_gtest_dbg("Err: Stitch_worker Invaild src data type was set !\n");
			ret = -1;
		}
	}

	ASSERT_EQ(ret, 0);

	stitch_res.running = 1;
	ret = pthread_create(&stitch_worker_thid, NULL, stitch_inner_process_worker_thread, (void *)(&stitch_res));
	printf("Test stitch_inner_process wosrk thread %lu---running.\n", stitch_worker_thid);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);
	stitch_res.running = 0; //stop stitch worker

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	//request stitch thread quit
	pthread_join(stitch_worker_thid, NULL);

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
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_GDC_DATA]);
	}
#if 0

	if (TestContext[0].need_bpu_process == 1) {
		bpu_mem_unattach(g_bpu_region);
	}
#endif
	stitch_deinit(&stitch_res);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmStitchTest, evm_pym_bpu_gdc_stitch_4in1_process)
{
	vio_gtest_dbg("------- Test case VpmStitchTest evm_pym_bpu_gdc_stitch_4in1_process -----\n");

	int32_t ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	pthread_t stitch_worker_thid;
	stitch_resource_t stitch_res;

	//TEST INFO CHECK
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] =
			buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8); //Fixed type in Stitch worker
		context_info_check(&TestContext[id]);

		if (((bpu_enable_mask >> id) & 0x0001) == 1) {
			TestContext[id].need_bpu_process = 1;
		}
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(start_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif
#ifdef ENABLE_BPU

	//bpu_init();
#endif
#if 0
	//BPU INIT
	if (TestContext[0].need_bpu_process == 1) {
		if (TestContext[0].hbm_type == HBM_DETECT) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/detection.hbm");
			snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
			snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
		} else {
			vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
			ret = -1;
		}

		int feature_num = -1;

		ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
		ASSERT_EQ(ret, (int32_t)0);
		ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
		ASSERT_EQ(ret, (int32_t)0);
		ASSERT_NE(feature_num, -1);

		g_bpu_region = bpu_mem_attach(g_bpu_total_size);
	}
#endif
	//VPM INIT
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/540p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
			      gdc_cfg);
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	const char *alpha_file = "/app/testcase/S09_VPS/testsuite/res/alpha_2000_2000.bin";
	const char *beta_file = "/app/testcase/S09_VPS/testsuite/res/beta_2000_2000.bin";
	char stitch_cfg_file[255] =
		"/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_540p.json";

	const char *stitch_roi_file = stitch_cfg_file;
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].stitch_cfg != NULL) {
			stitch_roi_file = TestContext[id].stitch_cfg;
		}
	}

	ASSERT_EQ(stitch_cfg_parser(stitch_roi_file, &stitch_res), 0);
	ASSERT_EQ(stitch_init(alpha_file, beta_file, &stitch_res), 0);

	uint32_t stitch_src_ctl_id = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		//Limit Max 4 src chn for stitch
		ASSERT_LT(stitch_src_ctl_id, STITCH_SRC_IMAGE_CH);
		stitch_res.src_buf_ctl[stitch_src_ctl_id] = TestContext[id].buf_ctl[HB_VIO_GDC_DATA];
		ASSERT_NE(stitch_res.src_buf_ctl[stitch_src_ctl_id], (buf_trans_controler *)NULL);
		stitch_src_ctl_id++;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (TestContext[0].isp_show > 0 || TestContext[0].work_info.data_type == HB_VIO_ISP_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, isp_gdc_4Stitch_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test isp_gdc_4Stitch_worker_thread thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);

			vio_gtest_info("mask = %d, TestContext[id].need_bpu_process = %d\n", bpu_enable_mask,
				       TestContext[id].need_bpu_process);

			if (TestContext[id].need_bpu_process == 1) {
				ret = pthread_create(&TestContext[id].work_info.thid_second, NULL,
						     pym_data_worker_thread, (void *)(&TestContext[id]));
				vio_gtest_info("pipe(%d)Test pym_data_worker_thread %lu---running.\n", id,
					       TestContext[id].work_info.thid_second);
			}

		} else if (TestContext[0].work_info.data_type == HB_VIO_PYM_DATA_V3) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, pym_gdc_4Stitch_worker_thread,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test pym_gdc_4Stitch_worker_thread %lu---running.\n", id,
				      TestContext[id].work_info.thid);
		} else {
			vio_gtest_dbg("Err: Stitch_worker Invaild src data type was set !\n");
			ret = -1;
		}
	}

	ASSERT_EQ(ret, 0);

	stitch_res.running = 1;
	ret = pthread_create(&stitch_worker_thid, NULL, stitch_inner_process_worker_thread, (void *)(&stitch_res));
	printf("Test stitch_inner_process wosrk thread %lu---running.\n", stitch_worker_thid);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);
	stitch_res.running = 0; //stop stitch worker

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	//request stitch thread quit
	pthread_join(stitch_worker_thid, NULL);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);

		if (TestContext[id].need_bpu_process == 1) {
			pthread_join(TestContext[id].work_info.thid_second, NULL);
			vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id,
				      TestContext[id].work_info.thid_second);
		}

		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(stop_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_GDC_DATA]);
	}

#if 0
	if (TestContext[0].need_bpu_process == 1) {
		bpu_mem_unattach(g_bpu_region);
	}
#endif
	stitch_deinit(&stitch_res);
#ifdef ENABLE_BPU

	//bpu_deinit();
#endif
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmStitchTest, evm_cimdma_bpu_gdc_stitch_4in1_process)
{
	vio_gtest_dbg("------- Test case VpmStitchTest evm_cimdma_bpu_gdc_stitch_4in1_process -----\n");

	int32_t ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	char bpu_model_file[MAX_VIO_FILE_NAME];
	char src_input_file[MAX_VIO_FILE_NAME];
	char request_model[MAX_VIO_FILE_NAME];

	pthread_t stitch_worker_thid;
	stitch_resource_t stitch_res;

	//TEST INFO CHECK
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] =
			buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8); //Fixed type in Stitch worker
		context_info_check(&TestContext[id]);
		//TestContext[id].need_bpu_process = 1;
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(start_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif
#if 0

	//BPU INIT
	if (TestContext[0].need_bpu_process == 1) {
		if (TestContext[0].hbm_type == HBM_DETECT) {
			snprintf(bpu_model_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/hbm/detection.hbm");
			snprintf(src_input_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/bpu_sample_1280_704.yuv");
			snprintf(request_model, MAX_VIO_FILE_NAME, "detection");
		} else {
			vio_gtest_dbg("err Invaild hbm_type %u\n", TestContext[0].hbm_type);
			ret = -1;
		}

		int feature_num = -1;

		ret = bpu_model_load(bpu_model_file, request_model, &g_model_handle);
		ASSERT_EQ(ret, (int32_t)0);
		ret = bpu_feature_handle_load(g_model_handle, &g_feature_handle, &feature_num, &g_bpu_total_size);
		ASSERT_EQ(ret, (int32_t)0);
		ASSERT_NE(feature_num, -1);

		g_bpu_region = bpu_mem_attach(g_bpu_total_size);
	}
#endif
	//VPM INIT
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/540p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
			      gdc_cfg);
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	const char *alpha_file = "/app/testcase/S09_VPS/testsuite/res/alpha_2000_2000.bin";
	const char *beta_file = "/app/testcase/S09_VPS/testsuite/res/beta_2000_2000.bin";
	char stitch_cfg_file[255] =
		"/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_540p.json";

	const char *stitch_roi_file = stitch_cfg_file;
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (TestContext[id].stitch_cfg != NULL) {
			stitch_roi_file = TestContext[id].stitch_cfg;
		}
	}

	ASSERT_EQ(stitch_cfg_parser(stitch_roi_file, &stitch_res), 0);
	ASSERT_EQ(stitch_init(alpha_file, beta_file, &stitch_res), 0);

	uint32_t stitch_src_ctl_id = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		//Limit Max 4 src chn for stitch
		ASSERT_LT(stitch_src_ctl_id, STITCH_SRC_IMAGE_CH);
		stitch_res.src_buf_ctl[stitch_src_ctl_id] = TestContext[id].buf_ctl[HB_VIO_GDC_DATA];
		ASSERT_NE(stitch_res.src_buf_ctl[stitch_src_ctl_id], (buf_trans_controler *)NULL);
		stitch_src_ctl_id++;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cimdma_gdc_4Stitch_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym_gdc_4Stitch_worker_thread %lu---running.\n", id,
			      TestContext[id].work_info.thid);
	}

	ASSERT_EQ(ret, 0);

	stitch_res.running = 1;
	ret = pthread_create(&stitch_worker_thid, NULL, stitch_inner_process_worker_thread, (void *)(&stitch_res));
	printf("Test stitch_inner_process wosrk thread %lu---running.\n", stitch_worker_thid);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);
	stitch_res.running = 0; //stop stitch worker

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	//request stitch thread quit
	pthread_join(stitch_worker_thid, NULL);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(stop_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_GDC_DATA]);
	}
#if 0

	if (TestContext[0].need_bpu_process == 1) {
		bpu_mem_unattach(g_bpu_region);
	}
#endif
	stitch_deinit(&stitch_res);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmStitchTest, evm_gdc_stitch_4in1_process)
{
	vio_gtest_dbg("------- Test case VpmStitchTest evm_gdc_stitch_4in1_process -----\n");

	int32_t ret = 0;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	pthread_t stitch_worker_thid;
	stitch_resource_t stitch_res;

	//TEST INFO CHECK
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] =
			buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8); //Fixed type in Stitch worker
		context_info_check(&TestContext[id]);
	}

#ifdef ENABLE_DISPLAY
	if (TestContext[0].iar_display > 0) {
		ASSERT_EQ(start_idu_display(&TestContext[0]), (int32_t)0);
	}
#endif

	//VPM INIT
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);
	}

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_to_540p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n", TestContext[id].work_info.pipe_id,
			      gdc_cfg);
	}
	vio_gtest_dbg("Test Stitch Prepare GDC cfg bin end\n");

	const char *alpha_file = "/app/testcase/S09_VPS/testsuite/res/alpha_2000_2000.bin";
	const char *beta_file = "/app/testcase/S09_VPS/testsuite/res/beta_2000_2000.bin";
	const char *stitch_roi_file =
		"/app/testcase/S09_VPS/testsuite/cfg/stitch_cfg/stitch_four_in_one_540p.json";

	ASSERT_EQ(stitch_cfg_parser(stitch_roi_file, &stitch_res), 0);
	ASSERT_EQ(stitch_init(alpha_file, beta_file, &stitch_res), 0);

	uint32_t stitch_src_ctl_id = 0;

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		//Limit Max 4 src chn for stitch
		ASSERT_LT(stitch_src_ctl_id, STITCH_SRC_IMAGE_CH);
		stitch_res.src_buf_ctl[stitch_src_ctl_id] = TestContext[id].buf_ctl[HB_VIO_GDC_DATA];
		ASSERT_NE(stitch_res.src_buf_ctl[stitch_src_ctl_id], (buf_trans_controler *)NULL);
		stitch_src_ctl_id++;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, cimdma_gdc_4Stitch_worker_thread,
				     (void *)(&TestContext[id]));
		vio_gtest_dbg("pipe(%d)Test pym_gdc_4Stitch_worker_thread %lu---running.\n", id,
			      TestContext[id].work_info.thid);
	}

	ASSERT_EQ(ret, 0);

	stitch_res.running = 1;
	ret = pthread_create(&stitch_worker_thid, NULL, stitch_inner_process_worker_thread, (void *)(&stitch_res));
	printf("Test stitch_inner_process wosrk thread %lu---running.\n", stitch_worker_thid);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_cam_start(id), 0);
	}

	sleep(TestContext[0].run_time);
	stitch_res.running = 0; //stop stitch worker

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	//request stitch thread quit
	pthread_join(stitch_worker_thid, NULL);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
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
		buf_trans_controler_deinit(TestContext[id].buf_ctl[HB_VIO_GDC_DATA]);
	}

	stitch_deinit(&stitch_res);

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}
