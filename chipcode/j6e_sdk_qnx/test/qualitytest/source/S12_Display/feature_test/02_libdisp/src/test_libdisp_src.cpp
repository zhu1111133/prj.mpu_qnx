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

#include "test_libdisp_common.h"

using namespace ::testing;
using namespace ::std;

namespace TEST_DISPLAY_SRC_SPACE
{

class TEST_DISPLAY_SRC : public ::testing::Test {
    protected:
	virtual void SetUp()
	{
		ASSERT_GT(int(g_display_ctx.idu_id_mask), 0);
		ASSERT_EQ(hb_mem_module_open(), 0);
		//init all idu
		for (i = 0; i < MAX_IDU_NUM; i++) {
			if (g_display_ctx.idu_id_mask & (1 << i)) {
				display_node[i].idu_id = i;
				display_node[i].layer_mask =
					g_display_ctx.layer_mask;
				ASSERT_EQ(test_display_init(&display_node[i]),
					  0);
			}
		}
		clock_gettime(CLOCK_MONOTONIC, &start_test);
		start_time = start_test.tv_sec;
		g_display_ctx.end_time = start_time + g_display_ctx.run_time;
	}

	virtual void TearDown()
	{
		for (i = 0; i < MAX_IDU_NUM; i++) {
			if (g_display_ctx.idu_id_mask & (1 << i)) {
				test_display_deinit(&display_node[i]);
			}
		}
		hb_mem_module_close();
	}
	
    public:
	test_display_node_t display_node[2] = { 0 };
	struct timespec	    start_test = { 0 };
	time_t		    start_time;
	int32_t		    ret = 0;
	int32_t		    k = 0;
	int32_t		    i = 0;
};

TEST_F(TEST_DISPLAY_SRC, test_display_default_multi)
{
	output_cfg_t output_cfg = { 0 };
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			ASSERT_EQ(hb_disp_get_output_cfg_id(&output_cfg, i), 0);
			display_node[i].output_cfg = output_cfg;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_default_multi_split_2)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].split_cnt = 2;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_default_multi_split_4)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].split_cnt = 4;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_enable_writeback)
{
	output_cfg_t output_cfg = { 0 };

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			ASSERT_EQ(hb_disp_get_output_cfg_id(&output_cfg, i), 0);
			output_cfg.wb_cfg.enable = 1;
			output_cfg.wb_cfg.point = 1;
			output_cfg.wb_cfg.format = 8;
			display_node[i].output_cfg = output_cfg;
			display_node[i].idu_static_cfg =
				DISPLAY_CFG_S_WRITEBACK;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_cfg_hdmi_timing)
{
	disp_timing_t user_timing;
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			// hdmi timing
			user_timing.hbp = 148;
			user_timing.hfp = 88;
			user_timing.hs = 44;
			user_timing.vbp = 36;
			user_timing.vfp = 4;
			user_timing.vs =  5;
			user_timing.vfp_cnt = 0;
			user_timing.pix_rate = 148500;
			
			display_node[i].user_timing = user_timing;
			display_node[i].idu_static_cfg = DISPLAY_CFG_S_TIMING;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_cfg_lcd_timing)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			// lcd timing
			display_node[i].user_timing = { 36, 232, 12, 30,
							10, 5,	 0,  148500 };
			display_node[i].idu_static_cfg = DISPLAY_CFG_S_TIMING;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

// TEST_F(TEST_DISPLAY_SRC, test_display_cfg_timing_dynamic)
// {
// 	for (i = 0; i < MAX_IDU_NUM; i++) {
// 		if (g_display_ctx.idu_id_mask & (1 << i)) {
// 			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_TIMING;
// 			display_node[i].user_timing = { 36, 232, 12, 30,
// 							10, 5,	 0,  148500 };
// 			ret = pthread_create(&display_node[i].idu_thread, NULL,
// 					     test_display_sendframe_thread,
// 					     &display_node[i]);
// 			ASSERT_EQ(ret, 0);
// 		}
// 	}

// 	for (i = 0; i < MAX_IDU_NUM; i++) {
// 		if (g_display_ctx.idu_id_mask & (1 << i)) {
// 			pthread_join(display_node[i].idu_thread, NULL);
// 		}
// 	}
// }

