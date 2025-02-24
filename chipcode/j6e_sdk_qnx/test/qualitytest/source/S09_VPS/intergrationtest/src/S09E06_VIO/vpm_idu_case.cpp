#include <unistd.h>
#include <cstdint>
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
#include "stitch_process.h"
#include "hb_videostitch_interface.h"
#include "sth_vnode.h"
#include "hb_camera_interface.h"
#include "hbn_idu_vnode.h"

#define vio_test_pr_fmt(fmt) "[VIO TEST IDU TC]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmIduTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmIduTest case" << std::endl;
		pthread_mutex_init(&idu_lock, NULL);
		// dp_worker_init();
		m_pipeid = 0;
		// #ifdef ENABLE_HBPLAYER
		// 		vpm_idu_event = hb_tool_start_transfer(0);
		// 		hb_tool_event_setcb(vpm_idu_event, NULL, NULL, NULL, NULL, NULL);
		// #endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmIduTest case" << std::endl;
		pthread_mutex_destroy(&idu_lock);
		// dp_worker_deinit();
		// #ifdef ENABLE_HBPLAYER
		// 		hb_tool_stop_transfer(vpm_idu_event);
		// #endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t idu_lock;
};

TEST_F(VpmIduTest, vpf_gdc_sth_idu_mipitx_test)
{
	vio_gtest_info("------- Test case VpmIduTest vpf_gdc_sth_idu_mipitx_test test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t vnode_fd, idu_vnode_fd;
	int32_t sth_fd;
	int32_t i, j, cnt = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	struct timeval time_now;
	vpf_ext_ctrl_t ext_ctrl;
	uint64_t rel_seq = 1;

	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hb_mem_common_buf_t config_bin[HBN_VFLOW_PIPELINE_MAX];
	gdc_settings_t gdc_setting;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	bool abnormal = false;
	uint32_t rand_val = 0;
	srand((unsigned)time(NULL));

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
	//初始化GDC
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			gdc_cfg_bin_gen(TestContext[i].gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
			alloc_com_buffer(&config_bin[i], config_size, 1);
			memcpy(config_bin[i].virt_addr, cfg_buf, config_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)config_bin[i].virt_addr, config_size);
			for (j = 0; j < 16; j++) {
				vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
				if (vnode_fd > 0)
					break;
			}
			// hbn_vflow_start(vflow_fd[i]);
			hbn_vnode_get_attr(vnode_fd, &gdc_setting);
			gdc_setting.gdc_config.config_addr = config_bin[i].phys_addr;
			gdc_setting.gdc_config.config_size = config_bin[i].size;
			gdc_setting.binary_ion_id = config_bin[i].share_id;
			gdc_setting.binary_offset = config_bin[i].offset;
			hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);
		}
	}
	//准备gdc buf
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_info("-------%d %d %d-----\n", i, gdc_setting.gdc_config.input_stride,
			       gdc_setting.gdc_config.input_height);
		alloc_graphic_buffer(&src_img[i], gdc_setting.gdc_config.input_stride,
				     gdc_setting.gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
		read_yuv420_file(TestContext[0].gdc_src_pic, (char *)(src_img[i].buffer.virt_addr[0]),
				 (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]);

		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], src_img[i].buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1], src_img[i].buffer.size[1]);
	}

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		hbn_vflow_start(vflow_fd[i]);
	}
	vio_gtest_info("-------loop %d -----\n", TestContext[0].loop_cnt);
	for (cnt = 0; cnt < TestContext[0].loop_cnt; cnt++) {
		// while (TestContext[0].work_info.running) {
		gettimeofday(&time_now, NULL);
		for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
			if (vflow_fd[i] != 0) {
				src_img[i].info.timestamps = cnt * 33000;
				src_img[i].info.bufferindex = cnt % 8;
				src_img[i].info.frame_id = cnt;
				src_img[i].info.tv.tv_sec = time_now.tv_sec;
				src_img[i].info.tv.tv_usec = time_now.tv_usec;
				for (j = 0; j < 16; j++) {
					vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_GDC, j);
					if (vnode_fd > 0)
						break;
				}
				if (i == 0) {
					idu_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_IDU, 0);
					if (idu_vnode_fd > 0) {
						ext_ctrl.id = DISPLAY_EXT_GET_WAIT_VSYNC;
						ext_ctrl.arg = (void *)&rel_seq;
						ASSERT_EQ(hbn_vnode_get_ctrl(idu_vnode_fd, &ext_ctrl), 0);
					} else {
						ASSERT_EQ(-1, 0);
					}
				}

				ASSERT_EQ(hbn_vnode_sendframe(vnode_fd, 0, &src_img[i]), 0);
			}
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_stop(vflow_fd[i]);
		}
	}
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_destroy(vflow_fd[i]);
			hb_mem_free_buf(config_bin[i].fd);
		}
	}
	vpm_hb_mem_deinit();
}

