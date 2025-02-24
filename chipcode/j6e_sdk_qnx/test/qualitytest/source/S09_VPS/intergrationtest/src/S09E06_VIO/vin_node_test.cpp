#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <dirent.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "common_utils.h"
#include "vpm_test.h"
#include "dp_worker.h"
#include "md5.h"
#include "iar_draw.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "hb_camera_interface.h"
#include "hb_deserial_interface.h"
#include "hb_txser_interface.h"
#include "cJSON.h"
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vin_node_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST VIN TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmVin : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmVin case" << std::endl;
		pthread_mutex_init(&vin_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
#ifdef ENABLE_HBPLAYER
		vin_node_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vin_node_event, NULL, NULL, NULL, NULL, NULL);
#endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmVin case" << std::endl;
		pthread_mutex_destroy(&vin_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vin_node_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t vin_lock;
};

#define RAW_DUMP_PATH "/app/raw_dump"
#define YUV_DUMP_PATH "/app/yuv_dump"
#define DUMP_PATH "/app/dump"
#define bit(n) (1UL << (n))
pthread_mutex_t flag_mutex;
static int64_t get_data_time[24] = { 0 };
static uint8_t frame_flag = 0;
static int32_t error, error_drop, done = 0;

TEST_F(VpmVin, vpf_vin_test)
{
	vio_gtest_info("------- Test case VpmVin vpf_vin_test -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	vin_node_attr_t vin_node_attr;
	vin_ochn_attr_t vin_ochn_attr;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V2;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	char file_name[100] = { 0 };
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t vnode_fd;

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		return;
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}
	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_VIN, 0);
	if (vnode_fd < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		return;
	}
	vio_gtest_info("hbn_vflow_get_vnode_hanle end\n");

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		return;
	}

	ret = hbn_vnode_get_attr(vnode_fd, &vin_node_attr);
	if (ret < 0) {
		vio_gtest_err("get vin node attr failed !\n");
		ASSERT_EQ(ret, 0);
	} else {
		vio_gtest_info("get vin attr rx%d ipi%d tpg_en%d\n",
				vin_node_attr.cim_attr.mipi_rx,
				vin_node_attr.cim_attr.vc_index,
				vin_node_attr.cim_attr.func.enable_pattern);
	}

	ret = hbn_vnode_get_ochn_attr(vnode_fd, 0, &vin_ochn_attr);
	if (ret < 0) {
		vio_gtest_err("get vin ochn attr failed !\n");
		ASSERT_EQ(ret, 0);
	} else {
		vio_gtest_info("get vin ochn attr wstride%d ddr_en%d\n",
				vin_ochn_attr.vin_basic_attr.wstride,
				vin_ochn_attr.ddr_en);
	}

	vio_gtest_info("hbn_vflow_start end\n");
	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
		}
	}
	for (i = 0; i < TestContext[0].loop_cnt; i++) {
		usleep(1);
		vio_gtest_info("working ...!0000000000000000000000000\n");
		ASSERT_EQ(hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img), 0);
		sprintf(file_name, "%s/bufferindex%di%d.raw", RAW_DUMP_PATH, out_img.info.bufferindex, i);
		vio_gtest_info("out_img.buffer.size[0] %lu\n", out_img.buffer.size[0]);
		dumpToFile(file_name, (char *)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
		//dumpToFile("dst_3840p_1.raw", (char *)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
		ASSERT_EQ(hbn_vnode_releaseframe(vnode_fd, 0, &out_img), 0);
	}

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);

	hb_mem_free_buf(src_img.buffer.fd[0]);
	vpm_hb_mem_deinit();

#if 0
	TestContext.run_time--;
#endif
	sleep(1);
}

void vin_node_data_func(vpm_test_context *TestContext)
{
	char file_name[100] = { 0 };
	int32_t vnode_fd, ret, i;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img = { 0 };
	struct stat statbuf;
	hbn_vflow_handle_t vflow_fd = TestContext->work_info.pipe_id;

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
	if (vnode_fd < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		return;
	}

	if (TestContext->need_cim_fb && TestContext->cim_src_pic) {
		stat(TestContext->cim_src_pic, &statbuf);
		vio_gtest_dbg("%s size %d\n", TestContext->cim_src_pic, statbuf.st_size);
		alloc_graphic_buffer(&src_img, 1920, statbuf.st_size / 1920, 0, MEM_PIX_FMT_NV12);
	}

	for (i = 0; i < TestContext->loop_cnt; i++) {
		if (TestContext->need_cim_fb && TestContext->cim_src_pic) {
			ret = hbn_vnode_sendframe(vnode_fd, 0, &src_img);
			if (ret)
				TestContext->error[TestContext->work_info.data_type]++;
		}

		usleep(10000);

		for (int chn = 0; chn <= 4; chn++) {
			if (!(TestContext->work_info.data_type & (1 << chn)))
				continue;

			ret = hbn_vnode_getframe(vnode_fd, chn, 5000, &out_img);
			if (ret) {
				TestContext->error[TestContext->work_info.data_type]++;
				continue;
			}
			vio_gtest_dbg("%s get flow %x chn %d frame success!!!\n", __func__, vflow_fd, chn);

			if (TestContext->need_dump) {
				sprintf(file_name, "%s/s%d_chn%d_bufindex%di%d.raw", RAW_DUMP_PATH, vflow_fd, chn,
					out_img.info.bufferindex, i);
				vio_gtest_info("out_img.buffer.size[0] %d\n", out_img.buffer.size[0]);
				dumpToFile(file_name, (char *)out_img.buffer.virt_addr[0], out_img.buffer.size[0]);
			}

			hbn_vnode_releaseframe(vnode_fd, chn, &out_img);
		}
	}

	return;
}

void *vin_node_data_thread(void *arg)
{
	int32_t vnode_fd, ret, i;
	vpm_test_context *TestContext = (vpm_test_context *)arg;
	hbn_vflow_handle_t vflow_fd = TestContext->work_info.pipe_id;

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, 0);
	if (vnode_fd < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		return NULL;
	}
	vio_gtest_info("hbn_vflow_get_vnode_hanle end\n");

	hbn_vflow_start(vflow_fd);

	vio_gtest_info("hbn_vflow_start end\n");
	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
		}
	}

	vin_node_data_func(TestContext);

	for (i = 0; i < TestContext->vio_start_stop; i++) {
		ret = hbn_vflow_stop(vflow_fd);
		if (ret != 0)
			vio_gtest_err("repeat stop fail\n");

		ret = hbn_vflow_start(vflow_fd);
		if (ret != 0)
			vio_gtest_err("repeat start fail\n");

		vin_node_data_func(TestContext);
	}

	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);

	// hb_mem_free_buf(src_img.buffer.fd[0]);
	// vpm_hb_mem_deinit();

	return NULL;
}

TEST_F(VpmVin, vpf_vin_multi_flow)
{
	vio_gtest_info("------- Test case VpmVin vpf_vin_multi_flow -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	hbn_vnode_image_t src_img = { 0 };
	hbn_vnode_image_t out_img;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = need_dump;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		// TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V2;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			vio_gtest_dbg("vflow_fd[%d] = 0x%x\n", i, vflow_fd[i]);
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, vin_node_data_thread,
					     (void *)(&TestContext[i]));
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

#if 0
	TestContext.run_time--;
#endif
	sleep(1);
}

TEST_F(VpmVin, vin_test_dummy_error)
{
	vio_gtest_info("------- Test case VpmVin vin_1v_raw_cim0_ddr -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s\n", cam_cfg_file);

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ret = hb_cam_init(cam_index, cam_cfg_file);
	if(ret == 0)
	{
		vio_gtest_err("dummy so is write\n");
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
		ASSERT_EQ(hb_vio_deinit(), 0);
		FAIL();
	}else {
		ASSERT_EQ(hb_vio_deinit(), 0);
	}
}

