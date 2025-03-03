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
#include <gtest/gtest.h>

#include "common/include/md5.h"
#include "test_libdisp_common.h"

test_display_ctx_t g_display_ctx = { 0 };

int32_t test_display_cfg_timing(test_display_node_t *display_node)
{
	int32_t ret = 0;

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_TIMING) {
		display_node->user_timing.hbp++;
		display_node->user_timing.hfp++;
	}

	test_debug(DISPLAY_TAG, "display_node.user_timing.pix_rate = %d", display_node->user_timing.pix_rate);
	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_set_timing_id(&display_node->user_timing,
					    display_node->idu_id);
	} else {
		ret = hb_disp_set_timing(&display_node->user_timing);
	}
	output_cfg_t output_cfg;
	ret = hb_disp_get_output_cfg_id(&output_cfg, display_node->idu_id);
	test_debug(DISPLAY_TAG, "output_cfg.timing.pix_rate = %d", output_cfg.timing.pix_rate);

	FAIL_IF(output_cfg.timing.pix_rate != display_node->user_timing.pix_rate, "set user timing fail!");
	return ret;
}

int32_t test_display_layer_on_off(test_display_node_t *display_node,
				  uint32_t	      *cfg_count)
{
	int32_t ret = 0;

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_LAYER_ON_OFF) {
		if (display_node->layer_mask > 0) {
			// layer by layer closure
			display_node->layer_mask = display_node->layer_mask >> 1;
		} else {
			// open layer by layer
			display_node->layer_mask = *cfg_count;
		}
	}
	if (display_node->idu_static_cfg & DISPLAY_CFG_S_LAYER_ON_ALL) {
		for (uint32_t k = 0; k < MAX_LAYER_NUM; k++) {
		 display_node->layer_mask |= 1 << k;
		}
	}
	test_debug(DISPLAY_TAG, "display_node->layer_mask:%d", display_node->layer_mask);
	g_display_ctx.layer_mask = display_node->layer_mask;
	for (int32_t k = 0; k < MAX_LAYER_NUM; k++) {
		if (display_node->layer_mask & (1 << k)) {
			test_debug(DISPLAY_TAG, "idu(%d) layer on:%d", display_node->idu_id, k);
			if (!g_display_ctx.interface_with_id) {
				ret = hb_disp_layer_on_id(k,
							  display_node->idu_id);
			} else {
				ret = hb_disp_layer_on(k);
			}
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		} else {
			test_debug(DISPLAY_TAG, "idu(%d) layer off:%d", display_node->idu_id, k);
			if (!g_display_ctx.interface_with_id) {
				ret = hb_disp_layer_off_id(
					k, display_node->idu_id);
			} else {
				ret = hb_disp_layer_off(k);
			}
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		}
	}
	return 0;
}

int32_t test_display_cfg_upscale(test_display_node_t *display_node)
{
	int32_t ret = 0;
	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_UPSCALE) {
		display_node->ampli_coeff += 0.1;
		// 16 alignment
		display_node->upscale_cfg.tgt_width =
				((uint32_t)(display_node->upscale_cfg.src_width *
						display_node->ampli_coeff) + 15) & (~15);
		display_node->upscale_cfg.tgt_height =
				((uint32_t)(display_node->upscale_cfg.src_height *
						display_node->ampli_coeff) + 15) & (~15);
	}
	output_cfg_t output_cfg;
	ret = hb_disp_get_output_cfg_id(&output_cfg, display_node->idu_id);
	if (output_cfg.width < display_node->upscale_cfg.tgt_width) {
		display_node->upscale_cfg.tgt_width = output_cfg.width;
	}
	if (output_cfg.height < display_node->upscale_cfg.tgt_height) {
		display_node->upscale_cfg.tgt_height = output_cfg.height;
	}
	test_debug(DISPLAY_TAG, "display_node->upscale_cfg.src_width:%d", display_node->upscale_cfg.src_width);
	test_debug(DISPLAY_TAG, "display_node->upscale_cfg.src_height:%d", display_node->upscale_cfg.src_height);
	test_debug(DISPLAY_TAG, "display_node->upscale_cfg.tgt_width:%d", display_node->upscale_cfg.tgt_width);
	test_debug(DISPLAY_TAG, "display_node->upscale_cfg.tgt_height:%d", display_node->upscale_cfg.tgt_height);
	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_out_upscale_id(
			display_node->upscale_cfg.src_width,
			display_node->upscale_cfg.src_height,
			display_node->upscale_cfg.tgt_width,
			display_node->upscale_cfg.tgt_height,
			display_node->idu_id);
	} else {
		ret = hb_disp_out_upscale(display_node->upscale_cfg.src_width,
					  display_node->upscale_cfg.src_height,
					  display_node->upscale_cfg.tgt_width,
					  display_node->upscale_cfg.tgt_height);
	}

	return ret;
}

