#include <getopt.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>
#include <argp.h>
#include <gtest/gtest.h>

#include "openwfd_common.h"

using namespace ::testing;
using namespace ::std;

namespace TEST_OPENWFD_SRC_SPACE
{

class TEST_OPENWFD_SRC : public ::testing::Test {
    protected:
	virtual void SetUp()
	{
		ASSERT_GT(g_openwfd_ctx.dev_id_mask, 0);
		//init all idu
		for (i = 0; i < MAX_IDU_NUM; i++) {
			if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
				openwfd_node[i].dev_id = i;
				ASSERT_EQ(test_openwfd_init(&openwfd_node[i]),
					  0);
			}
		}
		clock_gettime(CLOCK_MONOTONIC, &start_test);
		start_time = start_test.tv_sec;
		g_openwfd_ctx.end_time = start_time + g_openwfd_ctx.run_time;
	}

	virtual void TearDown()
	{
		for (i = 0; i < MAX_IDU_NUM; i++) {
			if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
				test_openwfd_deinit(&openwfd_node[i]);
			}
		}
	}

    public:
	test_openwfd_node_t openwfd_node[2] = { 0 };
	struct timespec	    start_test = { 0 };
	time_t		    start_time;
	int32_t		    ret = 0;
	int32_t		    k = 0;
	int32_t		    i = 0;
};

TEST_F(TEST_OPENWFD_SRC, test_openwfd_default_multi)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].width[1] = 1920;
			openwfd_node[i].height[1] = 1080;
			openwfd_node[i].img_file[1] = ARGB_1920_1080;
			openwfd_node[i].format[1] = OWF_IMAGE_ARGB8888;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_flip)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_static_cfg = DISPLAY_CFG_S_FLIP;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_mirror)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_static_cfg = DISPLAY_CFG_S_MIRROR;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_flip_mirror)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_FLIP |
						     DISPLAY_CFG_S_MIRROR);
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_crop_1280_720)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_static_cfg = DISPLAY_CFG_S_ROI;
			openwfd_node[i].roi_rect[0][0] = 0;
			openwfd_node[i].roi_rect[0][1] = 0;
			openwfd_node[i].roi_rect[0][2] = 1280;
			openwfd_node[i].roi_rect[0][3] = 720;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_crop_top_right)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_dynamic_cfg = DISPLAY_CFG_D_ROI;
			openwfd_node[i].roi_rect[0][0] = 0;
			openwfd_node[i].roi_rect[0][1] = 0;
			openwfd_node[i].roi_rect[0][2] = 1920;
			openwfd_node[i].roi_rect[0][3] = 1080;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_xpos_bottom_right)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 800;
			openwfd_node[i].height[0] = 640;
			openwfd_node[i].img_file[0] = ARGB_800_640;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_static_cfg = DISPLAY_CFG_S_XPOS;
			openwfd_node[i].xpos_rect[0][0] = 500;
			openwfd_node[i].xpos_rect[0][1] = 300;
			openwfd_node[i].xpos_rect[0][2] = 800;
			openwfd_node[i].xpos_rect[0][3] = 640;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_xpos)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 800;
			openwfd_node[i].height[0] = 640;
			openwfd_node[i].img_file[0] = ARGB_800_640;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_dynamic_cfg = DISPLAY_CFG_D_XPOS;
			openwfd_node[i].xpos_rect[0][0] = 0;
			openwfd_node[i].xpos_rect[0][1] = 0;
			openwfd_node[i].xpos_rect[0][2] = 800;
			openwfd_node[i].xpos_rect[0][3] = 640;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_pipeline_alpha)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_dynamic_cfg =
				DISPLAY_CFG_D_PIPELINE_ALPHA;
			openwfd_node[i].alpha = 255;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_port_gamma)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_dynamic_cfg =
				DISPLAY_CFG_D_OUTPUT_GAMMA;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

TEST_F(TEST_OPENWFD_SRC, test_openwfd_port_mask)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			openwfd_node[i].width[0] = 1920;
			openwfd_node[i].height[0] = 1080;
			openwfd_node[i].img_file[0] = ARGB_1920_1080;
			openwfd_node[i].format[0] = OWF_IMAGE_ARGB8888;
			openwfd_node[i].wfd_dynamic_cfg =
				DISPLAY_CFG_D_PIPELINE_MASK;
			test_openwfd_cfg_pipeline(&openwfd_node[i]);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			ret = pthread_create(&openwfd_node[i].dev_thread, NULL,
					     test_openwfd_commit_thread,
					     &openwfd_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_openwfd_ctx.dev_id_mask & (1 << i)) {
			pthread_join(openwfd_node[i].dev_thread, NULL);
		}
	}
}

}