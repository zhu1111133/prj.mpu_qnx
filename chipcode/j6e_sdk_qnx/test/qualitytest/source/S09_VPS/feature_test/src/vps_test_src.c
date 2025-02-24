#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>
#include <errno.h>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hbn_vpf_interface.h"
#include "hb_vpm_common.h"
#include "hb_api_isp.h"
#include "hb_vpfhl_interface.h"
#include "idu_interface.h"

#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "vps_test.h"
#include "stitch_test.h"
#include "buf_queue.h"
#include "vpfhl_pym_test.h"
#include "vpfhl_gdc_test.h"
#include "vpfhl_sth_test.h"
#include "hb_tool_server.h"

#define TIME_TOLERANCE 100000
#define FRAME_DELAY_TOLERANCE 100
#define DECOUPLE_TEST_NUM 4
#define MAX_DATA_TYPE_ONE_PIPE 6 // Temporarily, up to 6 datatype can be obatained

int g_timer_terminate_flag = 0;
static int g_good_mask = 0;
static pthread_t g_cam_reset_tid = 0;
int g_test_running = 1;
int g_test_suspended[MAX_PIPE] = {0};
// static int g_get_data_terminate_flag = 0;
vps_test_context_t vps_ctx;
vio_test_context_t vio_ctx;
hbn_vnode_handle_t g_pym_handle[MAX_PYM_HW_ID];
hbn_vnode_handle_t g_gdc_handle[MAX_GDC_HW_ID];
hbn_vnode_handle_t g_sth_handle;
tool_event_t* vps_test_event;
static int g_latest_frameid[MAX_PIPE][DATA_INDEX_MAX];
static int g_frame_get_flag[MAX_PIPE][DATA_INDEX_MAX];
static int g_ready_sleep_flag[MAX_PIPE];
static pthread_mutex_t g_pipe_mtx[MAX_PIPE];
static pthread_cond_t g_pipe_cond[MAX_PIPE];

int32_t get_vio_multi_flag(void)
{
	// int32_t fd, val;
	// ssize_t rcnt;
	// char buff[32];

	// fd = open(MULTI_FLAG_PATH, OPEN_FLAG_RW);
	// if (fd < 0) {
	// 	test_vio_warn("open %s fail\n", MULTI_FLAG_PATH);
	// 	return -1;
	// }
	// rcnt = read(fd, (void *)buff, sizeof(buff));
	// if (rcnt < 1) {
	// 	test_vio_warn("read fail %ld\n", rcnt);
	// 	(void)close(fd);
	// 	return -1;
	// }
	// errno = 0;
	// val = (int32_t)strtol(buff, NULL, 0);
	// if (errno != 0) {
	// 	test_vio_warn("strtol fail, errno: %d\n", errno);
	// }
	// (void)close(fd);
	return 0;
}

void exec_shell(const char *command, char *output, size_t output_size) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        test_vio_err("popen failed");
        return;
    }

    if (output != NULL) {
        memset(output, 0, output_size);
        size_t total_read = 0;
        while (fgets(output + total_read, output_size - total_read, fp) != NULL) {
            total_read = strlen(output);
            if (total_read >= output_size - 1) {
                break;
            }
        }
    }

    int status = pclose(fp);
    if (status == -1) {
        test_vio_err("pclose failed");
        return;
    }
    
}

void endless_loop(){
    test_vio_warn("Enter endless loop because of error!!!");
    int loop = 0;
    while (1){
        test_vio_info("endless loop%d...", loop);
        loop++;
        sleep(10);
    }
}

int rename_trace_file() {
    const char *filename = "trace.dat";
    if (access(filename, F_OK) == -1) {
        return 1;
    }

    char new_filename[256];
    int index = 1;
    do {
        snprintf(new_filename, sizeof(new_filename), "trace.dat.%d", index);
        index++;
    } while (access(new_filename, F_OK) == 0);

    if (rename(filename, new_filename) == 0) {
        return 0;
    } else {
        test_vio_err("rename failed");
        return -1;
    }
}

void start_vio_trace(){
    char output[1024];
    exec_shell("stat=$(trace-cmd stat);if echo ${stat} |grep -q \"vio_trace\" && echo ${stat} |grep -q \"Tracing is enabled\"; then echo true;else echo false;fi",
        output, sizeof(output));
    if(strcmp("true\n", output) == 0){
        test_vio_info("no need to start vio_trace");
    } else {
        test_vio_info("starting vio_trace");
        exec_shell("trace-cmd reset -b 20480", NULL, 0);
        exec_shell("trace-cmd start -e  vio_trace", NULL, 0);
        test_vio_info("vio_trace start done");
    }
}

void extract_trace(){
    test_vio_keyinfo("Extracting trace.dat...");
    (void)rename_trace_file();
    exec_shell("trace-cmd extract", NULL, 0);
    test_vio_keyinfo("Extract finished");
}

static int gdc_cfg_bin_update_with_bin(int pipe_id, char* bin_file, int is_gdc_opt){
    struct stat statbuf;
    int ret = 0;
    ret = stat(bin_file, &statbuf);
    if(ret != 0){
        test_vio_err("stat failed.");
        return ret;
    }
    int cfg_bin_size = statbuf.st_size;
    void* cfg_bin_buf = malloc(cfg_bin_size);
    memset(cfg_bin_buf, 0, cfg_bin_size);
    int cfg_bin_fd = open(bin_file, O_RDWR);
    if(cfg_bin_fd < 0){
        test_vio_err("open failed.");
        free(cfg_bin_buf);
        cfg_bin_buf = NULL;
        return -1;
    }
    ret = read(cfg_bin_fd, cfg_bin_buf, cfg_bin_size);
    if (ret != cfg_bin_size) {
        test_vio_err("read file %s failed... read size:%d, actual:%d", bin_file, ret, cfg_bin_size);
        free(cfg_bin_buf);
        cfg_bin_buf = NULL;
    }
    close(cfg_bin_fd);
    if(is_gdc_opt == 1){
        ret = hb_vio_set_gdc_cfg_opt(pipe_id, vps_ctx.gdc_id[pipe_id], cfg_bin_buf, cfg_bin_size);
    } else {
        ret = hb_vio_set_gdc_cfg(pipe_id, (uint32_t*)cfg_bin_buf, cfg_bin_size);
    }

    if(ret != 0){
        test_vio_err("pipe %d error set gdc cfg bin, ret = %d", pipe_id, ret);
    }
    
    if(cfg_bin_buf != NULL){
        free(cfg_bin_buf);
        cfg_bin_buf = NULL;
    }

    return ret;
}

int set_gdc_cfg(int gdc_pipe_mask, char* layout_cfg_file[MAX_PIPE], char* gdc_bin_file[MAX_PIPE], int gdc_api[MAX_PIPE]){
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
            } else if (gdc_bin_file[i] != NULL){
                ret = gdc_cfg_bin_update_with_bin(i, gdc_bin_file[i], is_gdc_opt);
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

static int check_all_suspended(int mask) {
    for (int i = 0; i < MAX_PIPE; i++) {
        if ((mask & (1 << i)) && g_test_suspended[i] != 1) {
            return 1;
        }
    }
    return 0;
}


int pym_img_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf, PYM_LAYER_TYPE enable_layer)
{
	uint32_t pipe_id;
	uint32_t img_width;
	uint32_t img_height;
	uint32_t img_stride_size;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;
	uint32_t type_index = 0;
	uint32_t ds_index = 0;

	if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA || event == NULL) {
		test_vio_info("invaild param set, err.");
		return -1;
	}
	pipe_id = pym_buf->pym_img_info.pipeline_id;
	int buf_index = pym_buf->pym_img_info.buf_index;

	pic_info_t hbplayer_info = {0};
	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = pym_buf->pym_img_info.frame_id;
	hbplayer_info.pipe_id = pym_buf->pym_img_info.pipeline_id;
	hbplayer_info.chn_id = enable_layer;

	ds_index = (uint32_t)enable_layer;
	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {

		img_width = pym_buf->ds_out[ds_index].width;
		img_height = pym_buf->ds_out[ds_index].height;
		img_stride_size = pym_buf->ds_out[ds_index].stride_size;
		plane0_addr = pym_buf->ds_out[ds_index].addr[0];
		plane1_addr = pym_buf->ds_out[ds_index].addr[1];
	}
	hbplayer_info.width = img_width;
	hbplayer_info.height = img_height;
	hbplayer_info.stride = img_stride_size;

	uint32_t size = img_stride_size * img_height;
	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_info(
			"Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
			hbplayer_info.height, hbplayer_info.stride);
		return -1;
	}
	hb_tool_send_yuv_pic((tool_event_t *)event, &hbplayer_info, (void *)plane0_addr, size, (void *)(plane1_addr),
			     size / 2, 0, 0);
	test_vio_info("Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		      "plane size %d  add0 %p add1 %p\n",
		      pipe_id, enable_layer, type_index, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
		      hbplayer_info.height, hbplayer_info.stride, size, plane0_addr, plane1_addr);
	return 0;
}

int normal_img_hbplayer_show(void *event, const hb_vio_buffer_t *normal_buf)
{
	uint32_t pipe_id;
	char *plane0_addr = NULL;
	char *plane1_addr = NULL;

	if (normal_buf == NULL) {
		test_vio_info("NULL param set, err.");
		return -1;
	}
	pipe_id = normal_buf->img_info.pipeline_id;
	int buf_index = normal_buf->img_info.buf_index;

	pic_info_t hbplayer_info = {0};

	hbplayer_info.type = YUV_DATA;
	hbplayer_info.format = YUVNV12;
	hbplayer_info.frame_id = normal_buf->img_info.frame_id;

	plane0_addr = normal_buf->img_addr.addr[0];
	plane1_addr = normal_buf->img_addr.addr[1];

	hbplayer_info.width = normal_buf->img_addr.width;
	hbplayer_info.height = normal_buf->img_addr.height;
	hbplayer_info.stride = normal_buf->img_addr.stride_size;
	hbplayer_info.chn_id = 0;
	hbplayer_info.pipe_id = pipe_id;
	uint32_t size = hbplayer_info.height * hbplayer_info.stride;
	uint32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = { 0 };

	switch (normal_buf->img_info.img_format) {
	case HB_YUV422:
		hbplayer_info.format = YUV422;
		test_vio_info("isp image format YUV422 buf plane0 size (%d)plane1 size(%d)\n",
			      normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
		plane_size[0] = size;
		plane_size[1] = size;
		test_vio_info("isp image format YUV422 y plane size %u\n", size);
		break;
	case HB_YUV420SP:
		hbplayer_info.format = YUVNV12;
		test_vio_info("isp image format NV12 buf plane0 size (%d)plane1 size(%d)\n",
			      normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
		plane_size[0] = size;
		plane_size[1] = size / 2;
		test_vio_info("isp image format NV12 y planesiz %u\n", size);
		break;
	default:
		test_vio_info("invaild image format %d\n", (int32_t)normal_buf->img_info.img_format);
		return -1;
	}

	if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
		test_vio_info("Pipe(%u) invaild frame %d buf%d size w x h = %d x %d stride %d, skip send hbplayer\n",
			      pipe_id,

			      hbplayer_info.frame_id, buf_index, hbplayer_info.width, hbplayer_info.height,
			      hbplayer_info.stride);
		return -1;
	}

	test_vio_info("Pipe(%u) yuv Send to Hbplayer frame %d buf%d size w x h = %d x %d stride %d "
		      "plane size %d add0 %p size %u add1 %p size %u\n",
		      pipe_id, hbplayer_info.frame_id, buf_index, hbplayer_info.width, hbplayer_info.height,
		      hbplayer_info.stride, size, plane0_addr, plane_size[0], plane1_addr, plane_size[1]);
	hb_tool_send_yuv_pic((tool_event_t *)event, &hbplayer_info, (void *)plane0_addr, plane_size[0],
			     (void *)(plane1_addr), plane_size[1], 0, 0);


	return 0;
}

int32_t idu_test_process(idu_test_config_t *idu_ctx)
{
	int32_t		ret = 0;
	uint64_t	request_vsync_count = 1;

	// layer 0
	ret = hb_disp_check_video_bufaddr_valid_id(idu_ctx->data_size * 8, 0,
						   idu_ctx->idu_id);
	if (ret) {
		test_vio_err("idu(%d) check_video_bufaddr_valid ret=%d\n",
			     idu_ctx->idu_id, ret);
	}

	ret = hb_disp_set_video_bufaddr_id(idu_ctx->idu_id, 0,
					   (void *)idu_ctx->addr_y,
					   (void *)idu_ctx->addr_c);
	if (ret) {
		test_vio_err("idu(%d) set_video_bufaddr ret=%d\n",
			     idu_ctx->idu_id, ret);
	}
	ret = hb_disp_get_disp_done_sync_id(idu_ctx->idu_id,
					    request_vsync_count);
	if (ret) {
		test_vio_err("idu(%d)  get_disp_done_sync ret=%d\n",
			     idu_ctx->idu_id, ret);
	}

	test_vio_info("idu(%d) process done.\n", idu_ctx->idu_id);

	return 0;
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
        if (g_timer_terminate_flag == 1){
            pthread_exit(NULL);
        }

        if (time2.tv_sec - time1.tv_sec >= 3600){
            for (int i = 0; i < MAX_PIPE; i++){
                if (g_frame_drop_cnt[i] > 0){
                    test_vio_warn("This hour(%ld - %ld) pipe %d frame drop = %d", 
                                    time1.tv_sec, time2.tv_sec, i, g_frame_drop_cnt[i] - frame_loss_hour[i]);
                    total_frame_loss_hour += g_frame_drop_cnt[i] - frame_loss_hour[i];
                    frame_loss_hour[i] = g_frame_drop_cnt[i];
                } 
            }
            if (total_frame_loss_hour > 0){
                test_vio_warn("This hour(%ld - %ld) total frame drop = %d", 
                                time1.tv_sec, time2.tv_sec, total_frame_loss_hour);
            }  
            time1 = time2;
        }

    }

}