int32_t test_display_cfg_channel(test_display_node_t *display_node)
{
	int32_t		   ret = 0;
	int32_t		   priority_max = 5 + 1; // max priority is 5
	uint32_t	  *pri = NULL;
	uint32_t	  *crop_x = NULL;
	uint32_t	  *crop_y = NULL;
	uint32_t	  *width = NULL;
	// uint32_t	  *height = NULL;
	uint32_t	  *crop_width = NULL;
	uint32_t	  *crop_height = NULL;
	channel_base_cfg_t get_channel_base_cfg = { 0 };
	int32_t		   k = 0;
	uint32_t		   scope = 0;

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL_PRI) {
		for (k = 0; k < MAX_LAYER_NUM; k++) {
			if (g_display_ctx.layer_mask & (1 << k)) {
				pri = &display_node->channel_base_cfg[k].pri;
				// 0~5
				*pri = (*pri + 1) % priority_max;
			}
		}
	}

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL_ROI) {
		for (k = 0; k < MAX_LAYER_NUM; k++) {
			if (g_display_ctx.layer_mask & (1 << k)) {
				crop_x = &display_node->channel_base_cfg[k]
						  .crop_x;
				crop_y = &display_node->channel_base_cfg[k]
						  .crop_y;
				crop_width = &display_node->channel_base_cfg[k]
						      .crop_width;
				crop_height = &display_node->channel_base_cfg[k]
						       .crop_height;
				width = &display_node->channel_base_cfg[k].width;
				scope = *width / 4;
				if (*crop_x < scope) {
					// roi down to the right
					*crop_x = *crop_x + 16;
					*crop_y = *crop_y + 16;
					*crop_width = *crop_width - 16;
					*crop_height = *crop_height - 16;
				} else {
					*crop_x = 0;
					*crop_y = 0;
					*crop_width = display_node->channel_base_cfg[k].width;
					*crop_height = display_node->channel_base_cfg[k].height;
				}
			}
		}
	}

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL_ALPHA) {
		for (k = 0; k < MAX_LAYER_NUM; k++) {
			if (g_display_ctx.layer_mask & (1 << k)) {
				// control the maximum offset value
				if (display_node->channel_base_cfg[k].alpha > 0) {
					// different layers shift in different directions
					display_node->channel_base_cfg[k].alpha--;
				} else {
					display_node->channel_base_cfg[k].alpha =
						(display_node->channel_base_cfg[k].alpha +
						 255) %
						256;
				}
			}
			test_debug(DISPLAY_TAG, "display_node->channel_base_cfg[%d].alpha:%d", k,display_node->channel_base_cfg[k].alpha);
		}
	}

	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			// there are two interfaces for setting display offset
			// general channel setup
			if (!g_display_ctx.interface_with_id) {
				ret = hb_disp_set_channel_cfg_id(
					k, &display_node->channel_base_cfg[k],
					display_node->idu_id);
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
				ret = hb_disp_get_channel_cfg_id(
					k, &get_channel_base_cfg,
					display_node->idu_id);
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
			} else {
				ret = hb_disp_set_channel_cfg(
					k, &display_node->channel_base_cfg[k]);
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
				ret = hb_disp_get_channel_cfg(
					k, &get_channel_base_cfg);
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
			}
			ret = memcmp(&get_channel_base_cfg,
				     &display_node->channel_base_cfg[k],
				     sizeof(channel_base_cfg_t));
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		}
	}
	return 0;
}

