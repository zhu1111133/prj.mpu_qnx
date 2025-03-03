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
#include <md5.h>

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
#include "test_vin_fb.h"


int time_cost_ms(struct timespec *start, struct timespec *end)
{
    int time_ms = -1;
    time_ms = (end->tv_sec - start->tv_sec) * 1000 +
          (end->tv_nsec - start->tv_nsec) / 1000000;
    return time_ms;
}
void *fb_cim_raw_worker(void *arg)
{
    work_info_t* info = (work_info_t*)arg;
    cim_raw_feedback_worker(info->pipe_id);
    return NULL;
}

int cim_raw_feedback_worker(uint32_t pipe_id) {
    int32_t ret, time_cost_bak, count, frame_count = 0;
    uint32_t time_out = 20000;
    hb_vio_buffer_t fb_buf, buf;
    int data_type_index = 0;
    FILE *fd;
    struct timespec raw_fd_begin, write_buf, dump_begin, dump_end, tp1, tp2, tp3, tp4;
    int pid = getpid();

    fd = fopen(vin_ctx.fb_input_file, "rb");
    if (!fd) {
        test_vio_err("pipe_id(%d) open cim_raw_file fd is null.\n", pipe_id);
        return -1;
    }

    for (uint32_t i = 0; i < vio_ctx.get_data_loops; i++) {
        for (data_type_index = 0; data_type_index < HB_VIO_DATA_TYPE_MAX; data_type_index++) {
            if (vio_ctx.data_type_mask & BIT(data_type_index)) {
                clock_gettime(CLOCK_MONOTONIC, &raw_fd_begin);
                memset(&fb_buf, 0x00, sizeof(hb_vio_buffer_t));
                ret = hb_vio_get_data(pipe_id, HB_VIO_CIM_FEEDBACK_SRC_DATA, &fb_buf);
                if (ret) {
                    test_vio_err("pipe_id(%d) raw feedback ret = %d !\n", pipe_id, ret);
                    goto FREE_BUF;
                }

                fseek(fd, 0, SEEK_SET);  // Reset file pointer to the beginning

                count = fread(fb_buf.img_addr.addr[0], 1, fb_buf.img_info.size[0], fd);
                if (count <= 0) {
                    test_vio_err("pipe_id(%d) read fb_buf size < 0.\n", pipe_id);
                    goto FREE_BUF;
                }

                ret = hb_mem_flush_buf_with_vaddr(
                    (uint64_t)fb_buf.img_addr.addr[0],
                    fb_buf.img_info.size[0]);
                if (ret != 0) {
                    test_vio_err("fb_buf hb_mem_flush_buf_with_vaddr(%d) ret=%d.\n", pipe_id, ret);
                    goto FREE_BUF;
                }

                clock_gettime(CLOCK_MONOTONIC, &write_buf);
                time_cost_bak = time_cost_ms(&raw_fd_begin, &write_buf);
                test_vio_info("fb_buf write_buf(%d) time_cost_bak=%d.\n", pipe_id, time_cost_bak);

                buf.img_info.frame_id = frame_count;
                ret = hb_vio_run_raw(pipe_id, &fb_buf, time_out);
                if (ret < 0) {
                    test_vio_err("pipe_id(%d) raw feedback ret=%d.\n", pipe_id, ret);
                    goto FREE_BUF;
                } 
                    
                test_vio_info("pipe_id(%d) hb_vio_run_raw ret=%d\n", pipe_id, ret);
                memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
                   
                data_type_index = HB_VIO_CIM_RAW_DATA;
                CAM_DATA_TYPE_E cam_data_type = HB_CAM_RAW_DATA;
                trans_vio_cam_type(data_type_index, &cam_data_type);
                ret = hb_cam_get_data(pipe_id, cam_data_type, &buf);
                test_vio_info("pipe_id=%d cam_data_type = %d\n", pipe_id, cam_data_type);
                
                if (ret) {
                    test_vio_err("pipe_id(%d) hb_vio_get_data ret = %d !\n", pipe_id, ret);
                    goto FREE_BUF;
                } 
                frame_count++;

                if (vio_ctx.need_dump && (i % vio_ctx.need_dump == 0)) {
                    ret = hb_mem_invalidate_buf_with_vaddr(
                        (uint64_t)buf.img_addr.addr[0],
                        buf.img_info.size[0]);
                    clock_gettime(CLOCK_MONOTONIC, &dump_begin);
                    dump_vio_buf(data_type_index, pid, &buf);
                    clock_gettime(CLOCK_MONOTONIC, &dump_end);
                    time_cost_bak = time_cost_ms(&dump_begin, &dump_end);
                    test_vio_info("pipe_id(%d) dump file time_cost_bak %d ms\n", pipe_id, time_cost_bak);
                }

                clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
                free_vio_buf(data_type_index, &buf);
                clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
                test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms)", 
                pipe_id, buf.img_info.frame_id, vio_buf_name[data_type_index], 
                time_cost(tp1, tp4, MILLISECOND), time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND));
            }
        }
    }

    fclose(fd);
    return 0;

FREE_BUF:
    fclose(fd);
    return -1;
}