#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "vps_test.h"
#include "vpfhl_sth_test.h"
#include "hb_vpfhl_interface.h"

stitch_resource_t sth_cfgs[MAX_PIPE];

void vpfhl_stitch_cfg_parse(void){
    int ret = 0;
    int cfg_file_num = 0;

    if ((vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_SAME_PROCESS) ||
        (vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD)){
        cfg_file_num = count_pipe_num(vps_ctx.sth_vpfhl_mask);
    }
    else if ((vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_DIFF_PROCESS) ||
             (vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_DIFF_PROCESS_INIT_IN_CHILD_THREAD)){
        cfg_file_num = 4;
    }
    else{
        test_vio_warn("not support sth_vpfhl_test mode %d", vps_ctx.sth_vpfhl_test_mode);
    }

    for(int i = 0; i < cfg_file_num; i++){
        ret = stitch_cfg_parser(vps_ctx.sth_cfg_file[i], &sth_cfgs[i]);
        if (ret != 0){
            test_vio_err("stitch cfg index %d parse fail, ret = %d", i, ret);
        }
    }
}

static void set_stitch_attr(sthAttr *attr, stitch_resource_t sth_cfgs[], int thread_id){
    uint32_t src0_index = 0, src1_index = 0;
    attr->base_attr.img_nums = sth_cfgs[thread_id].src_nums;
    for (int i = 0; i < MAX_SRC_PIC_NUM; i++) {
        attr->inch_attr[i].width = sth_cfgs[thread_id].src_w[i];
        attr->inch_attr[i].height = sth_cfgs[thread_id].src_h[i];
        attr->inch_attr[i].strid[0] = sth_cfgs[thread_id].src_w[i];
        attr->inch_attr[i].strid[1] = sth_cfgs[thread_id].src_w[i];
    }

    attr->och_attr.width = sth_cfgs[thread_id].out_w;
    attr->och_attr.height = sth_cfgs[thread_id].out_h;
    attr->och_attr.strid[0] = sth_cfgs[thread_id].out_w;
    attr->och_attr.strid[1] = sth_cfgs[thread_id].out_w;
    attr->base_attr.roi_nums = sth_cfgs[thread_id].roi_num;

    for (int i = 0; i < (int32_t)sth_cfgs[thread_id].roi_num; i++) {
        attr->base_attr.blending[i].roi_index = sth_cfgs[thread_id].roi_cfg[i].index;
        src0_index = attr->base_attr.blending[i].src0_index = sth_cfgs[thread_id].roi_cfg[i].src_rect.src0_idx;
        src1_index = attr->base_attr.blending[i].src1_index = sth_cfgs[thread_id].roi_cfg[i].src_rect.src1_idx;
        attr->base_attr.blending[i].blending_mode = sth_cfgs[thread_id].roi_cfg[i].ctrl.mode;
        attr->base_attr.blending[i].uv_en = sth_cfgs[thread_id].roi_cfg[i].ctrl.uven;
        attr->base_attr.blending[i].direct = sth_cfgs[thread_id].roi_cfg[i].ctrl.direct;
        attr->base_attr.blending[i].margin = sth_cfgs[thread_id].roi_cfg[i].ctrl.margin;
        attr->base_attr.blending[i].margin_inv = sth_cfgs[thread_id].roi_cfg[i].ctrl.margin_inv;
        attr->base_attr.blending[i].gain_src0_yuv[0] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src0_gain_y;
        attr->base_attr.blending[i].gain_src1_yuv[0] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src1_gain_y;
        attr->base_attr.blending[i].gain_src0_yuv[1] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src0_gain_u;
        attr->base_attr.blending[i].gain_src1_yuv[1] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src1_gain_u;
        attr->base_attr.blending[i].gain_src0_yuv[2] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src0_gain_v;
        attr->base_attr.blending[i].gain_src1_yuv[2] = sth_cfgs[thread_id].roi_cfg[i].src_gain.src1_gain_v;
        attr->inch_attr[src0_index].rois[i].roi_index = sth_cfgs[thread_id].roi_cfg[i].index;
        attr->inch_attr[src0_index].rois[i].roi_x = sth_cfgs[thread_id].roi_cfg[i].src_rect.src0_x;
        attr->inch_attr[src0_index].rois[i].roi_y = sth_cfgs[thread_id].roi_cfg[i].src_rect.src0_y;
        attr->inch_attr[src0_index].rois[i].roi_w = sth_cfgs[thread_id].roi_cfg[i].src_rect.src0_w;
        attr->inch_attr[src0_index].rois[i].roi_h = sth_cfgs[thread_id].roi_cfg[i].src_rect.src0_h;
        attr->inch_attr[src1_index].rois[i].roi_index = sth_cfgs[thread_id].roi_cfg[i].index;
        attr->inch_attr[src1_index].rois[i].roi_x = sth_cfgs[thread_id].roi_cfg[i].src_rect.src1_x;
        attr->inch_attr[src1_index].rois[i].roi_y = sth_cfgs[thread_id].roi_cfg[i].src_rect.src1_y;
        attr->inch_attr[src1_index].rois[i].roi_w = sth_cfgs[thread_id].roi_cfg[i].src_rect.src1_w;
        attr->inch_attr[src1_index].rois[i].roi_h = sth_cfgs[thread_id].roi_cfg[i].src_rect.src1_h;
        attr->och_attr.rois[i].roi_index = sth_cfgs[thread_id].roi_cfg[i].index;
        attr->och_attr.rois[i].roi_x = sth_cfgs[thread_id].roi_cfg[i].dst_rect.dst_xpos;
        attr->och_attr.rois[i].roi_y = sth_cfgs[thread_id].roi_cfg[i].dst_rect.dst_ypos;
        attr->och_attr.rois[i].roi_w = sth_cfgs[thread_id].roi_cfg[i].dst_rect.roi_w;
        attr->och_attr.rois[i].roi_h = sth_cfgs[thread_id].roi_cfg[i].dst_rect.roi_h;
    }
}