int32_t test_display_cfg_set_layer(test_display_node_t *display_node)
{
	int32_t		   ret = 0;
	channel_base_cfg_t get_channel_base_cfg = { 0 };
	int32_t		   k = 0;

	output_cfg_t output_cfg;
	ret = hb_disp_get_output_cfg_id(&output_cfg, display_node->idu_id);

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL_XPOS) {
		for (k = 0; k < MAX_LAYER_NUM; k++) {
			if (g_display_ctx.layer_mask & (1 << k)) {
				// control the maximum offset value
				if (display_node->channel_base_cfg[k].xposition + display_node->channel_base_cfg[k].crop_width <
					    output_cfg.width &&
				    display_node->channel_base_cfg[k].yposition + display_node->channel_base_cfg[k].crop_height<
					    output_cfg.height) {
					// different layers shift in different directions
					switch (k) {
						case 0:
							display_node->channel_base_cfg[k].xposition += 16;
							display_node->channel_base_cfg[k].yposition += 16;
							break;
						case 1:
							display_node->channel_base_cfg[k].yposition += 16;
							break;
						case 4:
							display_node->channel_base_cfg[k].xposition += 16;
							break;
						case 5:
							display_node->channel_base_cfg[k].xposition += 16;
							break;
						default:
							display_node->channel_base_cfg[k].xposition += 16;
							display_node->channel_base_cfg[k].yposition += 16;
							break;
					}
				}
			}
		}
	}

	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			// command line incoming
			// there are two interfaces for setting display offset
			if (g_display_ctx.set_interface_type) {
				if (!g_display_ctx.interface_with_id) {
					ret = hb_disp_set_layer_cfg_id(
						k,
						display_node
							->channel_base_cfg[k]
							.width,
						display_node
							->channel_base_cfg[k]
							.height,
						display_node
							->channel_base_cfg[k]
							.xposition,
						display_node
							->channel_base_cfg[k]
							.yposition,
						display_node->idu_id);
				} else {
					ret = hb_disp_set_layer_cfg(
						k,
						display_node
							->channel_base_cfg[k]
							.width,
						display_node
							->channel_base_cfg[k]
							.height,
						display_node
							->channel_base_cfg[k]
							.xposition,
						display_node
							->channel_base_cfg[k]
							.yposition);
				}
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
			} else {
				// general channel setup
				if (!g_display_ctx.interface_with_id) {
					ret = hb_disp_set_channel_cfg_id(
						k,
						&display_node
							 ->channel_base_cfg[k],
						display_node->idu_id);
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
					usleep(100 * 1000);
					ret = hb_disp_get_channel_cfg_id(
						k, &get_channel_base_cfg,
						display_node->idu_id);
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
				} else {
					ret = hb_disp_set_channel_cfg(
						k,
						&display_node
							 ->channel_base_cfg[k]);
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
					usleep(100 * 1000);
					ret = hb_disp_get_channel_cfg(
						k, &get_channel_base_cfg);
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
				}
				ret = memcmp(&get_channel_base_cfg,
					     &display_node->channel_base_cfg[k],
					     sizeof(channel_base_cfg_t));
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
			}
		}
	}

	return 0;
}

int32_t test_display_cfg_upscaling_cfg(test_display_node_t *display_node)
{
	int32_t		ret = 0;
	int32_t		layer_no = 0;
	float		max_ampli_coeff = 6.0;
	upscaling_cfg_t get_upscaling_cfg = { 0 };

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_UPSCALING_CFG) {
		// the current layer is not complete
		if (display_node->operation_state[0] == 0) {
			// value increment
			if (display_node->decrease_value == 0) {
				display_node->ampli_coeff += 0.1;
				// when the maximum value is reached, reverse the operation
				if (display_node->ampli_coeff >=
				    max_ampli_coeff) {
					display_node->decrease_value = 1;
				}
			} else {
				display_node->ampli_coeff -= 0.1;
				// when the minimum value is reached, reverse the operation
				// prepare for the next layer you want to work on
				if (display_node->ampli_coeff <= 1.0) {
					display_node->operation_state[0] = 1;
					display_node->operation_state[1] = 0;
					display_node->decrease_value = 0;
				}
			}
			layer_no = 0;
		} else if (display_node->operation_state[1] == 0) {
			// value increment
			if (display_node->decrease_value == 0) {
				display_node->ampli_coeff += 0.1;
				// when the maximum value is reached, reverse the operation
				if (display_node->ampli_coeff >=
				    max_ampli_coeff) {
					display_node->decrease_value = 1;
				}
			} else {
				display_node->ampli_coeff -= 0.1;
				// when the minimum value is reached, reverse the operation
				// prepare for the next layer you want to work on
				if (display_node->ampli_coeff <= 1.0) {
					display_node->operation_state[1] = 1;
					display_node->operation_state[4] = 0;
					display_node->decrease_value = 0;
				}
			}
			layer_no = 1;
		} else if (display_node->operation_state[4] == 0) {
			// value increment
			if (display_node->decrease_value == 0) {
				display_node->ampli_coeff += 0.1;
				// when the maximum value is reached, reverse the operation
				if (display_node->ampli_coeff >=
				    max_ampli_coeff) {
					display_node->decrease_value = 1;
				}
			} else {
				display_node->ampli_coeff -= 0.1;
				// when the minimum value is reached, reverse the operation
				// prepare for the next layer you want to work on
				if (display_node->ampli_coeff <= 1.0) {
					display_node->operation_state[4] = 1;
					display_node->operation_state[5] = 0;
					display_node->decrease_value = 0;
				}
			}
			layer_no = 4;
		} else if (display_node->operation_state[5] == 0) {
			// value increment
			if (display_node->decrease_value == 0) {
				display_node->ampli_coeff += 0.1;
				// when the maximum value is reached, reverse the operation
				if (display_node->ampli_coeff >=
				    max_ampli_coeff) {
					display_node->decrease_value = 1;
				}
			} else {
				display_node->ampli_coeff -= 0.1;
				// when the minimum value is reached, reverse the operation
				// prepare for the next layer you want to work on
				if (display_node->ampli_coeff <= 1.0) {
					display_node->operation_state[5] = 1;
					display_node->operation_state[0] = 0;
					display_node->decrease_value = 0;
				}
			}
			layer_no = 5;
		}
	}
	// 16 alignment
	display_node->upscaling_cfg[layer_no].tgt_width =
		((uint32_t)(display_node->upscaling_cfg[layer_no].src_width * display_node->ampli_coeff) + 15) & (~15);
	display_node->upscaling_cfg[layer_no].tgt_height =
		((uint32_t)(display_node->upscaling_cfg[layer_no].src_height * display_node->ampli_coeff) + 15) & (~15);
	output_cfg_t output_cfg;
	ret = hb_disp_get_output_cfg_id(&output_cfg, display_node->idu_id);
	if (output_cfg.width < display_node->upscaling_cfg[layer_no].tgt_width) {
		display_node->upscaling_cfg[layer_no].tgt_width = output_cfg.width;
	}
	if (output_cfg.height < display_node->upscaling_cfg[layer_no].tgt_height) {
		display_node->upscaling_cfg[layer_no].tgt_height = output_cfg.height;
	}
	test_debug(DISPLAY_TAG, "display_node->upscaling_cfg[%d].src_height = %d", layer_no, display_node->upscaling_cfg[layer_no].src_height);
	test_debug(DISPLAY_TAG, "display_node->upscaling_cfg[%d].tgt_height = %d", layer_no, display_node->upscaling_cfg[layer_no].tgt_height);
	get_upscaling_cfg.layer_no = layer_no;
	get_upscaling_cfg.enable = 1;
	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_set_upscaling_cfg_id(
			&display_node->upscaling_cfg[layer_no],
			display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = hb_disp_get_upscaling_cfg_id(&get_upscaling_cfg,
						   display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	} else {
		ret = hb_disp_set_upscaling_cfg(
			&display_node->upscaling_cfg[layer_no]);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = hb_disp_get_upscaling_cfg(&get_upscaling_cfg);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}
	ret = memcmp(&get_upscaling_cfg, &display_node->upscaling_cfg[layer_no],
		     sizeof(upscaling_cfg_t));
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);

	return 0;
}