int count_pipe_num(int mask) {
    int count = 0;
    while (mask) {
        count += mask & 1;
        mask >>= 1;
    }
    return count;
}

int get_img_info_from_pym(PYM_LAYER_TYPE pym_layer, const pym_buffer_v3_t *pym_data, hb_vio_buffer_t *data){
	if (data == NULL || pym_data == NULL || pym_layer >= PYM_INVAILD_DATA || pym_layer < PYM_DS0_DATA) {
		test_vio_err("get_img_info_from_pym -> invaild param set\n");
		return -1;
	}
	uint32_t pipe_id = pym_data->pym_img_info.pipeline_id;
	data->img_info = pym_data->pym_img_info;

	uint32_t layer_index;

	layer_index = (uint32_t)pym_layer;

	data->img_addr = pym_data->ds_out[layer_index];
	data->img_info.size[0] = data->img_addr.width * data->img_addr.height;
	data->img_info.size[1] = data->img_info.size[0] / 2;
	test_vio_verbose("Pipe(%u)Pym layer %d info: frame %d buf index %d,fd0=%d,fd1=%d\n", pipe_id, pym_layer,
		      data->img_info.frame_id, data->img_info.buf_index, data->img_info.fd[0], data->img_info.fd[1]);
	test_vio_verbose(
		"Pipe(%u)Pym layer %d info: frame %d buf %d w x h = %d x %d addr0 %p, addr1 %p pddr0 0x%lx pddr1 0x%lx size0 %u size1 %u\n",
		pipe_id, pym_layer, data->img_info.frame_id, data->img_info.buf_index, data->img_addr.width,
		data->img_addr.height, data->img_addr.addr[0], data->img_addr.addr[1], data->img_addr.paddr[0],
		data->img_addr.paddr[1], data->img_info.size[0], data->img_info.size[1]);
	return 0;
}

void sig_handler(int signum) {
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
    signal(signum, SIG_DFL);
    raise(signum);
}

int align_16(int num) {
    if (num % 16 == 0) {
        return num;
    } else {
        return ((num / 16) + 1) * 16;
    }
}

int align_down_2(int num){
    if (num % 2 == 0) {
        return num;
    } else {
        return num - 1;
    }
}

void release_buf_from_queue(buf_trans_controler *buf_ctl, VIO_DATA_TYPE_E buf_type){
    pym_buffer_v3_t pym_buf;
    hb_vio_buffer_t buf;
    buf_ctl_en_lock(buf_ctl);

    if (!vio_test_list_empty(&buf_ctl->buf_queue[DONE])){
        queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, DONE);
        if (buf_node != NULL){
            if(buf_type != HB_VIO_PYM_DATA_V3){
                buf = buf_node->normal_buf;
                free_vio_buf(buf_type, &buf);
            } else {
                pym_buf = buf_node->pym_buf_v3;
                hb_vio_free_pymbuf(pym_buf.pym_img_info.pipeline_id, buf_type, &pym_buf);
            }
            push_queue(buf_ctl, &(buf_node->node), FREE);
            test_vio_info(
                "buf_queue DONE trans to FREE (FREE_Q %d READY_Q %d DONE_Q %d)",
                buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
                buf_ctl->queued_count[DONE]);
        }
    } 
    
    buf_ctl_un_lock(buf_ctl);
}

void push_vio_data_to_buf_queue(buf_trans_controler *buf_ctl, VIO_DATA_TYPE_E buf_type, hb_vio_buffer_t buf,
                                    uint32_t queue_ready_max){
    buf_ctl_en_lock(buf_ctl);
    if (buf_ctl->queued_count[READY] < queue_ready_max){
        queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
        if (buf_node != NULL){
            buf_node->normal_buf = buf;
            buf_node->data_type = buf_type;
            push_queue(buf_ctl, &(buf_node->node), READY);
            test_vio_verbose(
                "buf_queue FREE trans to READY pipe(%d)type(%d)frame(%d) (FREE_Q %d READY_Q %d DONE_Q %d)\n",
                buf.img_info.pipeline_id, buf.img_info.data_type, buf.img_info.frame_id,
                buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
                buf_ctl->queued_count[DONE]);
        }
        else{
            buf_ctl_un_lock(buf_ctl);
            test_vio_warn("vio trans free node was null, release buf. retry !!!\n");
            free_vio_buf(buf_type, &buf);
            return ;
        }
    }
    else{
        test_vio_info(
            "Pipe(%u) READY buf >= %d, release the new buf.(FREE_Q %d READY_Q %d DONE_Q %d)\n",
            buf.img_info.pipeline_id, queue_ready_max, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
            buf_ctl->queued_count[DONE]);
        free_vio_buf(buf_type, &buf);
    }
    buf_ctl_un_lock(buf_ctl);
}

void push_pym_data_to_buf_queue(buf_trans_controler *buf_ctl, pym_buffer_v3_t pym_buf, uint32_t queue_ready_max){
    buf_ctl_en_lock(buf_ctl);
    if (buf_ctl->queued_count[READY] < queue_ready_max){
        queue_node_t *buf_node = (queue_node_t *)pop_queue(buf_ctl, FREE);
        if (buf_node != NULL){
            buf_node->pym_buf_v3 = pym_buf;
            buf_node->data_type = HB_VIO_PYM_DATA_V3;
            push_queue(buf_ctl, &(buf_node->node), READY);
            test_vio_info(
                "buf_queue FREE trans to READY pipe(%d)type(%d)frame(%d) (FREE_Q %d READY_Q %d DONE_Q %d)\n",
                pym_buf.pym_img_info.pipeline_id, pym_buf.pym_img_info.data_type, pym_buf.pym_img_info.frame_id,
                buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY], buf_ctl->queued_count[DONE]);
        }
        else{
            buf_ctl_un_lock(buf_ctl);
            test_vio_warn("vio trans free node was null, release buf. retry !!!\n");
            hb_vio_free_pymbuf(pym_buf.pym_img_info.pipeline_id, HB_VIO_PYM_DATA_V3, &pym_buf);
            return ;
        }
    }
    else{
        test_vio_info(
            "Pipe(%u) READY buf >= %d, release the new buf.(FREE_Q %d READY_Q %d DONE_Q %d)\n",
            pym_buf.pym_img_info.pipeline_id, queue_ready_max, buf_ctl->queued_count[FREE], buf_ctl->queued_count[READY],
            buf_ctl->queued_count[DONE]);
        hb_vio_free_pymbuf(pym_buf.pym_img_info.pipeline_id, HB_VIO_PYM_DATA_V3, &pym_buf);
    }
    buf_ctl_un_lock(buf_ctl);
}

static void image_memcpy(address_info_t buf_addr, int64_t* accumulate_time){
    hb_mem_common_buf_t y_com_buf;
    hb_mem_common_buf_t uv_com_buf;
    struct timespec memcpy_time_before;
    struct timespec memcpy_time_after;
    int64_t memcpy_time = 0;
    int64_t buf_flags = HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED;
    int y_size, uv_size;
    if (buf_addr.stride_size != 0)
        y_size = buf_addr.stride_size * buf_addr.height;
    else
        y_size = buf_addr.width * buf_addr.height;
    uv_size = y_size / 2;
    hb_mem_alloc_com_buf(y_size, buf_flags, &y_com_buf);
    hb_mem_alloc_com_buf(uv_size, buf_flags, &uv_com_buf);
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &memcpy_time_before);
    memcpy(y_com_buf.virt_addr, buf_addr.addr[0], y_size);
    memcpy(uv_com_buf.virt_addr, buf_addr.addr[1], uv_size);
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &memcpy_time_after);
    memcpy_time = (memcpy_time_after.tv_sec - memcpy_time_before.tv_sec) * 1000000000 + (memcpy_time_after.tv_nsec - memcpy_time_before.tv_nsec);
    //test_vio_info("memcpy_time %ld", memcpy_time);
    *accumulate_time += memcpy_time;
    hb_mem_free_buf(y_com_buf.fd);
    hb_mem_free_buf(uv_com_buf.fd);
}

