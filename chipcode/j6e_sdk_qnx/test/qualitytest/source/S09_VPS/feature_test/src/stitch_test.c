#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_videostitch_interface.h"

#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "vps_test.h"
#include "cJSON.h"
#include "stitch_test.h"

stitch_resource_t sth_res[MAX_PIPE];

static int32_t cgp_hbmem_alloc(int32_t roinum, cgp_addr_t* cgp_addr)
{
    int ret = 0;
    hb_mem_common_buf_t common_buf = {0};

    hb_videostitch_cgp_size(roinum, &cgp_addr->size);
    if(cgp_addr->size == 0){
        test_vio_err("hb_videostitch_cgp_size roi number = %d cgp_addr.size = %d\n",
                roinum, cgp_addr->size);
        return -1;
    }
    ret = hb_mem_alloc_com_buf(cgp_addr->size,
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN
                | HB_MEM_USAGE_HW_STITCH 
                | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, &common_buf);
    if(ret < 0) {
        test_vio_err("fail to alloc hbmem_com_buf, ret = %d\n", ret);
        return ret;
    }
    cgp_addr->virt_cgp = (char *)common_buf.virt_addr;
    cgp_addr->pa_cgp = common_buf.phys_addr;
    if(cgp_addr->virt_cgp ==  NULL) {
        test_vio_err("hbmem alloc cgp alloc size = %d\n", cgp_addr->size);
        return -1;
    }

    test_vio_info("cgp hbmem alloc virt_addr:%p pa_addr:0x%lx cpg_size = %d\n",
        cgp_addr->virt_cgp,
        cgp_addr->pa_cgp,
        cgp_addr->size);
    return ret;
}

static void cgp_hbmem_free(cgp_addr_t* cgp_addr)
{
    if(cgp_addr->virt_cgp != NULL) {
        hb_mem_free_buf_with_vaddr((uint64_t)cgp_addr->virt_cgp);
        cgp_addr->virt_cgp = NULL;
        test_vio_info("cgp hbmem free finished\n");
    }
}

static void result_hbmem_free(frame_t* dst_frame)
{
    if (dst_frame->virt_y_addr != NULL) {
        hb_mem_free_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr);
        dst_frame->virt_y_addr = NULL;
        test_vio_info("result_y hbmem free finished\n");
    }

    if (dst_frame->virt_uv_addr != NULL) {
        hb_mem_free_buf_with_vaddr((uint64_t)dst_frame->virt_uv_addr);
        dst_frame->virt_uv_addr = NULL;
        test_vio_info("result_uv hbmem free finished\n");
    }
}

static int result_hbmem_alloc(frame_t* dst_frame, int32_t dst_w, int32_t dst_h)
{
    int32_t ret = 0;
    hb_mem_common_buf_t common_buf = {0};
    buffer_offset_t buf_offset = {0};

    ret = hb_videostitch_calc_outbuf_size(dst_w, dst_h, &buf_offset);
    if(ret < 0) {
        test_vio_err("hb_videostitch_calc_outbuf_size failed, ret = %d", ret);
    } else {
        test_vio_info("width = %d, height = %d, planeCount = %d, y size=%d, uv size = %d\n",
            buf_offset.width, buf_offset.height,  buf_offset.planeCount,
            buf_offset.size[0], buf_offset.size[1]);
    }

    dst_frame->y_size = buf_offset.size[0];
    dst_frame->uv_size = buf_offset.size[1];

    ret = hb_mem_alloc_com_buf(dst_frame->y_size,
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED
                | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, &common_buf);
    if(ret < 0) {
        test_vio_err("fail to alloc hbmem_com_buf, ret = %d\n", ret);
        return ret;
    }
    dst_frame->virt_y_addr = (char *)common_buf.virt_addr;
    dst_frame->phy_y_addr = common_buf.phys_addr;
    if(dst_frame->virt_y_addr == NULL) {
        test_vio_err("hb_mem_alloc y alloc size = %d\n", dst_frame->y_size);
        return -1;
    }

    (void)memset((void *)&common_buf, 0, sizeof(hb_mem_common_buf_t));
    ret = hb_mem_alloc_com_buf(dst_frame->uv_size,
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED
                | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, &common_buf);
    if(ret < 0) {
        test_vio_err("fail to alloc hbmem_com_buf, ret = %d\n", ret);
        result_hbmem_free(dst_frame);
        return ret;
    }

    dst_frame->virt_uv_addr = (char *)common_buf.virt_addr;
    dst_frame->phy_uv_addr = common_buf.phys_addr;
    if(dst_frame->virt_uv_addr ==  NULL) {
        test_vio_err("hb_mem_alloc uv alloc size = %d\n", dst_frame->uv_size);
        result_hbmem_free(dst_frame);
        return -1;
    }

    memset(dst_frame->virt_y_addr, 0, dst_frame->y_size);
    memset(dst_frame->virt_uv_addr, 0, dst_frame->uv_size);
    //hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr, dst_frame->y_size);
    //hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame->virt_uv_addr, dst_frame->uv_size);

    test_vio_info("result hbmem alloc virt_y_addr:%p virt_uv_addr:%p y_paddr:0x%lx, uv_paddr:0x%lx y alloc size = %d, uv alloc size=%d",
        dst_frame->virt_y_addr,
        dst_frame->virt_uv_addr,
        dst_frame->phy_y_addr,
        dst_frame->phy_uv_addr,
        dst_frame->y_size,
        dst_frame->uv_size);
    return 0;
    
}