TEST_F(TEST_DISPLAY_SRC, test_display_layer_on_all)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_LAYER_ON_ALL;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_on_off_idu_start_stop)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].idu_dynamic_cfg =
				DISPLAY_CFG_D_LAYER_ON_OFF;
			display_node[i].idu_reset = 1;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_upscale_idu_start_stop)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].upscale_cfg = { 1920, 1080, 0, 0 };
			display_node[i].ampli_coeff = 1.0;
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_UPSCALE;
			display_node[i].idu_reset = 1;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_upscale)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			display_node[i].upscale_cfg = { 640, 360, 0, 0 };
			display_node[i].ampli_coeff = 1.0;
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_UPSCALE;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_priority)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_channel_cfg_id(
							k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_channel_cfg(
							k,
							&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
				}
			}
			display_node[i].idu_dynamic_cfg =
				(dynamic_configure_e)(DISPLAY_CFG_D_CHANNEL |
						      DISPLAY_CFG_D_CHANNEL_PRI);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_upscaling_cfg)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				// supports yuv layers
				if (k == 0 || k == 1 || k == 4 || k == 5) {
					// get default upscaling_cfg
					display_node[i].upscaling_cfg[k].layer_no = k;
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_upscaling_cfg_id(
							&display_node[i].upscaling_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_upscaling_cfg(
							&display_node[i].upscaling_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					display_node[i].upscaling_cfg[k].enable = 1;
					// layer operation state
					display_node[i].operation_state[k] = 0;
				}
				display_node[i].ampli_coeff = 1.0;
				// the growth direction of the value
				display_node[i].decrease_value = 0;
				display_node[i].idu_dynamic_cfg =
					DISPLAY_CFG_D_UPSCALING_CFG;
				ret = pthread_create(
					&display_node[i].idu_thread, NULL,
					test_display_sendframe_thread,
					&display_node[i]);
				ASSERT_EQ(ret, 0);
			}
		}

		for (i = 0; i < MAX_IDU_NUM; i++) {
			if (g_display_ctx.idu_id_mask & (1 << i)) {
				pthread_join(display_node[i].idu_thread, NULL);
			}
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_crop)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_channel_cfg_id(k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_channel_cfg(k,
							&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					display_node[i].channel_base_cfg[k].crop_x = 0;
					display_node[i].channel_base_cfg[k].crop_y = 0;
					display_node[i].channel_base_cfg[k].width = display_node[i].layer_w[k];
					display_node[i].channel_base_cfg[k].height = display_node[i].layer_h[k];
				}
			}
			display_node[i].idu_dynamic_cfg =
				(dynamic_configure_e)(DISPLAY_CFG_D_CHANNEL |
						      DISPLAY_CFG_D_CHANNEL_ROI);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_xpos_ypos)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_channel_cfg_id(k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_channel_cfg(k, 
						&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					switch (k) {
					case 0:
						display_node[i].channel_base_cfg[k].xposition = 0;
						display_node[i].channel_base_cfg[k].yposition = 100;
						break;
					case 1:
						display_node[i].channel_base_cfg[k].xposition = 200;
						display_node[i].channel_base_cfg[k].yposition = 0;
						break;
					case 4:
						display_node[i].channel_base_cfg[k].xposition = 500;
						display_node[i].channel_base_cfg[k].yposition = 0;
						break;
					case 5:
						display_node[i].channel_base_cfg[k].xposition = 0;
						display_node[i].channel_base_cfg[k].yposition = 500;
						break;
					default:
						break;
					}
				}
			}
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_CHANNEL_XPOS;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
						test_display_sendframe_thread,
						&display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_xpos_ypos_start_stop)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_channel_cfg_id(
							k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_channel_cfg(
							k,
							&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					switch (k) {
					case 0:
						display_node[i].channel_base_cfg[k].xposition = 0;
						display_node[i].channel_base_cfg[k].yposition = 100;
						break;
					case 1:
						display_node[i].channel_base_cfg[k].xposition = 200;
						display_node[i].channel_base_cfg[k].yposition = 0;
						break;
					case 4:
						display_node[i].channel_base_cfg[k].xposition = 500;
						display_node[i].channel_base_cfg[k].yposition = 0;
						break;
					case 5:
						display_node[i].channel_base_cfg[k].xposition = 0;
						display_node[i].channel_base_cfg[k].yposition = 500;
						break;
					default:
						break;
					}
				}
			}
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_CHANNEL_XPOS;
			display_node[i].idu_reset = 1;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
						test_display_sendframe_thread,
						&display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_layer_alpha)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						hb_disp_get_channel_cfg_id(
							k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						hb_disp_get_channel_cfg(
							k,
							&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					display_node[i].channel_base_cfg[k].alpha_en = 1;
					display_node[i].channel_base_cfg[k].alpha = 100;
				}
			}
			display_node[i].idu_dynamic_cfg =
				(dynamic_configure_e)(DISPLAY_CFG_D_CHANNEL |
							DISPLAY_CFG_D_CHANNEL_ALPHA);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
						test_display_sendframe_thread,
						&display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_bright)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].decrease_value = 1;
			display_node[i].output_cfg.ppcon1.bright_en = 1;
			display_node[i].idu_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_BRIGHT);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_contrast)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].decrease_value = 1;
			display_node[i].output_cfg.ppcon1.con_en = 1;
			display_node[i].idu_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_CONTRAST);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_saturation)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].decrease_value = 1;
			display_node[i].output_cfg.ppcon1.sat_en = 1;
			display_node[i].idu_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_SATURATION);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_hue)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].decrease_value = 1;
			display_node[i].output_cfg.ppcon1.hue_en = 1;
			display_node[i].idu_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_HUE);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_gamma)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].decrease_value = 1;
			display_node[i].output_cfg.ppcon1.gamma_en = 1;
			display_node[i].idu_static_cfg =
				(static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_GAMMA);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_output_dithering)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].output_cfg.ppcon1.dithering_en = 1;
			display_node[i].output_cfg.ppcon1.dithering_flag = 1;
			display_node[i].idu_static_cfg = (static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_DITHERING);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_color_key)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					// get default channel base cfg
					if (!g_display_ctx.interface_with_id) {
						ret = hb_disp_get_channel_cfg_id(
							k,
							&display_node[i].channel_base_cfg[k],
							display_node[i].idu_id);
					} else {
						ret = hb_disp_get_channel_cfg(
							k,
							&display_node[i].channel_base_cfg[k]);
					}
					ASSERT_EQ(ret, 0);
					switch (k) {
					case 0:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					case 1:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					case 2:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					case 3:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					case 4:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					case 5:
						display_node[i].channel_base_cfg[k].keycolor_low = 0;
						display_node[i].channel_base_cfg[k].keycolor_hig = 16777215;
						break;
					default:
						break;
					}
				}
			}
			display_node[i].idu_reset = 1;
			display_node[i].idu_dynamic_cfg = DISPLAY_CFG_D_CHANNEL;
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_oneshot_en)
{
	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			if (!g_display_ctx.interface_with_id) {
				ASSERT_EQ(hb_disp_get_output_cfg_id(
						  &display_node[i].output_cfg,
						  i),
					  0);
			} else {
				ASSERT_EQ(hb_disp_get_output_cfg(
						  &display_node[i].output_cfg),
					  0);
			}
			display_node[i].idu_reset = 1;
			display_node[i].output_cfg.oneshot_en = 1;
			display_node[i].idu_static_cfg = (static_configure_e)(DISPLAY_CFG_S_OUTPUT |
						      DISPLAY_CFG_S_OUTPUT_ONESHOT);
			ret = pthread_create(&display_node[i].idu_thread, NULL,
					     test_display_sendframe_thread,
					     &display_node[i]);
			ASSERT_EQ(ret, 0);
		}
	}

	for (i = 0; i < MAX_IDU_NUM; i++) {
		if (g_display_ctx.idu_id_mask & (1 << i)) {
			pthread_join(display_node[i].idu_thread, NULL);
		}
	}
}

TEST_F(TEST_DISPLAY_SRC, test_display_vpg)
{
	sleep(g_display_ctx.run_time);
}

} // TEST_DISPLAY_SRC_SPACE