int image_compare_nv12(int pipe_id, int index, int width, int height, int stride, char* yaddr, char* uvaddr){
    hb_mem_graphic_buf_t graph_buf;
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                        HB_MEM_USAGE_CPU_READ_OFTEN |
                        HB_MEM_USAGE_CPU_WRITE_OFTEN |
                        HB_MEM_USAGE_MAP_INITIALIZED |
                        HB_MEM_USAGE_CACHED;
    static char* base_y_addr[MAX_PIPE];
    static char* base_uv_addr[MAX_PIPE];
    int y_size = stride * height;
    int uv_size = y_size / 2;
    int ret = 0;
    int need_update = 0;

    if ((yaddr == NULL) || (uvaddr == NULL)){
        test_vio_warn("Image compare pipe %d index %d addr is null!", 
                        pipe_id, index);
        return -1;
    }

    if (index > 0){
        hb_mem_invalidate_buf_with_vaddr(
            (uint64_t)base_y_addr[pipe_id], 
            y_size);
        hb_mem_invalidate_buf_with_vaddr(
            (uint64_t)base_uv_addr[pipe_id], 
            uv_size);
        ret = memcmp(base_y_addr[pipe_id], yaddr, y_size);
        if(ret != 0) {
            test_vio_warn("pipe %d index %d image is different from last frame!", 
                            pipe_id, index);
            need_update = 1;
        }
        ret = memcmp(base_uv_addr[pipe_id], uvaddr, uv_size);
        if(ret != 0) {
            test_vio_warn("pipe %d index %d image is different from last frame!", 
                            pipe_id, index);
            need_update = 1;
        }
        if (index == vio_ctx.get_data_loops - 1){
            hb_mem_free_buf_with_vaddr((uint64_t)base_y_addr[pipe_id]);
        }
        test_vio_info("pipe %d index %d check ok", pipe_id, index);
    }

    if (need_update == 1){
        hb_mem_free_buf_with_vaddr((uint64_t)base_y_addr[pipe_id]);
    }

    if ((index == 0) || (need_update == 1)){
        memset(&graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
        hb_mem_alloc_graph_buf(width, height, MEM_PIX_FMT_NV12, 
                            alloc_flags, stride, height,
                            &graph_buf);
        memset(graph_buf.virt_addr[0], 0, graph_buf.size[0]);
        memset(graph_buf.virt_addr[1], 0, graph_buf.size[1]);
        base_y_addr[pipe_id] = (char*)graph_buf.virt_addr[0];
        base_uv_addr[pipe_id] = (char*)graph_buf.virt_addr[1];
        memcpy(base_y_addr[pipe_id], yaddr, graph_buf.size[0]);
        memcpy(base_uv_addr[pipe_id], uvaddr, graph_buf.size[1]);
        hb_mem_flush_buf_with_vaddr(
            (uint64_t)base_y_addr[pipe_id], 
            graph_buf.size[0]);
        hb_mem_flush_buf_with_vaddr(
            (uint64_t)base_uv_addr[pipe_id], 
            graph_buf.size[1]);
        return 1;
    }

    return 0;

}

int get_fb_dump_flag(int thread_id, int index, int width, int height, int stride, char* yaddr, char* uvaddr){
    int result = 0;
    int ret = 0;
    if (vps_ctx.img_compare > 0){
        ret = image_compare_nv12(thread_id, index, 
                                width, height, stride, 
                                yaddr, uvaddr);
        if(ret != 0){
            result = 1;
        }
    } else {
        if((vio_ctx.need_dump > 0) && (index % vio_ctx.need_dump == 0)){
            result = 1;
        }
    }
    return result;
}

int image_compare_pym_buf(int pipe_id, int index, pym_buffer_v3_t pym_buf){
    hb_mem_graphic_buf_t graph_buf;
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                        HB_MEM_USAGE_CPU_READ_OFTEN |
                        HB_MEM_USAGE_CPU_WRITE_OFTEN |
                        HB_MEM_USAGE_MAP_INITIALIZED |
                        HB_MEM_USAGE_CACHED;
    static char* base_y_addr[MAX_PIPE][MAX_DS_LAYER_NUM];
    static char* base_uv_addr[MAX_PIPE][MAX_DS_LAYER_NUM];
    int y_size[MAX_DS_LAYER_NUM] = {0};
    int uv_size[MAX_DS_LAYER_NUM] = {0};
    int ret = 0;
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        y_size[i] = pym_buf.ds_out[i].stride_size * pym_buf.ds_out[i].height;
        uv_size[i] = y_size[i] / 2;
    }
    if (index == 0){
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if(y_size[i] > 0){
                memset(&graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
                hb_mem_alloc_graph_buf(pym_buf.ds_out[i].width, 
                                        pym_buf.ds_out[i].height,
                                        MEM_PIX_FMT_NV12, alloc_flags, 
                                        pym_buf.ds_out[i].stride_size, 
                                        pym_buf.ds_out[i].height,
                                        &graph_buf);
                memset(graph_buf.virt_addr[0], 0, graph_buf.size[0]);
                memset(graph_buf.virt_addr[1], 0, graph_buf.size[1]);
                base_y_addr[pipe_id][i] = (char*)graph_buf.virt_addr[0];
                base_uv_addr[pipe_id][i] = (char*)graph_buf.virt_addr[1];
                memcpy(base_y_addr[pipe_id][i], pym_buf.ds_out[i].addr[0], graph_buf.size[0]);
                memcpy(base_uv_addr[pipe_id][i], pym_buf.ds_out[i].addr[1], graph_buf.size[1]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][i], 
                    graph_buf.size[0]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][i], 
                    graph_buf.size[1]);
            }
        }
        return 1;
    } else {
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if(y_size[i] > 0){
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][i], 
                    y_size[i]);
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][i], 
                    uv_size[i]);
                if (pym_buf.ds_out[i].stride_size != pym_buf.ds_out[i].width){
                    ret = 0;
                    for(int j = 0; j < pym_buf.ds_out[i].height; j++){
                        ret = memcmp(base_y_addr[pipe_id][i] + (j * pym_buf.ds_out[i].stride_size),
                                    pym_buf.ds_out[i].addr[0] + (j * pym_buf.ds_out[i].stride_size),
                                    pym_buf.ds_out[i].width);
                        if(ret != 0) {
                            test_vio_warn("pipe %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    for(int j = 0; j < pym_buf.ds_out[i].height / 2; j++){
                        ret = memcmp(base_uv_addr[pipe_id][i] + (j * pym_buf.ds_out[i].stride_size),
                                    pym_buf.ds_out[i].addr[1] + (j * pym_buf.ds_out[i].stride_size),
                                    pym_buf.ds_out[i].width);
                        if(ret != 0) {
                            test_vio_warn("pipe %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    
                } else {
                    ret = memcmp(base_y_addr[pipe_id][i], pym_buf.ds_out[i].addr[0], y_size[i]);
                    if(ret != 0) {
                        test_vio_warn("pipe %d index %d image is different from first frame!", 
                                        pipe_id, index);
                        return -1;
                    }
                    ret = memcmp(base_uv_addr[pipe_id][i], pym_buf.ds_out[i].addr[1], uv_size[i]);
                    if(ret != 0) {
                        test_vio_warn("pipe %d index %d image is different from first frame!", 
                                        pipe_id, index);
                        return -1;
                    }
                }
                
                if (index == vio_ctx.get_data_loops - 1){
                    hb_mem_free_buf_with_vaddr((uint64_t)base_y_addr[pipe_id][i]);
                }
            }
        }
        test_vio_info("pipe %d index %d check ok", pipe_id, index);

    }
    return 0;

}

void init_gdc_user_cfg(int in_width, int in_height, int out_width, int out_height, char* layout_cfg, gdc_config_t* gdc_user_config){
    void *gdc_cfg_buf = NULL;
    uint64_t config_size = 0;
    int ret = 0;
    hb_mem_common_buf_t hb_common_buf;
    int64_t alloc_flags = 0;
    alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                  HB_MEM_USAGE_CPU_READ_OFTEN |
                  HB_MEM_USAGE_CPU_WRITE_OFTEN |
                  HB_MEM_USAGE_MAP_INITIALIZED |
                  HB_MEM_USAGE_CACHED;
    
    gdc_user_config->input_width = in_width;
    gdc_user_config->input_height = in_height;
    gdc_user_config->input_stride = in_width;
    gdc_user_config->output_width = out_width;
    gdc_user_config->output_height = out_height;
    gdc_user_config->output_stride = align_16(out_width);
    gdc_user_config->div_width = 0;
    gdc_user_config->div_height = 0;
    gdc_user_config->sequential_mode = 0;
    gdc_user_config->total_planes = 2;
    ret = gdc_cfg_bin_gen(layout_cfg, NULL, &gdc_cfg_buf, &config_size);
    if(ret != 0){
        test_vio_err("gdc cfg bin gen failed!");
    } else {
        gdc_user_config->config_size = config_size;
        memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
        hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf);
        gdc_user_config->config_addr = (uint64_t)hb_common_buf.virt_addr;
        memcpy(hb_common_buf.virt_addr, gdc_cfg_buf, config_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size);
        hb_vio_free_gdc_cfg((uint32_t*)gdc_cfg_buf);
    }
}

static void alloc_usr_vio_buf(int alloc_mode, int pipe_id, int width, int height, VIO_DATA_TYPE_E type, hb_vio_buffer_t* buf){
    int y_size = width * height;
    int uv_size = y_size / 2;
    hb_mem_common_buf_t hb_common_buf;
    hb_mem_graphic_buf_t hb_graph_buf;
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN | 
                            HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_CACHED;
    memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
    memset(&hb_graph_buf, 0, sizeof(hb_mem_graphic_buf_t));

    if (alloc_mode == DISCONTINUOUS_COM_BUF){
        hb_mem_alloc_com_buf(y_size, alloc_flags, &hb_common_buf);
        buf->img_addr.addr[0] = (char*)hb_common_buf.virt_addr;
        buf->img_addr.paddr[0] = hb_common_buf.phys_addr;
        buf->img_addr.fd[0] = hb_common_buf.fd;
        memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
        hb_mem_alloc_com_buf(uv_size, alloc_flags, &hb_common_buf);
        buf->img_addr.addr[1] = (char*)(hb_common_buf.virt_addr);
        buf->img_addr.paddr[1] = hb_common_buf.phys_addr;
        buf->img_addr.fd[1] = hb_common_buf.fd;
        buf->img_info.size[0] = y_size;
        buf->img_info.size[1] = uv_size;
    } else if (alloc_mode == CONTINUOUS_COM_BUF){
        hb_mem_alloc_com_buf(y_size + uv_size, alloc_flags, &hb_common_buf);
        buf->img_addr.addr[0] = (char*)hb_common_buf.virt_addr;
        buf->img_addr.paddr[0] = hb_common_buf.phys_addr;
        buf->img_addr.addr[1] = (char*)(hb_common_buf.virt_addr + y_size);
        buf->img_addr.paddr[1] = hb_common_buf.phys_addr + y_size;
        buf->img_info.size[0] = y_size;
        buf->img_info.size[1] = uv_size;
        buf->img_addr.fd[0] = hb_common_buf.fd;
    } else if ((alloc_mode == DISCONTINUOUS_GRAPH_BUF) || 
                (alloc_mode == CONTINUOUS_GRAPH_BUF)) {
        hb_graph_buf.is_contig = (alloc_mode == DISCONTINUOUS_GRAPH_BUF) ? 0 : 1;
        hb_mem_alloc_graph_buf(width, height, MEM_PIX_FMT_NV12, alloc_flags, 
                                align_16(width), height, &hb_graph_buf);
        buf->img_addr.addr[0] = (char*)hb_graph_buf.virt_addr[0];
        buf->img_addr.paddr[0] = hb_graph_buf.phys_addr[0];
        buf->img_addr.addr[1] = (char*)hb_graph_buf.virt_addr[1];
        buf->img_addr.paddr[1] = hb_graph_buf.phys_addr[1];
        buf->img_info.size[0] = hb_graph_buf.size[0];
        buf->img_info.size[1] = hb_graph_buf.size[1];
        buf->img_addr.fd[0] = hb_graph_buf.fd[0];
        buf->img_addr.fd[1] = hb_graph_buf.fd[1];
    } else {
        test_vio_warn("pipe %d unknown alloc mode %d", pipe_id, alloc_mode);
    }
    buf->img_info.planeCount = 2;
    buf->img_info.pipeline_id = pipe_id;
    buf->img_info.data_type = type;
    buf->img_addr.width = width;
    buf->img_addr.height = height;
    buf->img_addr.stride_size = align_16(width);

}

void init_gdc_dst_buf(int pipe_id, gdc_config_t gdc_cfg, hb_vio_buffer_t* output_buf){
    memset(output_buf, 0, sizeof(hb_vio_buffer_t));
    int dst_alloc_mode = (vps_ctx.usr_alloc_dst_buf == 0) ? DISCONTINUOUS_GRAPH_BUF : vps_ctx.usr_alloc_dst_buf;
    alloc_usr_vio_buf(dst_alloc_mode, pipe_id, gdc_cfg.output_width, gdc_cfg.output_height, 0, output_buf);
    hb_mem_flush_buf_with_vaddr((uint64_t)output_buf->img_addr.addr[0], output_buf->img_info.size[0]);
    hb_mem_flush_buf_with_vaddr((uint64_t)output_buf->img_addr.addr[1], output_buf->img_info.size[1]);

}

static int free_gdc_dst_buf(int pipe_id, int user_dst_buf, hb_vio_buffer_t* dst_buf){
    int ret = 0;
    int dst_alloc_mode = (vps_ctx.usr_alloc_dst_buf == 0) ? DISCONTINUOUS_GRAPH_BUF : vps_ctx.usr_alloc_dst_buf;
    if(user_dst_buf == 1){
        if(dst_alloc_mode == DISCONTINUOUS_COM_BUF){
            ret =  hb_mem_free_buf_with_vaddr((uint64_t)dst_buf->img_addr.addr[0]);
            ret +=  hb_mem_free_buf_with_vaddr((uint64_t)dst_buf->img_addr.addr[1]);
        } else if(dst_alloc_mode >= CONTINUOUS_COM_BUF){
            ret =  hb_mem_free_buf_with_vaddr((uint64_t)dst_buf->img_addr.addr[0]);
        } else {
            test_vio_err("unknwon dst_alloc_mode %d", dst_alloc_mode);
        }
    }
     else {
        ret = hb_vio_free_gdcbuf(pipe_id, dst_buf);
    }

    return ret;
}

int init_fb_src_buf(int pipe_id, char* srcBuf, VIO_DATA_TYPE_E type, hb_vio_buffer_t* fb_src_buf){
    int y_size = 0;
    int uv_size = 0;
    int ret = 0;
    hb_mem_common_buf_t hb_common_buf;
    hb_mem_graphic_buf_t hb_graph_buf;
    memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
    memset(&hb_graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
    int fb_src_width = vps_ctx.fb_input_width[pipe_id];
    int fb_src_height = vps_ctx.fb_input_height[pipe_id];
    if (vps_ctx.usr_alloc_src_buf[pipe_id] == 0){
        if(vps_ctx.adv_user_decouple_test == 1) {
            pipe_id = 0;   //use in adv user decouple test, bsp alloc src buf, only use pipe0
        }
        ret = hb_vio_get_data(pipe_id, type, fb_src_buf);
        if(ret != 0){
            test_vio_err("hb_vio_get_data failed, pipe_id:%d, ret=%d", pipe_id, ret);
            return ret;
        }
        y_size = fb_src_buf->img_addr.stride_size * fb_src_buf->img_addr.height;
        uv_size = y_size / 2;
    } else {
        alloc_usr_vio_buf(vps_ctx.usr_alloc_src_buf[pipe_id], pipe_id, 
                            fb_src_width, fb_src_height, type, fb_src_buf);
        y_size = fb_src_buf->img_info.size[0];
        uv_size = fb_src_buf->img_info.size[1];
    }

    memcpy(fb_src_buf->img_addr.addr[0], srcBuf, y_size);
    memcpy(fb_src_buf->img_addr.addr[1], srcBuf + y_size, uv_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)fb_src_buf->img_addr.addr[0], y_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)fb_src_buf->img_addr.addr[1], uv_size);
    return ret;

}

