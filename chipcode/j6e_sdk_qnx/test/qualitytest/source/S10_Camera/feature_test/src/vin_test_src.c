#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

#include "vio_test_utilities.h"
#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "test_vin_src.h"
#include "hb_vpm_common.h"
#include "hb_mem_mgr.h"
#include "cjson/cJSON.h"
#include "pr_comp.h"
#include "vio_log.h"
#include "hb_camera_interface.h"
#include "cam_diag.h"
#include "hb_tool_server.h"
#include "hbplay_vin_isp.h"

#define TIME_TOLERANCE 100000
#define FRAME_DELAY_TOLERANCE 120
#define NO_CHECK_FPS 0

uint32_t timer_terminate_flag = 0;
static int pause_flag[MAX_PIPE] = {0};
static int g_good_mask = 0;
int g_timer_terminate_flag = 0;
int g_test_running = 1;
int g_test_suspended[MAX_PIPE] = {0};
int all_threads_done = 0;
int frame_counts[MAX_PIPE] = {0};
pthread_mutex_t frame_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t frame_cond = PTHREAD_COND_INITIALIZER;
int max_frame_count = 0;
volatile int global_exit_flag = 0;

pthread_mutex_t time_lock;
struct timespec global_start_time, global_end_time;

#define FIFO_PATH_LEN 256

tool_event_t* vpm_vin_event;

uint32_t set_fps_ctrl_num[MAX_PIPE] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

static int call_reset_flag[MAX_PIPE] = {0};
void* reset_timer_thread(void* arg){
    sleep(3);
    uint32_t *pipe_id = (uint32_t*)arg;
    call_reset_flag[*pipe_id] = 0;
    free(pipe_id);
    pthread_exit(NULL);
}


static int resume_pipeline(uint32_t pipeline_id){
    int ret = 0;
    struct timespec call_time_before;
    struct timespec call_time_after;
    int64_t call_time = 0;
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &call_time_before);
    ret = hb_vio_resume_pipeline(pipeline_id);
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &call_time_after);
    if (ret != 0){
        test_vio_err("hb_vio_resume_pipeline failed! ret = %d", ret);
    } else {
        pause_flag[pipeline_id] = 0; 
        test_vio_info("hb_vio_resume_pipeline(%d) success!", pipeline_id);
    }
    call_time = (call_time_after.tv_sec - call_time_before.tv_sec) * 1000000000 + (call_time_after.tv_nsec - call_time_before.tv_nsec);
    if (call_time >= 10 * 1000 * 1000){  //10 ms
        test_vio_err("hb_vio_resume_pipeline time %ld ns too long!", call_time);
    } 
    return ret;

}

void sig_handler(int signum) {
    int total_frame_loss = 0;
    for (int i = 0; i < 16; i++){
        if (vin_ctx.frame_loss_count[i] > 0){
            test_vio_info("Pipe %d total frame loss = %d", i, vin_ctx.frame_loss_count[i]);
            total_frame_loss += vin_ctx.frame_loss_count[i];
        }
    }
    if (total_frame_loss > 0){
        test_vio_debug("All pipe total frame loss = %d", total_frame_loss);
    }  

    exit(signum);
}

static int pause_pipeline(uint32_t pipeline_id){
    int ret = 0;
    struct timespec call_time_before;
    struct timespec call_time_after;
    int64_t call_time = 0;
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &call_time_before);
    ret = hb_vio_pause_pipeline(pipeline_id);
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &call_time_after);
    if (ret != 0){
        test_vio_err("hb_vio_pause_pipeline failed! ret = %d", ret);
    } else {
        pause_flag[pipeline_id] = 1; 
        test_vio_info("hb_vio_pause_pipeline(%d) success!", pipeline_id);
    }
    call_time = (call_time_after.tv_sec - call_time_before.tv_sec) * 1000000000 + (call_time_after.tv_nsec - call_time_before.tv_nsec);
    if (call_time >= 10 * 1000 * 1000){  //10 ms
        test_vio_err("hb_vio_pause_pipeline time %ld ns too long!", call_time);
    } 
    return ret;
}

void vcs_print_sns_info(cam_parameter_t *sp)
{
    test_vio_info("sns_param frame_length:%d line_length:%d width:%d height:%d fps:%f\n",
            sp->sns_param.frame_length,
           sp->sns_param.line_length,
           sp->sns_param.width,
           sp->sns_param.height,
           sp->sns_param.fps
           /*,sp->sns_param.pclk,
           sp->sns_param.exp_num,
           sp->sns_param.lines_per_second,
           sp->sns_param.version*/);
    test_vio_info("sns_param pclk:%d exp_num:%d lines_per_second:%d version:%s\n",
           sp->sns_param.pclk,
           sp->sns_param.exp_num,
           sp->sns_param.lines_per_second,
           sp->sns_param.version);
   test_vio_info("sns_param vendor:%s sensor_name:%s fov:%s bayer_pattern:%s calb_name:%s sensor_hw_version:%s reserved:%s\n",
          sp->sns_param.vendor,
          sp->sns_param.sensor_name,
          sp->sns_param.fov,
          sp->sns_param.bayer_pattern,
          sp->sns_param.calb_name,
          sp->sns_param.sensor_hw_version,
          sp->sns_param.reserved
          );
    test_vio_info("sns_intrinsic_param major_version:%d minor_version:%d vendor_id:%d module_id:%d module_serial:0x%x\n",
           sp->sns_intrinsic_param.major_version,
           sp->sns_intrinsic_param.minor_version,
           sp->sns_intrinsic_param.vendor_id,
           sp->sns_intrinsic_param.module_id,
           sp->sns_intrinsic_param.module_serial);
    test_vio_info("sns_intrinsic_param module_falg:0x%x efl_flag:0x%x cod_flag:0x%x pp_flag:0x%x distortion_flag:0x%x\n",
           sp->sns_intrinsic_param.module_falg,
           sp->sns_intrinsic_param.efl_flag,
           sp->sns_intrinsic_param.cod_flag,
           sp->sns_intrinsic_param.pp_flag,
           sp->sns_intrinsic_param.distortion_flag);
    test_vio_info("sns_intrinsic_param image_height:%d image_width:%d crc32_1:0x%x crc_group1:0x%x distort_params:0x%x distort_model_type:%d\n",
           sp->sns_intrinsic_param.image_height,
           sp->sns_intrinsic_param.image_width,
           sp->sns_intrinsic_param.crc32_1,
           sp->sns_intrinsic_param.crc_group1,
           sp->sns_intrinsic_param.distort_params,
           sp->sns_intrinsic_param.distort_model_type);
    test_vio_info("sns_intrinsic_param serial_num:%s\n",
           sp->sns_intrinsic_param.serial_num);
    test_vio_info("sns_intrinsic_param pp_x:%f pp_y:%f cam_skew:%f\n",
           sp->sns_intrinsic_param.pp_x,
           sp->sns_intrinsic_param.pp_y,
           sp->sns_intrinsic_param.cam_skew);
    test_vio_info("sns_intrinsic_param focal_u:%f focal_v:%f center_u:%f center_v=%f hfov=%f\n",
           sp->sns_intrinsic_param.focal_u,
           sp->sns_intrinsic_param.focal_v,
           sp->sns_intrinsic_param.center_u,
           sp->sns_intrinsic_param.center_v,
           sp->sns_intrinsic_param.hfov);
    test_vio_info("sns_intrinsic_param k1:%f k2:%f p1:%f p2:%f k3:%f k4:%f k5:%f k6:%f\n",
           sp->sns_intrinsic_param.k1,
           sp->sns_intrinsic_param.k2,
           sp->sns_intrinsic_param.p1,
           sp->sns_intrinsic_param.p2,
           sp->sns_intrinsic_param.k3,
           sp->sns_intrinsic_param.k4,
           sp->sns_intrinsic_param.k5,
           sp->sns_intrinsic_param.k6);
    test_vio_info("sns_intrinsic_param k7:%f k8:%f k9:%f k10:%f k11:%f k12:%f k13:%f k14:%f\n",
           sp->sns_intrinsic_param.k7,
           sp->sns_intrinsic_param.k8,
           sp->sns_intrinsic_param.k9,
           sp->sns_intrinsic_param.k10,
           sp->sns_intrinsic_param.k11,
           sp->sns_intrinsic_param.k12,
           sp->sns_intrinsic_param.k13,
           sp->sns_intrinsic_param.k14);
    test_vio_info("sns_intrinsic_param focal_u:%f focal_v_2:%f center_u_2:%f center_v_2:%f\n",
           sp->sns_intrinsic_param.focal_u_2,
           sp->sns_intrinsic_param.focal_v_2,
           sp->sns_intrinsic_param.center_u_2,
           sp->sns_intrinsic_param.center_v_2);
    test_vio_info("sns_intrinsic_param k1_2:%f k2_2:%f k3_2:%f k4_2:%f\n",
           sp->sns_intrinsic_param.k1_2,
           sp->sns_intrinsic_param.k2_2,
           sp->sns_intrinsic_param.k3_2,
           sp->sns_intrinsic_param.k4_2);
}