static int result_hbmem_alloc_one_buf(frame_t* dst_frame, int32_t dst_w, int32_t dst_h)
{
    int32_t ret = 0;
    hb_mem_common_buf_t common_buf = {0};
    buffer_offset_t buf_offset = {0};

    ret = hb_videostitch_calc_outbuf_size(dst_w, dst_h, &buf_offset);
    if(ret < 0) {
        test_vio_err("hb_videostitch_calc_outbuf_size failed, ret = %d", ret);
    } else {
        test_vio_info("width = %d, height = %d, planeCount = %d, y size=%d, uv size = %d\n",
            buf_offset.width, buf_offset.height, buf_offset.planeCount,
            buf_offset.size[0], buf_offset.size[1]);
    }
    
    dst_frame->y_size = buf_offset.size[0];
    dst_frame->uv_size = buf_offset.size[1];

    ret = hb_mem_alloc_com_buf(dst_frame->y_size + dst_frame->uv_size,
                HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED
                | HB_MEM_USAGE_PRIV_HEAP_2_RESERVED, &common_buf);
    if(ret < 0) {
        test_vio_err("fail to alloc hbmem_com_buf, ret = %d\n", ret);
        return ret;
    }

    dst_frame->virt_y_addr = (char *)common_buf.virt_addr;
    dst_frame->phy_y_addr = common_buf.phys_addr;
    dst_frame->virt_uv_addr = (char *)(common_buf.virt_addr + buf_offset.size[0]);
    dst_frame->phy_uv_addr = common_buf.phys_addr + buf_offset.size[0];

    test_vio_info("result hbmem alloc virt_y_addr:%p virt_uv_addr:%p y_paddr:0x%lx, uv_paddr:0x%lx y alloc size = %d, uv alloc size=%d",
        dst_frame->virt_y_addr,
        dst_frame->virt_uv_addr,
        dst_frame->phy_y_addr,
        dst_frame->phy_uv_addr,
        dst_frame->y_size,
        dst_frame->uv_size);
    return 0;
}

void stitch_test_cfg_parse(void){
    int ret = 0;
    int cfg_file_num = 0;
    switch(vps_ctx.sth_test_case){
        case PROCESS_ONE_TIME:
        case PROCESS_ONE_TIME_LEGACY:
            cfg_file_num = 1;
            break;
        case PROCESS_THREE_TIME:
        case PROCESS_THREE_TIME_NOLOCK:
            cfg_file_num = 3;
            break;
        case PROCESS_ONE_TIME_SET_CFG_EVERY_FRAME:
            cfg_file_num = count_pipe_num(vps_ctx.fb_sth_pipe_mask);
            break;
        default:
            break;
    }
    for(int i = 0; i < cfg_file_num; i++){
        ret = stitch_cfg_parser(vps_ctx.sth_cfg_file[i], &sth_res[i]);
        if (ret != 0){
            test_vio_err("stitch cfg index %d parse fail, ret = %d", i, ret);
        }
    }

}