int32_t test_display_cfg_output(test_display_node_t *display_node)
{
	int32_t	     ret = 0;
	output_cfg_t get_output_cfg = { 0 };

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_BRIGHT) {
		// need < 127
		if (display_node->output_cfg.ppcon2.off_bright > 117) {
			display_node->output_cfg.ppcon2.off_bright = 0;
		}
		display_node->output_cfg.ppcon2.off_bright += 10;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon2.off_bright:%d", display_node->output_cfg.ppcon2.off_bright);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_CONTRAST) {
		// need < 64
		if (display_node->output_cfg.ppcon1.contrast > 53) {
			display_node->output_cfg.ppcon1.contrast = 0;
		}
		// need < 255
		if (display_node->output_cfg.ppcon2.off_contrast > 235) {
			display_node->output_cfg.ppcon2.off_contrast = 0;
		}
		display_node->output_cfg.ppcon2.off_contrast += 20;
		display_node->output_cfg.ppcon1.contrast += 10;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon2.off_contrast:%d", display_node->output_cfg.ppcon2.off_contrast);
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon1.contrast:%d", display_node->output_cfg.ppcon1.contrast);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_SATURATION) {
		// need < 255
		if (display_node->output_cfg.ppcon2.saturation > 235) {
			display_node->output_cfg.ppcon2.saturation = 0;
		}
		display_node->output_cfg.ppcon2.saturation += 20;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon2.saturation:%d", display_node->output_cfg.ppcon2.saturation);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_HUE) {
		// need < 255
		if (display_node->output_cfg.ppcon2.theta_abs > 235) {
			display_node->output_cfg.ppcon2.theta_abs = 0;
		}
		display_node->output_cfg.ppcon1.theta_sign = 1;
		display_node->output_cfg.ppcon2.theta_abs += 20;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon2.theta_abs:%d", display_node->output_cfg.ppcon2.theta_abs);
	}

	
	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_DITHERING) {
		// need < 255
		if (display_node->output_cfg.ppcon1.dithering_en == 1) {
			display_node->output_cfg.ppcon1.dithering_en = 0;
		} else {
			display_node->output_cfg.ppcon1.dithering_en = 1;
		}
		
		display_node->output_cfg.ppcon1.dithering_flag = 1;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon1.dithering_flag:%d", display_node->output_cfg.ppcon1.dithering_flag);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_ONESHOT) {
		// need < 255
		display_node->output_cfg.oneshot_en = 1;
		test_debug(DISPLAY_TAG, "display_node.output_cfg.oneshot_en:%d", display_node->output_cfg.oneshot_en);
	}

	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_set_output_cfg_id(&display_node->output_cfg,
						display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = hb_disp_get_output_cfg_id(&get_output_cfg,
						display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	} else {
		ret = hb_disp_set_output_cfg(&display_node->output_cfg);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = hb_disp_get_output_cfg(&get_output_cfg);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}
	ret = memcmp(&display_node->output_cfg, &get_output_cfg,
		     sizeof(output_cfg_t));
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);

	return 0;
}