void *frame_drop_cnt_thread(void *arg){
    struct timespec time1 = *(struct timespec*)arg;
    struct timespec time2;
    int frame_loss_hour[MAX_PIPE] = {0};
    int total_frame_loss_hour = 0;
    while(1){
        total_frame_loss_hour = 0;
        sleep(1);
        clock_gettime(CLOCK_MONOTONIC_RAW, &time2);
        if (timer_terminate_flag == 1){
            pthread_exit(NULL);
        }

        if (time2.tv_sec - time1.tv_sec >= 3600){
            for (int i = 0; i < MAX_PIPE; i++){
                if (g_frame_drop_cnt[i] > 0){
                    test_vio_debug("This hour(%ld - %ld) pipe %d frame drop = %d", time1.tv_sec, time2.tv_sec, i, g_frame_drop_cnt[i] - frame_loss_hour[i]);
                    total_frame_loss_hour += g_frame_drop_cnt[i] - frame_loss_hour[i];
                    frame_loss_hour[i] = g_frame_drop_cnt[i];
                } 
            }
            if (total_frame_loss_hour > 0){
                test_vio_debug("This hour(%ld - %ld) total frame drop = %d", time1.tv_sec, time2.tv_sec, total_frame_loss_hour);
            }  
            time1 = time2;
        }

    }

}

void sig_usr_handler(int signum) {
    test_vio_info("Received signal SIGUSR1");
}

int handle_key_value(char *line, char *key, char *sval, int *val)
{
	char *tmp = line;
	char sv[128], *pv, *pk = key;
	int is_key = 0, vi = 0;

	if (!line || !pk)
		return -1;

	while (*tmp) {
		if (*tmp == ' ' || *tmp == '\t') {
			tmp++;
			continue;
		} else if (*tmp == '\r' || *tmp == '\n') {
			break;
		}
		if (*tmp == '=') {
			if (!is_key)
				is_key = 1;
			tmp++;
			continue;
		}
		if (!is_key) {
			*pk = *tmp;
			pk ++;
		} else if (vi < (int)(sizeof(sv) - 1)) {
			sv[vi] = *tmp;
			vi ++;
		}
		tmp++;
	}
	*pk = '\0';
	sv[vi] = '\0';
	pv = (is_key) ? sv : key;
	if (sval)
		strcpy(sval, pv);
	if (val) {
		if (pv[0] == '0' &&
				(pv[1] == 'x' || pv[1] == 'X'))
			*val = strtol(pv, NULL, 16);
		else if (pv[0] >= '0' && pv[0] <= '9')
			*val = strtol(pv, NULL, 10);
	}
	return is_key;
}

int pause_manual_process(char *cmdline){
    char key[256];
	int value = -1;
	int ret;
	ret = handle_key_value(cmdline, key, NULL, &value);
	if (ret > 0) {
		test_vio_info("ret %d ... key %s v 0x%X\n", ret, key, value);
		if (strncmp(key, "pause_pipe_mask", 15) == 0)  {
			for(int i = 0; i < MAX_PIPE; i++){
                if(value & BIT(i)){
                    pause_pipeline(i);
                }
            }
		} else if (strncmp(key, "resume_pipe_mask", 16) == 0) {
			for(int i = 0; i < MAX_PIPE; i++){
                if(value & BIT(i)){
                    resume_pipeline(i);
                }
            }
		} else if (strncmp(key, "restart_pipe_mask", 17) == 0) {
			for(int i = 0; i < MAX_PIPE; i++){
                if(value & BIT(i)){
                    hb_cam_stop(i);
                }
            }
            sleep(10);
            for(int i = 0; i < MAX_PIPE; i++){
                if(value & BIT(i)){
                    hb_cam_start(i);
                }
            }
		} else {
			test_vio_err("not support key %s v 0x%X\n", key, value);
		}
	} else {
		test_vio_err("Pause/resume command parse failed!");
	}
	return 0;

}

void* pause_manual_thread(void* arg){
    uint32_t g_pause_manual_run = *(uint32_t *)arg;
    int ret, len;
	struct pollfd fdset[1];
	char buf[1024];
	struct sigaction sa;

    int fifo_fd = 0;
    char fifo_name[256];
    snprintf(fifo_name, sizeof(fifo_name), "%s%d", "/tmp/pause_test", getpid());
	mkfifo(fifo_name, 666);
    test_vio_debug("usage:");
    test_vio_debug("echo pause_pipe_mask=$VALUE > %s", fifo_name);
    test_vio_debug("echo resume_pipe_mask=$VALUE > %s", fifo_name);
    fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
	if (fifo_fd < 0) {
		test_vio_err("Open %s failed\n", fifo_name);
		pthread_exit(NULL);
		return NULL;
	}

    fdset[0].fd = fifo_fd;
	fdset[0].events = POLLIN;
    sa.sa_handler = sig_usr_handler;
    sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(SIGUSR1, &sa, NULL) == -1 ){
        test_vio_err("sigaction failed...");
    }
    while(g_pause_manual_run) {
		ret = poll(fdset, 1, -1);
		if (ret == -1) {
			// perror("poll error");
			break;
		} else if (ret == 0) {
			test_vio_err("Timeout occured\n");
			continue;
		}

		if (fdset[0].revents & POLLIN) {
			len = read(fifo_fd, buf, sizeof(buf));
			if (len > 0) {
				test_vio_info("Received data: %s\n", buf);
                pause_manual_process(buf);
				
			}
		} else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
			test_vio_info("Error occured on file descriptor events 0x%x\n", fdset[0].revents);
			continue;
		}
	}
    close(fifo_fd);
	unlink(fifo_name);
	pthread_exit(NULL);
	return 0;
}