static void init_stitch_src_buf(int resource_index, frameinfo_t* frameinfo){
    hb_mem_graphic_buf_t src_buf[MAX_SRC_PIC_NUM];
    hb_mem_common_buf_t com_buf[MAX_SRC_PIC_NUM];
    memset(src_buf, 0, MAX_SRC_PIC_NUM * sizeof(hb_mem_graphic_buf_t));
    memset(com_buf, 0, MAX_SRC_PIC_NUM * sizeof(hb_mem_common_buf_t));
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN | 
                            HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;
    int alloc_mode = (vps_ctx.usr_alloc_src_buf[0] == 0) ? DISCONTINUOUS_GRAPH_BUF : vps_ctx.usr_alloc_src_buf[0];
    int src_width[MAX_SRC_PIC_NUM] = {0};
    int src_height[MAX_SRC_PIC_NUM] = {0};
    for (int i = 0; i < (int32_t)sth_res[resource_index].src_nums; i++) {
        src_width[i] = sth_res[resource_index].src_w[i];
        src_height[i] = sth_res[resource_index].src_h[i];
    }

    for (int i = 0; i < (int32_t)sth_res[resource_index].src_nums; i++) {
        if ((alloc_mode == DISCONTINUOUS_GRAPH_BUF) || (alloc_mode == CONTINUOUS_GRAPH_BUF)){
            src_buf[i].is_contig = (alloc_mode == DISCONTINUOUS_GRAPH_BUF) ? 0 : 1;
            hb_mem_alloc_graph_buf(src_width[i], src_height[i], 
                                    MEM_PIX_FMT_NV12, alloc_flags, 
                                    src_width[i], src_height[i], &src_buf[i]);
        
            read_yuv420_file(sth_res[resource_index].test_image_file[i], (char *)src_buf[i].virt_addr[0],
                        (char *)src_buf[i].virt_addr[1], src_buf[i].size[0]);
            //hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[0], src_buf[i].size[0]);
            //hb_mem_flush_buf_with_vaddr((uint64_t)src_buf[i].virt_addr[1], src_buf[i].size[1]);

            frameinfo->frame[i].pic_id = 0;
            frameinfo->frame[i].virt_y_addr = (char *)src_buf[i].virt_addr[0];
            frameinfo->frame[i].virt_uv_addr = (char *)src_buf[i].virt_addr[1];
        } else if (alloc_mode == DISCONTINUOUS_COM_BUF) {
            int y_size = src_width[i] * src_height[i];
            int uv_size = y_size / 2;
            hb_mem_alloc_com_buf(y_size, alloc_flags, &com_buf[i]);
            frameinfo->frame[i].virt_y_addr = (char *)com_buf[i].virt_addr;
            memset(&com_buf[i], 0, sizeof(hb_mem_common_buf_t));
            hb_mem_alloc_com_buf(uv_size, alloc_flags, &com_buf[i]);
            frameinfo->frame[i].virt_uv_addr = (char *)com_buf[i].virt_addr;
            frameinfo->frame[i].pic_id = 0;
            read_yuv420_file(sth_res[resource_index].test_image_file[i], frameinfo->frame[i].virt_y_addr,
                        frameinfo->frame[i].virt_uv_addr, y_size);
            //hb_mem_flush_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_y_addr, y_size);
            //hb_mem_flush_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_uv_addr, uv_size);

        } else if (alloc_mode == CONTINUOUS_COM_BUF) {
            int y_size = src_width[i] * src_height[i];
            int uv_size = y_size / 2;
            hb_mem_alloc_com_buf(y_size + uv_size, alloc_flags, &com_buf[i]);
            frameinfo->frame[i].virt_y_addr = (char *)com_buf[i].virt_addr;
            frameinfo->frame[i].virt_uv_addr = (char *)com_buf[i].virt_addr + y_size;
            frameinfo->frame[i].pic_id = 0;
            read_yuv420_file(sth_res[resource_index].test_image_file[i], frameinfo->frame[i].virt_y_addr,
                        frameinfo->frame[i].virt_uv_addr, y_size);
            //hb_mem_flush_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_y_addr, y_size);
            //hb_mem_flush_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_uv_addr, uv_size);
            
        } else {
            test_vio_warn("warning! unknown alloc src mode %d", alloc_mode);
        }
    }
}

static void free_stitch_src_buf(int resource_index, frameinfo_t* frameinfo){
    int alloc_mode = (vps_ctx.usr_alloc_src_buf[0] == 0) ? DISCONTINUOUS_GRAPH_BUF : vps_ctx.usr_alloc_src_buf[0];
    for (int i = 0; i < (int32_t)sth_res[resource_index].src_nums; i++) {
        if (alloc_mode == DISCONTINUOUS_COM_BUF){
            hb_mem_free_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_y_addr);
            hb_mem_free_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_uv_addr);
        } else {
            hb_mem_free_buf_with_vaddr((uint64_t)frameinfo->frame[i].virt_y_addr);
        }
    }
}

