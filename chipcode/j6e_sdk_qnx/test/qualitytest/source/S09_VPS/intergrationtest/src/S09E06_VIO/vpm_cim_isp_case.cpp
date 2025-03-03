#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "common_utils.h"
#include "hb_vio_interface.h"
#include "hb_vpm_data_info.h"
#include "hb_comm_isp.h"

//#define MANUAL_TEST

#ifdef MANUAL_TEST
#define PAUSE(str)                                                  \
	do {                                                        \
		system("stty raw -echo");                           \
		printf("Press any key to continue . . . to call "); \
		printf(str);                                        \
		getchar();                                          \
		system("stty -raw echo");                           \
		printf("\n");                                       \
	} while (0);
#else
#define PAUSE(str)            \
	do {                  \
		printf(str);  \
		printf("\n"); \
	} while (0);
#endif

#define test_00_1v_cpe0_tp_cim_online_isp_mode2_4k(x, y) TEST_F(x, y)
#define test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k(x, y) TEST_F(x, y)
#define test_02_1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k(x, y) TEST_F(x, y)
#define test_03_1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k(x, y) TEST_F(x, y)
#define test_04_1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size(x, y) TEST_F(x, y)
#define test_05_2v_cpe0_cim0_isp0_mode0_4k(x, y) TEST_F(x, y)
#define test_06_9v_cpe0_cim0_isp0_mode0_720p(x, y) TEST_F(x, y)
#define test_07_1v_cpe1_tp_cim_online_isp_mode2_4k(x, y) TEST_F(x, y)
#define test_08_1v_cpe1_tp_cim_ddr_isp_mode0_4k(x, y) TEST_F(x, y)
#define test_09_1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k(x, y) TEST_F(x, y)
#define test_10_1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k(x, y) TEST_F(x, y)
#define test_11_1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size(x, y) TEST_F(x, y)
#define test_12_2v_cpe1_cim1_isp1_mode0_4k(x, y) TEST_F(x, y)
#define test_13_9v_cpe1_cim1_isp1_mode0_720p(x, y) TEST_F(x, y)
#define test_14_2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k(x, y) TEST_F(x, y)
#define test_15_8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k(x, y) TEST_F(x, y)
#define test_16_2v_cpe0_cim0_ddr_isp0_mode0_4k(x, y) TEST_F(x, y)
#define test_17_2v_cpe1_cim1_ddr_isp1_mode0_4k(x, y) TEST_F(x, y)

#define vio_test_pr_fmt(fmt) "[VpmCimIspTest]:[%s][%d]" fmt, __func__, __LINE__

using namespace ::testing;

class VpmCimIspTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmCimIspTest case" << std::endl;
		m_pipeid = 0;
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmCimIspTest case" << std::endl;
	}

    public:
	uint32_t m_pipeid;
};