void listen_event_callback(cam_event_t* fault_info)
{
    static uint32_t link_flag[MAX_PIPE] = {0};
    int ret = 0;
    pthread_t tid;
    uint32_t *pipe_id = (uint32_t*)malloc(sizeof(uint32_t));
    *pipe_id = fault_info->port;
    test_vio_info("listen_event_callback: port%d, status %d, event_id 0x%x, module_id 0x%x, event_type %d\n",
        fault_info->port,
        fault_info->status,
        fault_info->event_id,
        fault_info->module_id,
        fault_info->event_type);
    if ((link_flag[fault_info->port] == 1) && (fault_info->module_id == 0xc010) && (fault_info->status == 0) && (call_reset_flag[fault_info->port] == 0)){
        call_reset_flag[fault_info->port] = 1;

        pthread_create(&tid, NULL, reset_timer_thread, (void*)pipe_id);
        test_vio_info("listen_event_callback: pipe %d relink, try to cam reset", fault_info->port);
        ret = hb_cam_reset(fault_info->port);
        if (ret != 0){
            test_vio_err("listen_event_callback: hb_cam_reset(%d) failed, ret = %d", fault_info->port, ret);
        }

    }

    if (fault_info->module_id == 0xc010) {
        link_flag[fault_info->port] = fault_info->status;
    }

}

void *resume_timer_thread(void *arg){
    sleep(10);
    for(int i = 0; i < MAX_PIPE; i++){
        if(vin_ctx.pause_pipe_mask & BIT(i)){
            resume_pipeline(i);
        }
    }
    pthread_exit(NULL);
}

void sig_usr_handler_1(int signum) {
    if (signum == SIGUSR1) {
        vin_ctx.g_dynamic_switch_fps_run = 0;
        vin_ctx.g_run = 0;
    }
}

void dynamic_switch_fps_process(const char *data) {
    char *data_copy = strdup(data);
    if (data_copy == NULL) {
        perror("strdup");
        return;
    }
    uint32_t fps = 0;
    const char *delimiter = "=";
    char *token = strtok(data_copy, delimiter);
    while (token != NULL) {
        if (strcmp(token, "dynamic_switch_fps") == 0) {
            token = strtok(NULL, delimiter);
            if (token != NULL) {
                fps = atoi(token);
            }
        }
        token = strtok(NULL, delimiter);
    }

    free(data_copy);

    for (int i = 0; i < MAX_PIPE; i++) {
        if (vin_ctx.cam_pipeline & BIT(i)) {
            int ret = hb_cam_dynamic_switch_fps(i, fps);
            if (ret != 0) {
                test_vio_err("pipeid %d hb_cam_dynamic_switch_fps(%d)@@@@@@@@@@ failed... ret=%d", i,fps, ret);
            }
        }
    }
}

void *dynamic_switch_fps_thread(void *arg) {
    uint32_t g_dynamic_switch_fps_run = *(uint32_t *)arg;
    char fifo_name[FIFO_PATH_LEN];
    snprintf(fifo_name, sizeof(fifo_name), "%s%d", "/tmp/dynamic_switch_fps", getpid());
    mkfifo(fifo_name, 666);
    int fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
    if (fifo_fd < 0) {
        test_vio_err("open");
        pthread_exit(NULL);
    }

    struct pollfd fdset[1];
    fdset[0].fd = fifo_fd;
    fdset[0].events = POLLIN;

    struct sigaction sa;
    sa.sa_handler = sig_usr_handler_1;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        test_vio_info("sigaction");
    }
    while (g_dynamic_switch_fps_run) {
        int ret = poll(fdset, 1, -1);
        if (ret == -1) {
            test_vio_err("poll");
            break;
        } else if (ret == 0) {
            test_vio_info("Timeout occurred\n");
            continue;
        }
        if (fdset[0].revents & POLLIN) {
            char buf[1024];
            ssize_t len = read(fifo_fd, buf, sizeof(buf) - 1);
            if (len > 0) {
                buf[len] = '\0';
                dynamic_switch_fps_process(buf);
            } else if (len < 0) {
                test_vio_err("read");
                break;
            }
        } else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
            test_vio_err("Error occurred on file descriptor events 0x%x\n", fdset[0].revents);
            break;
        }
    }

    close(fifo_fd);
    unlink(fifo_name);
    pthread_exit(NULL);
}

int set_fps_ctrl(const char *data){
    const char *in_ptr = strstr(data, "set_fps_ctrl_in=");
    const char *out_ptr = strstr(data, "set_fps_ctrl_out=");

    if (in_ptr == NULL || out_ptr == NULL) {
        test_vio_err("Error: Missing keywords\n");
        return -1;
    }

    uint32_t temp1 = atoi(in_ptr + strlen("set_fps_ctrl_in="));
    uint32_t temp2 = atoi(out_ptr + strlen("set_fps_ctrl_out="));

    for (int i = 0; i < MAX_PIPE; i++) {
        if (vin_ctx.cam_pipeline & BIT(i)) {
         int ret = hb_cam_set_fps_ctrl(i, 1, temp1, temp2);
         if (ret != 0) {
            test_vio_err("hb_cam_set_fps_ctrl(%d) failed... ret=%d\n", i, ret);
            //hb_vio_stop_pipeline(i);
            //hb_cam_deinit(vio_ctx.cam_index);
            //hb_vio_deinit();
         }
        }
    }

	return 0;

}

void *control_thread(void *arg) {
    uint32_t g_run = *(uint32_t *)arg;
    char fifo_name[FIFO_PATH_LEN];
    snprintf(fifo_name, sizeof(fifo_name), "%s%d","/tmp/control_fifo", getpid());
    mkfifo(fifo_name, 666);
    int fifo_fd = open(fifo_name, O_RDWR | O_NONBLOCK);
    if (fifo_fd < 0) {
        test_vio_err("open");
        pthread_exit(NULL);
    }

    struct pollfd fdset[1];
    fdset[0].fd = fifo_fd;
    fdset[0].events = POLLIN;

    struct sigaction sa;
    sa.sa_handler = sig_usr_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        test_vio_err("sigaction");
    }

    while (g_run) {
        int ret = poll(fdset, 1, -1);
        if (ret == -1) {
            test_vio_err("poll");
            break;
        } else if (ret == 0) {
            test_vio_err("Timeout occurred\n");
            continue;
        }

        if (fdset[0].revents & POLLIN) {
            char buf[1024];
            int len = read(fifo_fd, buf, sizeof(buf));
            if (len > 0) {
                buf[len] = '\0';
                set_fps_ctrl(buf);
            }
        } else if (fdset[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
            test_vio_err("Error occurred on file descriptor events 0x%x\n", fdset[0].revents);
            continue;
        }
    }

    close(fifo_fd);
    unlink(fifo_name);
    pthread_exit(NULL);
}