static void alloc_stitch_dst_buf(int32_t alloc_mode, int32_t dst_w, int32_t dst_h, frame_t* dst_frame){
    hb_mem_graphic_buf_t graph_buf;
    memset(&graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN | 
                            HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;

    if (alloc_mode == DISCONTINUOUS_COM_BUF) {
        result_hbmem_alloc(dst_frame, dst_w, dst_h);
    } else if (alloc_mode == CONTINUOUS_COM_BUF){
        result_hbmem_alloc_one_buf(dst_frame, dst_w, dst_h);
    } else if ((alloc_mode == DISCONTINUOUS_GRAPH_BUF) || (alloc_mode == CONTINUOUS_GRAPH_BUF)){
        graph_buf.is_contig = (alloc_mode == DISCONTINUOUS_GRAPH_BUF) ? 0 : 1;
        hb_mem_alloc_graph_buf(dst_w, dst_h, MEM_PIX_FMT_NV12, alloc_flags, 
                                dst_w, dst_h, &graph_buf);
        dst_frame->virt_y_addr = (char *)graph_buf.virt_addr[0];
        dst_frame->virt_uv_addr = (char *)graph_buf.virt_addr[1];
        dst_frame->y_size = graph_buf.size[0];
        dst_frame->uv_size = graph_buf.size[1];
    } else {
        test_vio_warn("warning! unknown alloc dst mode %d", alloc_mode);
    }

    memset(dst_frame->virt_y_addr, 0, dst_frame->y_size);
    memset(dst_frame->virt_uv_addr, 0, dst_frame->uv_size);
    //hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr, dst_frame->y_size);
    //hb_mem_flush_buf_with_vaddr((uint64_t)dst_frame->virt_uv_addr, dst_frame->uv_size);

}

static void free_stitch_dst_buf(int32_t alloc_mode, frame_t* dst_frame){
    int ret = 0;
    if(alloc_mode == DISCONTINUOUS_COM_BUF){
        ret = hb_mem_free_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr);
        ret += hb_mem_free_buf_with_vaddr((uint64_t)dst_frame->virt_uv_addr);
    } else {
        ret = hb_mem_free_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr);
    }
    if (ret != 0){
        test_vio_err("free_stitch_dst_buf failed, ret=%d", ret);
    }


}

static void set_dst_alloc_mode(int* mode){
    if (vps_ctx.usr_alloc_dst_buf == 0){
        *mode = (vps_ctx.sth_test_case == PROCESS_ONE_TIME_LEGACY) ? CONTINUOUS_COM_BUF : DISCONTINUOUS_GRAPH_BUF;
    } else {
        *mode = vps_ctx.usr_alloc_dst_buf;
    }
}

static void fb_stitch_process_one_time(int thread_id){
    int ret = 0;
    char filename[64] = { 0 };
    uint32_t roinum = sth_res[0].roi_num;
    roi_cfg_t *roi_cfg = sth_res[0].roi_cfg;
    cgp_addr_t cgp_addr = {0};
	lut_table_t lut_table = {0};
    frameinfo_t frameinfo = {0};
    frame_t dst_frame = {0};
    frameinfo.frame_num = sth_res[0].src_nums;
    sth_mode_ctrl_t mode_ctrl;
    memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
    mode_ctrl.working_mode = vps_ctx.sth_work_mode;
    mode_ctrl.obuf_num = (mode_ctrl.working_mode == STITCH_MODE_EXTERNAL_BUF) ? 0 : 32;
    struct timespec tp1, tp2;
    int dst_alloc_mode = 0;
    int dump_flag = 0;
    int pid = getpid();
    int calc_fps_flag = 0;

    init_stitch_src_buf(0, &frameinfo);
    init_lut_buf(sth_res[0], &lut_table);
    set_dst_alloc_mode(&dst_alloc_mode);

    if(vps_ctx.sth_test_case == PROCESS_ONE_TIME_LEGACY){
        cgp_hbmem_alloc(roinum, &cgp_addr);
        //hb_mem_flush_buf_with_vaddr((uint64_t)cgp_addr.virt_cgp, cgp_addr.size);
        ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &lut_table, &cgp_addr);
    } else {
        ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &lut_table, NULL);
    }
    if(ret != 0){
        test_vio_err("hb_videostitch_set_cfg fail, ret = %d", ret);
    }

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        while(1) {
            if (g_test_running == 0){
                g_test_suspended[thread_id] = 1;
                sleep(1);
            } else {
                g_test_suspended[thread_id] = 0;
                break;
            }
        }
        memset(&dst_frame, 0, sizeof(frame_t));
        dump_flag = 0;
        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            alloc_stitch_dst_buf(dst_alloc_mode, sth_res[0].out_w, sth_res[0].out_h, &dst_frame);
        }
        (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
        ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame, &dst_frame);
        (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
        if (ret < 0) {
            test_vio_err("process error: ret = %d", ret);
        } else {
            test_vio_info("thread %d videostitch process index %d success, time cost %ld ms", thread_id, i, time_cost(tp1, tp2, MILLISECOND));
            test_vio_verbose("thread %d index %d, width %d height %d ystride %d uv stride %d", 
                            thread_id, i, dst_frame.width, dst_frame.height, dst_frame.y_stride, dst_frame.uv_stride);
        

        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
            calc_fps_flag = get_frame_flag(i);
            calc_fps(thread_id, calc_fps_flag, NO_CHECK_FPS);
            dump_flag = get_fb_dump_flag(thread_id, i, 
                                        sth_res[0].out_w, sth_res[0].out_h, sth_res[0].out_w, 
                                        dst_frame.virt_y_addr, dst_frame.virt_uv_addr);

            if(dump_flag > 0){
                sprintf(filename, "pid%d_thread%d_dst_cnt%d_%d_%d.yuv", 
                            pid, thread_id, i, sth_res[0].out_w, sth_res[0].out_h);
                dumpToFile2plane(filename, (char *)(dst_frame.virt_y_addr),
                        (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
                        dst_frame.uv_size);
            }
        }
        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            free_stitch_dst_buf(dst_alloc_mode, &dst_frame);
        } else {
            hb_videostitch_releaseframe(&dst_frame);
        }

    }

    if(vps_ctx.sth_test_case == PROCESS_ONE_TIME_LEGACY){
        cgp_hbmem_free(&cgp_addr);
    }

    free_stitch_src_buf(0, &frameinfo);
    free_lut_buf(sth_res[0], &lut_table);

}

