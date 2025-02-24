#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "hb_vpfhl_interface.h"
#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vps_test.h"
#include "vpfhl_gdc_test.h"

#define MAX_DIFF_SIZE_NUM 4

void vpfhl_gdc_run_same_size(int thread_id)
{
    int ret = 0;
    int gdc_hw_id = vps_ctx.gdc_id[thread_id];
    hbn_vnode_handle_t handle = 0;
    gdc_config_t gdc_user_cfg;
    memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));
    hb_mem_graphic_buf_t input_graph_buf;
    hb_mem_graphic_buf_t output_graph_buf;
    void *outbuf_addr_y;
    void *outbuf_addr_uv;
    char file_name[256] = {0};
    calc_fps_flag_e flag = 0;
    int pid = getpid();
    static int loop_num[MAX_PIPE] = {0};
    int dump_flag = 0;

    handle = g_gdc_handle[gdc_hw_id];
    init_gdc_user_cfg(
        vps_ctx.fb_input_width[thread_id],
        vps_ctx.fb_input_height[thread_id],
        vps_ctx.gdc_output_width[thread_id],
        vps_ctx.gdc_output_height[thread_id],
        vps_ctx.gdc_layout_cfg[thread_id],
        &gdc_user_cfg);

    alloc_graphic_buffer(&input_graph_buf, vps_ctx.fb_input_width[thread_id], vps_ctx.fb_input_height[thread_id], 1, MEM_PIX_FMT_NV12);
    alloc_graphic_buffer(&output_graph_buf, vps_ctx.gdc_output_width[thread_id], vps_ctx.gdc_output_height[thread_id], 1, MEM_PIX_FMT_NV12);

    memset(input_graph_buf.virt_addr[0], 0, input_graph_buf.size[0]);
    memset(input_graph_buf.virt_addr[1], 0, input_graph_buf.size[1]);
    read_yuv420_file(vps_ctx.fb_input_file[thread_id], (char*)input_graph_buf.virt_addr[0],
                        (char*)input_graph_buf.virt_addr[1], input_graph_buf.size[0]);
    outbuf_addr_y = output_graph_buf.virt_addr[0];
    outbuf_addr_uv = output_graph_buf.virt_addr[1];
    (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[0], input_graph_buf.size[0]);
    (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[1], input_graph_buf.size[1]);

    for (uint32_t i = 0; i < vio_ctx.get_data_loops; i++)
    {
        dump_flag = 0;
        ret = gdcProcessImage(handle, input_graph_buf.virt_addr[0], input_graph_buf.virt_addr[1], outbuf_addr_y, outbuf_addr_uv, &gdc_user_cfg);
        if (ret != 0)
        {
            test_vio_err("thread %d gdcProcessImage index %d failed, ret=%d", thread_id, i, ret);
        }
        else
        {
            test_vio_info("thread %d gdcProcessImage index %d success", thread_id, i);
            flag = get_frame_flag(i);
            calc_fps(thread_id, flag, 0);
            hb_mem_invalidate_buf_with_vaddr((uint64_t)outbuf_addr_y, output_graph_buf.size[0]);
            hb_mem_invalidate_buf_with_vaddr((uint64_t)outbuf_addr_uv, output_graph_buf.size[1]);

            dump_flag = get_fb_dump_flag(thread_id, i, 
                                        gdc_user_cfg.output_width, 
                                        gdc_user_cfg.output_height, 
                                        gdc_user_cfg.output_stride, 
                                        outbuf_addr_y, outbuf_addr_uv);
            
            if (dump_flag > 0){
                snprintf(file_name, sizeof(file_name), "./pid%05d_gdc_thread%d_loop%d_index%u_%d_%d.yuv",
                         pid, thread_id, loop_num[thread_id], i, vps_ctx.gdc_output_width[thread_id], vps_ctx.gdc_output_height[thread_id]);
                dumpToFile2plane(file_name, (char *)outbuf_addr_y, (char *)outbuf_addr_uv,
                                 output_graph_buf.size[0], output_graph_buf.size[1]);
            }
            
        }
    }
    loop_num[thread_id]++;
    hb_mem_free_buf(input_graph_buf.fd[0]);
    hb_mem_free_buf(output_graph_buf.fd[0]);
}