int vio_cam_start(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx) {

    clock_t start, end;
    double cam_start_all_time_used;
    int32_t fps = 0;
    double vio_start_pipe_time_used;
    int ret = 0,value;
  
    if (vin_ctx.need_start_vio) {
        for (int i = 0; i < MAX_PIPE; i++) {
            if (vio_ctx.vio_pipe_mask & BIT(i)) {
                if ((((vio_ctx.vio_pipe_mask >> i) & 0x0001) == 0 || !(BIT(i) & vin_ctx.partial_enable)) && vin_ctx.cam_init_mask == 1) {
                    continue;
                }
                start = clock();
                ret = hb_vio_start_pipeline(i);
                end = clock();
                vio_start_pipe_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
                test_vio_info("vio_start_pipe_time_used = %f s\n",vio_start_pipe_time_used);
                if (ret != 0) {
                    test_vio_err("hb_vio_start_pipeline(%d) failed... ret=%d", i, ret);
                    goto api_err;
                }
                if (vin_ctx.get_param == 1){
                    print_img_info(i, HB_VIO_ISP_IMG_INFO);
                    print_img_info(i, HB_VIO_PYM_V3_IMG_INFO);
                }
                test_vio_info("hb_vio_start_pipeline(%d) ok... ret=%d", i, ret);

                if(vin_ctx.set_fps_ctrl == 1){
                    vin_ctx.g_run=1;
                    pthread_create(&vin_ctx.in_out_fps_tid, NULL, control_thread, (void *)&vin_ctx.g_run);
                }
            }
            if(vin_ctx.get_fps == 1){
                ret = hb_cam_get_fps(i, (uint32_t *)&fps);
                if(ret < 0){
                    test_vio_err("cam get fps fail\n");
                    hb_cam_deinit(vio_ctx.cam_index);
                    return -1;
                }
            }
        }
    }

    if (vin_ctx.cam_start_all == 1) {
        start = clock();
        ret = hb_cam_start_all();
        if (ret != 0) {
            test_vio_err("hb_cam_start_all() failed... ret=%d", ret);
            goto api_err;
        }
        test_vio_info("hb_cam_start_all() ok... ret=%d", ret);
        end = clock();
        cam_start_all_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        test_vio_info("cam_start_all_time_used = %f s \n",cam_start_all_time_used);
    }
    else {
        if (vin_ctx.pause_manual > 0){
            vin_ctx.g_pause_manual_run = 1;
            pthread_create(&vin_ctx.pause_manual_tid, NULL,(void *)pause_manual_thread, (void *)&vin_ctx.g_pause_manual_run);
        }
        for (int i = 0; i < MAX_PIPE; i++) {
            if (vin_ctx.pause_pipe_mask & BIT(i)) {
                pause_pipeline(i);
            }

            if (vio_ctx.cam_port_mask & BIT(i)) { //15
                if ((((vio_ctx.cam_port_mask >> i) & 0x0001) == 0 || !(BIT(i) & vin_ctx.partial_enable)) && vin_ctx.cam_init_mask == 1) {
                    continue;
                }
                start = clock();
                if (vin_ctx.cam_start_mask & BIT(i)) {
                    ret = hb_cam_start(i);
                    if (ret != 0) {
                        test_vio_err("hb_cam_start(%d) failed... ret=%d", i, ret);
                        goto api_err;
                    }
                    test_vio_info("hb_cam_start(%d) ok... ret=%d", i, ret);
                }
                end = clock();
            //double cam_start_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
            //test_vio_info("cam_start_time_used = %f s \n",cam_start_all_time_used);
            }
            if (vin_ctx.recov_pipe_mask & BIT(i)) {
                hb_cam_set_event_callback(i, listen_event_callback);
            }

            if(vin_ctx.i2c_read == 1){
                value = hb_cam_i2c_read(i, 0x3018); //(uint32_t port，uint32_t reg_addr) port，uint32_t sensor(0-23),reg_addr addt 0-4294967295
                if(value < 0){
                    test_vio_err("hb_cam_i2c_read fail, do cam deinit\n");
                    hb_cam_stop(i);
                    hb_cam_deinit(vio_ctx.cam_index);
                return -1;
                }
            }
        }

        if(vin_ctx.switch_fps == 1){
                vin_ctx.g_dynamic_switch_fps_run=1;
                pthread_create(&vin_ctx.switch_fps_tid, NULL, dynamic_switch_fps_thread, (void *)&vin_ctx.g_dynamic_switch_fps_run);
            }
        if (vin_ctx.pause_pipe_mask > 0){
            pthread_t tid;
            pthread_create(&tid, NULL, resume_timer_thread, NULL);
        }
    }
    test_vio_info("vio & cam init & start ok...");

    return 0;
api_err:
    for (int i = 0; i < MAX_PIPE; i++) {
            if (vio_ctx.cam_port_mask & BIT(i)) {
                if ((((vio_ctx.cam_port_mask >> i) & 0x0001) == 0 || !(BIT(i) & vin_ctx.partial_enable)) && vin_ctx.cam_init_mask == 1) {
                    continue;
                } 
                hb_cam_stop(i);
                hb_vio_stop_pipeline(i);
            }
        }
    return ret;

}