static void fb_stitch_process_one_time_set_cfg_every_frame(int thread_id){
    int ret = 0;
    char filename[64] = { 0 };
    uint32_t roinum = sth_res[thread_id].roi_num;
    roi_cfg_t *roi_cfg = sth_res[thread_id].roi_cfg;
	lut_table_t lut_table = {0};
    frameinfo_t frameinfo = {0};
    frame_t dst_frame = {0};
    frameinfo.frame_num = sth_res[thread_id].src_nums;
    sth_mode_ctrl_t mode_ctrl;
    memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
    mode_ctrl.working_mode = vps_ctx.sth_work_mode;
    mode_ctrl.obuf_num = (mode_ctrl.working_mode == STITCH_MODE_EXTERNAL_BUF) ? 0 : 32;
    int dump_flag = 0;
    int pid = getpid();

    init_stitch_src_buf(thread_id, &frameinfo);
    init_lut_buf(sth_res[thread_id], &lut_table);

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        while(1) {
            if (g_test_running == 0){
                g_test_suspended[thread_id] = 1;
                sleep(1);
            } else {
                g_test_suspended[thread_id] = 0;
                break;
            }
        }
        memset(&dst_frame, 0, sizeof(frame_t));
        dump_flag = 0;
        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            alloc_stitch_dst_buf(DISCONTINUOUS_GRAPH_BUF, sth_res[thread_id].out_w, sth_res[thread_id].out_h, &dst_frame);
        }

        pthread_mutex_lock(&g_sth_mutex);
        ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &lut_table, NULL);
        if(ret != 0){
            test_vio_err("hb_videostitch_set_cfg fail, ret = %d", ret);
        } else {
            ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame, &dst_frame);
            if (ret < 0) {
                test_vio_err("process error: ret = %d", ret);
            }
        }
        pthread_mutex_unlock(&g_sth_mutex);
        
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);

        dump_flag = get_fb_dump_flag(thread_id, i, 
                                    sth_res[thread_id].out_w, sth_res[thread_id].out_h, sth_res[thread_id].out_w, 
                                    dst_frame.virt_y_addr, dst_frame.virt_uv_addr);

        if(dump_flag > 0){
            sprintf(filename, "pid%d_thread%d_dst_cnt%d_%d_%d.yuv", 
                    pid, thread_id, i, sth_res[thread_id].out_w, sth_res[thread_id].out_h);
            dumpToFile2plane(filename, (char *)(dst_frame.virt_y_addr),
                    (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
                    dst_frame.uv_size);  
        }

        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            free_stitch_dst_buf(DISCONTINUOUS_GRAPH_BUF, &dst_frame);
        } else {
            hb_videostitch_releaseframe(&dst_frame);
        }

    }

    free_stitch_src_buf(thread_id, &frameinfo);
    free_lut_buf(sth_res[thread_id], &lut_table);

}

