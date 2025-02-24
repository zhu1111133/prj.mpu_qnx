/**
 * Copyright 2023 <Copyright hobot>
 * @brief isp function test code entry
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
#include <argp.h>

#include "isp_test_utils.h"
#include "test_isp_common_data.h"
#include "test_isp_init.h"
#include "test_isp_src.h"
#include "test_isp_tuning.h"
#include "test_isp_collect_fb.h"
#include "hbplay_vin_isp.h"

#define INIT_DEINIT_LOOPS 1
#define RESTART_LOOPS 1
#define FEEDBACK_LOOP_MAX 1
#define DIFF_MD5 1

static void parse_arr_args_with_length(char* optarg, int* ret, int arr_length) {
    char* p = optarg, * d;
    int i = 0;
    test_vio_info("optarg %s", optarg);
    while (p && *p && i < arr_length) {
        d = strchr(p, ',');
        if (d)
            *d = '\0';
        ret[i] = atoi(p);
        i++;
        p = (d) ? (d + 1) : NULL;
    }
}

static void parse_char_arr_args(char* optarg, char** ret) {
    char* p = optarg, * d;
    int i = 0;
    test_vio_info("optarg %s", optarg);
    while (p && *p && i < MAX_PIPE) {
        d = strchr(p, ',');
        if (d)
            *d = '\0';
        ret[i] = p;
        i++;
        p = (d) ? (d + 1) : NULL;
    }
}

static void parse_arr_args(char* optarg, int* ret) {
    parse_arr_args_with_length(optarg, ret, MAX_PIPE);
}

static void test_parse_opts(int argc, char* argv[]) {
    int cmd_ret;
    while (1) {
        static const char short_opts[] = "v:c:C:M:m:d:n:j:S:l:i:r:f:E:u:B:I:P:Y:T:p:R:N:K:F:J:a:G:D:A:b:e:g:h:k:L:s:";
        static const struct option long_opts[] = {
		{ "vpm_cfg_file", 					1, 0, 'v'},
		{"cam_cfg_file",            		1, 0, 'c'},
		{"cam_index",      		         	1, 0, 'C'},
		{"vio_pipe_mask",   	        	1, 0, 'M'},
		{"cam_port_mask",         		  	1, 0, 'm'},
		{"need_dump",      		         	1, 0, 'd'},
		{ "pipeline", 						1, 0, 'n'},
		{ "output_dir", 					1, 0, 'j'},
		{ "hbplayer_show_pym", 				1, 0,  'S'},
		{ "get_data_loops", 				1, 0,  'l'},
		{ "isp_cfg_file", 					1, 0,  's'},
		{ "isp_index", 						1, 0,  'i'},
		{ "info_check", 					1, 0,  'r'},
		{ "func_type", 						1, 0,  'f'},
		{ "get_tuning", 					1, 0,  'E'},
		{ "ae_5bin_weight", 				1, 0,  'u'},
		{ "raw_caseid", 					1, 0,  'B'},
		{ "isp_raw_file", 					1, 0,  'I'},
		{ "static_param", 					1, 0,  'P'},
		{ "dynamic_param", 					1, 0,  'Y'},
		{ "isp_stability", 					1, 0,  'T'},
		{ "image_compare", 					1, 0,  'p'},
		{ "pym_show_layer", 				1, 0,  'R'},
		{ "auto_tuning", 					1, 0,  'N'},
		{ "tuning_cfg_file", 				1, 0,  'K'},
		{ "tuning_index", 					1, 0,  'F'},
		{ "tuning_val_index", 				1, 0,  'J'},
		{ "tuning_2a", 						1, 0,  'a'},
		{ "isp_printf_check", 				1, 0,  'G'},
		{ "data_type", 						1, 0,  'D'},
		{ "data_type_mask", 				1, 0,  'A'},
		{ "cond_time", 						1, 0,  'b'},
		{ "check_frameinfo", 				1, 0,  'e'},
		{ "fps", 							1, 0,  'g'},
		{ "isp_free_buf", 					1, 0,  'h'},
		{"init_deinit_loops", 				1, 0,  'k'},
		{"restart_loops", 					1, 0,  'L'},
		{"check_fps", 					 	1, 0, 1},
		{"dynamic_pause", 					1, 0, 2},
		{"hbplayer_show_isp", 				1, 0, 3},
		{"ae_awb_debug", 					1, 0, 4},
		{"solt_2a_info", 					1, 0, 5},
		{"check_frameid", 					1, 0, 6},
		{"feedback_loop", 					1, 0, 7},
		{"diff_md5",						1, 0, 8},
		{"x3c60_dgain",						1, 0, 9},
		{"gdc_layout_cfg",          		1, 0, 10},
		{"gdc_pipe_mask",          			1, 0, 11},
		{"gdc_api",                 		1, 0, 12},
		{"chroma_calculate",                1, 0, 13},
		{"isp_yuv_sensor",					1, 0, 14},
		{"isp_cur_lux",						1, 0, 15},
		{"trace_enable",					1, 0, 16},
		{"exit_on_error",           		1, 0, 17},
		{"benchmark_test",           		1, 0, 18},
		{NULL,                     			 0, 0, 0},
	};
        cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        switch (cmd_ret) {
	case 'v': 
		g_vio_ctx.vpm_cfg_file = optarg;
		break;
	case 'c': 
		g_vio_ctx.cam_cfg_file = optarg;
		break;
	case 'C': 
		g_vio_ctx.cam_index = atoi(optarg);
		break;
	case 'M': 
		g_vio_ctx.vio_pipe_mask = atoi(optarg);
		break;
	case 'm': 
		g_vio_ctx.cam_port_mask = atoi(optarg);
		break;
	case 'n': 
		g_vio_ctx.pipeline = atoi(optarg);
		break;
	case 'd': 
		g_vio_ctx.need_dump = atoi(optarg);
		break;
	case 'j': 
		g_vio_ctx.output_dir = optarg;
		break;
	case 'S': 
		g_vio_ctx.hbplayer_show_pym = atoi(optarg);
		break;
	case 'l': 
		g_vio_ctx.get_data_loops = atoi(optarg);
		break;
	case 's': 
		g_vio_ctx.isp_cfg_file = optarg;
		break;
	case 'i': 
		g_vio_ctx.isp_index = atoi(optarg);
		break;
	case 'r': 
		g_vio_ctx.info_check = atoi(optarg);
		break;
	case 'f': 
		g_vio_ctx.func_type = (func_type_selection_e)atoi(optarg);
		break;
	case 'E': 
		g_vio_ctx.get_tuning = atoi(optarg);
		break;
	case 'u': 
		g_vio_ctx.ae_5bin_weight = atoi(optarg);
		break;
	case 'B': 
		g_vio_ctx.raw_caseid = atoi(optarg);
		break;
	case 'I': 
		g_vio_ctx.isp_raw_file = optarg;
		break;
	case 'P': 
		g_vio_ctx.static_param = atoi(optarg);
		break;
	case 'Y': 
		g_vio_ctx.dynamic_param = atoi(optarg);
		break;
	case 'T': 
		g_vio_ctx.isp_stability = atoi(optarg);
		break;
	case 'p': 
		g_vio_ctx.image_compare = atoi(optarg);
		break;
	case 'R': 
		g_vio_ctx.pym_show_layer = atoi(optarg);
		break;
	case 'N': 
		g_vio_ctx.auto_tuning = atoi(optarg);
		break;
	case 'K': 
		g_vio_ctx.tuning_cfg_file = optarg;
		break;
	case 'F': 
		g_vio_ctx.tuning_index = atoi(optarg);
		break;
	case 'J': 
		g_vio_ctx.tuning_val_index = atoi(optarg);
		break;
	case 'a': 
		g_vio_ctx.tuning_2a = atoi(optarg);
		break;
	case 'G': 
		g_vio_ctx.isp_printf_check = atoi(optarg);
		default:
		break;
	case 'D': 
		g_vio_ctx.get_data_api = atoi(optarg);
		break;
	case 'A': 
		g_vio_ctx.data_type_mask = atoi(optarg);
		break;
	case 'b': 
		g_vio_ctx.cond_time = atoi(optarg);
		break;
	case 'e': 
		g_vio_ctx.check_frameinfo = atoi(optarg);
		break;
	case 'g': 
		parse_arr_args(optarg, g_vio_ctx.fps);
		break;
	case 'h': 
		g_vio_ctx.isp_free_buf = atoi(optarg);
		break;
	case 'k': 
		g_vio_ctx.init_deinit_loops = atoi(optarg);
		break;
	case 'L': 
		g_vio_ctx.restart_loops = atoi(optarg);
		break;
	case 1:
        g_vio_ctx.check_fps = atoi(optarg);
        test_vio_info("check_fps=%d", g_vio_ctx.check_fps);
        break;
	case 2:
        g_vio_ctx.dynamic_pause = atoi(optarg);
        test_vio_info("g_vio_ctx.dynamic_pause=%d", g_vio_ctx.dynamic_pause);
        break;
	case 3: 
		g_vio_ctx.hbplayer_show_isp = atoi(optarg);
		test_vio_info("g_vio_ctx.hbplayer_show_isp=%d", g_vio_ctx.hbplayer_show_isp);
		break;
	case 4: 
		g_vio_ctx.ae_awb_debug = atoi(optarg);
		test_vio_info("g_vio_ctx.ae_awb_debug=%d", g_vio_ctx.ae_awb_debug);
		break;
	case 5: 
		g_vio_ctx.solt_2a_info = atoi(optarg);
		test_vio_info("g_vio_ctx.solt_2a_info=%d", g_vio_ctx.solt_2a_info);
		break;
	case 6: 
		g_vio_ctx.check_frameid = atoi(optarg);
		test_vio_info("g_vio_ctx.check_frameid=%d", g_vio_ctx.check_frameid);
		break;
	case 7: 
		g_vio_ctx.feedback_loop = atoi(optarg);
		test_vio_info("g_vio_ctx.feedback_loop=%d", g_vio_ctx.feedback_loop);
		break;
	case 8: 
		g_vio_ctx.diff_md5 = atoi(optarg);
		test_vio_info("g_vio_ctx.diff_md5=%d", g_vio_ctx.diff_md5);
		break;
	case 9: 
		g_vio_ctx.x3c60_dgain = atoi(optarg);
		test_vio_info("g_vio_ctx.x3c60_dgain=%d", g_vio_ctx.x3c60_dgain);
		break;
	case 10: 
		parse_char_arr_args(optarg, g_vio_ctx.gdc_layout_cfg);
		break;
	case 11: 
		g_vio_ctx.gdc_pipe_mask = atoi(optarg);
		test_vio_info("g_vio_ctx.gdc_pipe_mask=%d", g_vio_ctx.gdc_pipe_mask);
		break;
	case 12: 
		parse_arr_args(optarg, g_vio_ctx.gdc_api);
		break;
	case 13: 
		g_vio_ctx.chroma_calculate = atoi(optarg);
		test_vio_info("g_vio_ctx.chroma_calculate=%d", g_vio_ctx.chroma_calculate);
		break;
	case 14: 
		g_vio_ctx.isp_yuv_sensor = atoi(optarg);
		test_vio_info("g_vio_ctx.isp_yuv_sensor=%d", g_vio_ctx.isp_yuv_sensor);
		break;
	case 15: 
		g_vio_ctx.isp_cur_lux = atoi(optarg);
		test_vio_info("g_vio_ctx.isp_cur_lux=%d", g_vio_ctx.isp_cur_lux);
		break;
	case 16: 
		g_vio_ctx.trace_enable  = atoi(optarg);
		test_vio_info("g_vio_ctx.trace_enable=%d", g_vio_ctx.trace_enable);
		break;
	case 17: 
		g_vio_ctx.exit_on_error  = atoi(optarg);
		test_vio_info("g_vio_ctx.exit_on_error =%d", g_vio_ctx.exit_on_error );
		break;
	case 18: 
		g_vio_ctx.benchmark_test  = atoi(optarg);
		test_vio_info("g_vio_ctx.benchmark_test =%d", g_vio_ctx.benchmark_test );
		break;
        }
    }
}


int main(int argc, char **argv)
{
	int32_t		   ret = -1;
	uint32_t	   i = 0;

	test_isp_context_t isp_ctx[FIRMWARE_CONTEXT_NUMBER] = { 0 };
	//struct argp	   argp = { options, parse_opt, 0, 0 };

	memset(&g_vio_ctx, 0, sizeof(vio_test_common_context_s));
	// Parse command line arguments
	//argp_parse(&argp, argc, argv, 0, 0, 0);

	g_vio_ctx.init_deinit_loops = INIT_DEINIT_LOOPS;
	g_vio_ctx.restart_loops = RESTART_LOOPS;
	g_vio_ctx.cond_time = DEFAULT_COND_TIME;
	g_vio_ctx.feedback_loop = FEEDBACK_LOOP_MAX;
	g_vio_ctx.feedback_loop = DIFF_MD5;
	g_vio_ctx.trace_enable = 1;
	g_vio_ctx.exit_on_error = 1;

	preheat_trace_cmd();

	for (int i = 0; i < MAX_PIPE; i++){
        g_vio_ctx.fps[i] = DEFAULT_FPS;
    }

	test_parse_opts(argc, argv);

	// example Initialize user configuration
	ret = init_isp_ctx(isp_ctx, &g_vio_ctx, &g_tuning_ctx, &g_calib_parame,
			   &g_command_parame, &g_hardware_parame);
	if (ret) {
		test_vio_err("init isp ctx ret=%d.\n", ret);
		return ret;
	}

	if((g_vio_ctx.trace_enable == 1) && (g_vio_ctx.benchmark_test == 0)){
        start_vio_trace();
    }

	for (int L = 0; L < g_vio_ctx.init_deinit_loops; L++) {
		if(g_vio_ctx.init_deinit_loops > 2){
			test_vio_info("L = %d < g_vio_ctx.init_deinit_loops=%d.\n", L, g_vio_ctx.init_deinit_loops);
		}
		if(g_vio_ctx.benchmark_test == 0){
			ret = initVIO(&g_vio_ctx);
        	if (ret != 0) {
				if(g_vio_ctx.trace_enable == 1){
                    extract_trace();
                }
                if (g_vio_ctx.exit_on_error == 0){
                    endless_loop();
                } else {
                    break;
                }
			}
		}
        
		 for (int j = 0; j < g_vio_ctx.restart_loops; j++) {
			if(g_vio_ctx.restart_loops > 2){
				test_vio_info("j = %d < g_vio_ctx.restart_loops=%d.\n", j,g_vio_ctx.restart_loops);
			}
            ret = startVIO(&g_vio_ctx);
            if(ret != 0) {
                if(g_vio_ctx.trace_enable == 1){
                    extract_trace();
                }
                if (g_vio_ctx.exit_on_error == 0){
                    endless_loop();
                } else {
                    break;
                }
            }
		// Start cam after the thread that gets the data starts
	if (g_vio_ctx.cam_port_mask) {
		for (int i = 0; i < (int)FIRMWARE_CONTEXT_NUMBER; i++) {
			if (g_vio_ctx.cam_port_mask & BIT(i)) {
				ret = hb_cam_start(i);
				if (ret) {
					test_vio_err(
						"start camera(%d) ret=%d.\n", i,
						ret);
					//hb_cam_deinit(g_vio_ctx.cam_index);
					//hb_vio_deinit();
					//goto RELE_MEM;
					return ret;
				}
				test_vio_info("cam_start(%d) ret=%d.\n", i,
						ret);
			}
		}
	}

	// Start with the corresponding thread according to the function option
	for (i = 0; i < (int)FIRMWARE_CONTEXT_NUMBER; i++) {
		if (g_vio_ctx.pipeline & BIT(i)) {
			if (g_vio_ctx.func_type & RUN_FUNC_GET_ISP ||
			    g_vio_ctx.func_type & RUN_FUNC_ISP_FB_GET_ISP ||
			    g_vio_ctx.func_type & RUN_FUNC_ISP_FB_GET_PYM) {
				ret = pthread_create(&isp_ctx[i].thread, NULL,
						     test_isp_src_thread,
						     (void *)&isp_ctx[i]);
			}
			if (g_vio_ctx.func_type & RUN_FUNC_GET_ISP_TUNING ||
			    g_vio_ctx.func_type & RUN_FUNC_AUTO_TUNING) {
				ret = pthread_create(&isp_ctx[i].thread, NULL,
						     test_isp_tuning_thread,
						     (void *)&isp_ctx[i]);
			}
			if (g_vio_ctx.func_type & RUN_FUNC_GET_RAW_CONTEXT ||
			    g_vio_ctx.func_type & RUN_FUNC_FB_RAW_CONTEXT ||
			    g_vio_ctx.func_type & RUN_FUNC_GET_RAW_AE ||
			    g_vio_ctx.func_type & RUN_FUNC_FB_RAW_AE) {
				ret = pthread_create(&isp_ctx[i].thread, NULL,
						     test_isp_collect_fb_thread,
						     (void *)&isp_ctx[i]);
			}
			if (ret) {
				test_vio_err(
					"pipe_id(%d) create thread ret=%d.\n",
					i, ret);
				goto RELE_MEM;
			}
		}
	}

	for (i = 0; i < (int)FIRMWARE_CONTEXT_NUMBER; i++) {
		if (g_vio_ctx.pipeline & BIT(i)) {
			pthread_join(isp_ctx[i].thread, &isp_ctx[i].retval);
			test_vio_info(
				"pipe_id(%d) test isp thread(%lu)---return(%ld).\n",
				i, isp_ctx[i].thread,
				(intptr_t)isp_ctx[i].retval);
		}
	}

	for (i = 0; i < (int)FIRMWARE_CONTEXT_NUMBER; i++) {
		if (g_vio_ctx.pipeline & BIT(i)) {
			if (isp_ctx[i].error_num) {
				test_vio_err("isp_ctx[%d].error_num=%d.\n", i,
					      isp_ctx[i].error_num);
			}
		}
	}

	// Release vps resources
	stopVIO(&g_vio_ctx);
	}
	deinitVIO(&g_vio_ctx);
	}

RELE_MEM:
	deinit_isp_ctx(&g_vio_ctx, &g_calib_parame, &g_hardware_parame);

	return 0;
}
