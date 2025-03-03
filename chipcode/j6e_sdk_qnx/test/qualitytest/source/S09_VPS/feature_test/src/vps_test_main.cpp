#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <getopt.h>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"

#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "vps_test.h"
#include "stitch_test.h"
#include "hb_videostitch_interface.h"
#include "vpfhl_pym_test.h"
#include "vpfhl_gdc_test.h"
#include "vpfhl_sth_test.h"

#include "multi_process.h"

static int keep_original_arr_args = 0;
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

static void parse_arr_args(char* optarg, int* ret) {
    parse_arr_args_with_length(optarg, ret, MAX_PIPE);
}

static void init_test_ctx(void){
    memset(&vio_ctx, 0, sizeof(vio_ctx));
    memset(&vps_ctx, 0, sizeof(vps_ctx));
    vio_ctx.data_type_mask = GET_DATA_PYM_V3_MASK;
    vio_ctx.get_data_loops = DEFAULT_GET_DATA_LOOPS;
    vps_ctx.init_deinit_loops = DEFAULT_LOOPS;
    vps_ctx.restart_loops = DEFAULT_LOOPS;
    vps_ctx.cond_time = DEFAULT_COND_TIME;
    vps_ctx.get_retry_num = DEFAULT_RETRY_NUM;
    vps_ctx.get_data_api = USE_GET_DATA; 
    vps_ctx.datatype_mask[0] = GET_DATA_PYM_V3_MASK;
    vps_ctx.info_check = -1;
    vps_ctx.img_compare = 1;
    vps_ctx.push_data_rate = 1;
    vps_ctx.try_cam_reset = 1;
    vps_ctx.trace_enable = 1;
    vps_ctx.exit_on_error = 1;
    for (int i = 0; i < MAX_PIPE; i++){
        vps_ctx.fps[i] = DEFAULT_FPS;
        vps_ctx.pym_hw_id[i] = -1;
    }
    for(int i = 0; i < MAX_ROI_INFO_NUM; i++){
        vps_ctx.pym_roi_info[i] = -1;
    }
    vps_ctx.pym_ds_roi_en = MAX_DS_ROI_EN;
}

static int get_int_arr_length(int* arr, int size){
    int i;
    for (i = size - 1; i >= 0; i--) {
        if (arr[i] != 0) {
            return i + 1;
        }
    }
    return -1; 
}

static int get_fps_int_arr_length(int* arr, int size){
    int i;
    for (i = size - 1; i >= 0; i--) {
        if (arr[i] != 30) {
            return i + 1;
        }
    }
    return -1; 
}

static int get_char_arr_length(char** arr, int size){
    int i;
    for (i = size - 1; i >= 0; i--) {
        if (arr[i] != NULL) {
            return i + 1;
        }
    }
    return -1; 
}

static int get_highest_pipe_id(int mask){
    int result = -1;
    for(int i = 0; i < MAX_PIPE; i++){
        if(BIT(i) & mask){
            result = i;
        }
    }
    return result;
}

static void handle_int_arr(int length, int pipe_num, int highest_pipe, int valid_pipe_mask, int* arr){
    if (length == -1){
        return;
    }
    if(length < pipe_num){
        for(int i = length - 1; i < MAX_PIPE; i++){
            if(BIT(i) & valid_pipe_mask){
                arr[i] = arr[length - 1];
            }
        }
    } else if (length == pipe_num) {
        int tmp_arr[MAX_PIPE];
        memcpy(tmp_arr, arr, sizeof(int) * MAX_PIPE);
        if (highest_pipe + 1 > pipe_num) {
            int j = 0;
            for(int i = 0; i < MAX_PIPE; i++){
                if(BIT(i) & valid_pipe_mask){
                    arr[i] = tmp_arr[j];
                    j++;
                } else {
                    arr[i] = 0;
                }
            }
        }
    }
}