static void fb_stitch_process_three_time(int thread_id){
    int ret = 0;
    char filename[64] = { 0 };
    uint32_t roinum[3]; 
    roi_cfg_t *roi_cfg[3]; 
	lut_table_t lut_table = {0};
    frameinfo_t frameinfo = {0};
    frame_t dst_frame = {0};
    frameinfo.frame_num = sth_res[0].src_nums;
    sth_mode_ctrl_t mode_ctrl;
    memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
    mode_ctrl.working_mode = vps_ctx.sth_work_mode;
    mode_ctrl.obuf_num = (mode_ctrl.working_mode == STITCH_MODE_EXTERNAL_BUF) ? 0 : 1;
    int dump_flag = 0;
    int pid = getpid();

    init_stitch_src_buf(0, &frameinfo);
    init_lut_buf(sth_res[0], &lut_table);

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        while(1) {
            if (g_test_running == 0){
                g_test_suspended[thread_id] = 1;
                sleep(1);
            } else {
                g_test_suspended[thread_id] = 0;
                break;
            }
        }
        memset(&dst_frame, 0, sizeof(frame_t));
        dump_flag = 0;
        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            alloc_stitch_dst_buf(DISCONTINUOUS_GRAPH_BUF, sth_res[0].out_w, sth_res[0].out_h, &dst_frame);
        }
        for (int j = 0; j < 3; j++){
            roinum[j] = sth_res[j].roi_num;
            roi_cfg[j] = sth_res[j].roi_cfg;
            if(vps_ctx.sth_test_case != PROCESS_THREE_TIME_NOLOCK){
                pthread_mutex_lock(&g_sth_mutex);
            }
                
            ret = hb_videostitch_set_cfg(mode_ctrl, roinum[j], roi_cfg[j], &lut_table, NULL);
            if(ret != 0){
                test_vio_err("hb_videostitch_set_cfg fail, ret = %d", ret);
            } else {
                ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame, &dst_frame);
                if (ret < 0) {
                    test_vio_err("hb_videostitch_blending_process index %d error: ret = %d", j, ret);
                }
            }

            if(vps_ctx.sth_work_mode == STITCH_MODE_INTERNAL_BUF){
                hb_videostitch_releaseframe(&dst_frame);
            }

            if(vps_ctx.sth_test_case != PROCESS_THREE_TIME_NOLOCK){
                pthread_mutex_unlock(&g_sth_mutex);
            }

        }

        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);

        dump_flag = get_fb_dump_flag(thread_id, i, 
                                    sth_res[0].out_w, sth_res[0].out_h, sth_res[0].out_w, 
                                    dst_frame.virt_y_addr, dst_frame.virt_uv_addr);

        if(dump_flag > 0){
            sprintf(filename, "pid%d_thread%d_dst_cnt%d_%d_%d.yuv", 
                    pid, thread_id, i, sth_res[0].out_w, sth_res[0].out_h);
            dumpToFile2plane(filename, (char *)(dst_frame.virt_y_addr),
                    (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
                    dst_frame.uv_size);
        }

        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            free_stitch_dst_buf(DISCONTINUOUS_GRAPH_BUF, &dst_frame);
        } 

    }

    free_stitch_src_buf(0, &frameinfo);
    free_lut_buf(sth_res[0], &lut_table);
}

void fb_stitch(int thread_id){
    switch(vps_ctx.sth_test_case){
        case PROCESS_ONE_TIME:
        case PROCESS_ONE_TIME_LEGACY:
            fb_stitch_process_one_time(thread_id);
            break;
        case PROCESS_THREE_TIME:
        case PROCESS_THREE_TIME_NOLOCK:
            fb_stitch_process_three_time(thread_id);
            break;
        case PROCESS_ONE_TIME_SET_CFG_EVERY_FRAME:
            fb_stitch_process_one_time_set_cfg_every_frame(thread_id);
            break;
        default:
            test_vio_warn("invalid stitch test case %d", vps_ctx.sth_test_case);
            break;
    }
}

static void push_back_to_queue(buf_trans_controler **buf_ctl, queue_node_t *stitch_src_node[FRAME_MAX]){
    int pipe_start = vps_ctx.sth_post_process_pipe;
    for (uint32_t i = 0; i < FRAME_MAX; i++){
        int buf_ctl_index = i + pipe_start;
        if (stitch_src_node[i] != NULL){
            buf_ctl_en_lock(buf_ctl[buf_ctl_index]);
            push_queue(buf_ctl[buf_ctl_index], &(stitch_src_node[i]->node), DONE); // Push to done for free real gdc buf
            test_vio_info(
                "STITCH: stitch_src_node %d push back to FREE (FREE_Q %d READY_Q %d DONE_Q %d)",
                i, (buf_ctl[buf_ctl_index])->queued_count[FREE], (buf_ctl[buf_ctl_index])->queued_count[READY],
                (buf_ctl[buf_ctl_index])->queued_count[DONE]);
            buf_ctl_un_lock(buf_ctl[buf_ctl_index]);
        }
    }
}

