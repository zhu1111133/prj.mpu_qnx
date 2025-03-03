#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>
#include <signal.h>
#include <time.h>
#include <sys/syscall.h>
#include <pthread.h>

#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "test_vin_src.h"
#include "vio_test_utilities.h"
//#include "hb_powerctl.h"

vio_test_context_t vio_ctx;
vin_test_context_t vin_ctx;
int pipe_width[MAX_PIPE] = { 0 }; //width used by gdc init
int fail_cnt[MAX_PIPE] = { 0 }; //get data failed count
pthread_barrier_t barrier;
pthread_t g_cam_reset_tid = 0;
extern pthread_mutex_t frame_mutex;
extern pthread_cond_t frame_cond;
pthread_t frame_drop_cnt_tid;

#define CAM_RESET 0
#define DEFAULT_FPS 30



static void parse_arr_args(char* optarg, int* ret) {
    char* p = optarg, * d;
    int i = 0;
    test_vio_info("optarg %s", optarg);
    while (p && *p && i < MAX_PIPE) {
        d = strchr(p, ',');
        if (d)
            *d = '\0';
        ret[i] = atoi(p);
        i++;
        p = (d) ? (d + 1) : NULL;
    }
}


static void test_parse_opts(int argc, char* argv[]) {
    int cmd_ret;
    while (1) {
        static const char short_opts[] = "v:c:i:m:n:d:p:g:u:h:L:";
        static const struct option long_opts[] = {
            {"vpm_cfg_file",            	1, 0, 'v'},
            {"cam_cfg_file",            	1, 0, 'c'},
            {"cam_index",               	1, 0, 'i'},
            {"vio_pipe_mask",           	1, 0, 'm'},
            {"cam_port_mask",           	1, 0, 'n'},
            {"need_dump",               	1, 0, 'd'},
            {"hbplayer_show_cim",           1, 0, 'p'},
            {"get_data_loops",          	1, 0, 'g'},
            {"data_type_mask",          	1, 0, 'u'},
            {"help",        				0, 0, 'h'},
            {"cam_init_mask",        		0, 0, 'L'},
            {"cam_start_stop_loops", 	1, 0, 1},
            {"cam_vio_init",            	1, 0, 2},
            {"need_start_vio",          	1, 0, 3},
            {"get_param",               	1, 0, 4},
            {"set_fps_ctrl_num",        	1, 0, 5},
            {"enable_diag_inject",      	1, 0, 6},
            {"cam_start_all",           	1, 0, 7},
            {"get_retry_num",           	1, 0, 8},
            {"need_print_sns",     			1, 0, 9},
            {"set_fps_ctrl_in",         	1, 0, 10},
            {"set_fps_ctrl_out",        	1, 0, 11},
            {"ipi_reset",               	1, 0, 12},
            {"init_deint_loops",            1, 0, 13},
            {"get_sns_info_type",           1, 0, 14},
            {"pause_manual",                1, 0, 15},
            {"pause_pipe_mask",             1, 0, 16},
            {"fps",                         1, 0, 17},
            {"cam_data_type",               1, 0, 18},
            {"cam_pipeline",           	    1, 0, 19},
            {"recov_pipe_mask",           	1, 0, 20},
            {"get_data_api",           		1, 0, 21},
            {"cond_time",           		1, 0, 22},
            {"set_fps_ctrl",           		1, 0, 23},
            {"cam_status",           		1, 0, 24},
            {"ipi_reset",           		1, 0, 25},
            {"check_frameinfo",           	1, 0, 26},
            {"stop_during_pause",           1, 0, 27},
            {"sleep_after_init",           	1, 0, 28},
            {"info_check",           	    1, 0, 29},
            {"pattern",           	        1, 0, 30},
            {"switch_fps",                  1, 0, 31},
            {"parse_emb",                   1, 0, 32},
            {"i2c_read",                    1, 0, 33},
            {"get_fps",                     1, 0, 34},
            {"check_fps",                   1, 0, 35},
            {"cam_reset",                   1, 0, 36},
            {"entry_num",                   1, 0, 37},
            {"pym_show_layer",              1, 0, 38},
            {"partial_enable",              1, 0, 39},
            {"fb_input_file",               1, 0, 40},
            {"pwr_enable",                  1, 0, 41},
            {"hbplayer_show_pym",           1, 0, 42},
            {"benchmark_test",              1, 0, 43},
            {"trace_enable",                1, 0, 44},
            {"exit_on_error",               1, 0, 45},
            {"lpwm_trig_tv",                1, 0, 46},
            {"sensor_lpwm_tv",              1, 0, 47},
            {"cam_start_mask",              1, 0, 48},
            {NULL,                      0, 0, 0},

		};
        cmd_ret = getopt_long(argc, argv, short_opts, long_opts, NULL);
        if (cmd_ret == -1) {
            break;
        }
        switch (cmd_ret) {
        case 'v':
            vio_ctx.vpm_cfg_file = optarg;
            test_vio_info("vio_cfg=%s", vio_ctx.vpm_cfg_file);
            break;
        case 'c':
            vio_ctx.cam_cfg_file = optarg;
            test_vio_info("cam_cfg=%s", vio_ctx.cam_cfg_file);
            break;
        case 'i':
            vio_ctx.cam_index = atoi(optarg);
            test_vio_info("cam_index=%d", vio_ctx.cam_index);
            break;
        case 'm':
            vio_ctx.vio_pipe_mask = atoi(optarg);
            test_vio_info("vio_pipe_mask=%d", vio_ctx.vio_pipe_mask);
            break;
        case 'n':
            vio_ctx.cam_port_mask = atoi(optarg);
            test_vio_info("cam_port_mask=%d", vio_ctx.cam_port_mask);
            break;
        case 'd':
            vio_ctx.need_dump = atoi(optarg);
            test_vio_info("need_dump=%d", vio_ctx.need_dump);
            break;
        case 'p':
            vin_ctx.hbplayer_show_cim = atoi(optarg);
            test_vio_info("hbplayer_show_cim=%d", vin_ctx.hbplayer_show_cim);
            break;
        case 'g':
            vio_ctx.get_data_loops = atoi(optarg);
            test_vio_info("get_data_loop=%d", vio_ctx.get_data_loops);
            break;
        case 'u':
            vio_ctx.data_type_mask = atoi(optarg);
            test_vio_info("data_type_mask=%d", vio_ctx.data_type_mask);
            break;
        case 'L':
            vin_ctx.cam_init_mask = atoi(optarg);
            test_vio_info("cam_init_mask=%d", vin_ctx.cam_init_mask);
            break;
        case 1:
            vin_ctx.cam_start_stop_loops = atoi(optarg);
            test_vio_info("cam_start_stop_loops=%d", vin_ctx.cam_start_stop_loops);
            break;
        case 2:
            vin_ctx.cam_vio_init = atoi(optarg);
            test_vio_info("cam_vio_init=%d", vin_ctx.cam_vio_init);
            break;
        case 3:
            vin_ctx.need_start_vio = atoi(optarg);
            test_vio_info("need_start_vio=%d", vin_ctx.need_start_vio);
            break;
        case 4:
            vin_ctx.get_param = atoi(optarg);
            test_vio_info("get_param=%d", vin_ctx.get_param);
            break;
        case 5:
            parse_arr_args(optarg,(int *)vin_ctx.set_fps_ctrl_num);
            test_vio_info("set_fps_ctrl_num=%ls", vin_ctx.set_fps_ctrl_num);
            break;
        case 6:
            vin_ctx.enable_diag_inject = atoi(optarg);
            test_vio_info("enable_diag_inject=%d", vin_ctx.enable_diag_inject);
            break;
        case 7:
            vin_ctx.cam_start_all = atoi(optarg);
            test_vio_info("cam_start_all=%d", vin_ctx.cam_start_all);
            break;
        case 8:
            vin_ctx.get_retry_num = atoi(optarg);
            test_vio_info("get_retry_num=%d", vin_ctx.get_retry_num);
            break;
        case 9:
            vin_ctx.need_print_sns = atoi(optarg);
            test_vio_info("need_print_sns=%d", vin_ctx.need_print_sns);
            break;
        case 10:
            parse_arr_args(optarg,(int *)vin_ctx.set_fps_ctrl_in);
            test_vio_info("set_fps_ctrl_in=%ls", vin_ctx.set_fps_ctrl_in);
            break;
        case 11:
            parse_arr_args(optarg,(int *)vin_ctx.set_fps_ctrl_out);
            test_vio_info("set_fps_ctrl_out=%ls", vin_ctx.set_fps_ctrl_out);
            break;
        case 12:
            vin_ctx.ipi_reset = atoi(optarg);
            test_vio_info("ipi_reset=%d", vin_ctx.ipi_reset);
            break;
        case 13:
            vin_ctx.init_deint_loops = atoi(optarg);
            test_vio_info("init_deint_loops=%d", vin_ctx.init_deint_loops);
            break;
        case 14:
            vin_ctx.get_sns_info_type = atoi(optarg);
            test_vio_info("get_sns_info_type=%d", vin_ctx.get_sns_info_type);
            break;
        case 15:
            vin_ctx.pause_manual = atoi(optarg);
            test_vio_info("pause_manual=%d", vin_ctx.pause_manual);
            break;
        case 16:
            vin_ctx.pause_pipe_mask = atoi(optarg);
            test_vio_info("pause_pipe_mask=%d", vin_ctx.pause_pipe_mask);
            break;
        case 17:
            parse_arr_args(optarg,(int *)vin_ctx.fps);
            test_vio_info("fps=%ls", vin_ctx.fps);
            break;
        case 18:
            vin_ctx.cam_data_type = atoi(optarg);
            test_vio_info("cam_data_type=%d", vin_ctx.cam_data_type);
            break;
        case 19:
            vin_ctx.cam_pipeline = atoi(optarg);
            test_vio_info("cam_pipeline=%d", vin_ctx.cam_pipeline);
            break;
        case 20:
            vin_ctx.recov_pipe_mask = atoi(optarg);
            test_vio_info("recov_pipe_mask=%d", vin_ctx.recov_pipe_mask);
            break;
        case 21:
            vin_ctx.get_data_api = atoi(optarg);
            test_vio_info("get_data_api=%d", vin_ctx.get_data_api);
            break;
        case 22:
            vin_ctx.cond_time = atoi(optarg);
            test_vio_info("cond_time=%d", vin_ctx.cond_time);
            break;
        case 23:
            vin_ctx.set_fps_ctrl = atoi(optarg);
            test_vio_info("set_fps_ctrl=%d", vin_ctx.set_fps_ctrl);
            break;
        case 24:
            vin_ctx.cam_status = atoi(optarg);
            test_vio_info("cam_status=%d", vin_ctx.cam_status);
            break;
        case 25:
            vin_ctx.ipi_reset = atoi(optarg);
            test_vio_info("ipi_reset=%d", vin_ctx.ipi_reset);
            break;
        case 26:
            vin_ctx.check_frameinfo = atoi(optarg);
            test_vio_info("ipi_reset=%d", vin_ctx.check_frameinfo);
            break;
        case 27:
            vin_ctx.stop_during_pause = atoi(optarg);
            test_vio_info("stop_during_pause=%d", vin_ctx.stop_during_pause);
            break;
        case 28:
            vin_ctx.sleep_after_init = atoi(optarg);
            test_vio_info("sleep_after_init=%d", vin_ctx.sleep_after_init);
            break;
        case 29:
            vin_ctx.info_check = atoi(optarg);
            test_vio_info("info_check=%d", vin_ctx.info_check);
            break;
        case 30:
            vin_ctx.pattern = atoi(optarg);
            test_vio_info("pattern=%d", vin_ctx.pattern);
            break;
        case 31:
            vin_ctx.switch_fps = atoi(optarg);
            test_vio_info("switch_fps=%d", vin_ctx.switch_fps);
            break;
        case 32:
            vin_ctx.parse_emb = atoi(optarg);
            test_vio_info("parse_emb=%d", vin_ctx.parse_emb);
            break;
        case 33:
            vin_ctx.i2c_read = atoi(optarg);
            test_vio_info("i2c_read=%d", vin_ctx.i2c_read);
            break;
        case 34:
            vin_ctx.get_fps = atoi(optarg);
            test_vio_info("get_fps=%d", vin_ctx.get_fps);
            break;
        case 35:
            vin_ctx.check_fps = atoi(optarg);
            test_vio_info("check_fps=%d", vin_ctx.check_fps);
            break;
        case 36:
            vin_ctx.cam_reset = atoi(optarg);
            test_vio_info("cam_reset=%d", vin_ctx.cam_reset);
            break;
        case 37:
            vin_ctx.entry_num = atoi(optarg);
            test_vio_info("entry_num=%d", vin_ctx.entry_num);
            break;
        case 38:
            vin_ctx.pym_show_layer = atoi(optarg);
            test_vio_info("pym_show_layer=%d", vin_ctx.pym_show_layer);
            break;
        case 39:
            vin_ctx.partial_enable = atoi(optarg);
            test_vio_info("partial_enable=%d", vin_ctx.partial_enable);
            break;
        case 40:
            vin_ctx.fb_input_file = optarg;
            break;
        case 41:
            vin_ctx.pwr_enable = atoi(optarg);
            test_vio_info("pwr_enable=%d", vin_ctx.pwr_enable);
            break;
        case 42:
            vin_ctx.hbplayer_show_pym = atoi(optarg);
            test_vio_info("hbplayer_show_pym=%d", vin_ctx.hbplayer_show_pym);
            break;
        case 43:
            vin_ctx.benchmark_test  = atoi(optarg);
            break;
        case 44:
            vin_ctx.trace_enable  = atoi(optarg);
            test_vio_info("trace_enable =%d", vin_ctx.trace_enable );
            break;
        case 45:
            vin_ctx.exit_on_error  = atoi(optarg);
            test_vio_info("exit_on_error =%d", vin_ctx.exit_on_error );
            break;
        case 46:
            vin_ctx.lpwm_trig_tv  = atoi(optarg);
            test_vio_info("vin_ctx.lpwm_trig_tv =%d", vin_ctx.lpwm_trig_tv);
            break;
        case 47:
            vin_ctx.sensor_lpwm_tv  = atoi(optarg);
            test_vio_info("vin_ctx.sensor_lpwm_tv =%d", vin_ctx.sensor_lpwm_tv);
            break;
        case 48:
            vin_ctx.cam_start_mask  = atoi(optarg);
            test_vio_info("vin_ctx.cam_start_mask =%d", vin_ctx.cam_start_mask);
            break;
        default:
            test_vio_info("%d", argc);
            break;
        }
    }
}

