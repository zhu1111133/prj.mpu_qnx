#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "hb_vpfhl_interface.h"
#include "hb_mem_mgr.h"
#include "vio_log.h"
#include "vps_test.h"
#include "vpfhl_pym_test.h"

#define MAX_DIFF_SIZE_NUM 4

static int image_compare_pym_vpfhl(int pipe_id, 
                                    int index, 
                                    pymAttr pym_attr, 
                                    void* yaddr[MAX_DS_LAYER_NUM], 
                                    void* uvaddr[MAX_DS_LAYER_NUM]){
    hb_mem_graphic_buf_t graph_buf;
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                        HB_MEM_USAGE_CPU_READ_OFTEN |
                        HB_MEM_USAGE_CPU_WRITE_OFTEN |
                        HB_MEM_USAGE_CACHED;
    static char* base_y_addr[MAX_PIPE][MAX_DS_LAYER_NUM];
    static char* base_uv_addr[MAX_PIPE][MAX_DS_LAYER_NUM];
    int y_size[MAX_DS_LAYER_NUM] = {0};
    int uv_size[MAX_DS_LAYER_NUM] = {0};
    int ret = 0;
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        y_size[i] = pym_attr.chnCtrl.dsRoiInfo[i].wstrideY * pym_attr.chnCtrl.dsRoiInfo[i].outHeight;
        uv_size[i] = y_size[i] / 2;
    }
    if (index == 0){
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if(pym_attr.chnCtrl.dsRoiEn & BIT(i)){
                memset(&graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
                hb_mem_alloc_graph_buf(pym_attr.chnCtrl.dsRoiInfo[i].outWidth, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].outHeight,
                                        MEM_PIX_FMT_NV12, alloc_flags, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].wstrideY, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].outHeight,
                                        &graph_buf);
                memset(graph_buf.virt_addr[0], 0, graph_buf.size[0]);
                memset(graph_buf.virt_addr[1], 0, graph_buf.size[1]);
                base_y_addr[pipe_id][i] = (char*)graph_buf.virt_addr[0];
                base_uv_addr[pipe_id][i] = (char*)graph_buf.virt_addr[1];
                memcpy(base_y_addr[pipe_id][i], yaddr[i], y_size[i]);
                memcpy(base_uv_addr[pipe_id][i], uvaddr[i], uv_size[i]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][i], 
                    y_size[i]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][i], 
                    uv_size[i]);
            }
        }
        return 1;
    } else {
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if(pym_attr.chnCtrl.dsRoiEn & BIT(i)){
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][i], 
                    y_size[i]);
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][i], 
                    uv_size[i]);

                if (pym_attr.chnCtrl.dsRoiInfo[i].outWidth != pym_attr.chnCtrl.dsRoiInfo[i].wstrideY){
                    ret = 0;
                    for(int j = 0; j < pym_attr.chnCtrl.dsRoiInfo[i].outHeight; j++){
                        ret = memcmp(base_y_addr[pipe_id][i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    yaddr[i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    pym_attr.chnCtrl.dsRoiInfo[i].outWidth);
                        if(ret != 0) {
                            test_vio_warn("thread %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    for(int j = 0; j < pym_attr.chnCtrl.dsRoiInfo[i].outHeight / 2; j++){
                        ret = memcmp(base_uv_addr[pipe_id][i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    uvaddr[i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    pym_attr.chnCtrl.dsRoiInfo[i].outWidth);
                        if(ret != 0) {
                            test_vio_warn("thread %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    
                } else {
                    ret = memcmp(base_y_addr[pipe_id][i], yaddr[i], y_size[i]);
                    if(ret != 0) {
                        test_vio_warn("thread %d index %d image is different from first frame!", 
                                        pipe_id, index);
                        return -1;
                    }
                    ret = memcmp(base_uv_addr[pipe_id][i], uvaddr[i], uv_size[i]);
                    if(ret != 0) {
                        test_vio_warn("thread %d index %d image is different from first frame!", 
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

static int image_compare_pym_vpfhl_diff_size(int pipe_id, int index, 
                                    pymAttr pym_attr, 
                                    void* yaddr[MAX_DS_LAYER_NUM], 
                                    void* uvaddr[MAX_DS_LAYER_NUM]){
    hb_mem_graphic_buf_t graph_buf;
    int64_t alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD |
                        HB_MEM_USAGE_CPU_READ_OFTEN |
                        HB_MEM_USAGE_CPU_WRITE_OFTEN |
                        HB_MEM_USAGE_CACHED;
    static char* base_y_addr[MAX_PIPE][MAX_DIFF_SIZE_NUM][MAX_DS_LAYER_NUM];
    static char* base_uv_addr[MAX_PIPE][MAX_DIFF_SIZE_NUM][MAX_DS_LAYER_NUM];
    int y_size[MAX_DS_LAYER_NUM] = {0};
    int uv_size[MAX_DS_LAYER_NUM] = {0};
    int ret = 0;
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        y_size[i] = pym_attr.chnCtrl.dsRoiInfo[i].wstrideY * 
                        pym_attr.chnCtrl.dsRoiInfo[i].outHeight;
        uv_size[i] = y_size[i] / 2;
    }
    if (index < MAX_DIFF_SIZE_NUM){
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if(pym_attr.chnCtrl.dsRoiEn & BIT(i)){
                memset(&graph_buf, 0, sizeof(hb_mem_graphic_buf_t));
                hb_mem_alloc_graph_buf(pym_attr.chnCtrl.dsRoiInfo[i].outWidth, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].outHeight,
                                        MEM_PIX_FMT_NV12, alloc_flags, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].wstrideY, 
                                        pym_attr.chnCtrl.dsRoiInfo[i].outHeight,
                                        &graph_buf);
                memset(graph_buf.virt_addr[0], 0, graph_buf.size[0]);
                memset(graph_buf.virt_addr[1], 0, graph_buf.size[1]);
                base_y_addr[pipe_id][index][i] = (char*)graph_buf.virt_addr[0];
                base_uv_addr[pipe_id][index][i] = (char*)graph_buf.virt_addr[1];
                memcpy(base_y_addr[pipe_id][index][i], 
                        yaddr[i], y_size[i]);
                memcpy(base_uv_addr[pipe_id][index][i], 
                        uvaddr[i], uv_size[i]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][index][i], y_size[i]);
                hb_mem_flush_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][index][i], uv_size[i]);
            }
        }
        return 1;
    } else {
        for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
            if (pym_attr.chnCtrl.dsRoiEn & BIT(i)){
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_y_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i], 
                    y_size[i]);
                hb_mem_invalidate_buf_with_vaddr(
                    (uint64_t)base_uv_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i], 
                    uv_size[i]);
                
                if (pym_attr.chnCtrl.dsRoiInfo[i].outWidth != pym_attr.chnCtrl.dsRoiInfo[i].wstrideY){
                    ret = 0;
                    for(int j = 0; j < pym_attr.chnCtrl.dsRoiInfo[i].outHeight; j++){
                        ret = memcmp(base_y_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    yaddr[i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    pym_attr.chnCtrl.dsRoiInfo[i].outWidth);
                        if(ret != 0) {
                            test_vio_warn("thread %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    for(int j = 0; j < pym_attr.chnCtrl.dsRoiInfo[i].outHeight / 2; j++){
                        ret = memcmp(base_uv_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    uvaddr[i] + (j * pym_attr.chnCtrl.dsRoiInfo[i].wstrideY),
                                    pym_attr.chnCtrl.dsRoiInfo[i].outWidth);
                        if(ret != 0) {
                            test_vio_warn("thread %d index %d image is different from first frame!", 
                                            pipe_id, index);
                            return -1;
                        }
                    }
                    
                } else {
                    ret = memcmp(base_y_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i], 
                                    yaddr[i], y_size[i]);
                    if(ret != 0) {
                        test_vio_warn("thread %d index %d image is different from first frame!", 
                                        pipe_id, index);
                        return -1;
                    }
                    ret = memcmp(base_uv_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i], 
                                    uvaddr[i], uv_size[i]);
                    if(ret != 0) {
                        test_vio_warn("thread %d index %d image is different from first frame!", 
                                        pipe_id, index);
                        return -1;
                    }
                }
                if (index == vio_ctx.get_data_loops - 1){
                    hb_mem_free_buf_with_vaddr(
                        (uint64_t)base_y_addr[pipe_id][index % MAX_DIFF_SIZE_NUM][i]);
                }
            }
        }

    }
    return 0;

}

static void set_default_pym_attr(int input_width, int input_height, int ds_roi_en, pymAttr* attr){
    int layer_width = input_width;
    int layer_height = input_height;
    int layer_stride = align_16(input_width);
    int size_too_small_flag = 0;

    attr->chnCtrl.srcInWidth = input_width;
    attr->chnCtrl.srcInHeight = input_height;
    attr->chnCtrl.srcInStrideY = align_16(input_width);
    attr->chnCtrl.srcInStrideUv = align_16(input_width);
    attr->chnCtrl.blMaxLayerEn = MAX_BL_LAYER_NUM;
    attr->chnCtrl.dsRoiEn = ds_roi_en;
    attr->chnCtrl.dsRoiSel[0] = DS_ROI_SEL_SRC;
    attr->chnCtrl.dsRoiLayer[0] = 0;
    
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        if (i >= 1){
            attr->chnCtrl.dsRoiSel[i] = DS_ROI_SEL_BL;
            attr->chnCtrl.dsRoiLayer[i] = i - 1;
        }

        if((layer_width < 32) || (layer_height < 32) || (size_too_small_flag == 1)){
            attr->chnCtrl.dsRoiSel[i] = DS_ROI_SEL_SRC;
            attr->chnCtrl.dsRoiLayer[i] = 0;
            layer_width = input_width;
            layer_height = input_height;
            layer_stride = align_16(input_width);
            size_too_small_flag = 1;
        }
        attr->chnCtrl.dsRoiInfo[i].startTop = 0;
        attr->chnCtrl.dsRoiInfo[i].startLeft = 0;
        attr->chnCtrl.dsRoiInfo[i].regionWidth = layer_width;
        attr->chnCtrl.dsRoiInfo[i].regionHeight = layer_height;
        attr->chnCtrl.dsRoiInfo[i].wstrideUv = layer_stride;
        attr->chnCtrl.dsRoiInfo[i].wstrideY = layer_stride;
        attr->chnCtrl.dsRoiInfo[i].outWidth = layer_width;
        attr->chnCtrl.dsRoiInfo[i].outHeight = layer_height;
        layer_width = align_down_2(layer_width / 2);
        layer_height = align_down_2(layer_height / 2);
        layer_stride = align_16(layer_width);
        
    }
    
}

static void set_pym_roi(pymAttr* attr, int layer_num, int dsRoiLayer, 
                        int dsRoiSel, int startTop, int startLeft, 
                        int regionWidth, int regionHeight, int wstride,
                        int outWidth, int outHeight){

    attr->chnCtrl.dsRoiLayer[layer_num] = (uint8_t)dsRoiLayer;
    attr->chnCtrl.dsRoiSel[layer_num] = (uint8_t)dsRoiSel;
    attr->chnCtrl.dsRoiInfo[layer_num].startTop = startTop;
    attr->chnCtrl.dsRoiInfo[layer_num].startLeft = startLeft;
    attr->chnCtrl.dsRoiInfo[layer_num].regionWidth = regionWidth;
    attr->chnCtrl.dsRoiInfo[layer_num].regionHeight = regionHeight;
    attr->chnCtrl.dsRoiInfo[layer_num].wstrideY = wstride;
    attr->chnCtrl.dsRoiInfo[layer_num].wstrideUv = wstride;
    attr->chnCtrl.dsRoiInfo[layer_num].outWidth = outWidth;
    attr->chnCtrl.dsRoiInfo[layer_num].outHeight = outHeight;

}

static void set_pym_roi_with_param(pymAttr* attr){
    int length = 0;
    int roi_info[60] = {0};
    memcpy(roi_info, vps_ctx.pym_roi_info, 60 * sizeof(int));
    for(int i = 0; i < 60; i++){
        if (roi_info[i] == -1){
            length = i;
            break;
        }
        if((i == 59) && (roi_info[i] != -1)){
            length = 60;
        }
    }
    
    if(length > 0){
        if(length % 10 != 0){
            test_vio_warn("pym roi info incomplete, length=%d", length);
            return;
        }

        for(int i = 0; i < length / 10; i++){
            int index = i * 10;
            set_pym_roi(attr, roi_info[index], roi_info[index+1], roi_info[index+2], 
                        roi_info[index+3], roi_info[index+4], roi_info[index+5], roi_info[index+6], 
                        roi_info[index+7], roi_info[index+8], roi_info[index+9]);
        }
    }

}

static void print_pym_attr_info(pymAttr attr){
    test_vio_info("print_pym_attr_info srcInWidth=%d", attr.chnCtrl.srcInWidth);
    test_vio_info("print_pym_attr_info srcInHeight=%d", attr.chnCtrl.srcInHeight);
    test_vio_info("print_pym_attr_info srcInStrideY=%d", attr.chnCtrl.srcInStrideY);
    test_vio_info("print_pym_attr_info srcInStrideUv=%d", attr.chnCtrl.srcInStrideUv);
    test_vio_info("print_pym_attr_info dsRoiEn=%d", attr.chnCtrl.dsRoiEn);
    test_vio_info("print_pym_attr_info blMaxLayerEn=%d", attr.chnCtrl.blMaxLayerEn);
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        test_vio_info("print_pym_attr_info dsRoiSel[%d]=%d", i, attr.chnCtrl.dsRoiSel[i]);
        test_vio_info("print_pym_attr_info dsRoiLayer[%d]=%d", i, attr.chnCtrl.dsRoiLayer[i]);
        test_vio_info("print_pym_attr_info startTop[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].startTop);
        test_vio_info("print_pym_attr_info startLeft[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].startLeft);
        test_vio_info("print_pym_attr_info regionWidth[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].regionWidth);
        test_vio_info("print_pym_attr_info regionHeight[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].regionHeight);
        test_vio_info("print_pym_attr_info wstrideUv[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].wstrideUv);
        test_vio_info("print_pym_attr_info wstrideY[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].wstrideY);
        test_vio_info("print_pym_attr_info outWidth[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].outWidth);
        test_vio_info("print_pym_attr_info outHeight[%d]=%d", i, attr.chnCtrl.dsRoiInfo[i].outHeight);
    }

}

static void vpfhl_pym_run_same_size(int thread_id){
    int ret = 0;
    int pym_hw_id = vps_ctx.pym_hw_id[thread_id];
    hbn_vnode_handle_t handle = 0;
    pymAttr pym_attr;
    memset(&pym_attr, 0, sizeof(pymAttr));
    hb_mem_graphic_buf_t input_graph_buf;
    hb_mem_graphic_buf_t output_graph_buf[MAX_DS_LAYER_NUM];
    void* outbuf_addr_y[MAX_DS_LAYER_NUM];
    void* outbuf_addr_uv[MAX_DS_LAYER_NUM];
    char file_name[256] = { 0 };
    calc_fps_flag_e flag = 0;
    int pid = getpid();
    int compare_result = 0;
    static int loop_num[MAX_PIPE] = {0};

    if (vps_ctx.pym_vpfhl_test_mode >= VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD){
        handle = pymInit(pym_hw_id);
        if(handle < 0){
            test_vio_err("pymInit(%d) failed, ret=%ld", pym_hw_id, handle);
            return;
        }
    } else {
        handle = g_pym_handle[pym_hw_id];
    }

    set_default_pym_attr(vps_ctx.fb_input_width[thread_id], vps_ctx.fb_input_height[thread_id], vps_ctx.pym_ds_roi_en, &pym_attr);
    set_pym_roi_with_param(&pym_attr);
    print_pym_attr_info(pym_attr);
    alloc_graphic_buffer(&input_graph_buf, vps_ctx.fb_input_width[thread_id], 
                            vps_ctx.fb_input_height[thread_id], 1, MEM_PIX_FMT_NV12);
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        alloc_graphic_buffer(&output_graph_buf[i], pym_attr.chnCtrl.dsRoiInfo[i].outWidth, 
                            pym_attr.chnCtrl.dsRoiInfo[i].outHeight, 1, MEM_PIX_FMT_NV12);
        outbuf_addr_y[i] = output_graph_buf[i].virt_addr[0];
        outbuf_addr_uv[i] = output_graph_buf[i].virt_addr[1];
    }
    memset(input_graph_buf.virt_addr[0], 0, input_graph_buf.size[0]);
    memset(input_graph_buf.virt_addr[1], 0, input_graph_buf.size[1]);
    read_yuv420_file(vps_ctx.fb_input_file[thread_id], (char*)input_graph_buf.virt_addr[0], 
                    (char*)input_graph_buf.virt_addr[1], input_graph_buf.size[0]);
    (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[0], input_graph_buf.size[0]);
    (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf.virt_addr[1], input_graph_buf.size[1]);
    
    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        compare_result = 0;
        for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
            memset(output_graph_buf[j].virt_addr[0], 0, output_graph_buf[j].size[0]);
            memset(output_graph_buf[j].virt_addr[1], 0, output_graph_buf[j].size[1]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)output_graph_buf[j].virt_addr[0], output_graph_buf[j].size[0]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)output_graph_buf[j].virt_addr[1], output_graph_buf[j].size[1]);
        }

        ret = pymProcessImage(handle, input_graph_buf.virt_addr[0], input_graph_buf.virt_addr[1], &pym_attr, 
                                outbuf_addr_y, outbuf_addr_uv);
        if(ret != 0){
            test_vio_err("thread %d pymProcessImage index %d failed, ret=%d", thread_id, i, ret);
            break;
        } else {
            test_vio_info("thread %d pymProcessImage index %d success", thread_id, i);
            flag = get_frame_flag(i);
            calc_fps(thread_id, flag, 0);

            for (int k = 0; k < MAX_DS_LAYER_NUM; k++){
                if(pym_attr.chnCtrl.dsRoiEn & BIT(k)){
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)output_graph_buf[k].virt_addr[0], output_graph_buf[k].size[0]);
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)output_graph_buf[k].virt_addr[1], output_graph_buf[k].size[1]);
                }
            }

            if (vps_ctx.img_compare > 0){
                compare_result = image_compare_pym_vpfhl(thread_id, i, pym_attr, outbuf_addr_y, outbuf_addr_uv);
            }
            if ((compare_result != 0) || 
                    ((vps_ctx.img_compare == 0) && (vio_ctx.need_dump) && (i % vio_ctx.need_dump == 0))) {
                for (int k = 0; k < MAX_DS_LAYER_NUM; k++){
                    if(pym_attr.chnCtrl.dsRoiEn & BIT(k)){
                        snprintf(file_name, sizeof(file_name),
                                "./pid%05d_pym_thread%d_loop%d_index%d_ds%d_%d_%d.yuv", 
                                pid, thread_id, loop_num[thread_id], i, k, pym_attr.chnCtrl.dsRoiInfo[k].outWidth, 
                                pym_attr.chnCtrl.dsRoiInfo[k].outHeight);
                        PymDumpToFile2plane(file_name, outbuf_addr_y[k], outbuf_addr_uv[k], 
                                            output_graph_buf[k].size[0], output_graph_buf[k].size[1],
                                            pym_attr.chnCtrl.dsRoiInfo[k].outWidth,
                                            pym_attr.chnCtrl.dsRoiInfo[k].outHeight,
                                            pym_attr.chnCtrl.dsRoiInfo[k].wstrideY);
                    }
                }

            }
        }
    }

    loop_num[thread_id]++;
    hb_mem_free_buf(input_graph_buf.fd[0]);
    for(int i = 0; i < MAX_DS_LAYER_NUM; i++){
        hb_mem_free_buf(output_graph_buf[i].fd[0]);
    }

    if (vps_ctx.pym_vpfhl_test_mode >= VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD){
        pymDeinit(handle);
    }

}