static int free_fb_src_buf(int pipe_id, VIO_DATA_TYPE_E type, hb_vio_buffer_t* src_buf){
    int ret = 0;
    if(vps_ctx.usr_alloc_src_buf[pipe_id] == DISCONTINUOUS_COM_BUF){
        ret =  hb_mem_free_buf_with_vaddr((uint64_t)src_buf->img_addr.addr[0]);
        ret +=  hb_mem_free_buf_with_vaddr((uint64_t)src_buf->img_addr.addr[1]);
    } else if(vps_ctx.usr_alloc_src_buf[pipe_id] >= CONTINUOUS_COM_BUF){
        ret =  hb_mem_free_buf_with_vaddr((uint64_t)src_buf->img_addr.addr[0]);
    } else {
        if(type == HB_VIO_GDC_FEEDBACK_SRC_DATA){
            ret = hb_vio_free_gdcbuf(pipe_id, src_buf);
        } else if (type == HB_VIO_PYM_FEEDBACK_SRC_DATA){
            ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, src_buf);
        } else {
            test_vio_err("unknown vio data type %d to free", type);
        }
    }

    return ret;
}

static int isp_buf_run_pym(int pipe_id){
    hb_vio_buffer_t isp_buf = { 0 };
    int ret = 0;

    ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &isp_buf);
    if (ret != 0) {
        test_vio_err("pipe(%d) date_type(HB_VIO_ISP_YUV_DATA) get failed...ret=%d", pipe_id, ret);
    } else {
        print_frame_info(HB_VIO_ISP_YUV_DATA, &isp_buf);
        ret = hb_vio_run_pym(pipe_id, &isp_buf);
        if (ret != 0) {
            test_vio_err("pipe(%d) run pym failed..., ret=%d", pipe_id, ret);
        }
        ret = hb_vio_free_ispbuf(pipe_id, &isp_buf);
        if (ret != 0){
            test_vio_err("pipe(%d) hb_vio_free_ispbuf failed...ret=%d", pipe_id, ret);
        }
    }

    return ret;
}

static int cim_buf_run_pym(int pipe_id){
    hb_vio_buffer_t cim_yuv_buf = { 0 };
    int ret = 0;

    ret = hb_cam_get_data(pipe_id, HB_CAM_YUV_DATA, &cim_yuv_buf);
    if (ret != 0){
        test_vio_err("pipe(%d) hb_cam_get_data(HB_CAM_YUV_DATA) failed...ret=%d", pipe_id, ret);
    } else {
        print_frame_info(HB_VIO_CIM_YUV_DATA, &cim_yuv_buf);
        ret = hb_vio_run_pym(pipe_id, &cim_yuv_buf);
        if (ret != 0){
            test_vio_err("pipe(%d) run pym failed..., ret=%d", pipe_id, ret);
        }
        ret = hb_cam_free_data(pipe_id, HB_CAM_YUV_DATA, &cim_yuv_buf);
        if (ret != 0){
            test_vio_err("pipe(%d) hb_cam_free_data failed...ret=%d", pipe_id, ret);
        }
    }

    return ret;
}

int run_gdc(int pipeline_id, hb_vio_buffer_t src_vio_buf, gdc_config_t* gdc_cfg, hb_vio_buffer_t* output_buf){
    int ret = 0;

    if(ret != 0){
        test_vio_err("pipe %d get gdc src buf failed, ret = %d", pipeline_id, ret);
        return ret;
    }
    switch(vps_ctx.gdc_api[pipeline_id]){
        case API_RUN_GDC_WITHOUT_SET_CFG:
        case API_RUN_GDC:
            ret = hb_vio_run_gdc(pipeline_id, &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            break;
        case API_RUN_GDC_OPT:
            ret = hb_vio_run_gdc_opt(pipeline_id, vps_ctx.gdc_id[pipeline_id], 
                                        &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            break;
        case API_RUN_GDC_ADV:
            if(gdc_cfg != NULL){
                ret = hb_vio_run_gdc_adv(pipeline_id, vps_ctx.gdc_id[pipeline_id], gdc_cfg, 
                                            &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            } else {
                test_vio_err("Need gdc user config!");
            }
            break;
        case API_RUN_GDC_ADV_USER:
            if(gdc_cfg != NULL){
                init_gdc_dst_buf(pipeline_id, *gdc_cfg, output_buf);
                ret = hb_vio_run_gdc_adv_user(pipeline_id, vps_ctx.gdc_id[pipeline_id], gdc_cfg, 
                                                &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            } else {
                test_vio_err("Need gdc user config!");
            }
            break;
        case API_RUN_GDC_ADV_NULL_USER_CFG:
            ret = hb_vio_run_gdc_adv(pipeline_id, vps_ctx.gdc_id[pipeline_id], NULL, 
                                        &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            break;
        case API_RUN_GDC_ADV_USER_NULL_USER_CFG:
            init_gdc_dst_buf(pipeline_id, *gdc_cfg, output_buf);
            ret = hb_vio_run_gdc_adv_user(pipeline_id, vps_ctx.gdc_id[pipeline_id], NULL, 
                                            &src_vio_buf, output_buf, vps_ctx.gdc_rotate[pipeline_id]);
            break;

        default: 
            test_vio_err("pipe %d unsupport gdc api %d", 
                            pipeline_id, vps_ctx.gdc_api[pipeline_id]);
            break;
    }
    
    if(ret != 0){
        test_vio_err("pipe %d run gdc (api %d) failed, ret = %d", 
                        pipeline_id, vps_ctx.gdc_api[pipeline_id], ret);
        return ret;
    }

    return ret; 
}

calc_fps_flag_e get_frame_flag(uint32_t index){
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

static int get_file_size(const char *filename) {
    struct stat st;

    if (stat(filename, &st) == 0) {
        return st.st_size; 
    } else {
        perror("Error getting file size");
        return -1; 
    }
}

void fb_ynr(int pipe_id){
    int ret = 0;
    hb_vio_buffer_t src_buf;
    pym_buffer_v3_t pym_buf;
    int pid = getpid();
    const char* extension = strrchr(vps_ctx.fb_input_file[pipe_id], '.');
    char* fb_buf = read_file_to_buf(vps_ctx.fb_input_file[pipe_id]);
    int file_size = get_file_size(vps_ctx.fb_input_file[pipe_id]);
    if ((fb_buf == NULL) || (file_size == -1)) {
        return;
    }

    if (extension && strcmp(extension, ".raw") == 0) {
        for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
            memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
            ret = hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &src_buf);
            if (ret != 0) {
                test_vio_err("pipe %d hb_vio_get_data(HB_VIO_SIF_FEEDBACK_SRC_DATA) failed, ret=%d", pipe_id, ret);
            }
            memcpy(src_buf.img_addr.addr[0], fb_buf, file_size);
            ret = hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
            if (ret != 0) {
                test_vio_err("fb_raw_worker hb_mem_flush_buf_with_vaddr(%d) fail %d", pipe_id, ret);
            }
            ret = hb_vio_run_raw(pipe_id, &src_buf, 30000);
            if (ret != 0) {
                test_vio_err("hb_vio_run_raw(%d) fail %d", pipe_id, ret);
                break;
            }
            ret = hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
            if (ret != 0) {
                test_vio_err("hb_vio_get_data HB_VIO_PYM_DATA_V3, pipe_id:%d fail %d", pipe_id, ret);
                break;
            } else {
                if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                    dump_pym_v3(pym_buf, i, pid); 
                }
                ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
                // ret += hb_vio_free_ispbuf(pipe_id, &src_buf);
                if (ret != 0){
                    test_vio_err("buf free pipe %d failed, ret=%d", pipe_id, ret);
                }
            }
        }
    } else if (extension && strcmp(extension, ".yuv") == 0) {
        //TODO: cim fillback yuv to ynr, maybe not support?
        test_vio_err("currently not support yuv fillback");
        
    } else {
        test_vio_err("unknown input file extension %s", vps_ctx.fb_input_file[pipe_id]);
    }
    free(fb_buf);

}

void fb_isp(int pipe_id){
    int ret = 0;
    hb_vio_buffer_t src_buf;
    hb_vio_buffer_t dst_buf;
    int pid = getpid();
    char* fb_buf = read_file_to_buf(vps_ctx.fb_input_file[pipe_id]);
    int file_size = get_file_size(vps_ctx.fb_input_file[pipe_id]);
    if ((fb_buf == NULL) || (file_size == -1)) {
        return;
    }

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        memset(&src_buf, 0, sizeof(hb_vio_buffer_t));
        ret = hb_vio_get_data(pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &src_buf);
        if (ret != 0) {
            test_vio_err("pipe %d hb_vio_get_data(HB_VIO_SIF_FEEDBACK_SRC_DATA) failed, ret=%d", pipe_id, ret);
        }
        memcpy(src_buf.img_addr.addr[0], fb_buf, file_size);
        ret = hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
        if (ret != 0) {
            test_vio_err("fb_raw_worker hb_mem_flush_buf_with_vaddr(%d) fail %d", pipe_id, ret);
        }
        ret = hb_vio_run_raw(pipe_id, &src_buf, 30000);
        if (ret != 0) {
            test_vio_err("hb_vio_run_raw(%d) fail %d", pipe_id, ret);
            break;
        }
        ret = hb_vio_get_data(pipe_id, HB_VIO_ISP_YUV_DATA, &dst_buf);
        if (ret != 0) {
            test_vio_err("hb_vio_get_data HB_VIO_ISP_YUV_DATA, pipe_id:%d fail %d", pipe_id, ret);
            break;
        } else {
            if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0], dst_buf.img_info.size[0]);
                hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[1], dst_buf.img_info.size[1]);
                dump_vio_buf(HB_VIO_ISP_YUV_DATA, pid, &dst_buf);
            }
            ret = hb_vio_free_ispbuf(pipe_id, &dst_buf);
            if (ret != 0){
                test_vio_err("buf free pipe %d failed, ret=%d", pipe_id, ret);
            }
        }
    }

    free(fb_buf);

}

void fb_pym(int pipe_id){
    int ret = 0;
    hb_vio_buffer_t src_buf;
    pym_buffer_v3_t pym_buf;
    calc_fps_flag_e flag = 0;
    int pid = getpid();
    char* fb_buf = read_file_to_buf(vps_ctx.fb_input_file[pipe_id]);
    int64_t total_inbuf_copy_time = 0;
    int64_t total_outbuf_copy_time[MAX_DS_LAYER_NUM] = {0};
    if (fb_buf == NULL) {
        return;
    }
    ret = init_fb_src_buf(pipe_id, fb_buf, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
    if(ret != 0){
        test_vio_err("failed to get fb src buf");
    }
    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        if(vps_ctx.calc_memcpy_time > 0){
            image_memcpy(src_buf.img_addr, &total_inbuf_copy_time);
            if (i == vio_ctx.get_data_loops - 1){
                 int64_t average_time = (total_inbuf_copy_time/vio_ctx.get_data_loops) ;
                test_vio_info("pipe %d pym input buf memcpy average time = %ld ns", 
                    pipe_id, average_time);
            }
        }
        ret = hb_vio_run_pym(pipe_id, &src_buf);
        if (ret != 0) {
            test_vio_err("hb_vio_run_pym(%d) fail, ret = %d", pipe_id, ret);
            break;
        }
        ret = hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
        if (ret != 0) {
            test_vio_err("hb_vio_get_data(%d) fail, ret = %d", pipe_id, ret);
            break;
        } else {
            flag = get_frame_flag(i);
            calc_fps(pipe_id, flag, NO_CHECK_FPS);
            if(vps_ctx.calc_memcpy_time > 0){
                for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
                    int ds_out_y_size = pym_buf.ds_out[j].width * pym_buf.ds_out[j].height;
                    if(ds_out_y_size != 0){
                        image_memcpy(pym_buf.ds_out[j], &total_outbuf_copy_time[j]);
                        if (i == vio_ctx.get_data_loops - 1){
                            int64_t average_time = (total_outbuf_copy_time[j]/vio_ctx.get_data_loops) ;
                            test_vio_info("pipe %d pym ds[%d] output buf memcpy average time = %ld ns", 
                                pipe_id, j, average_time);
                        }
                    }
                }
            }

            if(vps_ctx.benchmark_test == 0){
                for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
                    int ds_out_y_size = pym_buf.ds_out[j].width * pym_buf.ds_out[j].height;
                    if(ds_out_y_size != 0){
                        hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf.ds_out[j].addr[0], ds_out_y_size);
                        hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf.ds_out[j].addr[1], ds_out_y_size / 2);
                    }
                }

                if (vps_ctx.img_compare > 0){
                    ret = image_compare_pym_buf(pipe_id, i, pym_buf);
                    if (ret != 0){
                        dump_pym_v3(pym_buf, i, pid);
                    }
                } else{
                    if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                        dump_pym_v3(pym_buf, i, pid);
                    }
                }
            }
            
        }

        ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
        if (ret != 0) {
            test_vio_err("free dst buf pipe %d fail, ret = %d", pipe_id, ret);
        }

        if(vps_ctx.sleep_during_get_data > 0)
            usleep(vps_ctx.sleep_during_get_data * 1000);
    }
    ret = free_fb_src_buf(pipe_id, HB_VIO_PYM_FEEDBACK_SRC_DATA, &src_buf);
    if (ret != 0) {
        test_vio_err("free src buf pipe %d fail, ret = %d", pipe_id, ret);
    }
    free(fb_buf);

}