int vio_pipe_start(vio_test_context_t vio_ctx, vin_test_context_t *vin_ctx){
	int ret;
    clock_t start, end;
    double vio_int_time_used,cam_int_time_used;
    int max_retries = 2000;
    int retry_count = 0;
    pthread_mutex_init(&time_lock, NULL);

    if (vin_ctx->cam_vio_init == 0){
        if (vin_ctx->need_start_vio) {
            pthread_mutex_lock(&time_lock); 
            clock_gettime(CLOCK_MONOTONIC_RAW, &global_start_time); 
            pthread_mutex_unlock(&time_lock); 
            start = clock();
            ret = hb_vio_init(vio_ctx.vpm_cfg_file);
            if (ret != 0) {
                test_vio_err("hb_vio_init(%s) failed... ret=%d", vio_ctx.vpm_cfg_file, ret);
                goto api_test_err;
            }
            test_vio_info("hb_vio_init(%s) ok... ret=%d", vio_ctx.vpm_cfg_file, ret);
            end = clock();
            vio_int_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
            test_vio_info("vio_int_time_used = %f s\n",vio_int_time_used);
        }

        if (vio_ctx.cam_port_mask > 0) {
            
                start = clock();
                ret = hb_cam_init(vio_ctx.cam_index, vio_ctx.cam_cfg_file);
                end = clock();
                cam_int_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
                test_vio_info("cam_int_time_used = %f s\n",cam_int_time_used);
            if (vin_ctx->cam_init_mask == 0 && ret != 0) {
                test_vio_err("hb_cam_init(%d, %s) failed... ret=%d", vio_ctx.cam_index, vio_ctx.cam_cfg_file, ret);
                goto api_test_err;
            }
            while ((vin_ctx->cam_init_mask != 0 && ret < 0) && (retry_count < max_retries)) {
                test_vio_err("hb_cam_init(%s) failed... ret=%d", vio_ctx.vpm_cfg_file, ret);
                retry_count++;
                test_vio_info("Retrying hb_cam_init... Retry count: %d", retry_count);

                start = clock();
                    ret = hb_cam_init(vio_ctx.cam_index, vio_ctx.cam_cfg_file);
                end = clock();
                cam_int_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
                test_vio_info("cam_int_time_used = %f s\n", cam_int_time_used);
            }
                if (vin_ctx->cam_init_mask != 0) {
                    vin_ctx->partial_enable = (ret == 0) ? vio_ctx.vio_pipe_mask : ret;
                    test_vio_info("cam_port_mask 0x%x, partial_enable 0x%x\n", vio_ctx.cam_port_mask, vin_ctx->partial_enable);
                }
                test_vio_info("hb_cam_init(%d, %s) ok... ret=%d", vio_ctx.cam_index, vio_ctx.cam_cfg_file, ret);
        
        }
    }
    else{
        if (vio_ctx.cam_port_mask > 0) {
            start = clock();
            ret = hb_cam_init(vio_ctx.cam_index, vio_ctx.cam_cfg_file);
            end = clock();
            cam_int_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
            test_vio_info("cam_int_time_used = %f s\n",cam_int_time_used);
            if (vin_ctx->cam_init_mask == 0 && ret != 0) {
                test_vio_err("hb_cam_init(%d, %s) failed... ret=%d", vio_ctx.cam_index, vio_ctx.cam_cfg_file, ret);
                goto api_test_err;
            } 
            while ((vin_ctx->cam_init_mask != 0 && ret < 0) && (retry_count < max_retries)) {
                test_vio_err("hb_cam_init(%s) failed... ret=%d", vio_ctx.vpm_cfg_file, ret);
                retry_count++;
                test_vio_info("Retrying hb_cam_init... Retry count: %d", retry_count);

                start = clock();
                ret = hb_cam_init(vio_ctx.cam_index, vio_ctx.cam_cfg_file);
                end = clock();
                cam_int_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
                test_vio_info("cam_int_time_used = %f s\n", cam_int_time_used);
            }
                if (vin_ctx->cam_init_mask != 0) {
                    vin_ctx->partial_enable = (ret == 0) ? -1 : ret;
                    test_vio_info("cam_port_mask 0x%x, partial_enable 0x%x\n", vio_ctx.cam_port_mask, vin_ctx->partial_enable);
                }
                test_vio_info("hb_cam_init(%d, %s) ok... ret=%d", vio_ctx.cam_index, vio_ctx.cam_cfg_file, ret);
            
            test_vio_info("hb_cam_init(%d, %s) ok... ret=%d", vio_ctx.cam_index, vio_ctx.cam_cfg_file, ret);

        } 
        if (vin_ctx->need_start_vio) {
            start = clock();
            ret = hb_vio_init(vio_ctx.vpm_cfg_file);
            end = clock();
            vio_int_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
            test_vio_info("vio_int_time_used = %f s\n",vio_int_time_used);
            if (ret != 0) {
                test_vio_err("hb_vio_init(%s) failed... ret=%d", vio_ctx.vpm_cfg_file, ret);
                goto api_test_err;
            }
            test_vio_info("hb_vio_init(%s) ok... ret=%d", vio_ctx.vpm_cfg_file, ret);
        }
        
    }

    if (vin_ctx->enable_diag_inject == 1){
        ret = cam_diag_inject_start();
        if (ret != 0) {
            test_vio_err("Cam diag thread create failed! ret = %d", ret);
        }
    }

    if (vin_ctx->hbplayer_show_pym == 1 || vin_ctx->hbplayer_show_cim == 1){
		vpm_vin_event = hb_tool_start_transfer(0);
		test_vio_info("Success to start hbplayer.\n");
	}

api_test_err:
    /*if (vio_ctx.cam_port_mask != 0) {
        hb_cam_deinit(vio_ctx.cam_index);
    }
    if (vin_ctx->need_start_vio) {
        hb_vio_deinit();
    }*/

    return ret;
}

int vio_pipe_stop(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx)
{
	int ret = 0;
	if (vin_ctx.enable_diag_inject == 1) {
		cam_diag_inject_stop();
	}

	for (int i = 0; i < MAX_PIPE; i++) {
		if (vio_ctx.vio_pipe_mask & BIT(i)) {
            if (((vin_ctx.cam_pipeline >> i) & 0x0001) == 0 || (!(BIT(i) & vin_ctx.partial_enable) && vin_ctx.cam_init_mask == 1)){ 
                        continue;				  
            }
			ret += hb_vio_stop_pipeline(i);
			if (ret != 0) {
				test_vio_err("hb_vio_stop_pipeline(%d) failed... ret=%d", i, ret);
			} else {
				test_vio_info("hb_vio_stop_pipeline(%d) success", i);
			}
		}
	}

	if (vin_ctx.hbplayer_show_pym == 1 || vin_ctx.hbplayer_show_cim == 1){
		hb_tool_stop_transfer(vpm_vin_event);
		test_vio_info("Success to stop hbplayer.\n");
	}

	return ret;
}

int vio_cam_stop(vio_test_context_t vio_ctx, vin_test_context_t vin_ctx) {
    int ret = 0;

    if (vin_ctx.cam_start_all == 1) {
        ret = hb_cam_stop_all();
        if (ret != 0) {
            test_vio_err("hb_cam_stop_all failed... ret=%d", ret);
        }
    }
    else {
        for (int i = 0; i < MAX_PIPE; i++) {
            if (vio_ctx.cam_port_mask & BIT(i)) {
                /*if (((vio_ctx.cam_port_mask >> i) & 0x0001) == 0 ||
                (!(BIT(i) & vin_ctx.partial_enable) && !(BIT(i) & vin_ctx.g_good_mask)) &&
                vin_ctx.cam_init_mask == 1){*/
                if (((!(BIT(i) & vin_ctx.partial_enable)) && (!(BIT(i) & vin_ctx.g_good_mask))) ||
                (vin_ctx.cam_init_mask == 1)) {
                    continue;
                }
                ret += hb_cam_stop(i);
                if (ret != 0) {
                    test_vio_err("hb_cam_stop(%d) failed... ret=%d", i, ret);
                }
                else {
                    test_vio_info("hb_cam_stop(%d) success", i);
                }
            }
        }
    }


    return ret;
}


int64_t vio_test_utils_get_cost_time_ms(const struct timeval *start, const struct timeval *end)
{
	int64_t time_ms;
	time_ms = (int64_t)(((end->tv_sec * TIME_CALCULATE_UNIT_1000) + (end->tv_usec / TIME_CALCULATE_UNIT_1000)) -
			    ((start->tv_sec * TIME_CALCULATE_UNIT_1000) + (start->tv_usec / TIME_CALCULATE_UNIT_1000)));
	return time_ms;
}

static calc_fps_flag_e get_frame_flag(uint32_t index){
    calc_fps_flag_e result = MIDDLE_FRAME;
    if(index == 0){
        result = FIRST_FRAME;
    } else if (index == vio_ctx.get_data_loops - 1){
        result = LAST_FRAME;
    } else {
        result = MIDDLE_FRAME;
    }
    return result;

}

static void get_frameinfo_check_mask(int* mask){
    int dump_check = FRAME_DIFF_LE_ZERO | TS_DIFF_LE_ZERO | 
                        TV_DIFF_LE_ZERO;
    int nodump_check = FRAME_DIFF_LE_ZERO | FRAME_DROP | 
                        TS_DIFF_LE_ZERO | TS_JUMP | 
                        TV_DIFF_LE_ZERO | TV_JUMP | FRAME_DELAY;

    if (vin_ctx.info_check == -1){
        *mask = ((vio_ctx.need_dump > 0) || 
                    (vio_ctx.hbplayer_show > 0)) ? dump_check : nodump_check;
    } else {
        *mask = vin_ctx.info_check;
    }
}