static int get_stitch_src_node_from_queue(buf_trans_controler** buf_ctl, frameinfo_t* frameinfo, queue_node_t *stitch_src_node[FRAME_MAX]){
    struct timespec tp1, tp2;
    uint32_t frame_all_ready = 0;
	uint32_t frame_state[FRAME_MAX] = { 0, 0, 0, 0 };
    int timeout = 1000;
    int pipe_start = vps_ctx.sth_post_process_pipe;

    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
    (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);

    while ((time_cost(tp1, tp2, MILLISECOND) < timeout)){
        for (uint32_t i = 0; i < FRAME_MAX; i++){
            int buf_ctl_index = i + pipe_start;
            if (stitch_src_node[i] == NULL){
                buf_ctl_en_lock(buf_ctl[buf_ctl_index]);
                stitch_src_node[i] = (queue_node_t *)pop_queue(buf_ctl[buf_ctl_index], READY);
                buf_ctl_un_lock(buf_ctl[buf_ctl_index]);
            }
            if (stitch_src_node[i] != NULL && frame_state[i] == 0){
                frame_state[i] = 1;
                frame_all_ready++;
                test_vio_info(
                    "STITCH: check Total %d Ready SRC chn %d.",
                    frame_all_ready, i);
            }
            usleep(TEST_SLEEP_TIME);
            (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
        }
        if (frame_all_ready == FRAME_MAX && frame_state[0] == 1 && frame_state[1] == 1 &&
            frame_state[2] == 1 && frame_state[3] == 1){
            test_vio_info(
                "STITCH: Total %u Ready SRC chn[0] = %d chn[1] = %d chn[2] = %d chn[3] = %d in %lu ms\n",
                frame_all_ready, frame_state[0], frame_state[1], frame_state[2], frame_state[3],
                time_cost(tp1, tp2, MILLISECOND));
            break;
        }
    }

    // frame missing, push back
    if (frame_all_ready != FRAME_MAX){
        push_back_to_queue(buf_ctl, stitch_src_node);
        test_vio_info("STITCH: missing frame, exit stitch process thread");
        return -1;
    }

    frameinfo->frame_num = PIC_ID_ALL;
    frameinfo->frame_ready = PIC_ID_ALL;
    for (uint32_t i = 0; i < FRAME_MAX; i++){
        frameinfo->frame[i].pic_id = i;
        if(vps_ctx.get_data_pipe_mask & BIT(HB_VIO_PYM_DATA_V3)){
            int trans_layer = vps_ctx.pym_trans_layer[stitch_src_node[i]->pym_buf_v3.pym_img_info.pipeline_id];
            frameinfo->frame[i].buf_index = stitch_src_node[i]->pym_buf_v3.pym_img_info.buf_index;
            frameinfo->frame[i].height = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].height;
            frameinfo->frame[i].width = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].width;
            frameinfo->frame[i].y_stride = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].stride_size;
            frameinfo->frame[i].y_size = stitch_src_node[i]->pym_buf_v3.pym_img_info.size[0];
            frameinfo->frame[i].uv_stride = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].stride_size;
            frameinfo->frame[i].uv_size = stitch_src_node[i]->pym_buf_v3.pym_img_info.size[1];
            frameinfo->frame[i].phy_y_addr = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].paddr[0];
            frameinfo->frame[i].phy_uv_addr = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].paddr[1];
            frameinfo->frame[i].virt_y_addr = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].addr[0];
            frameinfo->frame[i].virt_uv_addr = stitch_src_node[i]->pym_buf_v3.ds_out[trans_layer].addr[1];
            test_vio_info("STITCH: Stitch src node %d pipe %d, frame_id %d", 
            i, stitch_src_node[i]->pym_buf_v3.pym_img_info.pipeline_id, stitch_src_node[i]->pym_buf_v3.pym_img_info.frame_id);

        } else {
            frameinfo->frame[i].buf_index = stitch_src_node[i]->normal_buf.img_info.buf_index;
            frameinfo->frame[i].height = stitch_src_node[i]->normal_buf.img_addr.height;
            frameinfo->frame[i].width = stitch_src_node[i]->normal_buf.img_addr.width;
            frameinfo->frame[i].y_stride = stitch_src_node[i]->normal_buf.img_addr.stride_size;
            frameinfo->frame[i].y_size = stitch_src_node[i]->normal_buf.img_info.size[0];
            frameinfo->frame[i].uv_stride = stitch_src_node[i]->normal_buf.img_addr.stride_size;
            frameinfo->frame[i].uv_size = stitch_src_node[i]->normal_buf.img_info.size[1];
            frameinfo->frame[i].phy_y_addr = stitch_src_node[i]->normal_buf.img_addr.paddr[0];
            frameinfo->frame[i].phy_uv_addr = stitch_src_node[i]->normal_buf.img_addr.paddr[1];
            frameinfo->frame[i].virt_y_addr = stitch_src_node[i]->normal_buf.img_addr.addr[0];
            frameinfo->frame[i].virt_uv_addr = stitch_src_node[i]->normal_buf.img_addr.addr[1];
            test_vio_info("STITCH: Stitch src node %d pipe %d, frame_id %d", 
            i, stitch_src_node[i]->normal_buf.img_info.pipeline_id, stitch_src_node[i]->normal_buf.img_info.frame_id);
        }
    }
    return 0;
}