static void free_gdc_user_cfg(gdc_config_t usr_cfg){
    hb_mem_free_buf_with_vaddr((uint64_t)usr_cfg.config_addr);
}

void fb_gdc(int pipe_id){
    int ret = 0;
    const int need_usr_dst_buf = ((vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV_USER) || 
                                    (vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV_USER_NULL_USER_CFG) ) ? 1 : 0;
    const int need_usr_cfg = ((vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV) || 
                                (vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV_USER)) ? 1 : 0;
    hb_vio_buffer_t src_vio_buf;
    hb_vio_buffer_t dst_buf;
    gdc_config_t gdc_user_cfg;
    calc_fps_flag_e flag = 0;
    int64_t total_inbuf_copy_time = 0;
    int64_t total_outbuf_copy_time = 0;
    memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));
    int pid = getpid();
    char* fb_buf = read_file_to_buf(vps_ctx.fb_input_file[pipe_id]);

    if (fb_buf == NULL) {
        return;
    }

    if (need_usr_cfg == 1){
        init_gdc_user_cfg(vps_ctx.fb_input_width[pipe_id], vps_ctx.fb_input_height[pipe_id],
                    vps_ctx.gdc_output_width[pipe_id], vps_ctx.gdc_output_height[pipe_id], 
                    vps_ctx.gdc_layout_cfg[pipe_id], &gdc_user_cfg);
    }

    memset(&src_vio_buf, 0, sizeof(hb_vio_buffer_t));
    ret = init_fb_src_buf(pipe_id, fb_buf, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_vio_buf);
    if(ret != 0){
        test_vio_err("pipe %d get gdc src buf failed, ret = %d", pipe_id, ret);
    }
    
    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        if(vps_ctx.calc_memcpy_time > 0){
            image_memcpy(src_vio_buf.img_addr, &total_inbuf_copy_time);
            if (i == vio_ctx.get_data_loops - 1){
                int64_t average_time_ms = (total_inbuf_copy_time/vio_ctx.get_data_loops) ;
                test_vio_info("pipe %d gdc input buf memcpy average time = %ld ns", 
                    pipe_id, average_time_ms);
            }
        }
        if(vps_ctx.run_post_process > 0){
            release_buf_from_queue(vps_ctx.buf_ctl[pipe_id], HB_VIO_GDC_DATA);
        }
        ret = run_gdc(pipe_id, src_vio_buf, &gdc_user_cfg, &dst_buf);
        if(ret != 0){
            test_vio_err("run gdc failed, ret=%d", ret);
            break;
        } else {
            test_vio_info("pipe id %d index %d run gdc success, width %d, height %d, stride %d, addr[0] 0x%lx, addr[1] 0x%lx", 
                pipe_id, i, dst_buf.img_addr.width, dst_buf.img_addr.height, 
                dst_buf.img_addr.stride_size, (uint64_t)dst_buf.img_addr.addr[0], (uint64_t)dst_buf.img_addr.addr[1]);
            flag = get_frame_flag(i);
            calc_fps(pipe_id, flag, NO_CHECK_FPS);
            if(vps_ctx.calc_memcpy_time > 0){
                image_memcpy(dst_buf.img_addr, &total_outbuf_copy_time);
                if (i == vio_ctx.get_data_loops - 1){
                    int64_t average_time_ms = (total_outbuf_copy_time/vio_ctx.get_data_loops) ;
                    test_vio_info("pipe %d gdc output buf memcpy average time = %ld ns", 
                        pipe_id, average_time_ms);
                }
            }

            if(vps_ctx.benchmark_test == 0){
                (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0], dst_buf.img_info.size[0]);
                (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[1], dst_buf.img_info.size[1]);
                if (vps_ctx.img_compare > 0){
                    ret = image_compare_nv12(pipe_id, i, 
                                        dst_buf.img_addr.width, 
                                        dst_buf.img_addr.height, 
                                        dst_buf.img_addr.stride_size, 
                                        dst_buf.img_addr.addr[0], 
                                        dst_buf.img_addr.addr[1]);
                    if (ret != 0){
                        dump_vio_buf(HB_VIO_GDC_DATA, pid, &dst_buf);
                    }
                } else {
                    if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                        dump_vio_buf(HB_VIO_GDC_DATA, pid, &dst_buf);
                    }
                }
            }
        }

        if((vps_ctx.run_post_process > 0) && (i % vps_ctx.push_data_rate == 0)){
            push_vio_data_to_buf_queue(vps_ctx.buf_ctl[pipe_id], HB_VIO_GDC_DATA, dst_buf, 4);
        } else{
            ret = free_gdc_dst_buf(pipe_id, need_usr_dst_buf, &dst_buf);
            if (ret != 0) {
                test_vio_err("free_gdc_dst_buf pipe %d fail, ret = %d", pipe_id, ret);
            }
        }
        if(vps_ctx.sleep_during_get_data > 0)
            usleep(vps_ctx.sleep_during_get_data * 1000);
    }

    ret = free_fb_src_buf(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_vio_buf);
    if(ret != 0){
        test_vio_err("pipe %d free gdc src buf failed, ret = %d", pipe_id, ret);
    }

    if (need_usr_cfg == 1){
        free_gdc_user_cfg(gdc_user_cfg);
    }
    free(fb_buf);

}

void fb_gdc_adv_user_decouple_test(int pipe_id){
    int ret = 0;
    const int need_usr_dst_buf = 1;
    hb_vio_buffer_t src_vio_buf[DECOUPLE_TEST_NUM];
    hb_vio_buffer_t dst_buf;
    gdc_config_t gdc_user_cfg[DECOUPLE_TEST_NUM];
    char* fb_buf[DECOUPLE_TEST_NUM];
    int pid = getpid();
    memset(&gdc_user_cfg[0], 0, DECOUPLE_TEST_NUM * sizeof(gdc_config_t));
    memset(src_vio_buf, 0, DECOUPLE_TEST_NUM * sizeof(hb_vio_buffer_t));
    
    for(int i = 0; i < DECOUPLE_TEST_NUM; i++){
        fb_buf[i] = read_file_to_buf(vps_ctx.fb_input_file[i]);
        if (fb_buf[i] == NULL) {
            return;
        }
        init_gdc_user_cfg(vps_ctx.fb_input_width[i], vps_ctx.fb_input_height[i],
                    vps_ctx.gdc_output_width[i], vps_ctx.gdc_output_height[i], 
                    vps_ctx.gdc_layout_cfg[i], &gdc_user_cfg[i]);
        
        ret = init_fb_src_buf(i, fb_buf[i], HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_vio_buf[i]);
        src_vio_buf[i].img_info.pipeline_id = pipe_id;
        if(ret != 0){
            test_vio_err("pipe %d get gdc src buf failed, ret = %d", pipe_id, ret);
        }
    }
    
    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        for(int j = 0; j < DECOUPLE_TEST_NUM; j++){
            init_gdc_dst_buf(pipe_id, gdc_user_cfg[j], &dst_buf);
            ret = hb_vio_run_gdc_adv_user(pipe_id, vps_ctx.gdc_id[pipe_id], 
                                            &gdc_user_cfg[j], &src_vio_buf[j], 
                                            &dst_buf, vps_ctx.gdc_rotate[j]);
            if(ret != 0){
                test_vio_err("run gdc failed, ret=%d", ret);
            } else {
                test_vio_info("pipe id %d index %d run gdc success, width %d, height %d, stride %d, addr[0] 0x%lx, addr[1] 0x%lx", 
                    pipe_id, i, dst_buf.img_addr.width, dst_buf.img_addr.height, dst_buf.img_addr.stride_size, 
                    (uint64_t)dst_buf.img_addr.addr[0], (uint64_t)dst_buf.img_addr.addr[1]);
                if(vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                    (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0], dst_buf.img_info.size[0]);
                    (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[1], dst_buf.img_info.size[1]);
                    dump_vio_buf(HB_VIO_GDC_DATA, pid, &dst_buf);
                }
            }

            ret = free_gdc_dst_buf(pipe_id, need_usr_dst_buf, &dst_buf);
            if (ret != 0) {
                test_vio_err("hb_vio_free_gdcbuf pipe %d fail, ret = %d", pipe_id, ret);
            }
        }

    }

    for(int i = 0; i < DECOUPLE_TEST_NUM; i++){
        ret = free_fb_src_buf(i, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_vio_buf[i]);
        if(ret != 0){
            test_vio_err("pipe %d free gdc src buf failed, ret = %d", pipe_id, ret);
        }
        free_gdc_user_cfg(gdc_user_cfg[i]);
        free(fb_buf[i]);
    }

}

static void check_ae_info(uint32_t pipe_id, uint32_t frameid, ae_info_t *info1)
{
    if (info1->again > 255 || info1->dgain > 255 ||
        info1->ispgain > 255 || info1->sys_exposure > 0x7FFFFFF) {
        test_vio_err("pipe(%d) frameid(%d) fail again=%u dgain=%u ispgain=%u sys_exposure=%u\n",
                      pipe_id, frameid, info1->again, info1->dgain, info1->ispgain, info1->sys_exposure);
    } else if (info1->ae_exposure < 1 || info1->status_info_exp_log2 < 1 || info1->cur_lux < 1) {
        test_vio_warn("pipe(%d) frameid(%d) warning ae_exposure=%u status_info_exp_log2=%u cur_lux=%u\n",
                      pipe_id, frameid, info1->ae_exposure, info1->status_info_exp_log2, info1->cur_lux);
    } else{
        test_vio_info("pipe(%d) frameid(%d) ae_exposure=%u again=%u dgain=%u ispgain=%u sys_exposure=%u status_info_exp_log2=%u cur_lux=%u\n",
                    pipe_id, frameid, info1->ae_exposure, info1->again, info1->dgain, info1->ispgain, 
                    info1->sys_exposure, info1->status_info_exp_log2, info1->cur_lux);
    }

}

static void check_awb_info(uint32_t pipe_id, uint32_t frameid, awb_info_t *info1)
{
    if (info1->rgain > 65535 || info1->bgain > 65535 || info1->cct > 65535){
        test_vio_err("pipe(%d) fail rgain=%u bgain=%u cct=%u\n",
                      pipe_id, info1->rgain, info1->bgain, info1->cct);
    } else{
        test_vio_info("pipe(%d) frameid(%d) rgain=%u bgain=%u cct=%u\n",
                pipe_id, frameid, info1->rgain, info1->bgain, info1->cct);
    }
    
}

static void check_isp_2a(int pipeline_id, int frame_id){
    ae_info_t ae_info_2a;
    awb_info_t awb_info_2a;
    // check ae
    memset(&ae_info_2a, 0x00, sizeof(ae_info_t));
    hb_isp_get_ae_info(pipeline_id, &ae_info_2a);
    check_ae_info(pipeline_id, frame_id, &ae_info_2a);
    
    // check awb
    memset(&awb_info_2a, 0x00, sizeof(awb_info_t));
    hb_isp_get_awb_info(pipeline_id, &awb_info_2a);
    check_awb_info(pipeline_id, frame_id, &awb_info_2a);
}