static void handle_char_arr(int length, int pipe_num, int highest_pipe, int valid_pipe_mask, char** arr){
    if (length == -1){
        return;
    }
    if(length < pipe_num){
        for(int i = length - 1; i < MAX_PIPE; i++){
            if(BIT(i) & valid_pipe_mask){
                arr[i] = arr[length - 1];
            }
        }
    } else if (length == pipe_num) {
        char* tmp_arr[MAX_PIPE];
        memcpy(tmp_arr, arr, sizeof(char*) * MAX_PIPE);
        if (highest_pipe + 1 > pipe_num) {
            int j = 0;
            for(int i = 0; i < MAX_PIPE; i++){
                if(BIT(i) & valid_pipe_mask){
                    arr[i] = tmp_arr[j];
                    j++;
                } else {
                    arr[i] = NULL;
                }
            }
        }
    } 
    
}

static void process_arr_args(void){
    int get_data_pipe_num = count_pipe_num(vps_ctx.get_data_pipe_mask);
    int fb_pipe_num = count_pipe_num(vps_ctx.fb_pym_pipe_mask | vps_ctx.fb_gdc_pipe_mask | vps_ctx.fb_ynr_pipe_mask);
    int gdc_pipe_num = count_pipe_num(vps_ctx.fb_gdc_pipe_mask | vps_ctx.gdc_pipe_mask);

    int fb_input_file_len = get_char_arr_length(vps_ctx.fb_input_file, MAX_PIPE);
    int gdc_layout_cfg_len = get_char_arr_length(vps_ctx.gdc_layout_cfg, MAX_PIPE);
    int gdc_api_len = get_int_arr_length(vps_ctx.gdc_api, MAX_PIPE);
    int gdc_rotate_len = get_int_arr_length(vps_ctx.gdc_rotate, MAX_PIPE);
    int fps_len = get_fps_int_arr_length(vps_ctx.fps, MAX_PIPE);
    int datatype_len = get_int_arr_length(vps_ctx.datatype_mask, MAX_PIPE);
    
    int get_data_highest_pipe_id = get_highest_pipe_id(vps_ctx.get_data_pipe_mask);
    int fb_highest_pipe_id = get_highest_pipe_id(vps_ctx.fb_pym_pipe_mask | vps_ctx.fb_gdc_pipe_mask);
    int gdc_highest_pipe_id = get_highest_pipe_id(vps_ctx.fb_gdc_pipe_mask | vps_ctx.gdc_pipe_mask);

    handle_char_arr(fb_input_file_len, fb_pipe_num, fb_highest_pipe_id, (vps_ctx.fb_pym_pipe_mask | vps_ctx.fb_gdc_pipe_mask | vps_ctx.fb_ynr_pipe_mask), vps_ctx.fb_input_file);
    handle_char_arr(gdc_layout_cfg_len, gdc_pipe_num, gdc_highest_pipe_id, (vps_ctx.fb_gdc_pipe_mask | vps_ctx.gdc_pipe_mask), vps_ctx.gdc_layout_cfg);
    handle_int_arr(gdc_api_len, gdc_pipe_num, gdc_highest_pipe_id, (vps_ctx.fb_gdc_pipe_mask | vps_ctx.gdc_pipe_mask), vps_ctx.gdc_api);
    handle_int_arr(gdc_rotate_len, gdc_pipe_num, gdc_highest_pipe_id, (vps_ctx.fb_gdc_pipe_mask | vps_ctx.gdc_pipe_mask), vps_ctx.gdc_rotate);
    handle_int_arr(fps_len, get_data_pipe_num, get_data_highest_pipe_id, vps_ctx.get_data_pipe_mask, vps_ctx.fps);
    handle_int_arr(datatype_len, get_data_pipe_num, get_data_highest_pipe_id, vps_ctx.get_data_pipe_mask, vps_ctx.datatype_mask);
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

static void test_parse_opts(int argc, char* argv[]) {
    int cmd_ret;
    while (1) {
        static const char short_opts[] = "v:c:i:m:n:d:p:g:u:t:hX";
        static const struct option long_opts[] = {
                {"vpm_cfg_file",            1, 0, 'v'},
                {"cam_cfg_file",            1, 0, 'c'},
                {"cam_index",               1, 0, 'i'},
                {"vio_pipe_mask",           1, 0, 'm'},
                {"cam_port_mask",           1, 0, 'n'},
                {"need_dump",               1, 0, 'd'},
                {"hbplayer",                1, 0, 'p'},
                {"get_data_loops",          1, 0, 'g'},
                {"data_type_mask",          1, 0, 'u'},
                {"run_time",                1, 0, 't'},
                {"help",                    0, 0, 'h'},
                {"keep_original_arr_args",  0, 0, 'X'},
                {"fb_pym_pipe_mask",        1, 0, 1},
                {"fb_ynr_pipe_mask",        1, 0, 2},
                {"fb_gdc_pipe_mask",        1, 0, 3},
                {"get_data_pipe_mask",      1, 0, 4},
                {"fb_input_file",           1, 0, 5},
                {"gdc_pipe_mask",           1, 0, 6},
                {"gdc_api",                 1, 0, 7},
                {"gdc_layout_cfg",          1, 0, 8},
                {"gdc_rotate",              1, 0, 9},
                {"get_data_api",            1, 0, 10},
                {"cond_time",               1, 0, 11},
                {"fps",                     1, 0, 12},
                {"get_retry_num",           1, 0, 13},
                {"fb_input_width",          1, 0, 14},
                {"fb_input_height",         1, 0, 15},
                {"gdc_output_width",        1, 0, 16},
                {"gdc_output_height",       1, 0, 17},
                {"usr_alloc_src_buf",       1, 0, 18},
                {"gdc_id",                  1, 0, 19},
                {"init_deinit_loops",       1, 0, 20},
                {"restart_loops",           1, 0, 21},
                {"fb_sth_pipe_mask",        1, 0, 22},
                {"sth_test_case",           1, 0, 23},
                {"sth_cfg_file",            1, 0, 24},
                {"sth_work_mode",           1, 0, 25},
                {"get_consecutively_num",   1, 0, 26},
                {"ignore_frameinfo_check",  1, 0, 27},
                {"isp_run_pym_mask",        1, 0, 28},
                {"cim_run_pym_mask",        1, 0, 29},
                {"get_pym_run_gdc_mask",    1, 0, 30},
                {"pym_trans_layer",         1, 0, 31},
                {"run_gdc_pipe_id",         1, 0, 32},
                {"adv_user_decouple_test",  1, 0, 33},
                {"run_post_process",        1, 0, 34},
                {"sth_post_process_pipe",   1, 0, 35},
                {"gdc_cfg_bin",             1, 0, 36},
                {"pym_hw_id",               1, 0, 37},
                {"pym_vpfhl_test_mode",     1, 0, 38},
                {"pym_roi_info",            1, 0, 39},
                {"pym_vpfhl_mask",          1, 0, 40},
                {"pym_ds_roi_en",           1, 0, 41},
                {"get_data_mult_thread",    1, 0, 42},
                {"get_2a_pipe_mask",        1, 0, 43},
                {"info_check",              1, 0, 44},
                {"calc_memcpy_time",        1, 0, 45},
                {"usr_alloc_dst_buf",       1, 0, 46},
                {"gdc_vpfhl_test_mode",     1, 0, 47},
                {"gdc_vpfhl_mask",          1, 0, 48},
                {"get_param_pipe_mask",     1, 0, 49},
                {"multi_process_config",    1, 0, 50},
                {"img_compare",             1, 0, 51},
                {"sleep_before_get_data",   1, 0, 52},
                {"fb_isp_pipe_mask",        1, 0, 53},
                {"partial_enable",          1, 0, 54},
                {"sth_vpfhl_test_mode",     1, 0, 55},
                {"sth_vpfhl_mask",          1, 0, 56},
                {"check_isp_pym_frameid",   1, 0, 57},
                {"sleep_during_get_data",   1, 0, 58},
                {"push_data_rate",          1, 0, 59},
                {"enable_pwr_cb",           1, 0, 60},
                {"try_cam_reset",           1, 0, 61},
                {"benchmark_test",          1, 0, 62},
                {"trace_enable",            1, 0, 63},
                {"exit_on_error",           1, 0, 64},
                {NULL,                      0, 0, 0},
        };
        cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        switch (cmd_ret) {
        case 'v':
            vio_ctx.vpm_cfg_file = optarg;
            break;
        case 'c':
            vio_ctx.cam_cfg_file = optarg;
            break;
        case 'i':
            vio_ctx.cam_index = atoi(optarg);
            break;
        case 'm':
            vio_ctx.vio_pipe_mask = atoi(optarg);
            break;
        case 'n':
            vio_ctx.cam_port_mask = atoi(optarg);
            break;
        case 'd':
            vio_ctx.need_dump = atoi(optarg);
            break;
        case 'p':
            vio_ctx.hbplayer_show = atoi(optarg);
            break;
        case 'g':
            vio_ctx.get_data_loops = atoi(optarg);
            break;
        case 'u':
            parse_arr_args(optarg, vps_ctx.datatype_mask);
            break;
        case 't':
            vio_ctx.run_time = atoi(optarg);
            break;
        case 'X':
            keep_original_arr_args = 1;
            break;
        case 1:
            vps_ctx.fb_pym_pipe_mask = atoi(optarg);
            break;
        case 2:
            vps_ctx.fb_ynr_pipe_mask = atoi(optarg);
            break;
        case 3:
            vps_ctx.fb_gdc_pipe_mask = atoi(optarg);
            break;
        case 4:
            vps_ctx.get_data_pipe_mask = atoi(optarg);
            break;
        case 5:
            parse_char_arr_args(optarg, vps_ctx.fb_input_file);
            break;
        case 6:
            vps_ctx.gdc_pipe_mask = atoi(optarg);
            break;
        case 7:
            parse_arr_args(optarg, vps_ctx.gdc_api);
            break;
        case 8:
            parse_char_arr_args(optarg, vps_ctx.gdc_layout_cfg);
            break;
        case 9:
            parse_arr_args(optarg, vps_ctx.gdc_rotate);
            break;
        case 10:
            vps_ctx.get_data_api = atoi(optarg);
            break;
        case 11:
            vps_ctx.cond_time = atoi(optarg);
            break;
        case 12:
            parse_arr_args(optarg, vps_ctx.fps);
            break;
        case 13:
            vps_ctx.get_retry_num = atoi(optarg);
            break;
        case 14:
            parse_arr_args(optarg, vps_ctx.fb_input_width);
            break;
        case 15:
            parse_arr_args(optarg, vps_ctx.fb_input_height);
            break;
        case 16:
            parse_arr_args(optarg, vps_ctx.gdc_output_width);
            break;
        case 17:
            parse_arr_args(optarg, vps_ctx.gdc_output_height);
            break;
        case 18:
            parse_arr_args(optarg, vps_ctx.usr_alloc_src_buf);
            break;
        case 19:
            parse_arr_args(optarg, vps_ctx.gdc_id);
            break;
        case 20:
            vps_ctx.init_deinit_loops = atoi(optarg);
            break;
        case 21:
            vps_ctx.restart_loops = atoi(optarg);
            break;
        case 22:
            vps_ctx.fb_sth_pipe_mask = atoi(optarg);
            break;
        case 23:
            vps_ctx.sth_test_case = atoi(optarg);
            break;
        case 24:
            parse_char_arr_args(optarg, vps_ctx.sth_cfg_file);
            break;
        case 25:
            vps_ctx.sth_work_mode = atoi(optarg);
            break;
        case 26:
            vps_ctx.get_consecutively_num = atoi(optarg);
            break;
        case 27:
            vps_ctx.ignore_frameinfo_check = atoi(optarg);
            break;
        case 28:
            vps_ctx.isp_run_pym_mask = atoi(optarg);
            break;
        case 29:
            vps_ctx.cim_run_pym_mask = atoi(optarg);
            break;
        case 30:
            vps_ctx.get_pym_run_gdc_mask = atoi(optarg);
            break;
        case 31:
            parse_arr_args(optarg, vps_ctx.pym_trans_layer);
            break;
        case 32:
            vps_ctx.run_gdc_pipe_id = atoi(optarg);
            break;
        case 33:
            vps_ctx.adv_user_decouple_test = atoi(optarg);
            break;
        case 34:
            vps_ctx.run_post_process = atoi(optarg);
            break;
        case 35:
            vps_ctx.sth_post_process_pipe = atoi(optarg);
            break;
        case 36:
            parse_char_arr_args(optarg, vps_ctx.gdc_cfg_bin);
            break;
        case 37:
            parse_arr_args(optarg, vps_ctx.pym_hw_id);
            break;
        case 38:
            vps_ctx.pym_vpfhl_test_mode = atoi(optarg);
            break;
        case 39:
            parse_arr_args_with_length(optarg, vps_ctx.pym_roi_info, MAX_ROI_INFO_NUM);
            break;
        case 40:
            vps_ctx.pym_vpfhl_mask = atoi(optarg);
            break;
        case 41:
            vps_ctx.pym_ds_roi_en = atoi(optarg);
            break;
        case 42:
            vps_ctx.get_data_mult_thread = atoi(optarg);
            break;
        case 43:
            vps_ctx.get_2a_pipe_mask = atoi(optarg);
            break;
        case 44:
            vps_ctx.info_check = atoi(optarg);
            break;
        case 45:
            vps_ctx.calc_memcpy_time = atoi(optarg);
            break;
        case 46:
            vps_ctx.usr_alloc_dst_buf = atoi(optarg);
            break;
        case 47:
            vps_ctx.gdc_vpfhl_test_mode = atoi(optarg);
            break;
        case 48:
            vps_ctx.gdc_vpfhl_mask = atoi(optarg);
            break;
        case 49:
            vps_ctx.get_param_pipe_mask = atoi(optarg);
            break;
        case 50:
            vps_ctx.multi_process_config = optarg;
            break;
        case 51:
            vps_ctx.img_compare = atoi(optarg);
            break;
        case 52:
            vps_ctx.sleep_before_get_data = atoi(optarg);
            break;
        case 53:
            vps_ctx.fb_isp_pipe_mask = atoi(optarg);
            break;
        case 54:
            vps_ctx.partial_enable = atoi(optarg);
            break;
        case 55:
            vps_ctx.sth_vpfhl_test_mode = atoi(optarg);
            break;
        case 56:
            vps_ctx.sth_vpfhl_mask = atoi(optarg);
            break;
        case 57:
            vps_ctx.check_isp_pym_frameid = atoi(optarg);
            break;
        case 58:
            vps_ctx.sleep_during_get_data = atoi(optarg);
            break;
        case 59:
            vps_ctx.push_data_rate = atoi(optarg);
            break;
        case 60:
            vps_ctx.enable_pwr_cb = atoi(optarg);
            break;
        case 61:
            vps_ctx.try_cam_reset = atoi(optarg);
            break;
        case 62:
            vps_ctx.benchmark_test = atoi(optarg);
            break;
        case 63:
            vps_ctx.trace_enable = atoi(optarg);
            break;
        case 64:
            vps_ctx.exit_on_error = atoi(optarg);
            break;
        default:
            test_vio_info("%d", argc);
            break;
        }
    }
}

static void init_thread_info(test_thread_info_t* info){

    work_mapping_t mappings[] = {
        {vps_ctx.fb_ynr_pipe_mask, FILLBACK_YNR},
        {vps_ctx.fb_pym_pipe_mask, FILLBACK_PYM},
        {vps_ctx.fb_gdc_pipe_mask, FILLBACK_GDC},
        {vps_ctx.get_data_pipe_mask, GET_DATA},  
        {vps_ctx.fb_sth_pipe_mask, FILLBACK_STITCH},
        {vps_ctx.pym_vpfhl_mask, VPFHL_PYM},
        {vps_ctx.gdc_vpfhl_mask, VPFHL_GDC},
        {vps_ctx.sth_vpfhl_mask, VPFHL_STITCH},
        {vps_ctx.fb_isp_pipe_mask, FILLBACK_ISP},
        {0, THREAD_WORK_DEFAULT}  
    };

    for (int i = 0; i < MAX_PIPE; i++) {
        (info + i)->pipe_id = i;
        (info + i)->work = THREAD_WORK_DEFAULT;

        for (int j = 0; j < MAX_THREAD_WORK; j++) {
            if (BIT(i) & mappings[j].mask) {
                (info + i)->work = mappings[j].work;
                if (mappings[j].work == GET_DATA) {
                    (info + i)->get_data_type_mask = vps_ctx.datatype_mask[i];
                }
                break;  
            }
        }
    }

}

static int vio_start(int pipe_id){
    int ret = 0;
    struct timespec tp_1, tp_2;
    if (vio_ctx.vio_pipe_mask & BIT(pipe_id)){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_vio_start_pipeline(pipe_id);
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_vio_start_pipeline(%d) failed... ret=%d", pipe_id, ret);
            return ret;
        } else {
            test_vio_info("hb_vio_start_pipeline(%d) success, time cost %ld ms", pipe_id, time_cost(tp_1, tp_2, MILLISECOND));
        }
    }

    if (vio_ctx.cam_port_mask & BIT(pipe_id)){
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_1);
        ret = hb_cam_start(pipe_id);
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp_2);
        if(ret != 0){
            test_vio_err("hb_cam_start(%d) failed... ret=%d", pipe_id, ret);
            return ret;
        } else {
            test_vio_info("hb_cam_start(%d) success, time cost %ld ms", pipe_id, time_cost(tp_1, tp_2, MILLISECOND));
        }

    }
    
    return ret;
    

}