static void set_alpha_beta_lut(int resource_index, sthAttr *attr) {
    int32_t alpha_file_size = sth_cfgs[resource_index].alpha_file_size;
    int32_t beta_file_size = sth_cfgs[resource_index].beta_file_size;
    hb_mem_common_buf_t alpha_buffer = {0};
    hb_mem_common_buf_t beta_buffer = {0};
    struct stitch_base_attr *base_attr = &attr->base_attr;

    if (alpha_file_size != 0) {
        alloc_com_buffer(&alpha_buffer, alpha_file_size, 1);
        (void)load_file_2_buff(sth_cfgs[resource_index].alpha_file, (char *)alpha_buffer.virt_addr, alpha_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, alpha_file_size);
    }
    if (beta_file_size != 0) {
        alloc_com_buffer(&beta_buffer, beta_file_size, 1);
        (void)load_file_2_buff(sth_cfgs[resource_index].beta_file, (char *)beta_buffer.virt_addr, beta_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, beta_file_size);
    }

    base_attr->alpha_lut.share_id = alpha_buffer.share_id;
    base_attr->alpha_lut.size = alpha_file_size;
    base_attr->beta_lut.share_id = beta_buffer.share_id;
    base_attr->beta_lut.size = beta_file_size;
}

static void vpfhl_stitch_same_process(int thread_id){
    int ret = 0;
    int sth_hw_id = 0;
    hbn_vnode_handle_t handle = 0;
    sthAttr sth_attr;
    memset(&sth_attr, 0, sizeof(sthAttr));
    hb_mem_graphic_buf_t input_graph_buf[MAX_SRC_PIC_NUM];
    hb_mem_graphic_buf_t output_graph_buf;
    void *input_buffer_y[MAX_SRC_PIC_NUM];
    void *input_buffer_uv[MAX_SRC_PIC_NUM];
    void *output_buffer_y;
    void *output_buffer_uv;
    char filename[64] = {0};
    int pid = getpid();
    int dump_flag = 0;
    struct timespec tp1, tp2;
    static int loop_num[MAX_INIT_NUM] = {0};

    if (vps_ctx.sth_vpfhl_test_mode >= VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD){
        handle = sthInit(sth_hw_id);
        if(handle < 0){
            test_vio_err("sthInit(%d) failed, ret=%ld", sth_hw_id, handle);
            return;
        }
    } else {
        handle = g_sth_handle;
    }

    set_stitch_attr(&sth_attr, sth_cfgs, thread_id);
    set_alpha_beta_lut(thread_id, &sth_attr);

    for (int i = 0; i < (int32_t)sth_cfgs[thread_id].src_nums; i++){
        alloc_graphic_buffer(&input_graph_buf[i], sth_cfgs[thread_id].src_w[i],
                             sth_cfgs[thread_id].src_h[i], 1, MEM_PIX_FMT_NV12);
        memset(input_graph_buf[i].virt_addr[0], 0, input_graph_buf[i].size[0]);
        memset(input_graph_buf[i].virt_addr[1], 0, input_graph_buf[i].size[1]);
        read_yuv420_file(sth_cfgs[thread_id].test_image_file[i],
                         (char *)input_graph_buf[i].virt_addr[0],
                         (char *)input_graph_buf[i].virt_addr[1],
                         input_graph_buf[i].size[0]);
        hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i].virt_addr[0],
                                    input_graph_buf[i].size[0]);
        hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i].virt_addr[1],
                                    input_graph_buf[i].size[1]);
        input_buffer_y[i] = input_graph_buf[i].virt_addr[0];
        input_buffer_uv[i] = input_graph_buf[i].virt_addr[1];
    }

    alloc_graphic_buffer(&output_graph_buf, sth_cfgs[thread_id].out_w,
                         sth_cfgs[thread_id].out_h, 1, MEM_PIX_FMT_NV12);
    output_buffer_y = output_graph_buf.virt_addr[0];
    output_buffer_uv = output_graph_buf.virt_addr[1];

    for (uint32_t i = 0; i < vio_ctx.get_data_loops; i++) {
        dump_flag = 0;
        (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
        ret = sthProcessImage(handle, input_buffer_y, input_buffer_uv, &sth_attr, output_buffer_y, output_buffer_uv);
        (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
        if (ret < 0) {
            test_vio_err("sthProcessImage error: ret = %d", ret);
        } else {
            test_vio_info("thread %d sthProcessImage index %d success, time cost %ld ms",
                          thread_id, i, time_cost(tp1, tp2, MILLISECOND));

            dump_flag = get_fb_dump_flag(thread_id, i, sth_cfgs[thread_id].out_w,
                                         sth_cfgs[thread_id].out_h, sth_cfgs[thread_id].out_w,
                                         output_buffer_y, output_buffer_uv);

            if(dump_flag > 0){
                sprintf(filename, "pid%d_stitch_thread%d_loop%d_dst_cnt%d_%d_%d.yuv",
                        pid, thread_id, loop_num[thread_id], i, sth_cfgs[thread_id].out_w, sth_cfgs[thread_id].out_h);
                dumpToFile2plane(filename, (char *)(output_buffer_y), (char *)(output_buffer_uv),
                                 output_graph_buf.size[0], output_graph_buf.size[1]);
            }
        }
    }

    loop_num[thread_id]++;
    for (int i = 0; i < (int32_t)sth_cfgs[thread_id].src_nums; i++) {
        hb_mem_free_buf(input_graph_buf[i].fd[0]);
    }
    hb_mem_free_buf(output_graph_buf.fd[0]);

    if (vps_ctx.sth_vpfhl_test_mode >= VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD){
        sthDeinit(handle);
    }

}

static void vpfhl_stitch_diff_process(int thread_id){
    int ret = 0;
    int sth_hw_id = 0;
    hbn_vnode_handle_t handle = 0;
    sthAttr sth_attr[DIFF_PROCESS_FILE_NUM];
    memset(&sth_attr, 0, sizeof(sthAttr));
    hb_mem_graphic_buf_t input_graph_buf[MAX_SRC_PIC_NUM][DIFF_PROCESS_FILE_NUM];
    hb_mem_graphic_buf_t output_graph_buf[DIFF_PROCESS_FILE_NUM];
    void *input_buffer_y[MAX_SRC_PIC_NUM][DIFF_PROCESS_FILE_NUM];
    void *input_buffer_uv[MAX_SRC_PIC_NUM][DIFF_PROCESS_FILE_NUM];
    void *output_buffer_y[DIFF_PROCESS_FILE_NUM];
    void *output_buffer_uv[DIFF_PROCESS_FILE_NUM];
    char filename[64] = {0};
    int pid = getpid();
    static int loop_num[MAX_INIT_NUM];

    if (vps_ctx.sth_vpfhl_test_mode >= VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD){
        handle = sthInit(sth_hw_id);
        if(handle < 0){
            test_vio_err("sthInit(%d) failed, ret=%ld", sth_hw_id, handle);
            return;
        }
    } else {
        handle = g_sth_handle;
    }

    for (uint32_t j = 0; j < DIFF_PROCESS_FILE_NUM; j++){
        set_stitch_attr(&sth_attr[j], sth_cfgs, j);
        set_alpha_beta_lut(j, &sth_attr[j]);

        for (int i = 0; i < (int32_t)sth_cfgs[j].src_nums; i++){
            alloc_graphic_buffer(&input_graph_buf[i][j], sth_cfgs[j].src_w[i],
                                 sth_cfgs[j].src_h[i], 1, MEM_PIX_FMT_NV12);
            memset(input_graph_buf[i][j].virt_addr[0], 0, input_graph_buf[i][j].size[0]);
            memset(input_graph_buf[i][j].virt_addr[1], 0, input_graph_buf[i][j].size[1]);
            read_yuv420_file(sth_cfgs[j].test_image_file[i],
                             (char *)input_graph_buf[i][j].virt_addr[0],
                             (char *)input_graph_buf[i][j].virt_addr[1],
                             input_graph_buf[i][j].size[0]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i][j].virt_addr[0],
                                              input_graph_buf[i][j].size[0]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i][j].virt_addr[1],
                                              input_graph_buf[i][j].size[1]);
            input_buffer_y[i][j] = (void *)input_graph_buf[i][j].virt_addr[0];
            input_buffer_uv[i][j] = (void *)input_graph_buf[i][j].virt_addr[1];
        }

        alloc_graphic_buffer(&output_graph_buf[j], sth_cfgs[j].out_w,
                             sth_cfgs[j].out_h, 1, MEM_PIX_FMT_NV12);
        output_buffer_y[j] = output_graph_buf[j].virt_addr[0];
        output_buffer_uv[j] = output_graph_buf[j].virt_addr[1];
    }

    for (uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        for (uint32_t j = 0; j < DIFF_PROCESS_FILE_NUM; j++){
            ret = sthProcessImage(handle, input_buffer_y[j], input_buffer_uv[j], &sth_attr[j], output_buffer_y[j], output_buffer_uv[j]);
            if (ret < 0){
                test_vio_err("sthProcessImage error: ret = %d", ret);
            }

            sprintf(filename, "pid%d_stitch_thread%d_loop%d_dst_cnt%d_%d_%d.yuv",
                    pid, thread_id, loop_num[thread_id], i, sth_cfgs[j].out_w, sth_cfgs[j].out_h);
            dumpToFile2plane(filename, (char *)(output_buffer_y[j]), (char *)(output_buffer_uv[j]),
                             output_graph_buf[j].size[0], output_graph_buf[j].size[1]);
        }
    }

    loop_num[thread_id]++;
    for (uint32_t j = 0; j < DIFF_PROCESS_FILE_NUM; j++){
        for (int i = 0; i < (int32_t)sth_cfgs[j].src_nums; i++) {
            hb_mem_free_buf(input_graph_buf[i][j].fd[0]);
        }
        hb_mem_free_buf(output_graph_buf[j].fd[0]);
    }

    if (vps_ctx.sth_vpfhl_test_mode >= VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD){
        sthDeinit(handle);
    }

}

void vpfhl_stitch_run(int thread_id){
    if ((vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_SAME_PROCESS) ||
        (vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_SAME_PROCESS_INIT_IN_CHILD_THREAD)){
        vpfhl_stitch_same_process(thread_id);
    }
    else if ((vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_DIFF_PROCESS) ||
             (vps_ctx.sth_vpfhl_test_mode == VPFHL_STH_DIFF_PROCESS_INIT_IN_CHILD_THREAD)){
        vpfhl_stitch_diff_process(thread_id);
    }
    else{
        test_vio_warn("not support sth_vpfhl_test mode %d", vps_ctx.sth_vpfhl_test_mode);
    }
}