int main(int argc, char **argv) {

    int ret = 0;
    int init = 0;
    clock_t start, end;
    double vio_cam_start_time_used,vio_pipe_start_time_used;
    work_info_t worker[MAX_PIPE];
    //struct hb_power_cb_handle* pwr_cb_handle;
    memset(&vio_ctx, 0, sizeof(vio_test_context_t));
    memset(&vin_ctx, 0, sizeof(vin_test_context_t));

    preheat_trace_cmd();
    vin_ctx.partial_enable = CAM_RESET;
    vin_ctx.cond_time = DEFAULT_COND_TIME;
    vin_ctx.cam_start_mask = CAM_START_MAX;
    vin_ctx.trace_enable = 1;
    for (int i = 0; i < MAX_PIPE; i++){
        vin_ctx.fps[i] = DEFAULT_FPS;
    }
    test_parse_opts(argc, argv);

    ret = hb_mem_module_open();
    if (ret != 0) {
        test_vio_err("hb_mem_module open fail error code is %d", ret);
        return -1;
    }

    if((vin_ctx.trace_enable == 1) && (vin_ctx.benchmark_test == 1)){
        start_vio_trace();
    }

    /*if(vin_ctx.pwr_enable == 1){
        g_test_running = 1;
        pwr_cb_handle = hb_powerctl_register_notify(vps_pwr_callback, NULL);
        if(!pwr_cb_handle){
            test_vio_warn("pwr call back register failed");
        } else {
            test_vio_info("pwr call back register success");
        }
    }*/
    
    if (vio_ctx.cam_port_mask != 0) {
        ret = hb_vio_cfg_check(vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index);
        if (ret != 0) {
            test_vio_err("hb_vps_cfg_check(%s, %s, %d) failed... ret=%d", vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index, ret);
            return -1;
        } else {
            test_vio_info("hb_vps_cfg_check(%s, %s, %d) ok...", vio_ctx.vpm_cfg_file, vio_ctx.cam_cfg_file, vio_ctx.cam_index);
        }
    }

    test_vio_keyinfo("cam_cfg_file = %s", vio_ctx.cam_cfg_file);
    test_vio_keyinfo("vio_cfg_file = %s", vio_ctx.vpm_cfg_file);

    if(vin_ctx.benchmark_test == 0){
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

    for (int k = 0; k < vin_ctx.init_deint_loops; k++) {
        test_vio_info("loop = %d init_deint_loops = %d s\n",k , vin_ctx.init_deint_loops);
        start = clock();
        if(vin_ctx.partial_enable == 0){
            init = vio_pipe_start(vio_ctx, &vin_ctx);
            end = clock();
            vio_pipe_start_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
            test_vio_info("ret = %d vio_pipe_start_time_used = %f s\n", init,vio_pipe_start_time_used);
            if (init != 0) {
                test_vio_err("vio_pipe_start failed... ret=%d", init);
                test_vio_err("cam_init_mask=%d,trace_enable=%d,exit_on_error=%d\n",vin_ctx.cam_init_mask,vin_ctx.trace_enable,vin_ctx.exit_on_error);
                if(vin_ctx.cam_init_mask == 0){
                    if(vin_ctx.trace_enable == 1){
                        extract_trace();
                    }
                    if (vin_ctx.exit_on_error == 0){
                        test_vio_err("vio_cam_init endless_loop\n");
                        endless_loop();
                    } else {
                        return -1;
                    }
                }
            } 
        }
         if(vin_ctx.sleep_after_init > 0){
            sleep(vin_ctx.sleep_after_init);
        }

        if (vin_ctx.partial_enable > 0){
            cam_reset_retry();
        }
        for (int j = 0; j < vin_ctx.cam_start_stop_loops; j++) {
            test_vio_info("loop = %d cam_start_stop_loops = %d s\n",k , vin_ctx.cam_start_stop_loops);
        start = clock();
        //if(vin_ctx.pattern != 1){
            if(vin_ctx.partial_enable == 0){
                init = vio_cam_start(vio_ctx, vin_ctx);
                end = clock();
                vio_cam_start_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
                test_vio_info("ret start = %d vio_cam_start_time_used = %f s\n",init , vio_cam_start_time_used);
                if (init != 0) {
                    test_vio_err("vio_cam_start failed... init=%d\n", init);
                    if(vin_ctx.cam_init_mask == 0){
                        if(vin_ctx.trace_enable == 1){
                            extract_trace();
                        }
                        if (vin_ctx.exit_on_error == 0){
                            test_vio_err("vio_cam_start endless_loop\n");
                            endless_loop();
                        } else {
                            return -1;
                        }
                    }
                }
            }

            for(int k = 0; k < MAX_PIPE; k++){
				if (vin_ctx.cam_pipeline & BIT(k) ) {
                    if (((vin_ctx.cam_pipeline >> k) & 0x0001) == 0 || (!(BIT(k) & vin_ctx.partial_enable) && vin_ctx.cam_init_mask == 1)){ 
                        continue;				  
                    }
					if (vio_ctx.data_type_mask & BIT(HB_VIO_SIF_FEEDBACK_SRC_DATA)){
						//pthread_create(&(worker[k].thid), NULL, fb_sif_raw_worker, (void*)(&worker[k]));
					}else if (vio_ctx.data_type_mask & BIT(HB_VIO_CIM_FEEDBACK_SRC_DATA)){
                        memset(&worker[k], 0x0, sizeof(work_info_t));
                        worker[k].pipe_id = k;
						pthread_create(&(worker[k].thid), NULL, fb_cim_raw_worker, (void*)(&worker[k]));
					}else{
                        memset(&worker[k], 0x0, sizeof(work_info_t));
                        worker[k].pipe_id = k;
						pthread_create(&(worker[k].thid), NULL, vin_get_data_work, (void*)(&worker[k]));
					}
				}
                
            }
            if(1 == vin_ctx.need_print_sns){
                cam_parameter_t sp;
                for (int i = 0; i < MAX_PIPE; i++) {
                    if (vio_ctx.cam_port_mask & BIT(i)) {
                        memset(&sp, 0, sizeof(cam_parameter_t));
                        ret = hb_cam_get_sns_info(i, &sp, vin_ctx.get_sns_info_type);
                        if (ret < 0) {
                            test_vio_err("hb_cam_get_sns_info fail\n");
                            continue;
                        }
                        vcs_print_sns_info(&sp);
                    } 
                }
            }

            for (int k = 0; k < MAX_PIPE; k++) {
                if(vin_ctx.cam_pipeline & BIT(k)){
                    if (((vin_ctx.cam_pipeline >> k) & 0x0001) == 0 || (!(BIT(k) & vin_ctx.partial_enable) && vin_ctx.cam_init_mask == 1)){ 
                        continue;				  
                    }
                    pthread_join(worker[k].thid, NULL);
                }
            }

            
            pthread_mutex_unlock(&frame_mutex);
            pthread_cond_destroy(&frame_cond);
           
            ret = vio_cam_stop(vio_ctx, vin_ctx);
            if (ret != 0) {
                test_vio_err("vio_cam_stop failed... ret=%d", ret);
                // return -1;
            }
            else {
                test_vio_info("vio_cam_stop success");
            }

            if (vin_ctx.need_start_vio) {
            ret = vio_pipe_stop(vio_ctx, vin_ctx);
            if (ret != 0) {
                test_vio_err("vio_pipe_stop failed... ret=%d", ret);
                // return -1;
            }
            else {
                test_vio_info("vio_pipe_stop success");
            }

        }

        }
        
        if (vio_ctx.cam_port_mask != 0) {
            ret += hb_cam_deinit(vio_ctx.cam_index);
            if (ret != 0) {
                test_vio_err("hb_cam_deinit failed... ret=%d", ret);
            }else {
                test_vio_info("hb_cam_deinit success");
            }
            ret += hb_vio_deinit();
	        if (ret != 0) {
		        test_vio_err("hb_vio_deinit failed... ret=%d", ret);
	        }else {
                test_vio_info("hb_vio_deinit success");
            }
        }

    }

    timer_terminate_flag = 1;
    pthread_join(frame_drop_cnt_tid, NULL);

    if(vin_ctx.pause_manual > 0){
                vin_ctx.g_pause_manual_run = 0;
                if (vin_ctx.pause_manual_tid){
                    pthread_kill(vin_ctx.pause_manual_tid, SIGUSR1);
                    pthread_join(vin_ctx.pause_manual_tid,  NULL);
                }
            }

    if(vin_ctx.switch_fps){
        vin_ctx.g_dynamic_switch_fps_run=0;
        //pthread_kill(vin_ctx.switch_fps_tid, SIGUSR1);
        pthread_join(vin_ctx.switch_fps_tid, NULL);
    }
    if(vin_ctx.set_fps_ctrl){
        vin_ctx.g_run=0;
        pthread_kill(vin_ctx.in_out_fps_tid, SIGUSR1);
        pthread_join(vin_ctx.in_out_fps_tid, NULL);
    }

    int total_frame_loss = 0;

    for (int i = 0; i < 16; i++){
        if (vin_ctx.frame_loss_count[i] > 0){
            test_vio_debug("Pipe %d total frame loss = %d", i, vin_ctx.frame_loss_count[i]);
            total_frame_loss += vin_ctx.frame_loss_count[i];
        }
    }
    if (total_frame_loss > 0){
        test_vio_debug("All pipe total frame loss = %d", total_frame_loss);
    }  
    
    ret = hb_mem_module_close();   
    return ret;
}