static void vio_data_run_gdc(int pipe_id, int index, int pid, gdc_config_t gdc_cfg, hb_vio_buffer_t gdc_src_buf){
    hb_vio_buffer_t gdc_dst_buf;
    gdc_config_t gdc_user_cfg = gdc_cfg;
    int ret = 0;
    const int need_usr_dst_buf = ((vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV_USER) || 
                                    (vps_ctx.gdc_api[pipe_id] == API_RUN_GDC_ADV_USER_NULL_USER_CFG)) ? 1 : 0;
    if(vps_ctx.run_gdc_pipe_id > 0) {
        pipe_id = vps_ctx.run_gdc_pipe_id;
    }

    ret = run_gdc(pipe_id, gdc_src_buf, &gdc_user_cfg, &gdc_dst_buf);
    if(ret != 0){
        test_vio_err("pipe id %d frameid %d run gdc failed, ret=%d", pipe_id, gdc_dst_buf.img_info.frame_id, ret);
    } else {
        test_vio_info("pipe id %d frameid %d run gdc success, width %d, height %d, stride %d", 
            pipe_id, gdc_dst_buf.img_info.frame_id, gdc_dst_buf.img_addr.width, gdc_dst_buf.img_addr.height, gdc_dst_buf.img_addr.stride_size);
        if(vio_ctx.need_dump && (index % vio_ctx.need_dump == 0)){
            (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)gdc_dst_buf.img_addr.addr[0], gdc_dst_buf.img_info.size[0]);
            (void)hb_mem_invalidate_buf_with_vaddr((uint64_t)gdc_dst_buf.img_addr.addr[1], gdc_dst_buf.img_info.size[1]);
            dump_vio_buf(HB_VIO_GDC_DATA, pid, &gdc_dst_buf);
        }
    }
    ret = free_gdc_dst_buf(pipe_id, need_usr_dst_buf, &gdc_dst_buf);
    if (ret != 0) {
        test_vio_err("hb_vio_free_gdcbuf pipe %d fail, ret = %d", pipe_id, ret);
    }

}

static void get_frameinfo_check_mask(int* mask){
    int dump_check = FRAME_DIFF_LE_ZERO | TS_DIFF_LE_ZERO | 
                        TV_DIFF_LE_ZERO;
    int nodump_check = FRAME_DIFF_LE_ZERO | FRAME_DROP | 
                        TS_DIFF_LE_ZERO | TS_JUMP | 
                        TV_DIFF_LE_ZERO | TV_JUMP | FRAME_DELAY;

    if (vps_ctx.info_check == -1){
        *mask = (((vio_ctx.need_dump > 0) && (vio_ctx.need_dump <= 500)) || 
                    (vio_ctx.hbplayer_show > 0) || (vps_ctx.sleep_during_get_data > 0)) ? dump_check : nodump_check;
    } else {
        *mask = vps_ctx.info_check;
    }
}

static void check_isp_pym_frame_diff(int pipe_id){
    int thread_frameid_diff = abs(g_frame_get_flag[pipe_id][PYM_DATA] - g_frame_get_flag[pipe_id][ISP_DATA]);
    if (thread_frameid_diff >= 3){
        test_vio_err("Error! pipe %d pym frameid %d, isp latest frameid %d",
                            pipe_id, g_latest_frameid[pipe_id][PYM_DATA],
                            g_latest_frameid[pipe_id][ISP_DATA]);
    } else {
        test_vio_info("pipe %d pym frameid %d, isp latest frameid %d",
                            pipe_id, g_latest_frameid[pipe_id][PYM_DATA],
                            g_latest_frameid[pipe_id][ISP_DATA]);
    }

}

static int get_pym_data_and_free(int pipe_id, int index, int pid, 
                                data_process_info_t process_info, int need_calc_fps,
                                int multi_en_flag, uint32_t queue_ready_max){
    pym_buffer_v3_t pym_buf;
    struct timespec tp1, tp2, tp3, tp4;
    int ret = 0;
    int64_t frame_delay = 0;
    uint64_t get_data_time = 0;
    char* api_name = (vps_ctx.get_data_api == USE_GET_DATA_CONDITIONAL) ? "hb_vio_get_data_conditional" : "hb_vio_get_data";
    static image_info_t former_frame_info[MAX_PIPE] = {0};
    static int fail_cnt[MAX_PIPE] = {0};
    static uint8_t fail_flag[MAX_PIPE] = {0};
    int ignore_check = vps_ctx.ignore_frameinfo_check & BIT(pipe_id) ? 1 : 0;
    int frameinfo_check_mask = 0;
    get_frameinfo_check_mask(&frameinfo_check_mask);
    memset(&pym_buf, 0, sizeof(pym_buf));
    if(vps_ctx.run_post_process > 0){
        release_buf_from_queue(vps_ctx.buf_ctl[pipe_id], HB_VIO_PYM_DATA_V3);
    }

    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
    for(int k = 0; k < 100; k++){
        if(vps_ctx.get_data_api == USE_GET_DATA_CONDITIONAL){
            test_vio_info("pipe %d start get conditional, data type pym", pipe_id);
            ret = hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, vps_ctx.cond_time);
        } else {
            ret = hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
        }
        if(ret == -HB_VIO_NO_AVAILABLE_BUFF){
            test_vio_info("%s pipe %d return code -HB_VIO_NO_AVAILABLE_BUFF, try again, k=%d", api_name, pipe_id, k);
            usleep(20 * 1000);
            continue;
        }
        break;
    }
    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
    get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
    frame_delay = (get_data_time - pym_buf.pym_img_info.time_stamp) / (1000 * 1000);

    if (ret != 0){
        test_vio_err("%s pipe %d failed, ret=%d", api_name, pipe_id, ret);
        fail_cnt[pipe_id]++;
        fail_flag[pipe_id] = 1;
        vio_ctx.get_data_loops ++;
        if (fail_cnt[pipe_id] >= vps_ctx.get_retry_num){
            test_vio_err("%s pipe %d fail cnt %d, exiting...", api_name, pipe_id, fail_cnt[pipe_id]);
            return -1;
        }
    } else {
        if ((index != 0) && (ignore_check == 0)){
            check_frame_info_usr(former_frame_info[pipe_id], pym_buf.pym_img_info, 
                                    vps_ctx.fps[pipe_id], TIME_TOLERANCE, frameinfo_check_mask);
            if((frameinfo_check_mask & FRAME_DELAY) && 
                ((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                pipe_id, pym_buf.pym_img_info.frame_id, frame_delay);
            }
        }
        if (vps_ctx.check_isp_pym_frameid > 0){
            if(vps_ctx.get_data_mult_thread > 0){
                (void)pthread_mutex_lock(&g_pipe_mtx[pipe_id]);
                g_latest_frameid[pipe_id][PYM_DATA] = pym_buf.pym_img_info.frame_id;
                g_frame_get_flag[pipe_id][PYM_DATA] = 1;
                if ((g_frame_get_flag[pipe_id][PYM_DATA] == 1) && 
                        (g_frame_get_flag[pipe_id][ISP_DATA] == 1)){
                    check_isp_pym_frame_diff(pipe_id);
                    g_frame_get_flag[pipe_id][PYM_DATA] = 0;
                    g_frame_get_flag[pipe_id][ISP_DATA] = 0;
                    pthread_cond_broadcast(&g_pipe_cond[pipe_id]);

                } else {
                    pthread_cond_wait(&g_pipe_cond[pipe_id], &g_pipe_mtx[pipe_id]);
                }

                (void)pthread_mutex_unlock(&g_pipe_mtx[pipe_id]);
            } else {
                g_latest_frameid[pipe_id][PYM_DATA] = pym_buf.pym_img_info.frame_id;
            }
            
        }
        if ((index == 0) && (multi_en_flag == 0) && (vps_ctx.restart_loops == 1)){
            if (pym_buf.pym_img_info.frame_id != 1){
                test_vio_warn("pipe %d first frame id = %d, not equal to 1", 
                                pipe_id, pym_buf.pym_img_info.frame_id);
            }
        }

        if (fail_flag[pipe_id] == 1){
            test_vio_warn("pipe %d recov success!", pipe_id);
            fail_flag[pipe_id] = 0;
        }
        former_frame_info[pipe_id] = pym_buf.pym_img_info;
        (void)print_frame_info(HB_VIO_PYM_DATA_V3, &pym_buf);

        if (vio_ctx.hbplayer_show > 0){
            pym_img_hbplayer_show(vps_test_event, &pym_buf, vps_ctx.pym_trans_layer[pipe_id]);
        }
        if (vio_ctx.need_dump && (index % vio_ctx.need_dump == 0) && (pym_buf.pym_img_info.frame_id > 1)){
            for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
                int ds_out_y_size = pym_buf.ds_out[j].width * pym_buf.ds_out[j].height;
                if(ds_out_y_size != 0){
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf.ds_out[j].addr[0], ds_out_y_size);
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buf.ds_out[j].addr[1], ds_out_y_size / 2);
                }
            }
            dump_pym_v3(pym_buf, index, pid);
        }

        if((vps_ctx.get_pym_run_gdc_mask & BIT(pipe_id)) && (vps_ctx.run_post_process == 0)){
            hb_vio_buffer_t gdc_input_buf;
            memset(&gdc_input_buf, 0, sizeof(hb_vio_buffer_t));
            get_img_info_from_pym(vps_ctx.pym_trans_layer[pipe_id], &pym_buf, &gdc_input_buf);
            vio_data_run_gdc(pipe_id, index, pid, process_info.gdc_user_cfg, gdc_input_buf);
        }

        if(vps_ctx.get_2a_pipe_mask & BIT(pipe_id)){
            check_isp_2a(pipe_id, pym_buf.pym_img_info.frame_id);
        }

        if (pym_buf.pym_img_info.water_mark_line == 8){
            if(need_calc_fps > 0) {
                calc_fps_flag_e flag = get_frame_flag(index);
                int check_fps = ((vio_ctx.need_dump == 0) && 
                                    (vio_ctx.hbplayer_show == 0) &&
                                    (vps_ctx.sleep_during_get_data == 0)) ? vps_ctx.fps[pipe_id] : NO_CHECK_FPS;
                calc_fps(pipe_id, flag, check_fps);
            }
            clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
            if((vps_ctx.run_post_process > 0) && (index % vps_ctx.push_data_rate == 0)){
                push_pym_data_to_buf_queue(vps_ctx.buf_ctl[pipe_id], pym_buf, queue_ready_max);
            } else {
                ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
            }
            clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
            if (ret != 0){
                test_vio_err("hb_vio_free_pymbuf pipe %d failed, ret=%d", pipe_id, ret);
            }
            test_vio_info("pipe %d frame_id %d get HB_VIO_PYM_DATA_V3 cost %ld ms (get data %ld ms, free data %ld ms), frame delay %ld ms",
                          pipe_id, pym_buf.pym_img_info.frame_id, time_cost(tp1, tp4, MILLISECOND), 
                          time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND), frame_delay);
        }
    }
    return 0;
}