test_00_1v_cpe0_tp_cim_online_isp_mode2_4k(VpmCimIspTest, 1v_cpe0_tp_cim_online_isp_mode2_4k)
{
	vio_gtest_info("------- test_00_1v_cpe0_tp_cim_online_isp_mode2_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k(VpmCimIspTest, 1v_cpe0_tp_cim_ddr_isp_mode0_4k)
{
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k ----pipe_id = %d--\n", pipe_id);

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_02_1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k(VpmCimIspTest, 1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k)
{
	vio_gtest_info("------- test_02_1v_cpe0_tp_cim_rgbir_online_isp_mode1_4k -----\n");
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

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("-------cam_cfg_file =%s", cam_cfg_file);
	vio_gtest_info("-------vio_cfg_file =%s", vio_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}
	PAUSE("hb_cam_start...next...\n");

	//run loop count
	if (TestContext.loop_cnt > 0) {
		//coverity[loop_condition:SUPPRESS]
		while (TestContext.work_info.work_count < TestContext.loop_cnt) {
			//EXPECT_EQ(pym_data_worker_func(&TestContext), (int32_t)0);
			vio_gtest_dbg("pipe(%d)Test pym_data  func loop %d.\n", pipe_id,
				      TestContext.work_info.work_count);
			PAUSE("next...\n");
			//vin_handle_loop_do(0x1 << pipe_id);
		}
	} else {
		/*
        ret = pthread_create(&TestContext.work_info.thid,
        NULL,
        pym_data_worker_thread,
        (void *)(&TestContext));
        */
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---running.\n", pipe_id, TestContext.work_info.thid);

		//vin_handle_init(0x1 << pipe_id);
		sleep(TestContext.run_time);
		//vin_handle_deinit();

		TestContext.work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test pym work thread%lu---try stop.\n", pipe_id, TestContext.work_info.thid);
		//pthread_join(TestContext.work_info.thid, NULL);
		EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);
	}

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);

	/*
    if (1 == frame_info_check_enable) {
    vpm_frame_check_show(pipe_id, pipe_mask);
    ASSERT_EQ(vpm_frame_info_case_judge(pipe_id, pipe_mask), (uint32_t)0);
    }
    */
}

test_03_1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k(VpmCimIspTest, 1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k)
{
	vio_gtest_info("------- test_03_1v_cpe0_tp_cim_rgbir_ddr_isp_mode0_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_04_1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size(VpmCimIspTest, 1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size)
{
	vio_gtest_info("------- test_04_1v_cpe0_tp_cim_src_roi_isp_mode0_muilt_size -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_05_2v_cpe0_cim0_isp0_mode0_4k(VpmCimIspTest, 2v_cpe0_cim0_isp0_mode0_4k)
{
	vio_gtest_info("------- test_05_2v_cpe0_cim0_isp0_mode0_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_06_9v_cpe0_cim0_isp0_mode0_720p(VpmCimIspTest, 9v_cpe0_cim0_isp0_mode0_720p)
{
	vio_gtest_info("------- test_06_2v_cpe0_cim0_isp0_mode0_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_07_1v_cpe1_tp_cim_online_isp_mode2_4k(VpmCimIspTest, 1v_cpe1_tp_cim_online_isp_mode2_4k)
{
	vio_gtest_info("------- test_07_1v_cpe1_tp_cim_online_isp_mode2_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_08_1v_cpe1_tp_cim_ddr_isp_mode0_4k(VpmCimIspTest, 1v_cpe1_tp_cim_ddr_isp_mode0_4k)
{
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_08_1v_cpe1_tp_cim_ddr_isp_mode0_4k ---pipe_id = %d--\n", pipe_id);

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_09_1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k(VpmCimIspTest, 1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k)
{
	vio_gtest_info("------- test_09_1v_cpe1_tp_cim_rgbir_online_isp_mode1_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
	vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_10_1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k(VpmCimIspTest, 1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k)
{
	vio_gtest_info("------- test_10_1v_cpe1_tp_cim_rgbir_ddr_isp_mode0_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}

	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_11_1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size(VpmCimIspTest, 1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size)
{
	vio_gtest_info("------- test_11_1v_cpe1_tp_cim_src_roi_isp_mode0_muilt_size -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}
	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_12_2v_cpe1_cim1_isp1_mode0_4k(VpmCimIspTest, 2v_cpe1_cim1_isp1_mode0_4k)
{
	vio_gtest_info("------- test_12_2v_cpe1_cim1_isp1_mode0_4k -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_13_9v_cpe1_cim1_isp1_mode0_720p(VpmCimIspTest, 9v_cpe1_cim1_isp1_mode0_720p)
{
	vio_gtest_info("------- test_13_9v_cpe1_cim1_isp1_mode0_720p -----\n");
	int32_t ret;
	uint32_t i;
	hb_vio_buffer_t buf;
	vpm_test_context TestContext;

	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	context_info_check(&TestContext);

	vio_gtest_info("------- test_01_1v_cpe0_tp_cim_ddr_isp_mode0_4k -----\n");

	//ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	if (cam_cfg_file != NULL)
		vio_gtest_info("cam_cfg_file =%s", cam_cfg_file);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), HB_SUCCESS);
	}

	vio_gtest_info("vio_cfg_file =%s", vio_cfg_file);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), HB_SUCCESS);

	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_start(pipe_id), HB_SUCCESS);
	}

	for (i = 0; i < TestContext.loop_cnt; i++) {
		PAUSE("get frame next...\n");
#if 0
        ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf), HB_SUCCESS);
        normal_buf_info_print(&buf);
        ASSERT_EQ(hb_vio_free_ispbuf(pipe_id, &buf), HB_SUCCESS);
#else
		ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &buf);
		if (ret != HB_SUCCESS) {
			vio_gtest_info("hb_vio_get_data fail !\n");
		} else {
			normal_buf_info_print(&buf);

			ret = hb_vio_free_ispbuf(pipe_id, &buf);
			if (ret != HB_SUCCESS) {
				vio_gtest_info("hb_vio_free_ispbuf fail !\n");
			}
		}
#endif
	}

	PAUSE("exit...\n");

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_stop(pipe_id), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), HB_SUCCESS);

	if (cam_cfg_file != NULL) {
		ASSERT_EQ(hb_cam_deinit(cam_index), HB_SUCCESS);
	}
	ASSERT_EQ(hb_vio_deinit(), HB_SUCCESS);
}

test_14_2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k(
	VpmCimIspTest, 2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k)
{
	vio_gtest_info("------- test_14_2v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k -----\n");
}

test_15_8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k(
	VpmCimIspTest, 8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k)
{
	vio_gtest_info("------- test_15_8v_cpe01_cim0_ddr_isp1_cim1_ddr_isp0_mode01_cross0110_4k -----\n");
}

test_16_2v_cpe0_cim0_ddr_isp0_mode0_4k(VpmCimIspTest, 2v_cpe0_cim0_ddr_isp0_mode0_4k)
{
	vio_gtest_info("------- test_16_2v_cpe0_cim0_ddr_isp0_mode0_4k -----\n");
}
test_17_2v_cpe1_cim1_ddr_isp1_mode0_4k(VpmCimIspTest, 2v_cpe1_cim1_ddr_isp1_mode0_4k)
{
	vio_gtest_info("------- test_17_2v_cpe1_cim1_ddr_isp1_mode0_4k -----\n");
}