void vpfhl_gdc_run_diff_size(int thread_id)
{
    int ret = 0;
    int gdc_hw_id = vps_ctx.gdc_id[thread_id];
    hbn_vnode_handle_t handle = 0;
    gdc_config_t gdc_user_cfg;
    memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));
    hb_mem_graphic_buf_t input_graph_buf;
    hb_mem_graphic_buf_t output_graph_buf;
    void *outbuf_addr_y;
    void *outbuf_addr_uv;
    char file_name[256] = {0};
    calc_fps_flag_e flag = 0;
    int pid = getpid();
    static int loop_num[MAX_PIPE] = {0};
    int dump_flag = 0;

    handle = g_gdc_handle[gdc_hw_id];
    for (int j = 0; j < MAX_DIFF_SIZE_NUM; j++) {
        int image_source_id = thread_id*4+j;
        init_gdc_user_cfg(
            vps_ctx.fb_input_width[image_source_id],
            vps_ctx.fb_input_height[image_source_id],
            vps_ctx.gdc_output_width[image_source_id],
            vps_ctx.gdc_output_height[image_source_id],
            vps_ctx.gdc_layout_cfg[image_source_id],
            &gdc_user_cfg);
        
        alloc_graphic_buffer(&input_graph_buf, vps_ctx.fb_input_width[image_source_id], vps_ctx.fb_input_height[image_source_id], 1, MEM_PIX_FMT_NV12);
        alloc_graphic_buffer(&output_graph_buf, vps_ctx.gdc_output_width[image_source_id], vps_ctx.gdc_output_height[image_source_id], 1, MEM_PIX_FMT_NV12);

        memset(input_graph_buf.virt_addr[0], 0, input_graph_buf.size[0]);
        memset(input_graph_buf.virt_addr[1], 0, input_graph_buf.size[1]);
        read_yuv420_file(vps_ctx.fb_input_file[image_source_id], (char*)input_graph_buf.virt_addr[0],
                            (char*)input_graph_buf.virt_addr[1], input_graph_buf.size[0]);
        outbuf_addr_y = output_graph_buf.virt_addr[0];
        outbuf_addr_uv = output_graph_buf.virt_addr[1];
        (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[0], input_graph_buf.size[0]);
        (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[1], input_graph_buf.size[1]);

        for (uint32_t i = 0; i < vio_ctx.get_data_loops; i++) {
            dump_flag = 0;
            ret = gdcProcessImage(handle, input_graph_buf.virt_addr[0], input_graph_buf.virt_addr[1], outbuf_addr_y, outbuf_addr_uv, &gdc_user_cfg);
            if (ret != 0)
            {
                test_vio_err("thread %d gdcProcessImage index %d failed, ret=%d", thread_id, i, ret);
            }
            else
            {
                test_vio_info("thread %d gdcProcessImage index %d success", thread_id, i);
                flag = get_frame_flag(i);
                calc_fps(thread_id, flag, 0);
                hb_mem_invalidate_buf_with_vaddr((uint64_t)outbuf_addr_y, output_graph_buf.size[0]);
                hb_mem_invalidate_buf_with_vaddr((uint64_t)outbuf_addr_uv, output_graph_buf.size[1]);

                dump_flag = get_fb_dump_flag(thread_id, i, 
                                        gdc_user_cfg.output_width, 
                                        gdc_user_cfg.output_height, 
                                        gdc_user_cfg.output_stride, 
                                        outbuf_addr_y, outbuf_addr_uv);
                
                if (dump_flag > 0){
                    snprintf(file_name, sizeof(file_name), "./pid%05d_gdc_thread%d_input%d_loop%d_index%u_%d_%d.yuv",
                            pid, thread_id, loop_num[thread_id], j, i, vps_ctx.gdc_output_width[image_source_id], vps_ctx.gdc_output_height[image_source_id]);
                    dumpToFile2plane(file_name, (char *)outbuf_addr_y, (char *)outbuf_addr_uv,
                                    output_graph_buf.size[0], output_graph_buf.size[1]);
                }
            }
        }

        hb_mem_free_buf(input_graph_buf.fd[0]);
        hb_mem_free_buf(output_graph_buf.fd[0]);
    }

    loop_num[thread_id]++;
}

/// @brief The gdc decouples the vio execution main entry
/// @param thread_id 
void vpfhl_gdc_run(int thread_id){
    if(vps_ctx.gdc_vpfhl_test_mode == VPFHL_GDC_SAME_SIZE){
        vpfhl_gdc_run_same_size(thread_id);
    }
    else if(vps_ctx.gdc_vpfhl_test_mode == VPFHL_GDC_DIFF_SIZE){
        vpfhl_gdc_run_diff_size(thread_id);
    }
    else{
        test_vio_warn("not support gdc_vpfhl_test mode %d", vps_ctx.gdc_vpfhl_test_mode);
    }
}