static void vpfhl_pym_run_diff_size(int thread_id){
    int ret = 0;
    int pym_hw_id = vps_ctx.pym_hw_id[thread_id];
    hbn_vnode_handle_t handle = 0;
    pymAttr pym_attr[MAX_DIFF_SIZE_NUM];
    memset(&pym_attr, 0, MAX_DIFF_SIZE_NUM * sizeof(pymAttr));
    hb_mem_graphic_buf_t input_graph_buf[MAX_DIFF_SIZE_NUM];
    hb_mem_graphic_buf_t output_graph_buf[MAX_DIFF_SIZE_NUM][MAX_DS_LAYER_NUM];
    void* outbuf_addr_y[MAX_DIFF_SIZE_NUM][MAX_DS_LAYER_NUM];
    void* outbuf_addr_uv[MAX_DIFF_SIZE_NUM][MAX_DS_LAYER_NUM];
    char file_name[256] = { 0 };
    calc_fps_flag_e flag = 0;
    int pid = getpid();
    int compare_result = 0;
    static int loop_num[MAX_PIPE] = {0};

    if (vps_ctx.pym_vpfhl_test_mode >= VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD){
        handle = pymInit(pym_hw_id);
        if(handle < 0){
            test_vio_err("pymInit(%d) failed, ret=%ld", pym_hw_id, handle);
            return;
        }
    } else {
        handle = g_pym_handle[pym_hw_id];
    }

    for(int i = 0; i < MAX_DIFF_SIZE_NUM; i++){
        set_default_pym_attr(vps_ctx.fb_input_width[i], vps_ctx.fb_input_height[i], vps_ctx.pym_ds_roi_en, &pym_attr[i]);
        alloc_graphic_buffer(&input_graph_buf[i], vps_ctx.fb_input_width[i], 
                            vps_ctx.fb_input_height[i], 1, MEM_PIX_FMT_NV12);
        for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
            alloc_graphic_buffer(&output_graph_buf[i][j], pym_attr[i].chnCtrl.dsRoiInfo[j].outWidth, 
                                pym_attr[i].chnCtrl.dsRoiInfo[j].outHeight, 1, MEM_PIX_FMT_NV12);
            outbuf_addr_y[i][j] = output_graph_buf[i][j].virt_addr[0];
            outbuf_addr_uv[i][j] = output_graph_buf[i][j].virt_addr[1];
        }
        memset(input_graph_buf[i].virt_addr[0], 0, input_graph_buf[i].size[0]);
        memset(input_graph_buf[i].virt_addr[1], 0, input_graph_buf[i].size[1]);
        read_yuv420_file(vps_ctx.fb_input_file[i], (char*)input_graph_buf[i].virt_addr[0], 
                        (char*)input_graph_buf[i].virt_addr[1], input_graph_buf[i].size[0]);
        test_vio_info("vpfhl_pym_run_diff_size read yuv420 index %d, file %s, size %ld", i, vps_ctx.fb_input_file[i], input_graph_buf[i].size[0]);
        (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i].virt_addr[0], input_graph_buf[i].size[0]);
        (void)hb_mem_flush_buf_with_vaddr((uint64_t)input_graph_buf[i].virt_addr[1], input_graph_buf[i].size[1]);
    }

    int size_index = 0;

    for(uint32_t i = 0; i < vio_ctx.get_data_loops; i++){
        compare_result = 0;
        for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
            memset(output_graph_buf[size_index][j].virt_addr[0], 0, output_graph_buf[size_index][j].size[0]);
            memset(output_graph_buf[size_index][j].virt_addr[1], 0, output_graph_buf[size_index][j].size[1]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)output_graph_buf[size_index][j].virt_addr[0], output_graph_buf[size_index][j].size[0]);
            (void)hb_mem_flush_buf_with_vaddr((uint64_t)output_graph_buf[size_index][j].virt_addr[1], output_graph_buf[size_index][j].size[1]);
        }

        ret = pymProcessImage(handle, input_graph_buf[size_index].virt_addr[0], input_graph_buf[size_index].virt_addr[1], &pym_attr[size_index], 
                                outbuf_addr_y[size_index], outbuf_addr_uv[size_index]);
        if(ret != 0){
            test_vio_err("thread %d pymProcessImage index %d failed, ret=%d", thread_id, i, ret);
            break;
        } else {
            test_vio_info("thread %d pymProcessImage index %d success", thread_id, i);
            flag = get_frame_flag(i);
            calc_fps(thread_id, flag, 0);

            for (int k = 0; k < MAX_DS_LAYER_NUM; k++){
                if(pym_attr[size_index].chnCtrl.dsRoiEn & BIT(k)){
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)output_graph_buf[size_index][k].virt_addr[0], output_graph_buf[size_index][k].size[0]);
                    hb_mem_invalidate_buf_with_vaddr((uint64_t)output_graph_buf[size_index][k].virt_addr[1], output_graph_buf[size_index][k].size[1]);
                }
            }

            if (vps_ctx.img_compare > 0){
                compare_result = image_compare_pym_vpfhl_diff_size(thread_id, i, 
                                    pym_attr[size_index], outbuf_addr_y[size_index], outbuf_addr_uv[size_index]);
            }
            if ((compare_result > 0) || 
                    ((vps_ctx.img_compare == 0) && (vio_ctx.need_dump) && (i % vio_ctx.need_dump == 0))) {
                for (int k = 0; k < MAX_DS_LAYER_NUM; k++){
                    if(pym_attr[size_index].chnCtrl.dsRoiEn & BIT(k)){
                        snprintf(file_name, sizeof(file_name),
                                "./pid%05d_pym_thread%d_loop%d_index%d_ds%d_%d_%d.yuv", 
                                pid, thread_id, loop_num[thread_id], i, k, pym_attr[size_index].chnCtrl.dsRoiInfo[k].outWidth, 
                                pym_attr[size_index].chnCtrl.dsRoiInfo[k].outHeight);
                        PymDumpToFile2plane(file_name, outbuf_addr_y[size_index][k], outbuf_addr_uv[size_index][k], 
                                            output_graph_buf[size_index][k].size[0], output_graph_buf[size_index][k].size[1],
                                            pym_attr[size_index].chnCtrl.dsRoiInfo[k].outWidth,
                                            pym_attr[size_index].chnCtrl.dsRoiInfo[k].outHeight,
                                            pym_attr[size_index].chnCtrl.dsRoiInfo[k].wstrideY);
                    }
                }

            }
        }

        size_index++;
        if (size_index >= MAX_DIFF_SIZE_NUM){
            size_index = 0;
        }

    }

    loop_num[thread_id]++;
    for(int i = 0; i < MAX_DIFF_SIZE_NUM; i++){
        hb_mem_free_buf(input_graph_buf[i].fd[0]);
        for(int j = 0; j < MAX_DS_LAYER_NUM; j++){
            hb_mem_free_buf(output_graph_buf[i][j].fd[0]);
        }
    }

    if (vps_ctx.pym_vpfhl_test_mode >= VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD){
        pymDeinit(handle);
    }
    
}

void vpfhl_pym_run(int thread_id){
    if((vps_ctx.pym_vpfhl_test_mode == VPFHL_PYM_SAME_SIZE) || 
        (vps_ctx.pym_vpfhl_test_mode == VPFHL_PYM_SAME_SIZE_INIT_IN_CHILD_THREAD)){
        vpfhl_pym_run_same_size(thread_id);
    } else if((vps_ctx.pym_vpfhl_test_mode == VPFHL_PYM_DIFF_SIZE) || 
        (vps_ctx.pym_vpfhl_test_mode == VPFHL_PYM_DIFF_SIZE_INIT_IN_CHILD_THREAD)){
        vpfhl_pym_run_diff_size(thread_id);
    } else {
        test_vio_warn("not support pym_vpfhl_test mode %d", vps_ctx.pym_vpfhl_test_mode);
    }
    
}