void *vapi_cim_data_worker_func(void *arg)
{
	int32_t ret, i, j;
	hb_vio_buffer_t buf;
	char dumpfile[64];
	int32_t need_dump;
	vpm_test_context *context = (vpm_test_context *)arg;

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type = HB_CAM_RAW_DATA;
	if (info->data_type == HB_VIO_CIM_RAW_DATA) {		// 24
		cim_type = HB_CAM_RAW_DATA;
	} else if (info->data_type == HB_VIO_CIM_YUV_DATA) {	// 25
		cim_type = HB_CAM_YUV_DATA;
	} else if (info->data_type == HB_VIO_CIM_ROI_DATA) {	// 26
		cim_type = HB_CAM_ROI_DATA;
	} else if (info->data_type == HB_VIO_EMBED_DATA) {	// 27
		cim_type = HB_CAM_EMB_DATA;
	}
	vio_gtest_info("vapi_cim_data_worker_func....\n");
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	need_dump = context->need_dump;

	vio_gtest_info("Try to get Pipe(%u) data type %d. dump = %d\n", info->pipe_id, cim_type,
		       need_dump);

	while (info->running) {
		ret = hb_cam_get_data(info->pipe_id, cim_type, &buf);
		if (ret < 0) {
			if (ret == -HB_VIO_VIN_TYPE_MISSMATCH) {
				cim_type = HB_CAM_YUV_DATA;
				ret = hb_cam_get_data(info->pipe_id, cim_type, &buf);
				if (ret != 0) {
					context->error[info->data_type]++;
					continue;
				}
			} else {
				printf("err(%d):pipe(%u) data type (%d) get fail\n", ret, info->pipe_id,
					      cim_type);
				context->error[info->data_type]++;
				continue;
			}
		}
		if (buf.img_addr.addr[0][0] == 0 && buf.img_addr.addr[0][1] == 0 && buf.img_addr.addr[0][2] == 0
				&& buf.img_addr.addr[0][3] == 0 && buf.img_addr.addr[0][4] == 0) {
			vio_gtest_info("warning:(%d):pipe(%u) data type (%d) is 0 0 0 0 0\n", ret, info->pipe_id,
				      cim_type);
			for (j = 0; j < 32; j++)
			{
				vio_gtest_info("buf.img_addr.addr[0][%d]: %d\n", j, buf.img_addr.addr[0][j]);
			}
		}

		if (need_dump > 0) {
			//local dump
			struct timeval time_now;
			struct timeval time_next;

			gettimeofday(&time_now, NULL);
			if (HB_CAM_RAW_DATA == cim_type) {
				sprintf(dumpfile, "%s/id%d_index%d_pipe%d_.raw", RAW_DUMP_PATH,
					buf.img_info.frame_id, buf.img_info.buf_index, info->pipe_id);
				dumpToFile(dumpfile, buf.img_addr.addr[0], buf.img_info.size[0]);
			} else if (HB_CAM_YUV_DATA == cim_type) {
				sprintf(dumpfile, "%s/id%d_index%d_pipe%d_.yuv", YUV_DUMP_PATH,
					buf.img_info.frame_id, buf.img_info.buf_index, info->pipe_id);
				dumpToFile2plane(dumpfile, buf.img_addr.addr[0], buf.img_addr.addr[1],
						 buf.img_info.size[0], buf.img_info.size[1]);
			} else if (HB_CAM_EMB_DATA == cim_type) {
				snprintf(dumpfile, sizeof(dumpfile), "%s/s%d_emb_type%d_index%d_id%03d.raw",
						RAW_DUMP_PATH, info->pipe_id,
					 cim_type, buf.img_info.buf_index, buf.img_info.frame_id);
				dumpToFile(dumpfile, buf.img_addr.addr[0], buf.img_info.size[0]);
			} else if (HB_CAM_ROI_DATA == cim_type) {
				snprintf(dumpfile, sizeof(dumpfile), "%s/s%d_roi_type%d_index%d_id%03d.raw",
						RAW_DUMP_PATH, info->pipe_id,
					 cim_type, buf.img_info.buf_index, buf.img_info.frame_id);
				dumpToFile(dumpfile, buf.img_addr.addr[0], buf.img_info.size[0]);
			}
			gettimeofday(&time_next, NULL);
			int time_cost = time_cost_ms(&time_now, &time_next);

			vio_gtest_info("pipe(%u) dumpToFile cim dma image format %d cost time %d ms\n", info->pipe_id, cim_type,
				      time_cost);
		}

		ret = hb_cam_free_data(info->pipe_id, cim_type, &buf);
		if (ret < 0) {
			vio_gtest_err("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id,
				      cim_type);
			return NULL;
		}
		vio_gtest_info("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, cim_type);

		info->work_count++;

		if (context->vin_dynamic && info->work_count > 10) {
			usleep((rand() % 50) * 5000);
			if (context->vin_dynamic == 1) {
				ret = hb_cam_set_fps_ctrl(info->pipe_id, 1, 30, 15);
				if (ret != 0) {
					context->error[info->data_type]++;
					vio_gtest_err("set fps ctrl mode 1 fail\n");
				} else {
					vio_gtest_info("set fps ctrl mode 1 success\n");
				}
			}
			if (context->vin_dynamic == 3) {
				ret = hb_cam_set_fps_ctrl(info->pipe_id, 3, 1, 2);
				if (ret != 0) {
					context->error[info->data_type]++;
					vio_gtest_err("set fps ctrl mode 3 fail\n");
				} else {
					vio_gtest_info("set fps ctrl mode 3 success\n");
				}
			}
			usleep(2000 * 1000);
			ret = hb_cam_set_fps_ctrl(info->pipe_id, 0, 0, 0);
			if (ret != 0) {
				context->error[info->data_type]++;
				vio_gtest_err("set fps ctrl mode 0 fail\n");
			} else {
				vio_gtest_info("set fps ctrl mode 0 success\n");
			}

			context->vin_dynamic = 0;
		}
	}
	return NULL;
}

TEST_F(VpmVin, vin_1v_raw_cim0_ddr)
{
	vio_gtest_info("------- Test case VpmVin vin_1v_raw_cim0_ddr -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s\n", cam_cfg_file);

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext));

	sleep(run_time);

	TestContext.work_info.running = 0;

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_2v_raw_cim0_ddr)
{
	vio_gtest_info("------- Test case VpmVin vin_2v_raw_cim0_ddr -----\n");
	int32_t ret;
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	char file_name[100] = { 0 };
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (pipe_mask != 3) {
		vio_gtest_info("pipe mask val is err!\n");
		FAIL();
	}

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 20;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_EMBED_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(RAW_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_multi_raw_cim0_ddr)
{
	vio_gtest_info("------- Test case vin_4v_raw_cim0_ddr -----\n");
	int32_t ret;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	DIR *dir;
	struct dirent *p;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 50;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].loop_cnt = 10;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (ret < 0) {
				vio_gtest_err("pthread_create failed !\n");
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);
	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", RAW_DUMP_PATH);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(RAW_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_1v_yuv_cim0_ddr)
{
	vio_gtest_info("------- Test case vin_1v_yuv_cim0_ddr -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	DIR *dir;
	struct dirent *p;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_YUV_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	sleep(run_time);

	if (access(YUV_DUMP_PATH, 0)) {
		ret = mkdir(YUV_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", YUV_DUMP_PATH);
			FAIL();
		}
	}

	// not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));

	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_YUV_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.yuv", YUV_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1], buf.img_info.size[0],
			 buf.img_info.size[1]);
	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_YUV_DATA, &buf), 0);

	dir = opendir(YUV_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_2v_yuv_cim0_ddr)
{
	vio_gtest_info("------- Test case vin_2v_yuv_cim0_ddr -----\n");
	int32_t ret;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	DIR *dir;
	struct dirent *p;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (pipe_mask != 3) {
		vio_gtest_err("pipe_mask val is err\n");
		FAIL();
	}

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 20;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_YUV_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (ret < 0) {
				vio_gtest_err("pthread_create failed !\n");
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);

	if (access(YUV_DUMP_PATH, 0)) {
		ret = mkdir(YUV_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", YUV_DUMP_PATH);
			FAIL();
		}
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(YUV_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_2v_raw_yuv_cim0_ddr)
{
	vio_gtest_info("------- Test case vin_2v_raw_yuv_cim0_ddr -----\n");
	int32_t ret;
	DIR *dir;
	struct dirent *p;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (pipe_mask != 3) {
		vio_gtest_err("pipe_mask val is err\n");
		FAIL();
	}

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	TestContext[0].run_time = 20;
	TestContext[0].need_dump = 0;
	TestContext[0].need_gdc_process = -1;
	TestContext[0].need_pym_process = 0;
	TestContext[0].work_info.pipe_id = 0;
	TestContext[0].work_info.data_type = HB_VIO_CIM_YUV_DATA;
	TestContext[0].work_info.running = 1;
	TestContext[0].loop_cnt = loop;

	TestContext[1].run_time = 20;
	TestContext[1].need_dump = 0;
	TestContext[1].need_gdc_process = -1;
	TestContext[1].need_pym_process = 0;
	TestContext[1].work_info.pipe_id = 1;
	TestContext[1].work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext[1].work_info.running = 1;
	TestContext[1].loop_cnt = loop;

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}
	if (access(YUV_DUMP_PATH, 0)) {
		ret = mkdir(YUV_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", YUV_DUMP_PATH);
			FAIL();
		}
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(RAW_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	dir = opendir(YUV_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < 2; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_multi_yuv_cim0_ddr)
{
	vio_gtest_info("------- Test case vin_4v_yuv_cim0_ddr -----\n");
	int32_t ret;
	DIR *dir;
	struct dirent *p;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 50;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_YUV_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].loop_cnt = 10;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (ret < 0) {
				vio_gtest_err("pthread_create failed !\n");
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);
	if (access(YUV_DUMP_PATH, 0)) {
		ret = mkdir(YUV_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", YUV_DUMP_PATH);
			return;
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(YUV_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_multi_cim_ddr)
{
	vio_gtest_info("------- Test case vim_multi_cim_ddr -----\n");
	int32_t ret;
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	char file_name[100] = { 0 };
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	uint32_t max_pipe_num = 16;
	struct timeval time_now;
	struct timeval time_next;
	int time_cost;
	int fail = 0;

	gettimeofday(&time_now, NULL);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	gettimeofday(&time_next, NULL);
	time_cost = time_cost_ms(&time_now, &time_next);
	vio_gtest_info("hb_vio_init & hb_cam_init cost time %d ms\n", time_cost);

	for (uint32_t id = 0; id < max_pipe_num; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 20;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

loop_restart:

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}
	if (access(YUV_DUMP_PATH, 0)) {
		ret = mkdir(YUV_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", YUV_DUMP_PATH);
			FAIL();
		}
	}

	for (uint32_t id = 0; id < max_pipe_num; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		gettimeofday(&time_now, NULL);

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		gettimeofday(&time_next, NULL);
		time_cost = time_cost_ms(&time_now, &time_next);
		vio_gtest_info("pipe(%d) hb_vio_start_pipeline & hb_cam_start cost time %d ms\n", id, time_cost);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_ROI_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_EMBED_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (TestContext[id].work_info.data_type == HB_VIO_EMBED_DATA) {
				usleep(50000);
				TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
				pthread_create(&TestContext[id].work_info.thid_second, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < max_pipe_num; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < max_pipe_num; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		TestContext[id].work_info.running = 1;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(RAW_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < max_pipe_num; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		if (TestContext[id].error[TestContext[id].work_info.data_type] != 0)
			fail = 1;
	}

	if (TestContext[0].cam_start_stop > 0 && fail == 0) {
		TestContext[0].cam_start_stop--;
		printf("cam_start_stop(%d)\n", TestContext[0].cam_start_stop);
		goto loop_restart;
	}

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

//coverity[pass_by_value:SUPPRESS]
static int32_t multi_sync_handle(hb_vio_buffer_t buf, int32_t i)
{
	int32_t ret, j, k, err_flag = 0;
	ret = pthread_mutex_lock(&flag_mutex);
	if (ret) {
		vio_gtest_err("Pipe(%d) sync handle get mutex failed.\n", i);
		return ret;
	}
	vio_gtest_err("frame flag = %d, pipe %d\n", frame_flag, i);
	if (1 == ((frame_flag & bit(i)) >> i)) {
		if (done > 0) {
			error++; //已经同步过一次
			vio_gtest_info("error = %d\n", error);
		} else {
			error_drop++;
			vio_gtest_info("error drop = %d\n", error_drop);
		}
		frame_flag = frame_flag & bit(i); //本路为基准
		// get_data_time[i] = (int64_t)(buf.img_info.tv.tv_sec * 1000000 + buf.img_info.tv.tv_usec);
		get_data_time[i] = (int64_t)buf.img_info.time_stamp;
		ret = pthread_mutex_unlock(&flag_mutex);
		if (ret) {
			vio_gtest_err("Pipe(%d) sync handle free mutex failed.\n", i);
			return ret;
		}
		return ret;
	} else {
		frame_flag = frame_flag | bit(i);
		vio_gtest_info("frame flag = %hhu\n", frame_flag);
		// get_data_time[i] = (int64_t)(buf.img_info.tv.tv_sec * 1000000 + buf.img_info.tv.tv_usec);
		get_data_time[i] = (int64_t)buf.img_info.time_stamp;
		vio_gtest_info("pipe %d buf time %lld ns\n", i, get_data_time[i]);
		for (j = 0; j < HB_VIO_PIPELINE_MAX; j++) {
			if((pipe_mask & bit(j)) == 0)
				break;
			if (1 == ((frame_flag & bit(j)) >> j)) {
				if ((get_data_time[j] > (get_data_time[i] - 1000000)) &&
				    (get_data_time[j] < (get_data_time[i] + 1000000))) {
					continue;
				} else {
					err_flag = 1;
					break;
				}
			}
		}
		vio_gtest_err("after compare err flag %dn", err_flag);
		if (err_flag == 0) {
			if (frame_flag == pipe_mask) { //全匹配
				done++;
				frame_flag = 0;
				vio_gtest_err("FULL MATCH,done = %d\n", done);
			} else { //部分匹配
				ret = pthread_mutex_unlock(&flag_mutex);
				if (ret) {
					return ret;
				}
				vio_gtest_err("PART MATCH\n");
				return ret; //下一路
			}
		} else { //不匹配
			if (done > 0) {
				error++;
				vio_gtest_info("error =  %d\n", error);
			} else {
				error_drop++;
				vio_gtest_info("error_drop =  %d\n", error_drop);
			}
			frame_flag = frame_flag & bit(i); //本路为基准
			vio_gtest_info("frame flag = %hhu\n", frame_flag);
		}
	}
	ret = pthread_mutex_unlock(&flag_mutex);
	if (ret) {
		vio_gtest_dbg("Pipe(%d) sync handle free mutex failed.\n", i);
		return ret;
	}
	return ret;
}

void *vapi_cim_data_worker_multi_sync_func(void *arg)
{
	int32_t ret, i;
	hb_vio_buffer_t buf;
	char dumpfile[64];
	int32_t need_dump;
	vpm_test_context *context = (vpm_test_context *)arg;

	work_info_t *info = &context->work_info;
	CAM_DATA_TYPE_E cim_type;
	if (info->data_type == HB_VIO_CIM_RAW_DATA) {
		cim_type = HB_CAM_RAW_DATA;
	} else {
		cim_type = HB_CAM_YUV_DATA;
	}

	vio_gtest_info("vapi_cim_data_worker_func....\n");
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	need_dump = context->need_dump;

	vio_gtest_info("Try to get Pipe(%u) data type %d\n", info->pipe_id, info->data_type);
	while (info->running) {
		ret = hb_cam_get_data(info->pipe_id, cim_type, &buf);
		if (ret < 0) {
			vio_gtest_err("err(%d):pipe(%u)Not hb_cam_get_data data type (%d)\n", ret, info->pipe_id,
				      cim_type);
			return NULL;
		}
		ret = multi_sync_handle(buf, info->pipe_id);
		if (ret < 0) {
			vio_gtest_err("sync handle failed\n");
			return NULL;
		}

		ret = hb_cam_free_data(info->pipe_id, cim_type, &buf);
		if (ret < 0) {
			vio_gtest_err("err:pipe(%u)free cim dma data type(%d) failed.\n", info->pipe_id,
				      info->data_type);
			return NULL;
		}
		vio_gtest_info("Pipe(%u)cim dma free data type %d done.\n", info->pipe_id, info->data_type);
	}
	return NULL;
}

TEST_F(VpmVin, vin_multi_sync_raw_cim0_ddr)
{
	vio_gtest_info("------- Test case VpmVin vin_sync_raw_cim0_ddr -----\n");
	int32_t ret;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};
	ret = pthread_mutex_init(&flag_mutex, NULL);
	if (ret) {
		vio_gtest_err("flag_mutex_init failed\n");
		FAIL();
	}

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 20;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		// if (id == 3){
		// 	usleep(50000);
		// }
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_multi_sync_func,
					     (void *)(&TestContext[id]));
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	sleep(run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	if ((done > 0) && (error == 0)) {
		vio_gtest_err("sync success! error drop = %d, done = %d\n", error_drop, done);
	} else {
		vio_gtest_err("sync failed! error drop = %d, done = %d\n", error_drop, done);
		FAIL();
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

/*Convert a hex string to an integer*/
static int32_t hbn_htoi(char *s)
{
	int32_t i;
	int32_t n = 0;

	if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
		i = 2;
	} else {
		i = 0;
	}
	for (; (s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'); ++i) {
		if (tolower((uint8_t)s[i]) > (int32_t)'9') {
			n = 16 * n + (10 + tolower((uint8_t)s[i]) - (int32_t)'a');
		} else {
			n = 16 * n + (tolower((uint8_t)s[i]) - (int32_t)'0');
		}
	}
	return n;
}

int32_t get_json_param(camera_config_t *cam_cfg, deserial_config_t *des_cfg, txser_config_t *txser_cfg)
{
	vio_gtest_info("------------enter json param-------------!\n"); /* PRQA S ALL */ /* print api */
	char *filebuf;
	FILE *fp;
	int32_t ret;
	struct stat statbuf;
	uint32_t read_size;
	cJSON *root, *port_info, *deserial_info, *poc_info, *txser_info;
	cJSON *node;
	char str[32] = { 0 };

	ret = stat(cam_cfg_file, &statbuf);
	if (ret < 0 ) {
		vio_gtest_err("stat err\n");
		return -1;
	}
	if (0 == statbuf.st_size) {
		vio_gtest_err("cam config file size is zero !!\n"); /* PRQA S ALL */ /* print api */
		return -1;
	}
	fp = fopen(cam_cfg_file, "r"); /* PRQA S ALL */
	if (fp == NULL) {
		vio_gtest_err("open %s fail!!\n", cam_cfg_file); /* PRQA S ALL */ /* print api */
		return -1;
	}
	filebuf = (char *)malloc((uint32_t)(statbuf.st_size + 1)); /*PRQA S ALL */
	if (NULL == filebuf) {
		vio_gtest_err("malloc buff fail !!\n"); /* PRQA S ALL */ /* print api */
		(void)fclose(fp);
		return -1;
	}
	(void)memset((void *)filebuf, 0, (size_t)(statbuf.st_size + 1));
	read_size = (uint32_t)fread((void *)filebuf, (size_t)statbuf.st_size, (size_t)1, fp);
	if (read_size < 1u) {
		vio_gtest_err("read json fail\n"); /* PRQA S ALL */ /* print api */
		free((void *)filebuf); /* PRQA S 5118*/
		filebuf = NULL;
		(void)fclose(fp);
		return -1;
	}
	root = cJSON_Parse((const char *)filebuf); /* PRQA S ALL */
	if (NULL == root) {
		vio_gtest_err("parse json fail\n"); /* PRQA S ALL */ /* print api */
		free((void *)filebuf); /* PRQA S 5118*/
		filebuf = NULL;
		(void)fclose(fp);
		return -1;
	}
	/*sensor param*/
	if (cam_cfg != NULL) {
		port_info = cJSON_GetObjectItem(root, "port_0");

		node = cJSON_GetObjectItem(port_info, "sensor_name");
		if (NULL != node) {
			strcpy(cam_cfg->name, node->valuestring);
			vio_gtest_err("sensor_name = %s\n", cam_cfg->name); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "calib_lname");
		if (NULL != node) {
			strcpy(cam_cfg->calib_lname, node->valuestring);
			vio_gtest_err("calib_lname = %s\n", cam_cfg->calib_lname); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "serial_addr");
		if (NULL != node) {
			int serial_addr = hbn_htoi(node->valuestring);
			cam_cfg->serial_addr = uint32_t(serial_addr);
			vio_gtest_err("serial_addr = 0x%x\n", cam_cfg->serial_addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "sensor_addr");
		if (NULL != node) {
			int sensor_addr = hbn_htoi(node->valuestring);
			cam_cfg->addr = uint32_t(sensor_addr);
			vio_gtest_err("sensor_addr = 0x%x\n", cam_cfg->addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "eeprom_addr");
		if (NULL != node) {
			int eeprom_addr = hbn_htoi(node->valuestring);
			cam_cfg->eeprom_addr = uint32_t(eeprom_addr);
			vio_gtest_err("eeprom_addr = 0x%x\n", cam_cfg->eeprom_addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "sensor_mode");
		if (NULL != node) {
			cam_cfg->sensor_mode = (uint32_t)node->valueint;
			vio_gtest_err("sensor_mode = %d\n", cam_cfg->sensor_mode); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "fps");
		if (NULL != node) {
			cam_cfg->fps = (uint32_t)node->valueint;
			vio_gtest_err("fps = %d\n", cam_cfg->fps); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "width");
		if (NULL != node) {
			cam_cfg->width = (uint32_t)node->valueint;
			vio_gtest_err("width = %d\n", cam_cfg->width); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "height");
		if (NULL != node) {
			cam_cfg->height = (uint32_t)node->valueint;
			vio_gtest_err("height = %d\n", cam_cfg->height); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "extra_mode");
		if (NULL != node) {
			cam_cfg->extra_mode = (uint32_t)node->valueint;
			vio_gtest_err("extra_mode = %d\n", cam_cfg->extra_mode); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(port_info, "config_index");
		if (NULL != node) {
			cam_cfg->config_index = (uint32_t)node->valueint;
			vio_gtest_err("config_index = %d\n", cam_cfg->config_index); /* PRQA S ALL */ /* print api */
		}

		// node = cJSON_GetObjectItem(port_info, "iparam_mode");
		// if (NULL != node) {
		// 	cam_cfg->iparam_mode = (uint32_t)node->valueint;
		// 	vio_gtest_err("iparam_mode = %d\n", cam_cfg->iparam_mode); /* PRQA S ALL */ /* print api */
		// }

		node = cJSON_GetObjectItem(port_info, "end_flag");
		if (NULL != node) {
			cam_cfg->end_flag = (uint32_t)node->valueint;
			vio_gtest_err("end_flag = %d\n", cam_cfg->end_flag); /* PRQA S ALL */ /* print api */
		}
	}

	/*deserial param*/
	if (des_cfg != NULL) {
		deserial_info = cJSON_GetObjectItem(root, "deserial_0");

		node = cJSON_GetObjectItem(deserial_info, "deserial_name");
		if (NULL != node) {
			strcpy(des_cfg->name, node->valuestring);
			vio_gtest_err("deserial_name = %s\n", des_cfg->name); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(deserial_info, "deserial_addr");
		if (NULL != node) {
			int deserial_addr = hbn_htoi(node->valuestring);
			des_cfg->addr = uint32_t(deserial_addr);
			vio_gtest_err("deserial_addr = 0x%x\n", des_cfg->addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(deserial_info, "lane_speed");
		if (NULL != node) {
			des_cfg->lane_speed = (uint32_t)node->valueint;
			vio_gtest_err("lane_speed = 0x%x\n", des_cfg->lane_speed); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(deserial_info, "end_flag");
		if (NULL != node) {
			des_cfg->end_flag = (uint32_t)node->valueint;
			vio_gtest_err("end_flag = %d\n", des_cfg->end_flag); /* PRQA S ALL */ /* print api */
		}

		poc_info = cJSON_GetObjectItem(deserial_info, "deserial_0");

		node = cJSON_GetObjectItem(poc_info, "poc_addr");
		if (NULL != node) {
			int poc_addr = hbn_htoi(node->valuestring);
			des_cfg->poc_cfg->addr = uint32_t(poc_addr);
			vio_gtest_err("poc_addr = 0x%x\n", des_cfg->poc_cfg->addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(poc_info, "poc_map");
		if (NULL != node) {
			int poc_map = hbn_htoi(node->valuestring);
			des_cfg->poc_cfg->poc_map = uint32_t(poc_map);
			vio_gtest_err("poc_map = 0x%x\n", des_cfg->poc_cfg->poc_map); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(poc_info, "power_delay");
		if (NULL != node) {
			des_cfg->poc_cfg->power_delay = (uint32_t)node->valueint;
			vio_gtest_err("power_delay = 0x%x\n", des_cfg->poc_cfg->power_delay);
				/* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(poc_info, "end_flag");
		if (NULL != node) {
			des_cfg->poc_cfg->end_flag = (uint32_t)node->valueint;
			vio_gtest_err("end_flag = %d\n", des_cfg->poc_cfg->end_flag); /* PRQA S ALL */ /* print api */
		}
	}
	/*txser param*/
	if (txser_cfg != NULL) {
		txser_info = cJSON_GetObjectItem(root, "txser_0");

		node = cJSON_GetObjectItem(txser_info, "txser_name");
		if (NULL != node) {
			strcpy(txser_cfg->name, node->valuestring);
			vio_gtest_err("txser_name = %s\n", txser_cfg->name); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(txser_info, "txser_addr");
		if (NULL != node) {
			int txser_addr = hbn_htoi(node->valuestring);
			txser_cfg->addr = uint32_t(txser_addr);
			vio_gtest_err("deserial_addr = 0x%x\n", txser_cfg->addr); /* PRQA S ALL */ /* print api */
		}

		node = cJSON_GetObjectItem(txser_info, "reset_delay");
		if (NULL != node) {
			txser_cfg->reset_delay = (uint32_t)node->valueint;
			vio_gtest_err("reset_delay = %d\n", txser_cfg->reset_delay); /* PRQA S ALL */ /* print api */
		}
		vio_gtest_err("end_flag = %lu\n", CAMERA_CONFIG_END_FLAG);

		node = cJSON_GetObjectItem(txser_info, "end_flag");
		if (NULL != node) {
			txser_cfg->end_flag = (uint32_t)node->valueint;
			vio_gtest_err("end_flag = %d\n", txser_cfg->end_flag); /* PRQA S ALL */ /* print api */
		}
	}
	free((void *)filebuf);
	(void)fclose(fp);
	return ret;
}

TEST_F(VpmVin, test_hbn_camera_create)
{
	vio_gtest_info("------- Test case VpmVin hbn_camera_create -----\n");
	int32_t ret;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t tcam = 0;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free((camera_config_t *)cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, NULL, NULL), 0);

	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &tcam), 0);
	EXPECT_EQ(hbn_camera_destroy(tcam), 0);
	free((camera_config_t *)cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_destroy)
{
	vio_gtest_info("------- Test case VpmVin hbn_camera_create -----\n");
	int32_t ret;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t tcam = 0;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free((camera_config_t *)cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, NULL, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &tcam), 0);

	EXPECT_EQ(hbn_camera_destroy(tcam), 0);
	free((camera_config_t *)cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_destroy_after_attach_vin)
{
	vio_gtest_info("------- Test case hbn_camera_destroy_after_attach_vin -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	mipi_config_t *mipi_cfg;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	mipi_cfg = (mipi_config_t *)malloc(sizeof(mipi_config_t));
	if (mipi_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(mipi_cfg);
		FAIL();
	}

	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		free((mipi_config_t *)mipi_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	memset(mipi_cfg, 0, sizeof(mipi_config_t));
	cam_cfg->mipi_cfg = mipi_cfg;

	EXPECT_EQ(get_json_param(cam_cfg, NULL, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	cam_cfg->mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;
	vio_gtest_info("end_flag = %d\n", cam_cfg->mipi_cfg->end_flag); /* PRQA S ALL */ /* print api */

	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free((camera_config_t *)cam_cfg);
		free((mipi_config_t *)mipi_cfg);
		FAIL();
	}
	vio_gtest_info("end_flag = %d\n", cam_cfg->end_flag);

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free((camera_config_t *)cam_cfg);
		free((mipi_config_t *)mipi_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free((camera_config_t *)cam_cfg);
		free((mipi_config_t *)mipi_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_attach_to_vin(cam_fd, vin_fd), 0);

	EXPECT_EQ(hbn_camera_destroy(cam_fd), 0);
	free((camera_config_t *)cam_cfg);
	free((mipi_config_t *)mipi_cfg);
}

TEST_F(VpmVin, test_hbn_camera_attach_to_deserial)
{
	vio_gtest_info("------- Test case hbn_camera_attach_to_deserial -----\n");

	int32_t ret;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free((camera_config_t *)cam_cfg);
		free((deserial_config_t *)des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	/* create all handles */
	EXPECT_EQ(hbn_camera_attach_to_deserial(cam_fd, des_fd, link), 0);
	free((camera_config_t *)cam_cfg);
	free((deserial_config_t *)des_cfg);
}

TEST_F(VpmVin, test_hbn_camera_attach_to_vin)
{
	vio_gtest_info("------- Test case hbn_camera_attach_to_vin -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	mipi_config_t *mipi_cfg;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	mipi_cfg = (mipi_config_t *)malloc(sizeof(mipi_config_t));
	if (mipi_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(mipi_cfg);
		FAIL();
	}
	memset(mipi_cfg, 0, sizeof(mipi_config_t));
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	cam_cfg->mipi_cfg = mipi_cfg;

	EXPECT_EQ(get_json_param(cam_cfg, NULL, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	cam_cfg->mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;
	vio_gtest_err("end_flag = %d\n", cam_cfg->mipi_cfg->end_flag); /* PRQA S ALL */ /* print api */

	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_attach_to_vin(cam_fd, vin_fd), 0);
	free(mipi_cfg);
	free(cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_detach_from_vin)
{
	vio_gtest_info("------- Test case hbn_camera_detach_from_vin -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	mipi_config_t *mipi_cfg;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	mipi_cfg = (mipi_config_t *)malloc(sizeof(mipi_config_t));
	if (mipi_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(mipi_cfg);
		FAIL();
	}
	memset(mipi_cfg, 0, sizeof(mipi_config_t));
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	cam_cfg->mipi_cfg = mipi_cfg;

	EXPECT_EQ(get_json_param(cam_cfg, NULL, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	cam_cfg->mipi_cfg->end_flag = MIPI_CONFIG_END_FLAG;
	vio_gtest_err("end_flag = %d\n", cam_cfg->mipi_cfg->end_flag); /* PRQA S ALL */ /* print api */

	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free(mipi_cfg);
		free(cam_cfg);
		FAIL();
	}

	EXPECT_EQ(hbn_camera_attach_to_vin(cam_fd, vin_fd), 0);

	EXPECT_EQ(hbn_camera_detach_from_vin(cam_fd), 0);
	free(mipi_cfg);
	free(cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_detach_from_deserial)
{
	vio_gtest_info("------- Test case hbn_camera_detach_from_deserial -----\n");

	int32_t ret;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(des_cfg);
		free(cam_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	EXPECT_EQ(hbn_camera_detach_from_deserial(cam_fd), 0);
	free(des_cfg);
	free(cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_destroy_after_attach_des)
{
	vio_gtest_info("------- Test case hbn_camera_detach_from_deserial -----\n");

	int32_t ret;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(des_cfg);
		free(cam_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	EXPECT_EQ(hbn_camera_detach_from_deserial(cam_fd), 0);

	EXPECT_EQ(hbn_camera_destroy(cam_fd), 0);
	free(des_cfg);
	free(cam_cfg);
}

TEST_F(VpmVin, test_hbn_camera_stop)
{
	vio_gtest_info("------- Test case hbn_camera_stop -----\n");
	int32_t ret;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ASSERT_EQ(hbn_camera_stop(cam_fd), 0);

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_start)
{
	vio_gtest_info("------- Test case hbn_camera_start -----\n");
	int32_t ret;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ASSERT_EQ(hbn_camera_stop(cam_fd), 0);

	ASSERT_EQ(hbn_camera_start(cam_fd), 0);

	sleep(5);

	ASSERT_EQ(hbn_camera_stop(cam_fd), 0);
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_reset)
{
	vio_gtest_info("------- Test case hbn_camera_reset -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V2;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ret = hbn_camera_reset(cam_fd);
	if (ret < 0) {
		vio_gtest_err("vin hbn_camera_reset failed!\n");
		FAIL();
	}

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_update_ae_info)
{
	vio_gtest_info("------- Test case hbn_camera_updata_ae_info -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	camera_ae_info_t ae_info = { 0 };
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V2;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ae_info = { .line = 0, .again = 0x0066, .dgain = 0x0006 };

	ret = hbn_camera_update_ae_info(cam_fd, &ae_info);
	if (ret < 0) {
		vio_gtest_err("vin hbn_camera_update_ae_info failed!\n");
		FAIL();
	}

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_parse_emb)
{
	vio_gtest_info("------- Test case hbn_camera_parse_emb -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	camera_handle_t cam_fd;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	cam_parameter_t info;
	struct cam_statinfo stat_info;
	struct embed_data_info_s emb_info;
	char emb_raw[600] = {
		0x4c, 0x02, 0x10, 0x00, 0xa6, 0xfe, 0xc0, 0xb9, 0x23, 0x06, 0x01, 0x11, 0x08, 0x30, 0x62, 0x10, 0x17,
		0x16, 0x69, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xec, 0x04, 0x00, 0xec,
		0x04, 0x00, 0x06, 0x0f, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x15, 0x07, 0x0f, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x10, 0x00, 0xff, 0xff, 0x04, 0x00, 0xff, 0xff, 0xa0, 0x0a, 0xf0, 0x00, 0xa0,
		0x00, 0x00, 0x00, 0xe5, 0x0c, 0x1c, 0x07, 0x59, 0x04, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xec, 0x04,
		0x00, 0xec, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xcc, 0xfa, 0x94, 0x03, 0x00, 0x00, 0x00,
		0x00, 0xf9, 0x00, 0x0a, 0x00, 0x0b, 0x01, 0x2a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x04, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x40, 0x00, 0xd0, 0x07, 0x00, 0x00, 0x10, 0x05, 0x00, 0x00, 0x00, 0x00, 0x80, 0x07, 0x00,
		0x06, 0x80, 0x07, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x37, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
		0xca, 0x08, 0x00, 0x00, 0x78, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11,
		0x00, 0x00, 0x00, 0x21, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00,
		0x27, 0x30, 0x10, 0x00, 0x00, 0x00, 0xe4, 0x00, 0x00, 0x00, 0x22, 0x02, 0x00, 0x01, 0x00, 0x01, 0x0f,
		0x02, 0x01, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x10, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xcb, 0xff, 0xe5, 0xff,
		0xf2, 0xff, 0xe6, 0xff, 0xd9, 0xff, 0xd8, 0xff, 0xe0, 0xff, 0xe0, 0xff, 0x57, 0xfd, 0x64, 0xfd, 0x58,
		0xfd, 0x51, 0xfd, 0xd1, 0xff, 0xd6, 0xff, 0xce, 0xff, 0xca, 0xff, 0x4a, 0x01, 0x49, 0x01, 0x49, 0x01,
		0x51, 0x01, 0x29, 0x00, 0x2a, 0x00, 0x23, 0x00, 0x23, 0x00, 0xad, 0x02, 0xa0, 0x02, 0xac, 0x02, 0xb4,
		0x02, 0x58, 0x00, 0x52, 0x00, 0x56, 0x00, 0x5c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0xc1, 0x72, 0x03, 0xf6, 0x71, 0x03, 0x59, 0x71, 0x03, 0x5e, 0x73, 0x03, 0xda, 0x9c, 0x01, 0x51, 0xa2,
		0x01, 0x86, 0xa2, 0x01, 0x67, 0x9f, 0x01, 0x1e, 0x69, 0x19, 0x00, 0x00, 0x00, 0x00, 0x00, 0xdd, 0xa3,
		0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5f, 0xc7, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6e, 0xb3, 0x16,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x38, 0x53, 0x38, 0x49, 0x38, 0x6a, 0x38, 0xfd, 0x1e, 0x66, 0x1f,
		0x6a, 0x1f, 0x2e, 0x1f, 0xa6, 0x44, 0x1f, 0xe9, 0x16, 0x1d, 0x9b, 0x42, 0x1d, 0x0e, 0xef, 0x1b, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x3d, 0x00, 0x0f, 0x07, 0x07, 0x03, 0x3b, 0x2c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x9d, 0x84, 0xed, 0x38
	};
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ret = hbn_camera_parse_emb(cam_fd, emb_raw, &emb_info);
	if (ret < 0) {
		vio_gtest_err("hb_cam_parse_embed_data failed \n");
		FAIL();
	}
	vio_gtest_info("=========height: %d, width: %d, exposure: %d=========\n", emb_info.height, emb_info.width,
		       emb_info.exposure);

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_read_register)
{
	vio_gtest_info("------- Test case hbn_camera_read_register -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX] = {0};

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t vnode_fd;

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}
	vio_gtest_info("hbn_vflow_get_vnode_hanle end\n");

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	ret = hbn_camera_read_register(cam_fd, CAMERA_SENSOR_REG, 0x3366);
	if (ret < 0) {
		vio_gtest_err("vin hbn_camera_read_register failed!\n");
		FAIL();
	}

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_change_fps)
{
	vio_gtest_info("------- Test case hbn_camera_change_fps -----\n");
	int32_t ret;
	uint32_t pipe_id = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s\n", cam_cfg_file);

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	sleep(run_time);

	ret = hb_cam_dynamic_switch_fps(0, 12);
	if (ret < 0) {
		vio_gtest_err("change fps fail\n");
		FAIL();
	}

	ret = pthread_create(&TestContext.work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext));

	sleep(run_time);

	TestContext.work_info.running = 0;

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, test_hbn_camera_init_cfg)
{
	vio_gtest_info("------- Test case hbn_camera_start -----\n");
	int32_t ret;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}
}

TEST_F(VpmVin, test_hbn_camera_get_handle)
{
	vio_gtest_info("------- Test case hbn_camera_get_handle -----\n");
	int32_t ret;
	camera_handle_t cam_fd = 0;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}
}

TEST_F(VpmVin, test_hbn_camera_get_status)
{
	vio_gtest_info("------- Test case hbn_camera_get_status -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	camera_staus_t l_status;
	cam_parameter_t l_cam_param = { 0 };
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX] = {0};

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t vnode_fd;

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ret = hbn_camera_get_status(cam_fd, &l_status);
	if (ret < 0) {
		vio_gtest_err("vin hbn_camera_get_status failed!\n");
		FAIL();
	}
	vio_gtest_info("diag_enable: %d, inited: %d, link_status: %d,recov_enable: %d, recoving: %d, started: %d",
		       l_status.diag_enable, l_status.inited, l_status.link_status, l_status.recov_enable,
		       l_status.recoving, l_status.started);

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_get_version)
{
	vio_gtest_info("------- Test case hbn_camera_get_version -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	char name[128], version[128];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX] = {0};

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t vnode_fd;

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ret = hbn_camera_get_version(cam_fd, CAMERA_CAM_VERSION, name, version);
	if (ret < 0) {
		vio_gtest_err("vin hbn_camera_get_version failed!\n");
		FAIL();
	}
	vio_gtest_info("name: %s, version: %s", name, version);

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_hbn_camera_get_sns_info)
{
	vio_gtest_info("------- Test case hbn_camera_get_sns_info -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	cam_parameter_t l_cam_param = { 0 };
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX] = {0};

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = {0};
	int32_t vnode_fd;

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		FAIL();
	}
	if (cam_cfg_file) {
		ASSERT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_start failed!\n");
		FAIL();
	}

	cam_fd = hbn_camera_get_handle(0, 0);
	if (cam_fd < 0) {
		vio_gtest_err("vin hbn_camera_get_handle failed!\n");
		FAIL();
	}

	ASSERT_EQ(hbn_camera_get_sns_info(cam_fd, CAMERA_SENSOR_PARAM, &l_cam_param), 0);
	vio_gtest_info("====width: %d, height: %d, fps: %f==== %s", l_cam_param.sns_param.width,
		       l_cam_param.sns_param.height, l_cam_param.sns_param.fps, __func__);

	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_err("vin hbn_vflow_stop failed!\n");
		FAIL();
	}

	hbn_vflow_destroy(vflow_fd[0]);
}

TEST_F(VpmVin, test_only_hbn_camera_get_sns_info)
{
	vio_gtest_info("------- Test case hbn_camera_get_sns_info -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	camera_handle_t cam_fd;
	cam_parameter_t l_cam_param = { 0 };
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX] = {0};

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	ASSERT_EQ(hbn_camera_get_sns_info(0, CAMERA_SENSOR_PARAM, &l_cam_param), 0);
	vio_gtest_info("====width: %d, height: %d, fps: %f==== %s", l_cam_param.sns_param.width,
		       l_cam_param.sns_param.height, l_cam_param.sns_param.fps, __func__);
}

TEST_F(VpmVin, test_hbn_deserial_create)
{
	vio_gtest_info("------- Test case VpmVin hbn_deserial_create -----\n");

	int32_t ret;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;

	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(NULL, des_cfg, NULL), 0);
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);
	free(des_cfg);
}

TEST_F(VpmVin, test_hbn_deserial_destroy)
{
	vio_gtest_info("------- Test case VpmVin hbn_deserial_destroy -----\n");

	int32_t ret;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;

	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(NULL, des_cfg, NULL), 0);
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	EXPECT_EQ(hbn_deserial_destroy(des_fd), 0);
	free(des_cfg);
}

TEST_F(VpmVin, test_hbn_deserial_destroy_after_attach_vin)
{
	vio_gtest_info("------- Test case hbn_camera_attach_to_deserial -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0){
		vio_gtest_err("get vflow vin fd error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	EXPECT_EQ(hbn_camera_attach_to_deserial(cam_fd, des_fd, link), 0);

	/* create all handles */
	EXPECT_EQ(hbn_deserial_attach_to_vin(des_fd, link, vin_fd), 0);

	EXPECT_EQ(hbn_deserial_destroy(des_fd), 0);
	free(cam_cfg);
	free(des_cfg);
}

TEST_F(VpmVin, test_hbn_deserial_attach_to_vin)
{
	vio_gtest_info("------- Test case hbn_camera_attach_to_deserial -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	EXPECT_EQ(hbn_camera_attach_to_deserial(cam_fd, des_fd, link), 0);

	/* create all handles */
	EXPECT_EQ(hbn_deserial_attach_to_vin(des_fd, link, vin_fd), 0);
	free(cam_cfg);
	free(des_cfg);
}

TEST_F(VpmVin, test_hbn_deserial_detach_from_vin)
{
	vio_gtest_info("------- Test case hbn_deserial_detach_from_vin -----\n");

	int32_t ret;
	int32_t vflow_id = 0;
	camera_config_t *cam_cfg = NULL;
	camera_handle_t cam_fd = 0;
	deserial_config_t *des_cfg = NULL;
	deserial_handle_t des_fd = 0;
	camera_des_link_t link = CAMERA_DES_LINKA;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	cam_cfg = (camera_config_t *)malloc(sizeof(camera_config_t));
	if (cam_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		FAIL();
	}
	memset(cam_cfg, 0, sizeof(camera_config_t));
	/* config struct malloc */
	des_cfg = (deserial_config_t *)malloc(sizeof(deserial_config_t));
	if (des_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	memset(des_cfg, 0, sizeof(deserial_config_t));
	EXPECT_EQ(get_json_param(cam_cfg, des_cfg, NULL), 0);
	des_cfg->end_flag = DESERIAL_CONFIG_END_FLAG;
	cam_cfg->end_flag = CAMERA_CONFIG_END_FLAG;
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_camera_create(cam_cfg, &cam_fd), 0);

	EXPECT_EQ(hbn_deserial_create(des_cfg, &des_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[vflow_id] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[vflow_id], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free(cam_cfg);
		free(des_cfg);
		FAIL();
	}

	EXPECT_EQ(hbn_camera_attach_to_deserial(cam_fd, des_fd, link), 0);

	/* create all handles */
	EXPECT_EQ(hbn_deserial_attach_to_vin(des_fd, link, vin_fd), 0);

	/* create all handles */
	EXPECT_EQ(hbn_deserial_detach_from_vin(des_fd, link), 0);
	free(cam_cfg);
	free(des_cfg);
}

TEST_F(VpmVin, test_hbn_txser_create)
{
	vio_gtest_info("------- Test case VpmVin hbn_deserial_create -----\n");

	int32_t ret;
	txser_config_t *txser_cfg = NULL;
	txser_handle_t txser_fd = 0;

	/* config struct malloc */
	txser_cfg = (txser_config_t *)malloc(sizeof(txser_config_t));
	if (txser_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(txser_cfg);
		FAIL();
	}
	memset(txser_cfg, 0, sizeof(txser_config_t));
	EXPECT_EQ(get_json_param(NULL, NULL, txser_cfg), 0);
	txser_cfg->end_flag = TXSER_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_txser_create(txser_cfg, &txser_fd), 0);
	free(txser_cfg);
}

TEST_F(VpmVin, test_hbn_txser_destroy)
{
	vio_gtest_info("------- Test case VpmVin hbn_txser_destroy -----\n");

	int32_t ret;
	txser_config_t *txser_cfg = NULL;
	txser_handle_t txser_fd = 0;

	/* config struct malloc */
	txser_cfg = (txser_config_t *)malloc(sizeof(txser_config_t));
	if (txser_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(txser_cfg);
		FAIL();
	}
	memset(txser_cfg, 0, sizeof(txser_config_t));
	EXPECT_EQ(get_json_param(NULL, NULL, txser_cfg), 0);
	txser_cfg->end_flag = TXSER_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_txser_create(txser_cfg, &txser_fd), 0);

	EXPECT_EQ(hbn_txser_destroy(txser_fd), 0);
	free(txser_cfg);
}

TEST_F(VpmVin, test_hbn_txser_destroy_after_attach_vin)
{
	vio_gtest_info("------- Test case VpmVin hbn_txser_destroy_after_attach_vin -----\n");

	int32_t ret;
	txser_config_t *txser_cfg = NULL;
	txser_handle_t txser_fd = 0;
	int32_t bypass_from = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	txser_cfg = (txser_config_t *)malloc(sizeof(txser_config_t));
	if (txser_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(txser_cfg);
		FAIL();
	}
	memset(txser_cfg, 0, sizeof(txser_config_t));
	EXPECT_EQ(get_json_param(NULL, NULL, txser_cfg), 0);
	txser_cfg->end_flag = TXSER_CONFIG_END_FLAG;

	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(txser_cfg);
		FAIL();
	}

	/* create all handles */
	EXPECT_EQ(hbn_txser_create(txser_cfg, &txser_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	if ((ret < 0) || (vflow_fds[bypass_from] == 0UL)) {
		vio_gtest_err("get vflow fd error %d\n", ret);
		free(txser_cfg);
		FAIL();
	}
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[bypass_from], HB_VIN, 0);
	if (vin_fd <= 0) {
		vio_gtest_err("get vflow vin fd error\n");
		free(txser_cfg);
		FAIL();
	}

	EXPECT_EQ(hbn_txser_attach_to_vin(txser_fd, CAMERA_TXS_CSIA, vin_fd), 0);

	EXPECT_EQ(hbn_txser_destroy(txser_fd), 0);
	free(txser_cfg);
}

TEST_F(VpmVin, test_hbn_txser_detach_from_vin)
{
	vio_gtest_info("------- Test case VpmVin hbn_txser_detach_from_vin -----\n");

	int32_t ret;
	txser_config_t *txser_cfg = NULL;
	txser_handle_t txser_fd = 0;
	int32_t bypass_from = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	txser_cfg = (txser_config_t *)malloc(sizeof(txser_config_t));
	if (txser_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(txser_cfg);
		FAIL();
	}
	memset(txser_cfg, 0, sizeof(txser_config_t));
	EXPECT_EQ(get_json_param(NULL, NULL, txser_cfg), 0);
	txser_cfg->end_flag = TXSER_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_txser_create(txser_cfg, &txser_fd), 0);

	EXPECT_EQ(hbn_txser_detach_from_vin(txser_fd, CAMERA_TXS_CSIA), 0);
	free(txser_cfg);
}

TEST_F(VpmVin, test_hbn_txser_attach_to_vin)
{
	vio_gtest_info("------- Test case VpmVin hbn_txser_attach_to_vin -----\n");

	int32_t ret;
	txser_config_t *txser_cfg = NULL;
	txser_handle_t txser_fd = 0;
	int32_t bypass_from = 0;
	hbn_vflow_handle_t vflow_fds[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_handle_t vin_fd = 0UL;

	/* config struct malloc */
	txser_cfg = (txser_config_t *)malloc(sizeof(txser_config_t));
	if (txser_cfg == NULL) {
		vio_gtest_err("malloc config struct error\n");
		free(txser_cfg);
		FAIL();
	}
	memset(txser_cfg, 0, sizeof(txser_config_t));
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fds), 0);
	if (vflow_fds[0] < 0) {
		vio_gtest_err("vin hbn_vflow_get_vnode_hanle failed!\n");
		free(txser_cfg);
		return;
	}

	EXPECT_EQ(get_json_param(NULL, NULL, txser_cfg), 0);
	txser_cfg->end_flag = TXSER_CONFIG_END_FLAG;
	/* create all handles */
	EXPECT_EQ(hbn_txser_create(txser_cfg, &txser_fd), 0);

	ret = hbn_vflow_get_fd(vflow_fds);
	// if ((ret < 0) || (vflow_fds[bypass_from] == 0UL)) {
	// 	vio_gtest_err("get vflow fd error %d\n", ret);
	// 	free(txser_cfg);
	// 	FAIL();
	// }
	vin_fd = hbn_vflow_get_vnode_handle(vflow_fds[bypass_from], HB_VIN, 0);
	// if (vin_fd <= 0) {
	// 	vio_gtest_err("get vflow vin fd error\n");
	// 	free(txser_cfg);
	// 	FAIL();
	// }

	hbn_txser_attach_to_vin(txser_fd, CAMERA_TXS_CSIA, vin_fd);
	free(txser_cfg);
}

TEST_F(VpmVin, camera_hot_plug)
{
	vio_gtest_info("------- Test case VpmVin camera_hot_plug -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, cam_des_poc_diag)
{
	vio_gtest_info("------- Test case VpmVin camera_hot_plug -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);


	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	// cam_diag_inject_start();

	// sleep(run_time);

	// cam_diag_inject_stop();

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, camera_isx031)
{
	vio_gtest_info("------- Test case VpmVin camera_isx031 -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);


	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_YUV_DATA, &buf), 0);
	dir = opendir(YUV_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, camera_ov2311)
{
	vio_gtest_info("------- Test case VpmVin camera_ov2311 -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);


	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, camera_rador)
{
	vio_gtest_info("------- Test case VpmVin camera_rador -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);


	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, linear_ae_control)
{
	vio_gtest_info("------- Test case VpmVin linear_ae_control -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);


	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);


	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}

    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vcon_change_df_attr)
{
	vio_gtest_info("------- Test case VpmVin vcon_change_df_attr -----\n");
	int32_t ret;
    uint32_t pipe_id = 0;
	hb_vio_buffer_t buf;
	uint32_t port_index = 0;
	char file_name[100] = { 0 };
	DIR *dir;
	struct dirent *p;
	int32_t buffer_num = 0;
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_CIM_RAW_DATA;
	TestContext.work_info.running = 1;
	context_info_check(&TestContext);

	if (cam_cfg_file != NULL)
		vio_gtest_info("Test case VinCase cam_cfg_file =%s", cam_cfg_file);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_start(pipe_id), 0);

	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", RAW_DUMP_PATH);
			FAIL();
		}
	}
    // not set_module_control
	memset(&buf, 0, sizeof(hb_vio_buffer_t));
	ASSERT_EQ(hb_cam_get_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	vio_gtest_info("addr = 0x%p size = %d\n", buf.img_addr.addr[0], buf.img_info.size[0]);
	sprintf(file_name, "%s/bufferindex%d_id%d.raw",
			RAW_DUMP_PATH, buf.img_info.buf_index, buf.img_info.frame_id);
	dumpToFile(file_name, buf.img_addr.addr[0], buf.img_info.size[0]);

	ASSERT_EQ(hb_cam_free_data(port_index, HB_CAM_RAW_DATA, &buf), 0);
	dir = opendir(RAW_DUMP_PATH);
	while((p = readdir(dir)) != NULL){
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	sleep(run_time);

	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_stop(pipe_id), 0);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	if (cam_cfg_file != NULL)
		ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmVin, vin_multi_raw_diag)
{
	vio_gtest_info("------- Test case vin_4v_raw_cim0_ddr -----\n");
	int32_t ret;
	int32_t buffer_num = 0;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 50;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].loop_cnt = 10;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		// if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		//     TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
		// 	ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
		// 			     (void *)(&TestContext[id]));
		// 	if (ret < 0) {
		// 		vio_gtest_err("pthread_create failed !\n");
		// 	}
		// 	vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		// }
	}

	//cam_diag_inject_start();

	//sleep(run_time);

	//cam_diag_inject_stop();

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		hb_cam_stop(id);
		hb_vio_stop_pipeline(id);
	}

	hb_cam_deinit(cam_index);
	hb_vio_deinit();
}

TEST_F(VpmVin, vin_multi_process_cim0_ddr_yuv_raw)
{
	vio_gtest_info("------- Test case vin_4v_raw_cim0_ddr -----\n");
	int32_t ret;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	DIR *dir;
	struct dirent *p;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].loop_cnt = 10;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);

		if (cam_cfg_file != NULL)
			ASSERT_EQ(hb_cam_start(id), 0);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (ret < 0) {
				vio_gtest_err("pthread_create failed !\n");
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}


	sleep(run_time);
	if (access(RAW_DUMP_PATH, 0)) {
		ret = mkdir(RAW_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for yuv dump failed !\n", RAW_DUMP_PATH);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	dir = opendir(RAW_DUMP_PATH);
	while ((p = readdir(dir)) != NULL) {
		sprintf(file_name, "%s\n", p->d_name);
		buffer_num++;
	}
	closedir(dir);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_cam_stop(id), 0);
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}


TEST_F(VpmVin, vin_multi_process_cim0_ddr_yuv_raw_deserial_config_test)
{
	vio_gtest_info("------- Test case deserial config -----\n");
	int32_t ret;
	char file_name[100] = { 0 };
	int32_t buffer_num = 0;
	DIR *dir;
	struct dirent *p;
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	if (cam_cfg_file == NULL) {
		vio_gtest_err("cam_cfg_file is null\n");
		FAIL();
	}
	hb_vio_init(vio_cfg_file);
	hb_cam_init(cam_index, cam_cfg_file);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = -1;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_CIM_RAW_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].loop_cnt = 10;
		context_info_check(&TestContext[id]);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		hb_vio_start_pipeline(id);

		if (cam_cfg_file != NULL)
			hb_cam_start(id);

		if (TestContext[id].work_info.data_type == HB_VIO_CIM_RAW_DATA ||
		    TestContext[id].work_info.data_type == HB_VIO_CIM_YUV_DATA) {
			ret = pthread_create(&TestContext[id].work_info.thid, NULL, vapi_cim_data_worker_func,
					     (void *)(&TestContext[id]));
			if (ret < 0) {
				vio_gtest_err("pthread_create failed !\n");
			}
			vio_gtest_dbg("pipe(%d)Test work thread%lu---running.\n", id, TestContext[id].work_info.thid);
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		hb_cam_stop(id);
		hb_vio_stop_pipeline(id);
	}

	hb_cam_deinit(cam_index);
	hb_vio_deinit();
}