static int get_vio_data_and_free(int pipe_id, int index, int pid, 
                                VIO_DATA_TYPE_E data_type, int need_calc_fps,
                                int multi_en_flag, uint32_t queue_ready_max){
    hb_vio_buffer_t vio_buf;
    struct timespec tp1, tp2, tp3, tp4;
    int ret = 0;
    int64_t frame_delay = 0;
    uint64_t get_data_time = 0;
    char* api_name = (data_type <= HB_VIO_PYM_DATA_V3) ? "hb_vio_get_data" : "hb_cam_get_data";
    static image_info_t former_frame_info[MAX_PIPE][HB_VIO_DATA_TYPE_MAX] = {0};
    static int fail_cnt[MAX_PIPE] = {0};
    int ignore_check = vps_ctx.ignore_frameinfo_check & BIT(pipe_id) ? 1 : 0;
    int frameinfo_check_mask = 0;
    get_frameinfo_check_mask(&frameinfo_check_mask);
    if(vps_ctx.run_post_process > 0){
        release_buf_from_queue(vps_ctx.buf_ctl[pipe_id], data_type);
    }

    memset(&vio_buf, 0, sizeof(vio_buf));
    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
    if (data_type <= HB_VIO_PYM_DATA_V3){
        if((vps_ctx.get_data_api == USE_GET_DATA_CONDITIONAL) && 
            ((data_type == HB_VIO_ISP_RAW_DATA) || (data_type == HB_VIO_ISP_YUV_DATA))){
            test_vio_info("pipe %d start get conditional, data type isp", pipe_id);
            ret = hb_vio_get_data_conditional(pipe_id, data_type, &vio_buf, vps_ctx.cond_time);
        } else {
            ret = hb_vio_get_data(pipe_id, data_type, &vio_buf);
        }
        
    } else {
        CAM_DATA_TYPE_E cam_data_type = 0;
        trans_vio_cam_type(data_type, &cam_data_type);
        ret = hb_cam_get_data(pipe_id, cam_data_type, &vio_buf);
    }

    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
    get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
    frame_delay = (get_data_time - vio_buf.img_info.time_stamp) / (1000 * 1000);

    if (ret != 0){
        test_vio_err("%s pipe %d get type %d failed, ret=%d", 
                        api_name, pipe_id, data_type, ret);
        fail_cnt[pipe_id]++;
        vio_ctx.get_data_loops ++;
        if (fail_cnt[pipe_id] >= vps_ctx.get_retry_num){
            test_vio_err("%s pipe %d fail cnt %d, exiting...", 
                            api_name, pipe_id, fail_cnt[pipe_id]);
            return -1;
        }
    }
    else{
        if ((index != 0) && (ignore_check == 0)){
            check_frame_info_usr(former_frame_info[pipe_id][data_type], 
                                    vio_buf.img_info, vps_ctx.fps[pipe_id], 
                                    TIME_TOLERANCE, frameinfo_check_mask);
            if ((frameinfo_check_mask & FRAME_DELAY) && 
                ((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                pipe_id, vio_buf.img_info.frame_id, frame_delay);
            }
        }

        if (vps_ctx.check_isp_pym_frameid > 0){
            if(vps_ctx.get_data_mult_thread > 0){
                (void)pthread_mutex_lock(&g_pipe_mtx[pipe_id]);
                g_latest_frameid[pipe_id][ISP_DATA] = vio_buf.img_info.frame_id;
                g_frame_get_flag[pipe_id][ISP_DATA] = 1;
                if ((g_frame_get_flag[pipe_id][PYM_DATA] == 1) && 
                        (g_frame_get_flag[pipe_id][ISP_DATA] == 1)){
                    check_isp_pym_frame_diff(pipe_id);
                    g_frame_get_flag[pipe_id][PYM_DATA] = 0;
                    g_frame_get_flag[pipe_id][ISP_DATA] = 0;
                    pthread_cond_broadcast(&g_pipe_cond[pipe_id]);
                } else {
                    pthread_cond_wait(&g_pipe_cond[pipe_id], &g_pipe_mtx[pipe_id]);
                }

                (void)pthread_mutex_unlock(&g_pipe_mtx[pipe_id]);
            } else {
                g_latest_frameid[pipe_id][ISP_DATA] = vio_buf.img_info.frame_id;
            }
            
        }

        if ((index == 0) && (multi_en_flag == 0) && (vps_ctx.restart_loops == 1)){
            if (vio_buf.img_info.frame_id != 1){
                test_vio_warn("pipe %d first frame id = %d, not equal to 1", 
                                pipe_id, vio_buf.img_info.frame_id);
            }
        }
        former_frame_info[pipe_id][data_type] = vio_buf.img_info;
        (void)print_frame_info(data_type, &vio_buf);
        if(need_calc_fps > 0) {
            calc_fps_flag_e flag = get_frame_flag(index);
            int check_fps = ((vio_ctx.need_dump == 0) && 
                                (vio_ctx.hbplayer_show == 0)&&
                                (vps_ctx.sleep_during_get_data == 0)) ? vps_ctx.fps[pipe_id] : NO_CHECK_FPS;
            calc_fps(pipe_id, flag, check_fps);
        }
        if (vio_ctx.hbplayer_show > 0){
            normal_img_hbplayer_show(vps_test_event, &vio_buf);
        }
        if (vio_ctx.need_dump && (index % vio_ctx.need_dump == 0) && (vio_buf.img_info.frame_id > 1)){
            for(uint32_t j = 0; j < vio_buf.img_info.planeCount; j++){
                ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)vio_buf.img_addr.addr[j], 
                                                        vio_buf.img_info.size[j]);
                if(ret > 0){
                    test_vio_err("hb_mem_invalidate_buf_with_vaddr error, ret=%d", ret);
                }
            }
            
            dump_vio_buf(data_type, pid, &vio_buf);
        }
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
        if((vps_ctx.run_post_process > 0) && (index % vps_ctx.push_data_rate == 0)){
            push_vio_data_to_buf_queue(vps_ctx.buf_ctl[pipe_id], data_type, vio_buf, queue_ready_max);
        } else {
            free_vio_buf(data_type, &vio_buf);
        }
        
        clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
        test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms), frame delay %ld ms",
                      pipe_id, vio_buf.img_info.frame_id, vio_buf_name[data_type], time_cost(tp1, tp4, MILLISECOND),
                      time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND), frame_delay);
    } 
    return 0;
}

void get_data(int pipe_id, int data_type_mask, int need_calc_fps){
    int data_type_index = 0;
    int pid = getpid();
    int ret = 0;
    int calc_flag = 1;
    int gdc_pipe_id = (vps_ctx.run_gdc_pipe_id > 0) ? vps_ctx.run_gdc_pipe_id : pipe_id;
    const int need_usr_cfg = ((vps_ctx.gdc_api[gdc_pipe_id] == API_RUN_GDC_ADV) || 
                                (vps_ctx.gdc_api[gdc_pipe_id] == API_RUN_GDC_ADV_USER)) ? 1 : 0;
    data_process_info_t process_info;
    uint32_t queue_ready_max = 0;
    int multi_flag = get_vio_multi_flag();
    memset(&process_info, 0, sizeof(data_process_info_t));
    memset(g_latest_frameid, 0, sizeof(int) * MAX_PIPE * DATA_INDEX_MAX);
    g_ready_sleep_flag[pipe_id] = 0;
    g_test_suspended[pipe_id] = 0;
    if (need_usr_cfg == 1){
        init_gdc_user_cfg(vps_ctx.fb_input_width[gdc_pipe_id], vps_ctx.fb_input_height[gdc_pipe_id],
                    vps_ctx.gdc_output_width[gdc_pipe_id], vps_ctx.gdc_output_height[gdc_pipe_id], 
                    vps_ctx.gdc_layout_cfg[gdc_pipe_id], &process_info.gdc_user_cfg);
    }

    if(vps_ctx.sleep_before_get_data > 0){
        sleep(vps_ctx.sleep_before_get_data);
    }

    if(vps_ctx.partial_enable > 0){
        while(1){
            if(g_good_mask & BIT(pipe_id)){
                break;
            }
            usleep(20 * 1000);
        }
    }

	if (vps_ctx.run_post_process > 0) {
		for (data_type_index = 0;
		     data_type_index < HB_VIO_DATA_TYPE_MAX;
		     data_type_index++) {
			if (data_type_mask & BIT(data_type_index)) {
				queue_ready_max += 1;
			}
		}
		queue_ready_max *= 4;
	}


    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        if(vps_ctx.isp_run_pym_mask & BIT(pipe_id))
            isp_buf_run_pym(pipe_id);
        if(vps_ctx.cim_run_pym_mask & BIT(pipe_id))
            cim_buf_run_pym(pipe_id);
        calc_flag = (need_calc_fps > 0) ? 1 : 0;
        for(data_type_index = 0; data_type_index < HB_VIO_DATA_TYPE_MAX; data_type_index++){
            if(data_type_mask & BIT(data_type_index)){
                if(data_type_index == HB_VIO_PYM_DATA_V3){
                    ret = get_pym_data_and_free(pipe_id, i, pid, process_info, calc_flag, multi_flag, queue_ready_max);
                } else {
                    ret = get_vio_data_and_free(pipe_id, i, pid, data_type_index, calc_flag, multi_flag, queue_ready_max);
                }
                calc_flag = 0;
            }
        }
        if(ret == -1) {
            test_vio_err("pipe %d get data stop because of error, exit test process", pipe_id);
            if(ret != 0) {
                if(vps_ctx.trace_enable == 1){
                    extract_trace();
                }
                if (vps_ctx.exit_on_error == 0){
                    endless_loop();
                } else {
                    exit(1);
                }
            }
        }
        if((vps_ctx.check_isp_pym_frameid > 0) && (vps_ctx.get_data_mult_thread == 0)){
            check_isp_pym_frame_diff(pipe_id);
        }
        if((vps_ctx.sleep_during_get_data > 0) && (i % 100 == 0)){
            if (vps_ctx.get_data_mult_thread > 0){
                (void)pthread_mutex_lock(&g_pipe_mtx[pipe_id]);
                g_ready_sleep_flag[pipe_id]++;
                if(g_ready_sleep_flag[pipe_id] == DATA_INDEX_MAX){
                    g_ready_sleep_flag[pipe_id] = 0;
                    pthread_cond_broadcast(&g_pipe_cond[pipe_id]);
                } else {
                    pthread_cond_wait(&g_pipe_cond[pipe_id], &g_pipe_mtx[pipe_id]);
                }

                (void)pthread_mutex_unlock(&g_pipe_mtx[pipe_id]);
            }
            sleep(vps_ctx.sleep_during_get_data);
        }
    }

    if (need_usr_cfg == 1){
        free_gdc_user_cfg(process_info.gdc_user_cfg);
    }

    if (vps_ctx.run_post_process > 0){
        pthread_mutex_lock(&g_pipe_mtx[0]);
        g_test_suspended[pipe_id] = 1;
        g_test_running = check_all_suspended(vps_ctx.get_data_pipe_mask);
        pthread_mutex_unlock(&g_pipe_mtx[0]);
    }
    

    test_vio_info("pipe %d get data done", pipe_id);
    return;
}

void get_data_consecutively(int pipe_id){
    pym_buffer_v3_t pym_buf[30];
    memset(pym_buf, 0, 30 * sizeof(pym_buffer_v3_t));
    int ret = 0;
    int fail_cnt = 0;
    char* api_name = (vps_ctx.get_data_api == 1) ? "hb_vio_get_data_conditional" : "hb_vio_get_data";
    int pid = getpid();
    int buf_num = 0;
    // static struct timespec tp1, tp2;

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        memset(&pym_buf, 0, sizeof(pym_buf));
        buf_num = 0;
        if (vps_ctx.datatype_mask[pipe_id] & BIT(HB_VIO_PYM_DATA_V3)){
            for(int j = 0; j < vps_ctx.get_consecutively_num; j++){
                if(vps_ctx.isp_run_pym_mask & BIT(pipe_id))
                    isp_buf_run_pym(pipe_id);
                if(vps_ctx.cim_run_pym_mask & BIT(pipe_id))
                    cim_buf_run_pym(pipe_id);
                for (int k = 0; k < 100; k++){
                    if (vps_ctx.get_data_api == 1){
                        ret = hb_vio_get_data_conditional(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf[j], vps_ctx.cond_time);
                    } else {
                        ret = hb_vio_get_data(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf[j]);
                    }
                    if (ret == -HB_VIO_NO_AVAILABLE_BUFF){
                        test_vio_info("%s pipe %d return code HB_VIO_NO_AVAILABLE_BUFF, try again", api_name, pipe_id);
                        usleep(20 * 1000);
                        continue;
                    }
                    break;
                }
                if((ret == -HBN_STATUS_NODE_DEQUE_ERROR) || (ret == -HB_VIO_PYM_GET_BUF_FAIL)) {
                    test_vio_info("pipe(%d) hb_vio_get_data(%d) ret=%d", pipe_id, HB_VIO_PYM_DATA_V3, ret);
                    test_vio_info("pipe(%d) maximum buf num (%d), loop_cnt=(%d)", pipe_id, buf_num, i);
                    break;
                } else if (ret != 0) {
                    test_vio_err("pipe(%d) hb_vio_get_data(%d) failed...ret=%d, pid=%d", pipe_id, HB_VIO_PYM_DATA_V3, ret, pid);
                    fail_cnt++;
                } else {
                    if(pym_buf[j].pym_img_info.water_mark_line == 8){
                        buf_num += 1;
                    }
                    (void)print_frame_info(HB_VIO_PYM_DATA_V3, &pym_buf[j]);
                    if (vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)){
                        dump_pym_v3(pym_buf[j], i, pid);
                    }
                }
            }
            for(int j = 0; j < buf_num; j++){
                if (pym_buf[j].pym_img_info.water_mark_line == 8){
                    ret = hb_vio_free_pymbuf(pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf[j]);
                    if (ret != 0){
                        test_vio_err("hb_vio_free_pymbuf pipe %d failed, j=%d, ret=%d", pipe_id, j, ret);
                    }
                }
            }
        } else {
            test_vio_warn("get_data_consecutively dont support data type %d", vps_ctx.datatype_mask[pipe_id]);
        }
    }

    test_vio_info("pipe %d get data done", pipe_id);
    return;
}

