/**
 * Copyright 2023 <Copyright hobot>
 * @brief vio initialization process
 * @date 28/11/2023
 * @author v-yuan.liu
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
#include "test_isp_init.h"
#include "vio_test_utilities.h"
#include "hbplay_vin_isp.h"



int set_gdc_cfg(int gdc_pipe_mask, char* layout_cfg_file[MAX_PIPE], int gdc_api[MAX_PIPE]){
    int ret = 0;
    int is_gdc_opt = 0;
    
    for(int i = 0; i < MAX_PIPE; i++){
        if((gdc_api[i] == API_RUN_GDC_ADV) ||
            (gdc_api[i] == API_RUN_GDC_ADV_USER) ||
            (gdc_api[i] == API_RUN_GDC_WITHOUT_SET_CFG)) {
            test_vio_info("pipe %d no need to set gdc_cfg.", i);
            continue;
        }

        is_gdc_opt = (gdc_api[i] == API_RUN_GDC_OPT) ? 1: 0;
        if(BIT(i) & gdc_pipe_mask){
            if(layout_cfg_file[i] != NULL){
                ret =  gdc_cfg_bin_update(i, layout_cfg_file[i], is_gdc_opt);
            } else {
                test_vio_warn("No gdc cfg information, please input layout file or cfg bin");
            }
            
            if(ret != 0){
                test_vio_err("gdc_cfg_bin_update failed, ret=%d", ret);
                return ret;
            }
        }
    }
    return ret;

}


int startVIO(vio_test_common_context_t *vio_ctx)
{
	int	 ret = 0;
	uint32_t i;

	for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		if (vio_ctx->vio_pipe_mask & BIT(i)) {
			ret = hb_vio_start_pipeline(i);
			if (ret < 0) {
				test_vio_err("start vio pipeline %d ret=%d.\n",
					      i, ret);
				/*if (vio_ctx->cam_port_mask) {
					hb_cam_deinit(vio_ctx->cam_index);
				}
				hb_vio_deinit();
				return -1;*/
				return ret;
			}
		}
	}

	if (g_vio_ctx.hbplayer_show_pym == 1 || g_vio_ctx.hbplayer_show_isp == 1){
		vpm_isp_event = hb_tool_start_transfer(0);
		test_vio_info("Success to start hbplayer.\n");
	}
	test_vio_info("Success to start VIO.\n");
	return 0;
}

int initVIO(vio_test_common_context_t *vio_ctx)
{
	int	 ret = 0;
	ret = hb_vio_cfg_check(vio_ctx->vpm_cfg_file, vio_ctx->cam_cfg_file,
			       vio_ctx->cam_index);
	if (ret < 0) {
		test_vio_err("cfg check ret=%d.\n", ret);
		return -1;
	}

	if (vio_ctx->vio_pipe_mask) {
		ret = hb_vio_init(vio_ctx->vpm_cfg_file);
		if (ret < 0) {
			test_vio_err("init vio ret=%d.\n", ret);
			//return -1;
			return ret;
		}
	}

	if (vio_ctx->cam_port_mask) {
		ret = hb_cam_init(vio_ctx->cam_index, vio_ctx->cam_cfg_file);
		if (ret < 0) {
			test_vio_err("init camera ret=%d.\n", ret);
			//hb_vio_deinit();
			//return -1;
			return ret;
		}
	}

	int set_gdc_cfg_mask = g_vio_ctx.gdc_pipe_mask;
	if(set_gdc_cfg_mask > 0){
		(void)set_gdc_cfg(set_gdc_cfg_mask, g_vio_ctx.gdc_layout_cfg, g_vio_ctx.gdc_api);
	}

	test_vio_info("Success to start VIO.\n");
	return 0;
}

int stopVIO(vio_test_common_context_t *vio_ctx)
{
	uint32_t i;

	if (vio_ctx->cam_port_mask) {
		for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
			if (vio_ctx->cam_port_mask & BIT(i)) {
				hb_cam_stop(i);
			}
		}
	}
	sleep(1);
	for (i = 0; i < FIRMWARE_CONTEXT_NUMBER; i++) {
		if (vio_ctx->vio_pipe_mask & BIT(i)) {
			hb_vio_stop_pipeline(i);
		}
	}
	if (g_vio_ctx.hbplayer_show_pym == 1 || g_vio_ctx.hbplayer_show_isp == 1){
		hb_tool_stop_transfer(vpm_isp_event);
		test_vio_info("Success to stop hbplayer.\n");
	}
	test_vio_info("Success to stop VIO.\n");
	return 0;
}

int deinitVIO(vio_test_common_context_t *vio_ctx)
{

	if (vio_ctx->cam_port_mask) {
		hb_cam_deinit(vio_ctx->cam_index);
	}
	if (vio_ctx->vio_pipe_mask) {
		hb_vio_deinit();
	}

	test_vio_info("Success to stop VIO.\n");
	return 0;
}