int32_t test_display_cfg_output_gamma(test_display_node_t *display_node)
{
	int32_t	     ret = 0;
	output_cfg_t get_output_cfg = { 0 };
	float32_t    get_gamma_val = 0.0;

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_GAMMA) {
		if (display_node->decrease_value == 0) {
			display_node->output_cfg.ppcon2.gamma_value += 0.2;
			if (display_node->output_cfg.ppcon2.gamma_value > 3.0) {
				display_node->output_cfg.ppcon2.gamma_value = 3.0;
				display_node->decrease_value = 1;
			}
		} else {
			display_node->output_cfg.ppcon2.gamma_value -= 0.2;
			if (display_node->output_cfg.ppcon2.gamma_value < 0.0) {
				display_node->output_cfg.ppcon2.gamma_value =
					0.0;
				display_node->decrease_value = 0;
			}
		}
		
		display_node->output_cfg.ppcon1.gamma_en = 1;
		test_debug(DISPLAY_TAG, "display_node->output_cfg.ppcon2.gamma_value:%f", display_node->output_cfg.ppcon2.gamma_value);
	}

	// command line incoming
	if (g_display_ctx.set_interface_type) {
		if (!g_display_ctx.interface_with_id) {
			ret = hb_disp_set_gamma_cfg_id(
				display_node->output_cfg.ppcon2.gamma_value,
				display_node->idu_id);
		} else {
			ret = hb_disp_set_gamma_cfg(
				display_node->output_cfg.ppcon2.gamma_value);
		}
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	} else {
		if (!g_display_ctx.interface_with_id) {
			ret = hb_disp_set_output_cfg_id(
				&display_node->output_cfg,
				display_node->idu_id);
		} else {
			ret = hb_disp_set_output_cfg(&display_node->output_cfg);
		}
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}
	usleep(100 * 1000);
	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_get_gamma_cfg_id(&get_gamma_val,
					       display_node->idu_id);
	} else {
		ret = hb_disp_get_gamma_cfg(&get_gamma_val);
	}
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);
	if (get_gamma_val != display_node->output_cfg.ppcon2.gamma_value) {
		test_err(DISPLAY_TAG, "get_gamma_val %d inconsistent values.",
			 display_node->idu_id);
		return -1;
	}
	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_get_output_cfg_id(&get_output_cfg,
						display_node->idu_id);
	} else {
		ret = hb_disp_get_output_cfg(&get_output_cfg);
	}
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);
	ret = memcmp(&display_node->output_cfg, &get_output_cfg,
		     sizeof(output_cfg_t));
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);

	return 0;
}