void* stitch_process_thread(void* arg){
    int ret = 0;
    char filename[64] = { 0 };
    uint32_t roinum = sth_res[0].roi_num;
    roi_cfg_t *roi_cfg = sth_res[0].roi_cfg;
    lut_table_t lut_table = {0};
    frameinfo_t frameinfo = {0};
    frame_t dst_frame = {0};
    frameinfo.frame_num = sth_res[0].src_nums;
    sth_mode_ctrl_t mode_ctrl;
    idu_test_config_t idu_ctx;
    memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
    mode_ctrl.working_mode = vps_ctx.sth_work_mode;
    mode_ctrl.obuf_num = (mode_ctrl.working_mode == STITCH_MODE_EXTERNAL_BUF) ? 0 : 32;
    // struct timespec tp1, tp2;
    int pid = getpid();
    buf_trans_controler** buf_ctl = (buf_trans_controler**)arg;
    int process_index = 1;

    init_lut_buf(sth_res[0], &lut_table);
    ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, &lut_table, NULL);
    if(ret != 0){
        test_vio_err("hb_videostitch_set_cfg fail, ret = %d", ret);
    }

    // (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
    // (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);

    while (1){
        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            memset(&dst_frame, 0, sizeof(frame_t));
            alloc_stitch_dst_buf(DISCONTINUOUS_GRAPH_BUF, sth_res[0].out_w, sth_res[0].out_h, &dst_frame);
        }
        queue_node_t *stitch_src_node[FRAME_MAX] = { NULL, NULL, NULL, NULL };
        ret = get_stitch_src_node_from_queue(buf_ctl, &frameinfo, stitch_src_node);
        if (ret < 0) {
            test_vio_info("cannot get stitch src node, exit stitch process");
            break;
        }
        ret = hb_videostitch_blending_process(frameinfo.frame_num, frameinfo.frame, &dst_frame);
        if (ret < 0) {
            test_vio_err("process error: ret = %d", ret);
            break;
        } else {
            test_vio_info("videostitch process index %d success", process_index);
        }
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr, dst_frame.y_size);
        //hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame.virt_uv_addr, dst_frame.uv_size);
        
        
        if(vio_ctx.need_dump && (process_index % vio_ctx.need_dump == 0)){
            sprintf(filename, "pid%d_thread%d_dst_cnt%d_%d_%d.yuv", pid, 0, process_index, sth_res[0].out_w, sth_res[0].out_h);
            dumpToFile2plane(filename, (char *)(dst_frame.virt_y_addr),
                    (char *)(dst_frame.virt_uv_addr), dst_frame.y_size,
                    dst_frame.uv_size);  
        }

        if(vps_ctx.run_post_process & (1 << POST_PROCESS_IDU)){
            idu_ctx.idu_id = 0;
            idu_ctx.addr_y = dst_frame.virt_y_addr;
            idu_ctx.addr_c = dst_frame.virt_uv_addr;
            idu_ctx.data_size = dst_frame.y_size + dst_frame.uv_size;
            idu_test_process(&idu_ctx);
        }

        if(vps_ctx.sth_work_mode == STITCH_MODE_EXTERNAL_BUF){
            hb_mem_free_buf_with_vaddr((uint64_t)dst_frame.virt_y_addr);
        } else {
            hb_videostitch_releaseframe(&dst_frame);
        }
        push_back_to_queue(buf_ctl, stitch_src_node);
        // (void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
        process_index++;

    }

    free_lut_buf(sth_res[0], &lut_table);
    return 0;
    
}