int32_t init_isp_ctx(test_isp_context_t *isp_ctx, vio_test_common_context_t *vio_ctx,
		     test_isp_tuning_t	  *tuning_ctx,
		     calib_parameter_t	  *calib_parame,
		     command_parameter_t  *command_parame,
		     hardware_parameter_t *hardware_parame)
{
	struct timespec start_time;
	int32_t		ret = 0;

	ret = hb_mem_module_open();
	if (ret) {
		test_vio_err("hb_mem_module_open ret=%d.\n", ret);
		return -1;
	}

	// Parses isp and vps configuration files
	if (vio_ctx->isp_cfg_file && vio_ctx->static_param) {
		parse_isp_json(vio_ctx, tuning_ctx);
	}
	if (vio_ctx->vpm_cfg_file) {
		parse_vps_json(vio_ctx, isp_ctx);
	} else {
		test_vio_err("vpm_cfg_file is null.\n");
		return -1;
	}

	// Parse the tuning parameter configuration file
	if (vio_ctx->auto_tuning && vio_ctx->tuning_cfg_file) {
		if (vio_ctx->auto_tuning == 1) {
			parse_calib_josn_file(vio_ctx, calib_parame);
		} else if (vio_ctx->auto_tuning == 2) {
			parse_command_josn_file(vio_ctx, command_parame);
		} else if (vio_ctx->auto_tuning == 3) {
			parse_hard_josn_file(vio_ctx, hardware_parame);
		}
	}

	for (int32_t i = 0; i < (int32_t)(FIRMWARE_CONTEXT_NUMBER); i++) {
		isp_ctx[i].pipe_id = i;
		if (vio_ctx->vio_pipe_mask & BIT(i)) {
			// sharing tuning parameters
			isp_ctx[i].tuning_ctx = tuning_ctx;
			isp_ctx[i].calib_parame = calib_parame;
			isp_ctx[i].command_parame = command_parame;
			isp_ctx[i].hardware_parame = hardware_parame;

			// isp connection pym mode
			if (isp_ctx[i].pym_mode == 1 ||
			    isp_ctx[i].pym_mode == 2) {
				isp_ctx[i].isp_online_pym = 1;
			} else {
				isp_ctx[i].isp_online_pym =
					isp_ctx[i].stream_output_format;
			}

			// Data type of the isp ddr
			if (isp_ctx[i].dma_output_format < 7 ||
			    isp_ctx[i].dma_output_format == 10 ||
			    isp_ctx[i].dma_output_format == 15) {
				isp_ctx[i].data_type = HB_VIO_ISP_RAW_DATA;
			} else {
				isp_ctx[i].data_type = HB_VIO_ISP_YUV_DATA;
			}

			// Multiplex using different raw files
			if (vio_ctx->isp_raw_file &&
			    (vio_ctx->func_type & RUN_FUNC_ISP_FB_GET_ISP ||
			     vio_ctx->func_type & RUN_FUNC_ISP_FB_GET_PYM)) {
				snprintf(isp_ctx[i].raw_file, 100, "%s_%d%s",
					 vio_ctx->isp_raw_file, i, ".raw");
			}
		}
	}

	// The directory where the image is stored
	if (!vio_ctx->output_dir) {
		vio_ctx->output_dir = (char *)".";
	}

	// calculate the run end time
	clock_gettime(CLOCK_MONOTONIC, &start_time);
	vio_ctx->end_time = start_time.tv_sec + vio_ctx->run_time;

	test_vio_info("init isp user cfg done.\n");

	return 0;
}

void deinit_isp_ctx(vio_test_common_context_t	 *vio_ctx,
		    calib_parameter_t	 *calib_parame,
		    hardware_parameter_t *hardware_parame)
{
	hb_mem_module_close();

	if (vio_ctx->auto_tuning == 1) {
		switch (calib_parame->width) {
		case 1:
			if (calib_parame->value_u8) {
				free(calib_parame->value_u8);
				calib_parame->value_u8 = NULL;
			}
			break;
		case 2:
			if (calib_parame->value_u16) {
				free(calib_parame->value_u16);
				calib_parame->value_u16 = NULL;
			}
			break;
		case 4:
			if (calib_parame->value_u32) {
				free(calib_parame->value_u32);
				calib_parame->value_u32 = NULL;
			}
			break;
		default:
			break;
		}
	} else if (vio_ctx->auto_tuning == 3) {
		if (hardware_parame->rows != 1) {
			if (hardware_parame->value_s != NULL) {
				free(hardware_parame->value_s);
				hardware_parame->value_s = NULL;
			}
		}
	}

	return;
}