int get_data(int pipe_id)
{
    hb_vio_buffer_t vio_buf;
    pym_buffer_v3_t pym_buf;
    int ret = 0;
    //static image_info_t former_frame_info[MAX_PIPE] = {0};
    image_info_t former_frame_info[HB_VIO_DATA_TYPE_MAX] = {0};
    static int fail_cnt[MAX_PIPE] = {0};
    //int64_t time_tolerance = 5000;
    const char* api_name = (vin_ctx.get_data_api == 1) ? "hb_vio_get_data_conditional" : "hb_vio_get_data";
    struct timespec tp1, tp2, tp3, tp4;
    int data_type_index = 0;
    int pid = getpid();
    struct cam_statinfo cam_recov_stat = { 0 };
    uint8_t increase_loop_flag = 0;
    int frameinfo_check_mask = 0;
    get_frameinfo_check_mask(&frameinfo_check_mask);
    int64_t frame_delay = 0;
    uint64_t get_data_time = 0;
    struct embed_data_info_s emb_info = {0};

    memset(&vio_buf, 0, sizeof(vio_buf));
    memset(&pym_buf, 0, sizeof(pym_buf));
    memset(&emb_info, 0, sizeof(emb_info));

    //memset(&former_frame_info[pipe_id], 0, sizeof(image_info_t));
    for(int i = 0; i < vio_ctx.get_data_loops; i++){

        if (vin_ctx.partial_enable > 0 || vin_ctx.stop_during_pause > 0) {
            while (1) {
                if (vin_ctx.partial_enable > 0 && (g_good_mask & BIT(pipe_id))) {
                    break;
                }
                if (vin_ctx.stop_during_pause > 0) {
                    while (pause_flag[pipe_id] == 1) {
                        usleep(20 * 1000);
                    }
                    break;
                }
                if (g_test_running == 0) {
                    g_test_suspended[pipe_id] = 1;
                    sleep(1);
                } else {
                    g_test_suspended[pipe_id] = 0;
                    break;
                }
                usleep(20 * 1000);
            }
        }

        for(data_type_index = 0; data_type_index < HB_VIO_DATA_TYPE_MAX; data_type_index++){
            if(vio_ctx.data_type_mask & BIT(data_type_index)){
                
                if(data_type_index == HB_VIO_PYM_DATA_V3){
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
                    for(int k = 0; k < 100; k++){
                        if(vin_ctx.get_data_api == 1){
                            ret = hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, vin_ctx.cond_time);
                        } else {
                            ret = hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
                        }
                        if(ret == -24){
                            test_vio_info("%s pipe %d return code -24, try again", api_name, pipe_id);
                            usleep(20 * 1000);
                            continue;
                        }
                        break;
                    }
                    if(pym_buf.pym_img_info.frame_id < 2){
                        pthread_mutex_lock(&time_lock); 
                        clock_gettime(CLOCK_MONOTONIC_RAW, &global_end_time);
                        long time_diff = (global_end_time.tv_sec - global_start_time.tv_sec) * 1000 + (global_end_time.tv_nsec - global_start_time.tv_nsec) / 1000000;
                        pthread_mutex_unlock(&time_lock); 
                        test_vio_info("Time taken from hb_vio_init to first frame: %ld ms pym_buf.pym_img_info.frame_id =%d\n", time_diff,pym_buf.pym_img_info.frame_id);
                    }
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
                    get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
                    frame_delay = (get_data_time - pym_buf.pym_img_info.time_stamp) / (1000 * 1000);
                        
                    if(ret != 0){
                        test_vio_err("%s pipe %d failed, ret=%d", api_name, pipe_id, ret);
                        if(vin_ctx.trace_enable == 1 && vin_ctx.cam_status != 1){
                            extract_trace();
                        }
                        if (vin_ctx.exit_on_error == 0 && vin_ctx.cam_status != 1){
                            endless_loop();
                        } 
                        fail_cnt[pipe_id]++;
                        if(fail_cnt[pipe_id] >= vin_ctx.get_retry_num){
                            test_vio_err("%s pipe %d fail cnt %d, exiting...", api_name, pipe_id, fail_cnt[pipe_id]);
                            break;
                        }
                    } else {
                        if ((i != 0)&&(vin_ctx.check_frameinfo == 0)) {
                            check_frame_info_usr(former_frame_info[pipe_id], 
                            pym_buf.pym_img_info, 
                                    vin_ctx.fps[pipe_id], TIME_TOLERANCE, frameinfo_check_mask);
                            if (vin_ctx.lpwm_trig_tv == 1){
                                if(vin_ctx.sensor_lpwm_tv & BIT(pipe_id)){
                                    check_frame_info_usr_lpwm(former_frame_info[pipe_id], pym_buf.pym_img_info, 
                                    vin_ctx.fps[pipe_id], TIME_TOLERANCE, frameinfo_check_mask);
                                }
                            }
                            if((frameinfo_check_mask & FRAME_DELAY) && 
                            ((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                            test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                pipe_id, pym_buf.pym_img_info.frame_id, frame_delay);
                            }
                        }
                        former_frame_info[data_type_index] = pym_buf.pym_img_info;
                        (void)print_frame_info(HB_VIO_PYM_DATA_V3, &pym_buf);
                        if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                            dump_pym_v3(pym_buf, i, pid);  
                        }
                        if(pym_buf.pym_img_info.water_mark_line == 8){
                            clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
                            ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
                            clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
                            if (ret != 0){
                                test_vio_err("hb_vio_free_pymbuf pipe %d failed, ret=%d", pipe_id, ret);
                            }
                            test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms)", 
                                pipe_id, pym_buf.pym_img_info.frame_id, vio_buf_name[data_type_index], 
                                time_cost(tp1, tp4, MILLISECOND), time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND));
                        }
                        if(vin_ctx.check_fps == 1){
                            calc_fps_flag_e flag = get_frame_flag(i);
                            int check_fps_1 = ((vio_ctx.need_dump == 0) && 
                                            (vin_ctx.hbplayer_show_pym == 0)) ? vin_ctx.fps[pipe_id] : NO_CHECK_FPS;
                            calc_fps(pipe_id, flag, check_fps_1);
                        }
                    }
                    if (vin_ctx.hbplayer_show_pym) {
						test_vio_info(
							"send Pipe(%u) data type(%d) to hbplayer\n",
							pipe_id,
							pym_buf.pym_img_info
								.img_format);
						for (int32_t i = 0;
						     i < PYM_LAYER_MAX; i++) {
							if (vin_ctx.pym_show_layer &
							    BIT(i)) {
								PYM_LAYER_TYPE_E enable_layer =
									(PYM_LAYER_TYPE_E)
										i;
								pym_img_hbplayer_show(
									vpm_vin_event,
									&pym_buf,
									enable_layer);
							}
						}
					}
                } else {
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
                    if(data_type_index <= HB_VIO_PYM_DATA_V3){
                        ret = hb_vio_get_data(pipe_id, data_type_index, &vio_buf);
                    } else {
                        CAM_DATA_TYPE_E cam_data_type = HB_CAM_RAW_DATA;
                        trans_vio_cam_type(data_type_index, &cam_data_type);
                        ret = hb_cam_get_data(pipe_id, cam_data_type, &vio_buf);
                        test_vio_info("pipe_id=%d cam_data_type = %d\n",pipe_id,cam_data_type);  
                    }
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
                    get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
                    frame_delay = (get_data_time - vio_buf.img_info.time_stamp) / (1000 * 1000);
                    if(ret != 0){
                        test_vio_err("hb_vio_get_data pipe %d failed, ret=%d", pipe_id, ret);

                        if(vin_ctx.trace_enable == 1 && vin_ctx.cam_status != 1){
                            extract_trace();
                        }
                        if (vin_ctx.exit_on_error == 0 && vin_ctx.cam_status != 1){
                            endless_loop();
                        }

                        if (vin_ctx.cam_status == 1){
                            ret = hb_cam_get_status(pipe_id, &cam_recov_stat); 
                            if (ret != 0){
                                test_vio_info("pipe %d hb_cam_get_status failed. ret=%d", pipe_id, ret);
                            }
                            else{
                                test_vio_info("cam_recov_stat.link_status = %d, recoving=%d", cam_recov_stat.link_status, cam_recov_stat.recoving);
                            }
                        }
                        fail_cnt[pipe_id]++;
                        if(fail_cnt[pipe_id] >= vin_ctx.get_retry_num){
                            test_vio_err("%s pipe %d fail cnt %d, exiting...", api_name, pipe_id, fail_cnt[pipe_id]);
                            break;
                        }
                        fail_cnt[i]++;
                        if (((vio_ctx.get_data_loops - i) < vin_ctx.get_retry_num) && (increase_loop_flag == 0)) {
                            vio_ctx.get_data_loops += vin_ctx.get_retry_num;
                            increase_loop_flag = 1;
                        }
                        if (fail_cnt[i] >= vin_ctx.get_retry_num) {
                            test_vio_err("pipe(%d) get data failed count:%d", i, fail_cnt[i]);
                            break;
                        }

                    } else {

                        if(vin_ctx.parse_emb == 1){
                                char *emb_raw = vio_buf.img_addr.addr[0];
                                if (emb_raw == NULL) {
                                    test_vio_err("emb_raw is NULL, failed to get embed data");
                                    return -1;
                                }
                                test_vio_info("emb_raw address: %p", emb_raw);
                                test_vio_info("emb_info address: %p", &emb_info);
                                emb_info.frame_id = vio_buf.img_info.frame_id;
                                emb_info.time_stamp = vio_buf.img_info.time_stamp;
                                ret = hb_cam_parse_embed_data(pipe_id, emb_raw, &emb_info);
                                test_vio_info("hb_cam_parse_embed_data i=%d  ret = %d\n", pipe_id,ret);
                                if(ret < 0){
                                    test_vio_err("hb_cam_parse_embed_data fail = %d\n",ret);
                                    hb_cam_stop(pipe_id);
                                    hb_cam_deinit(vio_ctx.cam_index);
                                    return -1;
                                }
                                test_vio_info("Parsed embed data: frame_id=%d, time_stamp=%lu\n",
                                emb_info.frame_id, emb_info.time_stamp);
                        }

                        if ((i != 0)&&(vin_ctx.check_frameinfo == 0)) {
                            check_frame_info_usr(former_frame_info[pipe_id], vio_buf.img_info, 
                                            vin_ctx.fps[pipe_id], TIME_TOLERANCE, frameinfo_check_mask);
                            if (vin_ctx.lpwm_trig_tv == 1){
                                if(vin_ctx.sensor_lpwm_tv & BIT(pipe_id)){
                                    check_frame_info_usr_lpwm(former_frame_info[pipe_id], vio_buf.img_info, 
                                        vin_ctx.fps[pipe_id], TIME_TOLERANCE, frameinfo_check_mask);
                                }
                            }
                            if((frameinfo_check_mask & FRAME_DELAY) && 
                                ((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                                test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                    pipe_id, pym_buf.pym_img_info.frame_id, frame_delay);
                            }
                        }
                            former_frame_info[data_type_index] = vio_buf.img_info;
                        (void)print_frame_info(data_type_index, &vio_buf);
                        //calc_fps_flag_e flag = get_frame_flag(index);
                        if(vin_ctx.check_fps == 0){
                            calc_fps_flag_e flag = get_frame_flag(i);
                            int check_fps_2 = ((vio_ctx.need_dump == 0) && 
                                    (vin_ctx.hbplayer_show_cim)) ? vin_ctx.fps[pipe_id] : NO_CHECK_FPS;
                            calc_fps(pipe_id, flag,check_fps_2);
                        }
                        if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                            dump_vio_buf(data_type_index, pid, &vio_buf);
                        }
                        clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
                        free_vio_buf(data_type_index, &vio_buf);
                        clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
                        test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms)", 
                        pipe_id, vio_buf.img_info.frame_id, vio_buf_name[data_type_index], 
                        time_cost(tp1, tp4, MILLISECOND), time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND));

                        if (vin_ctx.hbplayer_show_cim) {
                        test_vio_info("send Pipe(%u) data type(%d) to hbplayer\n", pipe_id, vio_buf.img_info.img_format);
                        if ((vio_buf.img_info.img_format >= HB_RAW && vio_buf.img_info.img_format <= HB_RAW24) || vio_buf.img_info.img_format == HB_RGB) {
                            raw_img_hbplayer_show(vpm_vin_event, &vio_buf);
                        } else if (vio_buf.img_info.img_format >= HB_YUV422 && vio_buf.img_info.img_format <= HB_YUV444) {
                            yuv_img_hbplayer_show(vpm_vin_event, &vio_buf);
                        } else {
                            yuv_img_hbplayer_show(vpm_vin_event, &vio_buf);
                            raw_img_hbplayer_show(vpm_vin_event, &vio_buf);
                        }
                    }

                    }
                
                }

            }
            
        }

        pthread_mutex_lock(&frame_mutex);
        frame_counts[pipe_id]++;

        if (frame_counts[pipe_id] > max_frame_count) {
            max_frame_count = frame_counts[pipe_id];
        }

        int all_reached = 1; 

        for (int l = 0; l < MAX_PIPE; l++) {
            if (vin_ctx.cam_pipeline & BIT(l) ) {
                if (frame_counts[l]  < vio_ctx.get_data_loops) {
                    all_reached = 0;
                    break; 
                }
            }
        }
        if (all_reached) {
            all_threads_done = 1;
            pthread_cond_broadcast(&frame_cond); 
        }
        pthread_mutex_unlock(&frame_mutex);

    }
    return 0;

}