#if 0
TEST_F(VpmIduTest, vpf_pym_idu_mipitx_test)
{
	vio_gtest_info("------- Test case VpmIduTest vpf_pym_idu_mipitx_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i, loop;
	uint32_t port_index = 0;
	uint32_t camera_index = 0;
	int32_t pym_fd, idu_vnode_fd;
	hbn_vnode_image_t src_img[VNODE_ID_NUM][HBN_MAX_VNODE_CONFIG] = { 0 };
	pym_cfg_t pym_cfg[HBN_MAX_VNODE_CONFIG];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];
	vpf_ext_ctrl_t ext_ctrl;
	uint64_t rel_seq = 1;

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].loop_cnt = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	memset(vflow_fd, 0, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);

	if (cam_cfg_file)
		EXPECT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
			if (pym_fd > 0) {
				ret = hbn_vnode_get_attr(pym_fd, &pym_cfg[i]);
				if (ret < 0)
					ASSERT_EQ(-1, 0);
				if (pym_cfg[i].pym_mode == 0 && (vnode_get_mode(pym_fd) & 1 << BIND_M2M_INPUT) == 0) {
					ret = alloc_graphic_buffer(&src_img[VNODE_ID_PYM0][i],
								   pym_cfg[i].chn_ctrl.src_in_stride_y,
								   pym_cfg[i].chn_ctrl.src_in_height, 1,
								   MEM_PIX_FMT_NV12);
					if (ret < 0) {
						vio_gtest_info("PYM alloc buffer failed;");
						ASSERT_EQ(-1, 0);
					}
					ret = read_yuv420_file(TestContext[i].pym_src_pic,
							       (char *)(src_img[VNODE_ID_PYM0][i].buffer.virt_addr[0]),
							       (char *)(src_img[VNODE_ID_PYM0][i].buffer.virt_addr[1]),
							       src_img[VNODE_ID_PYM0][i].buffer.size[0]);
					if (ret < 0)
						ASSERT_EQ(-1, 0);

					hb_mem_flush_buf_with_vaddr(
						(uint64_t)src_img[VNODE_ID_PYM0][i].buffer.virt_addr[0],
						src_img[VNODE_ID_PYM0][i].buffer.size[0]);
					hb_mem_flush_buf_with_vaddr(
						(uint64_t)src_img[VNODE_ID_PYM0][i].buffer.virt_addr[1],
						src_img[VNODE_ID_PYM0][i].buffer.size[1]);
				}
			}
		}
	}

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		hbn_vflow_start(vflow_fd[i]);
	}
	for (loop = 0; loop < TestContext[0].loop_cnt; loop++) {
		for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
			if (vflow_fd[i] != 0) {
				pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
				if (pym_fd > 0) {
					if (pym_cfg[i].pym_mode == 0 &&
					    (vnode_get_mode(pym_fd) & 1 << BIND_M2M_INPUT) == 0) {
						// idu_vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_IDU, 0);
						// if (idu_vnode_fd > 0) {
						// 	ext_ctrl.id = DISPLAY_EXT_GET_WAIT_VSYNC;
						// 	ext_ctrl.arg = (void *)&rel_seq;
						// 	ASSERT_EQ(hbn_vnode_get_ctrl(idu_vnode_fd, &ext_ctrl), 0);
						// }
						hbn_vnode_sendframe(pym_fd, 0, &src_img[VNODE_ID_PYM0][i]);
					}
				}
			}
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_stop(vflow_fd[i]);
		}
	}
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			hbn_vflow_destroy(vflow_fd[i]);
		}
	}
	vpm_hb_mem_deinit();
}

#endif