int32_t test_display_configure_display(test_display_node_t *display_node,
				       uint32_t		   *cfg_count)
{
	int32_t ret = 0;

	test_debug(DISPLAY_TAG, "display_node->idu_static_cfg = %d", display_node->idu_static_cfg);
	test_debug(DISPLAY_TAG, "display_node->idu_dynamic_cfg = %d", display_node->idu_dynamic_cfg);
	if (display_node->idu_static_cfg & DISPLAY_CFG_S_WRITEBACK) {
		output_cfg_t get_output_cfg;
		ret = hb_disp_set_output_cfg_id(&display_node->output_cfg,
						display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		usleep(100 * 1000);
		ret = hb_disp_get_output_cfg_id(&get_output_cfg,
						display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = memcmp(&display_node->output_cfg, &get_output_cfg,
			     sizeof(output_cfg_t));
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_TIMING ||
	    display_node->idu_dynamic_cfg & DISPLAY_CFG_D_TIMING) {
		ret = test_display_cfg_timing(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_LAYER_ON_OFF ||
	    display_node->idu_dynamic_cfg & DISPLAY_CFG_D_LAYER_ON_OFF || 
		display_node->idu_dynamic_cfg & DISPLAY_CFG_D_LAYER_ON_ALL) {
		ret = test_display_layer_on_off(display_node, cfg_count);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_UPSCALE ||
	    display_node->idu_dynamic_cfg & DISPLAY_CFG_D_UPSCALE) {
		ret = test_display_cfg_upscale(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL) {
		ret = test_display_cfg_channel(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_dynamic_cfg & DISPLAY_CFG_D_CHANNEL_XPOS) {
		ret = test_display_cfg_set_layer(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_UPSCALING_CFG ||
	    display_node->idu_dynamic_cfg & DISPLAY_CFG_D_UPSCALING_CFG) {
		ret = test_display_cfg_upscaling_cfg(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT) {
		ret = test_display_cfg_output(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	if (display_node->idu_static_cfg & DISPLAY_CFG_S_OUTPUT_GAMMA) {
		ret = test_display_cfg_output_gamma(display_node);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	}

	return 0;
}

int32_t test_display_sendframe(test_display_node_t *display_node)
{
	int32_t		     ret = 0;
	uint32_t	     k = 0;
	uint32_t	     frame_count = 0;
	uint32_t         skip_count = 5;
	uint32_t	     config_count = 32;
	uint64_t	     request_vsync_count = 1;

	hb_mem_graphic_buf_t out_buf = { 0 };
	struct timespec	     ts = { 0 };
	struct timespec	     te = { 0 };
	uint64_t	     timeout = 30000;
	char		     file_name[MAX_FILE_PATH];

	// this parameter is configured before sending frames
	if (display_node->idu_static_cfg) {
		if (!g_display_ctx.interface_with_id) {
			EXPECT_EQ(hb_disp_stop_id(display_node->idu_id), 0);
			usleep(100 * 1000);
			EXPECT_EQ(test_display_configure_display(display_node, &config_count), 0);
			ret = hb_disp_start_id(display_node->idu_id);
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);
		} else {
			EXPECT_EQ(hb_disp_stop(), 0);
			usleep(100 * 1000);
			EXPECT_EQ(test_display_configure_display(display_node, &config_count), 0);
			ret = hb_disp_start();
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);
		}
	}

	// walk through each enabled layer
	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			read_pattern_file(display_node->layer_image[k], &display_node->layer_image_hbmem[k], (mem_pixel_format_t)display_node->layer_format[k]);
			hb_disp_set_video_bufaddr_id(display_node->idu_id, k, display_node->layer_image_hbmem[k].virt_addr[0], display_node->layer_image_hbmem[k].virt_addr[1]);
		}
	}

	channel_base_cfg_t get_channel_base_cfg = { 0 };
	while (check_end(g_display_ctx.end_time, g_display_ctx.run_time)) {
		test_debug(DISPLAY_TAG, "frame_count:%d", frame_count);
		if (g_display_ctx.check_tx_stl == 1) {
			for (k = 0; k < MAX_LAYER_NUM; k++) {
				if (g_display_ctx.layer_mask & (1 << k)) {
					ret = hb_disp_get_channel_cfg_id(k, &get_channel_base_cfg, display_node->idu_id);
					test_debug(DISPLAY_TAG, "idu(%d) layer %d get_channel_base_cfg->enable:%d", display_node->idu_id, k, get_channel_base_cfg.enable);
					if (get_channel_base_cfg.enable == 0) {
						continue;
					}
					read_pattern_file(display_node->layer_image[k], &display_node->layer_image_hbmem[k], (mem_pixel_format_t)display_node->layer_format[k]);
					hb_disp_set_video_bufaddr_id(display_node->idu_id, k, display_node->layer_image_hbmem[k].virt_addr[0], display_node->layer_image_hbmem[k].virt_addr[1]);
				}
			}
		}
		// walk through each enabled layer
		if (display_node->output_cfg.oneshot_en == 1) {
			test_debug(DISPLAY_TAG, "shot one: %d", frame_count);
			ret = hb_disp_set_disp_oneshot_trigger_id(display_node->idu_id);
			FAIL_IF(ret != 0, "ret=%d, failed to set idu%d oneshot", ret, display_node->idu_id);
		}
		// wait for display done
		if (g_display_ctx.wait_interface == 0) {
			ret = hb_disp_get_disp_done_sync_id(
				display_node->idu_id, request_vsync_count);
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		} else if (g_display_ctx.wait_interface == 1) {
			if (!g_display_ctx.interface_with_id) {
				ret = hb_disp_get_display_done_id(
					display_node->idu_id);
			} else {
				ret = hb_disp_get_display_done();
			}
			FAIL_IF(ret != 1, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		}

		// writeback 
		// The first few frames are the background layer because the initialization starts and no image is sent, so not dump
		if (display_node->output_cfg.wb_cfg.enable == 1) {
			char output_dir[MAX_FILE_PATH] = "output/";
			if (access(output_dir, 0) == -1) {
				test_debug(DISPLAY_TAG, "dir not exit, create it!");
				mkdir(output_dir, S_IRWXU);
			}
			ret = hb_disp_get_capture_buf_id(display_node->idu_id,
							timeout, &out_buf);
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
			hb_mem_flush_buf_with_vaddr(
				(uint64_t)out_buf.virt_addr[0],
				out_buf.size[0]);
			hb_mem_invalidate_buf_with_vaddr(
				(uint64_t)out_buf.virt_addr[0],
				out_buf.size[0]);
			clock_gettime(CLOCK_MONOTONIC, &ts);
			snprintf(file_name, 200, "%sidu%d_count%d_time%lu.yuv", output_dir,
				display_node->idu_id, frame_count,
				ts.tv_nsec * 1000);
			dumpToFile2plane(file_name,
					(char *)out_buf.virt_addr[0],
					(char *)out_buf.virt_addr[1],
					out_buf.size[0], out_buf.size[1]);
			clock_gettime(CLOCK_MONOTONIC, &te);
			ret = hb_disp_release_capture_buf_id(
				display_node->idu_id, &out_buf);
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
				// check md5 value
			if (frame_count > skip_count) {
				if (g_display_ctx.md5_value) {
					char md5_cur[32]; 
					memset(md5_cur, 0, 32); 
					calculate_md5sum_file(file_name, md5_cur);
					if (strcmp(md5_cur, g_display_ctx.md5_value) != 0){
						test_err(DISPLAY_TAG, "md5_value:%s", g_display_ctx.md5_value);
						test_err(DISPLAY_TAG, "md5_cur:%s", md5_cur);
						EXPECT_EQ(1, 0);
					} else {
						unlink(file_name); // É¾³ýÎÄ¼þ
					}
				}
			}
		}
		frame_count++;

		if (display_node->idu_dynamic_cfg) {
			// this parameter is set once every 30 frames
			if (frame_count % 10 == 0) {
				EXPECT_EQ(test_display_configure_display(
						  display_node, &config_count),
					  0);
				config_count++;
			}
		}

		if (display_node->idu_reset) {
			// starts and stops every 300 frames
			if (frame_count % 150 == 0) {
				test_info(DISPLAY_TAG, "idu reset");
				if (!g_display_ctx.interface_with_id) {
					EXPECT_EQ(hb_disp_stop_id(
							  display_node->idu_id),
						  0);
					usleep(100 * 1000);
					// this parameter is set once every 300 frames
					if (display_node->idu_static_cfg) {
						EXPECT_EQ(test_display_configure_display(
								display_node, &config_count),
							0);
						config_count++;
					}
					ret = hb_disp_start_id(
						display_node->idu_id);
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
				} else {
					EXPECT_EQ(hb_disp_stop(), 0);
					usleep(100 * 1000);
					// this parameter is set once every 300 frames
					if (display_node->idu_static_cfg) {
						EXPECT_EQ(test_display_configure_display(
								display_node, &config_count),
							0);
						config_count++;
					}
					ret = hb_disp_start();
					FAIL_IF(ret != 0,
						"ret=%d, idu(%d) an error occurs,", ret,
						display_node->idu_id);
				}
			}
		}
	}
	return 0;
}

void *test_display_sendframe_thread(void *arg)
{
	int32_t ret = 0;
	test_display_node_t *display_node = (test_display_node_t *)arg;
	ret = test_display_sendframe(display_node);
	EXPECT_EQ(ret, 0);

	pthread_exit(NULL);
}

int32_t prepare_image_buffer(char *path, hb_mem_graphic_buf_t *hbmem_buffer,
			     uint32_t w, uint32_t h, uint32_t format,
			     char **buffer)
{
	int64_t flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_HW_DISPLAY | HB_MEM_USAGE_GRAPHIC_CONTIGUOUS_BUF;
	int32_t frame_size;
	int32_t ret = 0;

	// gets size according to format
	if (format <= 6 or format == 23) { // rgb format
		frame_size =
			get_rgb_frame_size((mem_pixel_format_t)format, w, h);
		test_debug(DISPLAY_TAG, "rgb frame_size = %d", frame_size);
	} else { // yuv format
		frame_size =
			get_yuv_frame_size((mem_pixel_format_t)format, w, h);
		test_debug(DISPLAY_TAG, "yuv frame_size = %d", frame_size);
	}

	ret = hb_mem_alloc_graph_buf(w, h, format, flags, 0, 0, hbmem_buffer);

	FAIL_IF(ret != 0, "hb_mem_alloc_graph_buf an error occurs");

	// read the file data to the standby buffer
	// ret = read_image_file(path, buffer);
	// FAIL_IF(ret != 0, "read_image_file an error occurs");

	return frame_size;
}

int32_t test_display_prepare_image_buf(test_display_node_t *display_node)
{
	int32_t j = 0;
	int32_t k = 0;

	// layer id
	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			// hbmem graphic format
			display_node->layer_format[k] =
				g_display_ctx.layer_format[j];
			display_node->layer_image[k] = g_display_ctx.layer_image[j];
			// configure layer 
			test_debug(DISPLAY_TAG, "g_display_ctx.layer_size[%d] %d.",
				j, g_display_ctx.layer_size[j]);
			switch (g_display_ctx.layer_size[j]) {
			case 0:
				display_node->layer_w[k] = 2880;
				display_node->layer_h[k] = 2160;
				break;
			case 1:
				display_node->layer_w[k] = 2048;
				display_node->layer_h[k] = 1280;
				break;
			case 2:
				display_node->layer_w[k] = 1920;
				display_node->layer_h[k] = 1280;
				break;
			case 3:
				display_node->layer_w[k] = 1920;
				display_node->layer_h[k] = 1080;
				break;
			case 4:
				display_node->layer_w[k] = 1280;
				display_node->layer_h[k] = 720;
				break;
			case 5:
				display_node->layer_w[k] = 800;
				display_node->layer_h[k] = 480;
				break;
			default:
				break;
			}
			
			// read the yuv file and apply for hbmem memory
			display_node->layer_size[k] = prepare_image_buffer(
				g_display_ctx.layer_image[j],
				&display_node->layer_image_hbmem[k],
				display_node->layer_w[k],
				display_node->layer_h[k],
				display_node->layer_format[k],
				&display_node->src_buffer[k]);
			test_debug(DISPLAY_TAG, "display_node->layer_image_hbmem[%d].virt_addr[0] = %p", k, display_node->layer_image_hbmem[k].virt_addr[0]);
			test_debug(DISPLAY_TAG, "display_node->layer_image_hbmem[%d].virt_addr[1] = %p", k, display_node->layer_image_hbmem[k].virt_addr[1]);
			test_debug(DISPLAY_TAG, "display_node->src_buffer[%d] = %p", k, display_node->src_buffer[k]);
			j++;
		}
	}
	return 0;
}

int32_t test_display_init(test_display_node_t *display_node)
{
	int32_t k = 0;
	int32_t ret = 0;

	// configure the layer format and buf
	ret = test_display_prepare_image_buf(display_node);
	FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret, display_node->idu_id);

	if (!g_display_ctx.interface_with_id) {
		ret = hb_disp_init_dev_cfg(display_node->idu_id,
					   g_display_ctx.idu_cfg_file);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
		ret = hb_disp_start_id(display_node->idu_id);
		FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
			display_node->idu_id);
	} else {
		ret = hb_disp_init_cfg(g_display_ctx.idu_cfg_file);
		FAIL_IF(ret != 0, "ret=%d, idu0 an error occurs,", ret);
		ret = hb_disp_start();
		FAIL_IF(ret != 0, "ret=%d, idu0 an error occurs,", ret);
	}
	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			// enable and disable layers through the api
			if (g_display_ctx.api_layer_on) {
				if (!g_display_ctx.interface_with_id) {
					ret = hb_disp_layer_on_id(
						k, display_node->idu_id);
				} else {
					ret = hb_disp_layer_on(k);
				}
				FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
					display_node->idu_id);
			}
			// user check whether the graphic size matches the channel
			if (!g_display_ctx.interface_with_id) {
				ret = hb_disp_check_video_bufaddr_valid_id(
					display_node->layer_size[k] * 8, k,
					display_node->idu_id);
			} else {
				ret = hb_disp_check_video_bufaddr_valid(
					display_node->layer_size[k] * 8, k);
			}
			
			FAIL_IF(ret != 0, "ret=%d, idu(%d) an error occurs,", ret,
				display_node->idu_id);
		}
	}

	return 0;
}

int32_t test_display_deinit(test_display_node_t *display_node)
{
	int32_t k = 0;

	if (!g_display_ctx.interface_with_id) {
		hb_disp_stop_id(display_node->idu_id);
		hb_disp_close_id(display_node->idu_id);
	} else {
		hb_disp_stop();
		hb_disp_close();
	}
	for (k = 0; k < MAX_LAYER_NUM; k++) {
		if (g_display_ctx.layer_mask & (1 << k)) {
			// free standby buffer
			if (display_node->src_buffer[k]) {
				free(display_node->src_buffer[k]);
				display_node->src_buffer[k] = NULL;
			}
			// free hbmem buffer
			if (display_node->layer_image_hbmem[k].virt_addr[0]) {
				hb_mem_free_buf(
					display_node->layer_image_hbmem[k]
						.fd[0]);
			}
		}
	}

	return 0;
}