void *cam_reset_thread(void *arg)
{
    int ret = 0;
    while(1){
        for(int i = 0; i < MAX_PIPE; i++){
            if (((g_good_mask & BIT(i)) == 0) && (vio_ctx.vio_pipe_mask & BIT(i))) {
                ret = hb_cam_reset(i);
                if (ret == 0){
                    ret = hb_vio_start_pipeline(i);
                    if(ret == 0){
                        test_vio_info("pipe %d cam reset success, start get data", i);
                        g_good_mask = g_good_mask | BIT(i);
                        work_info_t* new_worker = malloc(sizeof(work_info_t));
                        memset(new_worker, 0, sizeof(work_info_t));
                        new_worker->pipe_id = i;
                        pthread_create(&(new_worker->thid), NULL, vin_get_data_work, (void*)new_worker);
                        pthread_detach(new_worker->thid);
                    } else {
                        test_vio_err("hb_vio_start_pipeline %d failed, ret=%d", i, ret);
                    }
                } else {
                    test_vio_info("pipe %d try to cam_reset....", i);
                }

            }
        }
        if ((g_timer_terminate_flag == 1) || (g_good_mask == vio_ctx.vio_pipe_mask)){
            break;
        }
        sleep(1);
        pthread_mutex_lock(&frame_mutex);
        if (all_threads_done) {
            pthread_mutex_unlock(&frame_mutex);
            break;
        }
        pthread_mutex_unlock(&frame_mutex);
    }

    pthread_exit(NULL);
}