void run_post_process_thread(test_thread_info_t* thread_info, multi_process_cmd_t* multi_process_cmd,
                                multi_process_ctx_t* multi_process_ctx){
    pthread_t stitch_process_tid;

    for(int i = 0; i < MAX_POST_PROCESS; i++){
        if(vps_ctx.run_post_process & BIT(i)){
            if(i == POST_PROCESS_STITCH){
                pthread_create(&stitch_process_tid, NULL, stitch_process_thread, (void*)vps_ctx.buf_ctl);
            }
        }
    }

// multi_process thread_create
#ifdef MULTI_PROCESS
	for (int k = 0, f = 0; k < MAX_PIPE; k++) {
		if (thread_info[k].work != 0) {
			if (multi_process_cmd->run_post_process[f] > 0) {
				multi_process_config_pipeline(
					multi_process_cmd,
					&multi_process_ctx[k],
					vps_ctx.buf_ctl[k], k, f);
				pthread_create(
					&(thread_info[k].post_process_tid),
					NULL, run_multi_post_process_thread,
					(void *)(&multi_process_ctx[k]));
			}
			f++;
		}
	}
	// multi_process join
	for (int k = 0, f = 0; k < MAX_PIPE; k++) {
		if (thread_info[k].work != 0) {
			if (multi_process_cmd->run_post_process[f] > 0) {
				pthread_join(thread_info[k].post_process_tid,
					     NULL);
				multi_process_release_pipeline(
					&multi_process_ctx[k]);
			}
			f++;
		}
	}
#endif

    for(int i = 0; i < MAX_POST_PROCESS; i++){
        if(vps_ctx.run_post_process & BIT(i)){
            if(i == POST_PROCESS_STITCH){
                pthread_join(stitch_process_tid, NULL);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    int ret = 0;
    test_thread_info_t thread_info[MAX_PIPE];
    uint32_t buf_ctl_num = 6;
    struct hb_power_cb_handle* pwr_cb_handle;

	// multi_process
#ifdef MULTI_PROCESS
	vps_ctx.multi_process_config = NULL;
	multi_process_cmd_t multi_process_cmd;
	multi_process_ctx_t multi_process_ctx[MAX_PIPE];
	// memset((void*)&multi_process_cmd, 0x0, sizeof(multi_process_cmd_t));
	memset(multi_process_ctx, 0x0, sizeof(multi_process_ctx_t) * MAX_PIPE);
#endif

	init_test_ctx();
	test_parse_opts(argc, argv);
    if(keep_original_arr_args == 0){
		process_arr_args();
	}
	ret = hb_mem_module_open();
	if (ret != 0) {
		test_vio_err("hb_mem_module open fail error code is %d", ret);
		return -1;
	}

    if((vps_ctx.trace_enable == 1) && (vps_ctx.benchmark_test == 0)){
        start_vio_trace();
    }

    g_test_running = 1;
    if (vps_ctx.enable_pwr_cb == 1){
        pwr_cb_handle = hb_powerctl_register_notify(vps_pwr_callback, NULL);
        if(!pwr_cb_handle){
            test_vio_warn("pwr call back register failed");
        } else {
            test_vio_info("pwr call back register success");
        }
    }
    

    int mult_flag = get_vio_multi_flag();

	// multi_process prepare cmd
#ifdef MULTI_PROCESS
	if (vps_ctx.multi_process_config != NULL) {
		ret = prepare_multi_process_cmd(&multi_process_cmd,
						vps_ctx.multi_process_config);
		if (ret) {
			return -1;
		}
		if (multi_process_cmd.enable_bpu) {
			ret = bpu_process_init(&multi_process_cmd.bpu_cmd,
					       &multi_process_cmd.bpu_obj);
			if (ret) {
				return -1;
			}
		}
		if (multi_process_cmd.enable_idu &&
		    !multi_process_cmd.idu_cmd.vps_bind_idu) {
			ret = idu_process_init(
				multi_process_cmd.idu_cmd.idu_id_mask,
				multi_process_cmd.idu_cmd.idu_config);
			if (ret) {
				return -1;
			}
		}
        buf_ctl_num = multi_process_cmd.buf_ctl_num;
	}
#endif

    if (vio_ctx.cam_port_mask != 0) {
        ret = hb_vio_cfg_check(vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index);
        if (ret != 0) {
            test_vio_err("hb_vps_cfg_check(%s, %s, %d) failed... ret=%d", 
                vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index, ret);
            return -1;
        } else {
            test_vio_info("hb_vps_cfg_check(%s, %s, %d) ok...", 
                vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index);
        }
    }
    test_vio_keyinfo("cam_cfg_file = %s", vio_ctx.cam_cfg_file);
    test_vio_keyinfo("vio_cfg_file = %s", vio_ctx.vpm_cfg_file);
    pthread_t frame_drop_cnt_tid;
    if(vps_ctx.benchmark_test == 0){
        struct timespec start_time_tp;
        (void)clock_gettime(CLOCK_MONOTONIC, &start_time_tp);
        pthread_create(&frame_drop_cnt_tid, NULL, frame_drop_cnt_thread, (void*)&start_time_tp);
        struct sigaction sa;
        sa.sa_handler = sig_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;
        if (sigaction(SIGTERM, &sa, NULL) == -1 || sigaction(SIGINT, &sa, NULL) == -1){
            test_vio_err("sigaction failed...");
        }
    }

	for (int i = 0; i < vps_ctx.init_deinit_loops; i++) {
        if (vps_ctx.partial_enable == 0){
            ret = vio_cam_setup(vio_ctx, VIO_INIT | CAM_INIT);
            if(ret != 0) {
                if(vps_ctx.trace_enable == 1){
                    extract_trace();
                }
                if (vps_ctx.exit_on_error == 0){
                    endless_loop();
                } else {
                    break;
                }
            }
        }
        vps_test_setup();
        for (int j = 0; j < vps_ctx.restart_loops; j++) {
            // if (vps_ctx.partial_enable == 0){
            //     ret = vio_cam_setup(vio_ctx, VIO_START | CAM_START);
            //     if(ret != 0) break;
            // }
            g_test_running = 1;
            memset(thread_info, 0, sizeof(test_thread_info_t) * MAX_PIPE);
            init_thread_info(thread_info);
            if(mult_flag == 1){    // if enable vio_service, start all pipe before get data
                ret = vio_cam_setup(vio_ctx, VIO_START | CAM_START);
                if(ret != 0) break;
            }
            for(int k = 0; k < MAX_PIPE; k++){
                if ((vio_ctx.vio_pipe_mask & BIT(k)) && (vps_ctx.partial_enable == 0) && (mult_flag == 0)){
                    ret = vio_start(k);
                    if(ret != 0) {
                        if(vps_ctx.trace_enable == 1){
                            extract_trace();
                        }
                        if (vps_ctx.exit_on_error == 0){
                            endless_loop();
                        } else {
                            break;
                        }
                    }
                }
                if(thread_info[k].work != 0){
                    if(vps_ctx.run_post_process > 0){
                        vps_ctx.buf_ctl[k] = buf_trans_controler_init(k, HB_VIO_GDC_DATA, buf_ctl_num);
                    }
                    pthread_create(&(thread_info[k].tid), NULL, 
                        vps_test_thread, (void*)(&thread_info[k]));
                }
            }
            if(vps_ctx.run_post_process > 0){
                #ifdef MULTI_PROCESS
                    run_post_process_thread(thread_info, &multi_process_cmd, multi_process_ctx);
                #else
                    run_post_process_thread(NULL, NULL, NULL);
                #endif
            }

            for (int k = 0; k < MAX_PIPE; k++) {
                if(thread_info[k].work != 0){
                    pthread_join(thread_info[k].tid, NULL);
                    if(vps_ctx.run_post_process > 0){
                        buf_trans_controler_deinit(vps_ctx.buf_ctl[k]);
                    }
                }
            }
            if (vps_ctx.partial_enable == 0)
			    vio_cam_teardown(vio_ctx, VIO_STOP | CAM_STOP);
            g_test_running = 0;
		}
		vps_test_teardown();
        if (vps_ctx.partial_enable == 0)
		    vio_cam_teardown(vio_ctx, VIO_DEINIT | CAM_DEINIT);
	}

    if(vps_ctx.benchmark_test == 0){
        g_timer_terminate_flag = 1;
        pthread_join(frame_drop_cnt_tid, NULL);
    }

	int total_frame_drop = 0;
	    for (int i = 0; i < MAX_PIPE; i++){
        if (g_frame_drop_cnt[i] > 0){
            test_vio_warn("Pipe %d total frame drop = %d", i, g_frame_drop_cnt[i]);
            total_frame_drop += g_frame_drop_cnt[i];
        }
    }
    if (total_frame_drop > 0){
        test_vio_warn("All pipe total frame drop = %d", total_frame_drop);
    } 
	// multi_process deinit
#ifdef MULTI_PROCESS
	if (multi_process_cmd.enable_bpu) {
		bpu_process_deinit(&multi_process_cmd.bpu_obj);
	}
	if (multi_process_cmd.enable_idu) {
		idu_process_deinit(multi_process_cmd.idu_cmd.idu_id_mask);
	}
#endif
    if (vps_ctx.enable_pwr_cb == 1){
        hb_powerctl_unregister_notify(pwr_cb_handle);
    }
	ret = hb_mem_module_close();
	return 0;
}