static void get_data_benchmark(){
    pym_buffer_v3_t pym_buf;
    memset(&pym_buf, 0, sizeof(pym_buffer_v3_t));
    int ret = 0;
    int flag = 0;

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        for(int p = 0; p < MAX_PIPE; p++){
            if (BIT(p) & vps_ctx.get_data_pipe_mask){
                ret = hb_vio_get_data(p, HB_VIO_PYM_DATA_V3, &pym_buf);
                if (ret != 0){
                    test_vio_err("hb_vio_free_pymbuf pipe %d failed, ret=%d", p, ret);
                } else {
                    flag = get_frame_flag(i);
                    calc_fps(p, flag, NO_CHECK_FPS);
                }
                ret = hb_vio_free_pymbuf(p, HB_VIO_PYM_DATA_V3, &pym_buf);
                if (ret != 0){
                    test_vio_err("hb_vio_free_pymbuf pipe %d failed, ret=%d", p, ret);
                }
            }
        }
    }
    return;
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

void* try_cam_reset_thread(void* arg){
    int ret = 0;
    while(1){
        for(int i = 0; i < MAX_PIPE; i++){
            if (((g_good_mask & BIT(i)) == 0) && (vio_ctx.vio_pipe_mask & BIT(i)) && (vps_ctx.try_cam_reset == 1)) {
                ret = hb_cam_reset(i);
                if (ret == 0){
                    ret = hb_vio_start_pipeline(i);
                    if(ret == 0){
                        test_vio_info("pipe %d cam reset success, start get data", i);
                        g_good_mask = g_good_mask | BIT(i);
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
    }
    pthread_exit(NULL);

}

void partial_setup(){
    int ret = 0;
    ret = hb_vio_init(vio_ctx.vpm_cfg_file);
    if(ret != 0){
        test_vio_err("hb_vio_init failed, ret=%d", ret);
    }
    ret = hb_cam_init(0, vio_ctx.cam_cfg_file);
    if(ret < 0){
        test_vio_err("hb_cam_init failed, ret=%d", ret);
    } else if(ret > 0){
        g_good_mask = ret;
	    pthread_create(&g_cam_reset_tid, NULL, try_cam_reset_thread, NULL);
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

}

void partial_teadown(){
    int ret = 0;
    if(g_cam_reset_tid){
        pthread_join(g_cam_reset_tid, NULL);
    }
    for (int i = 0; i < MAX_PIPE; i++){
        if (g_good_mask & BIT(i)){
            ret = hb_vio_stop_pipeline(i);
            if(ret != 0){
                test_vio_err("hb_vio_stop_pipeline(%d) failed, ret=%d", i, ret);
            }
        }
    }
    
    ret = hb_cam_deinit(0);
    if(ret < 0){
        test_vio_err("hb_cam_deinit failed, ret=%d", ret);
    }

    ret = hb_vio_deinit();
    if(ret != 0){
        test_vio_err("hb_vio_deinit failed, ret=%d", ret);
    }
    

}

void vps_test_setup(void){
    int set_gdc_cfg_mask = vps_ctx.gdc_pipe_mask | vps_ctx.fb_gdc_pipe_mask;
    if((set_gdc_cfg_mask > 0) && (vps_ctx.adv_user_decouple_test == 0)){
        (void)set_gdc_cfg(set_gdc_cfg_mask, vps_ctx.gdc_layout_cfg, vps_ctx.gdc_cfg_bin, vps_ctx.gdc_api);
    }
    if((vps_ctx.fb_sth_pipe_mask > 0) || (vps_ctx.run_post_process & BIT(POST_PROCESS_STITCH))){
        (void)stitch_test_init();
        stitch_test_cfg_parse();
    }
    if((vps_ctx.pym_vpfhl_mask > 0) && (vps_ctx.pym_vpfhl_test_mode <= 1)){
        int pym_hw_en[MAX_PYM_HW_ID] = {0};
        for(int i = 0; i < MAX_PIPE; i++){
            if(vps_ctx.pym_hw_id[i] >= 0){
                pym_hw_en[vps_ctx.pym_hw_id[i]] = 1;
            }
        }

        for(int i = 0; i < MAX_PYM_HW_ID; i++){
            if (pym_hw_en[i] == 1){
                g_pym_handle[i] = pymInit(i);
                if(g_pym_handle[i] < 0){
                    test_vio_err("pymInit(%d) failed, ret=%ld", i, g_pym_handle[i]);
                }
            }
        }
    }

    if(vps_ctx.gdc_vpfhl_mask > 0){
        int gdc_hw_en[MAX_GDC_HW_ID] = {0};
        for(int i = 0; i < MAX_PIPE; i++){
            if(vps_ctx.gdc_id[i] >= 0){
                gdc_hw_en[vps_ctx.gdc_id[i]] = 1;
            }
        }

        for(int i = 0; i < MAX_GDC_HW_ID; i++){
            if(gdc_hw_en[i] == 1){
                g_gdc_handle[i] = gdcInit(i);
                if(g_gdc_handle[i] < 0){
                    test_vio_err("gdcInit(%d) failed, ret=%ld", i, g_gdc_handle[i]);
                }
            }
        }
    }

    if(vps_ctx.sth_vpfhl_mask > 0){
        vpfhl_stitch_cfg_parse();
        if(vps_ctx.sth_vpfhl_test_mode <= 1){
            g_sth_handle = sthInit(0);
        }
    }

    if (vps_ctx.get_param_pipe_mask > 0){
        for(int i = 0; i < MAX_PIPE; i++){
            if(vps_ctx.get_param_pipe_mask & BIT(i)){
                print_img_info(i, HB_VIO_ISP_IMG_INFO);
                print_img_info(i, HB_VIO_PYM_V3_IMG_INFO);
            }
        }
    }

    if(vio_ctx.hbplayer_show > 0){
        vps_test_event = hb_tool_start_transfer(0);
    }

    if(vps_ctx.partial_enable > 0){
        partial_setup();
    }
}

void vps_test_teardown(void){
    if((vps_ctx.fb_sth_pipe_mask > 0) || (vps_ctx.run_post_process & BIT(POST_PROCESS_STITCH))){
        stitch_test_deinit();
    }
    if((vps_ctx.pym_vpfhl_mask > 0) && (vps_ctx.pym_vpfhl_test_mode <= 1)){
        int pym_hw_en[MAX_PYM_HW_ID] = {0};
        for(int i = 0; i < MAX_PIPE; i++){
            if(vps_ctx.pym_hw_id[i] >= 0){
                pym_hw_en[vps_ctx.pym_hw_id[i]] = 1;
            }
        }

        for(int i = 0; i < MAX_PYM_HW_ID; i++){
            if (pym_hw_en[i] == 1){
                pymDeinit(g_pym_handle[i]);
            }
        }
    }
    if(vps_ctx.gdc_vpfhl_mask > 0){
        int gdc_hw_en[MAX_GDC_HW_ID] = {0};
        for(int i = 0; i < MAX_PIPE; i++){
            if(vps_ctx.gdc_id[i] >= 0){
                gdc_hw_en[vps_ctx.gdc_id[i]] = 1;
            }
        }

        for(int i = 0; i < MAX_GDC_HW_ID; i++){
            if(gdc_hw_en[i] == 1){
                test_vio_info("gdc deinit gdc id %d", gdc_hw_en[i]);
                gdcDeinit(g_gdc_handle[i]);
            }
        }
    }

    if((vps_ctx.sth_vpfhl_mask > 0) && (vps_ctx.sth_vpfhl_test_mode <= 1)){
        sthDeinit(g_sth_handle);
    }

    if(vio_ctx.hbplayer_show > 0){
        hb_tool_stop_transfer(vps_test_event);
    }

    if(vps_ctx.partial_enable > 0){
        partial_teadown();
    }
}

void* get_data_thread(void* arg){
    test_thread_info_t info = *(test_thread_info_t*)arg;
    get_data(info.pipe_id, info.get_data_type_mask, info.need_calc_fps);
    test_vio_info("pipe %d get data type %d done", info.pipe_id, info.get_data_type_mask);
    pthread_exit(NULL);
}

void* vps_test_thread(void* arg){
    test_thread_info_t info = *(test_thread_info_t*)arg;
    test_thread_info_t mult_thread_info[MAX_DATA_TYPE_ONE_PIPE];
    memset(mult_thread_info, 0, MAX_DATA_TYPE_ONE_PIPE * sizeof(test_thread_info_t));
    switch(info.work){
        case FILLBACK_YNR:
            fb_ynr(info.pipe_id);
            break;
        case FILLBACK_PYM:
            fb_pym(info.pipe_id);
            break;
        case FILLBACK_GDC:
            if(vps_ctx.adv_user_decouple_test != 0)
                fb_gdc_adv_user_decouple_test(info.pipe_id);
            else
                fb_gdc(info.pipe_id);
            break;
        case GET_DATA:
            if(vps_ctx.get_consecutively_num > 0){
                get_data_consecutively(info.pipe_id);
            } else {
                if (vps_ctx.get_data_mult_thread == 0){
                    if(vps_ctx.benchmark_test == 0){
                        if (vps_ctx.run_post_process > 0){
                            (void)pthread_mutex_init(&g_pipe_mtx[0], NULL);
                        }
                        get_data(info.pipe_id, info.get_data_type_mask, 1);
                        if (vps_ctx.run_post_process > 0){
                            (void)pthread_mutex_destroy(&g_pipe_mtx[0]);
                        }
                    } else {
                        if (info.pipe_id == 0)
                            get_data_benchmark();
                    }
                } else {
                    if(vps_ctx.check_isp_pym_frameid > 0){
                        (void)pthread_mutex_init(&g_pipe_mtx[info.pipe_id], NULL);
                        (void)pthread_cond_init(&g_pipe_cond[info.pipe_id], NULL);
                    }
                    int info_index = 0;
                    for(int type_index = 0; type_index < HB_VIO_DATA_TYPE_MAX; type_index++){
                        if ((info.get_data_type_mask & BIT(type_index)) && (info_index < MAX_DATA_TYPE_ONE_PIPE)){
                            mult_thread_info[info_index].pipe_id = info.pipe_id;
                            mult_thread_info[info_index].work = GET_DATA;
                            mult_thread_info[info_index].get_data_type_mask = BIT(type_index);
                            mult_thread_info[info_index].need_calc_fps = (info_index == 0) ? 1 : 0;
                            pthread_create(&(mult_thread_info[info_index].tid), NULL,
                                        (void*)get_data_thread, (void*)(&mult_thread_info[info_index]));
                            info_index ++;
                        }
                    }

                    for(int i = 0; i < info_index; i++){
                        pthread_join(mult_thread_info[i].tid, NULL);
                    }
                    if(vps_ctx.check_isp_pym_frameid > 0){
                        (void)pthread_mutex_destroy(&g_pipe_mtx[info.pipe_id]);
                        (void)pthread_cond_destroy(&g_pipe_cond[info.pipe_id]);
                    }
                }
            } 
                
            break;
        case FILLBACK_STITCH:
            fb_stitch(info.pipe_id);
            break;
        case FILLBACK_ISP:
            fb_isp(info.pipe_id);
            break;
        case VPFHL_PYM:
            vpfhl_pym_run(info.pipe_id);
            break;
        case VPFHL_GDC:
            vpfhl_gdc_run(info.pipe_id);
            break;
        case VPFHL_STITCH:
            vpfhl_stitch_run(info.pipe_id);
            break;
        default:
            test_vio_warn("pipe %d unknown thread work %d", info.pipe_id, info.work);
            break;
    }
    
    pthread_exit(NULL);
}

int vps_pwr_callback (pwr_act_t act, void *arg){
    int ret = 0;
    if (act == PWR_ACT_SUSPEND){
        g_test_running = 0;
        if(vps_ctx.fb_sth_pipe_mask > 0){
            while(1){
                ret = check_all_suspended(vps_ctx.fb_sth_pipe_mask);
                if (ret == 0) {
                    break;
                } else {
                    usleep(100);
                }
            }
            ret = stitch_test_deinit();
            test_vio_info("system suspend, pwrctl cb deinit stitch");
        }
    } else if (act == PWR_ACT_RESUME){
        if(vps_ctx.fb_sth_pipe_mask > 0){
            ret = stitch_test_init();
            test_vio_info("system awake, pwrctl cb init stitch");
        }
        g_test_running = 1;

    } else {
        test_vio_warn("unkwon power act %d", act);
    }
    return ret;
}