int cam_reset_retry()
{
    int ret = 0;
    ret = hb_vio_init(vio_ctx.vpm_cfg_file);
    if(ret != 0){
        test_vio_err("hb_vio_init failed, ret=%d", ret);
    }
    ret = hb_cam_init(vio_ctx.cam_index, vio_ctx.cam_cfg_file);
    if (vin_ctx.cam_init_mask == 0 && ret != 0) {
        test_vio_err("hb_cam_init failed, ret=%d", ret);
    }
    if (vin_ctx.cam_init_mask != 0) {
        vin_ctx.partial_enable = (ret == 0) ? vio_ctx.vio_pipe_mask : ret;
        test_vio_info("cam_port_mask 0x%x, partial_enable 0x%x\n", vio_ctx.cam_port_mask, vin_ctx.partial_enable);
    }

    if(ret > 0){
        g_good_mask = ret;
	    pthread_create(&g_cam_reset_tid, NULL, cam_reset_thread, NULL);
        pthread_detach(g_cam_reset_tid);
    } else {
        g_good_mask = vio_ctx.vio_pipe_mask;
    }
    for (int i = 0; i < MAX_PIPE; i++){
        if (g_good_mask & BIT(i)){
            ret = hb_vio_start_pipeline(i);
            if(ret != 0){
                test_vio_err("hb_vio_start_pipeline(%d) failed, ret=%d", i, ret);
            }
        }
    }
    return ret;
}

void *vin_get_data_work(void *arg)
{
	int ret = 0;
	work_info_t* info = (work_info_t*)arg;
        test_alog_debug("pipe_id(%d) test vin get_data thread(%lu)---runing.\n",info->pipe_id, info->thid);
		ret = get_data(info->pipe_id);
		if (ret == 0) {
			test_alog_debug("pipe_id(%d) test vin get_data thread(%lu)---end.\n",info->pipe_id, info->thid);
		} else {
			test_alog_err(
				"pipe_id(%d) vin get_data thread(%lu)---error %d.\n",
				info->pipe_id, info->thid,
				ret);
		}
        
        pthread_mutex_lock(&frame_mutex);
        while (!all_threads_done) {
            pthread_cond_wait(&frame_cond, &frame_mutex);
        }
        
        pthread_mutex_unlock(&frame_mutex);
		usleep(1 * 1000 * 1000);
	    pthread_exit(NULL);
        pthread_mutex_destroy(&time_lock);
}

void print_img_info(uint32_t pipe_id, VIO_INFO_TYPE_E info_type){
    chn_img_info_t* img_info;
    hb_mem_common_buf_t common_buf;
    int64_t buf_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
    uint32_t i = 0;
    int ret = 0;

    if (info_type == HB_VIO_PYM_V3_IMG_INFO){
        ret = hb_mem_alloc_com_buf(sizeof(chn_img_info_t) * MAX_DS_LAYER_NUM, buf_flags, &common_buf);
    } else if (info_type == HB_VIO_ISP_IMG_INFO){
        ret = hb_mem_alloc_com_buf(sizeof(chn_img_info_t), buf_flags, &common_buf);
    } else {
        test_vio_err("Unsupported info type !");
        return;
    }

    if (ret != 0){
        test_vio_err("Img info buf alloc failed. ret  = %d", ret);
    }

    img_info = (chn_img_info_t*) common_buf.virt_addr;
    memset(img_info, 0, common_buf.size);

    ret = hb_vio_get_param(pipe_id, info_type, img_info);
    if (ret != 0){
        test_vio_err("hb_vio_get_param failed. ret  = %d", ret);
    } else{
        if (info_type == HB_VIO_PYM_V3_IMG_INFO){
            for (i = 0; i < MAX_DS_LAYER_NUM; i++){
                test_vio_info("=====================================PYM INFO======================================");
                test_vio_info("pipe %d get_param pym layer %d buffer count %d", pipe_id, i, (img_info + i)->buf_count );
                test_vio_info("pipe %d get_param pym layer %d format %d", pipe_id, i, (img_info + i)->format);
                test_vio_info("pipe %d get_param pym layer %d width %d", pipe_id, i, (img_info + i)->width);
                test_vio_info("pipe %d get_param pym layer %d height %d", pipe_id, i, (img_info + i)->height);
            }
        } else if (info_type == HB_VIO_ISP_IMG_INFO){
            test_vio_info("=====================================ISP INFO======================================");
            test_vio_info("pipe %d get_param isp buffer count %d", pipe_id, img_info->buf_count );
            test_vio_info("pipe %d get_param isp format %d", pipe_id, img_info->format);
            test_vio_info("pipe %d get_param isp width %d", pipe_id, img_info->width);
            test_vio_info("pipe %d get_param isp height %d", pipe_id, img_info->height);
        }
    }
    hb_mem_free_buf(common_buf.fd);

}

/*int pym_img_hbplayer_show(tool_event_t		*vpm_vin_event,
			  const pym_buffer_v3_t *pym_buf,
			  PYM_LAYER_TYPE_E	 enable_layer)
{
	uint32_t pipe_id;
	uint32_t img_width = 0;
	uint32_t img_height = 0;
	uint32_t img_stride_size = 0;
	char	*plane0_addr = NULL;
	char	*plane1_addr = NULL;
	uint32_t type_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA) {
		test_vio_info("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

	pic_info_t hbplayer_info;

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.pipe_id = pym_buf->pym_img_info.pipeline_id << 8;
	hbplayer_info.chn_id = enable_layer;

	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		img_width = pym_buf->ds_out[type_index].width;
		img_height = pym_buf->ds_out[type_index].height;
		img_stride_size = pym_buf->ds_out[type_index].stride_size;
		plane0_addr = pym_buf->ds_out[type_index].addr[0];
		plane1_addr = pym_buf->ds_out[type_index].addr[1];
	}

	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_err(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, enable_layer, type_index,
			hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_yuv_pic(vpm_vin_event, &hbplayer_info, (void *)plane0_addr,
			     size, (void *)(plane1_addr), size / 2, 0, 0);
	test_vio_info(
		"Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		"plane size %d add0 %p add1 %p\n",
		pipe_id, enable_layer, type_index, hbplayer_info.frame_id,
		buf_index, hbplayer_info.width, hbplayer_info.height,
		hbplayer_info.stride, size, plane0_addr, plane1_addr);
	return 0;
}*/

/*static int check_all_suspended(int mask) {
    for (int i = 0; i < MAX_PIPE; i++) {
        if ((mask & (1 << i)) && g_test_suspended[i] != 1) {
            return 1;
        }
    }
    return 0;
}

int vps_pwr_callback (pwr_act_t act, void *arg){
    int ret = 0;
    if (act == PWR_ACT_SUSPEND){
        g_test_running = 0;
        if(vio_ctx.vio_pipe_mask > 0){
            while(1){
                ret = check_all_suspended(vio_ctx.vio_pipe_mask);
                if (ret == 0) {
                    break;
                } else {
                    usleep(100);
                }
            }
            ret = hb_vio_deinit();
            test_vio_info("system suspend, pwrctl cb deinit vio");
        }
    } else if (act == PWR_ACT_RESUME){
        if(vio_ctx.vio_pipe_mask > 0){
            ret = hb_vio_init(vio_ctx.vpm_cfg_file);
            test_vio_info("system awake, pwrctl cb init vio");
        }
        g_test_running = 1;

    } else {
        test_vio_warn("unkwon power act %d", act);
    }
    return ret;
}*/


