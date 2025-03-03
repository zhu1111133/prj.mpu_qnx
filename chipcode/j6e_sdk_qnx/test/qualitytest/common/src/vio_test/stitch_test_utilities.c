#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>
#include <sys/stat.h>
#include <pthread.h>

#include "hb_mem_mgr.h"
#include "hb_videostitch_interface.h"
#include "vio_log.h"
#include "vio_test_utilities.h"
#include "stitch_test_utilities.h"
#include "cJSON.h"

pthread_mutex_t g_sth_mutex;
static inline void get_cfg_string(char *dst, char *src)
{
    if (src == NULL)
        return;
    strcpy(dst, src);
}

int stitch_cfg_parser(const char *cfg_file, stitch_resource_t *res_cfg)
{
    int fread_ret;
    struct stat statbuf;
    char *filebuf = NULL;
    FILE *p_file = NULL;

    cJSON *root = NULL;
    cJSON *node = NULL;
    cJSON *base_cfg = NULL;
    cJSON *roi_region = NULL;
    cJSON *p_node_roi = NULL;
    test_vio_info("=========stitch_cfg_parser start.====================\n");
    if (cfg_file == NULL || res_cfg == NULL) {
        test_vio_err("stitch_cfg_parser -> null param set\n");
        return -1;
    }

    p_file = fopen(cfg_file, "r");

    if (p_file == NULL) {
        test_vio_err("stitch_cfg_parser open %s fail!!", cfg_file);
        return -1;
    }

    stat(cfg_file, &statbuf);
    test_vio_info("cfg_file = %s , statbuf.st_size = %ld", cfg_file, statbuf.st_size);

    if (0 == statbuf.st_size) {
        test_vio_err("cfg_file size is zero !!\n");
        fclose(p_file);
        return -1;
    }

    filebuf = (char *)malloc(statbuf.st_size);
    if (NULL == filebuf) {
        test_vio_err("vio malloc buff fail !!");
        fclose(p_file);
        return -1;
    }
    memset(filebuf, 0, statbuf.st_size);

    fread_ret = fread(filebuf, statbuf.st_size, 1, p_file);
    test_vio_info("filebuf read size : %d", fread_ret);

    root = cJSON_Parse((const char *)filebuf);
    if (NULL == root) {
        test_vio_err("Parse stitch_cfg_parser json failed!");
        fclose(p_file);
        free(filebuf);
        return -1;
    }

    base_cfg = cJSON_GetObjectItem((cJSON *)root, "base");
    if (NULL == base_cfg) {
        test_vio_err("parse base cfg fail\n");
        fclose(p_file);
        free(filebuf);
        cJSON_Delete(root);
        return -1;
    } else {
        res_cfg->src_nums = GET_JSON_VALUE(base_cfg, src_nums);
        res_cfg->src_w[0] = GET_JSON_VALUE(base_cfg, src0_w);
        res_cfg->src_h[0] = GET_JSON_VALUE(base_cfg, src0_h);

        res_cfg->src_w[1] = GET_JSON_VALUE(base_cfg, src1_w);
        res_cfg->src_h[1] = GET_JSON_VALUE(base_cfg, src1_h);

        res_cfg->src_w[2] = GET_JSON_VALUE(base_cfg, src2_w);
        res_cfg->src_h[2] = GET_JSON_VALUE(base_cfg, src2_h);

        res_cfg->src_w[3] = GET_JSON_VALUE(base_cfg, src3_w);
        res_cfg->src_h[3] = GET_JSON_VALUE(base_cfg, src3_h);

        res_cfg->out_w = GET_JSON_VALUE(base_cfg, dst_w);
        res_cfg->out_h = GET_JSON_VALUE(base_cfg, dst_h);
        res_cfg->stitch_buf_num = GET_JSON_VALUE(base_cfg, output_buf_num);
        get_cfg_string(res_cfg->test_image_file[0], GET_JSON_STRING(base_cfg, src0_file));
        get_cfg_string(res_cfg->test_image_file[1], GET_JSON_STRING(base_cfg, src1_file));
        get_cfg_string(res_cfg->test_image_file[2], GET_JSON_STRING(base_cfg, src2_file));
        get_cfg_string(res_cfg->test_image_file[3], GET_JSON_STRING(base_cfg, src3_file));
        get_cfg_string(res_cfg->alpha_file, GET_JSON_STRING(base_cfg, alpha_file));
        get_cfg_string(res_cfg->beta_file, GET_JSON_STRING(base_cfg, beta_file));
        res_cfg->alpha_file_size = GET_JSON_VALUE(base_cfg, alpha_file_size);
        res_cfg->beta_file_size = GET_JSON_VALUE(base_cfg, beta_file_size);
    }

    for (int i = 0; i < 4; i++) {
        if (res_cfg->src_w[i] == 0 || res_cfg->src_h[i] == 0) {
            test_vio_err("invaild stitch res_cfg->src_w[%d] = %d res_cfg->src_h[%d] = %d\n", i,
                      res_cfg->src_w[i], i, res_cfg->src_h[i]);
            fclose(p_file);
            free(filebuf);
            cJSON_Delete(root);
            return -1;
        }
        test_vio_info("stitch res_cfg->src_w[%d] = %d res_cfg->src_h[%d] = %d\n", i, res_cfg->src_w[i], i,
                  res_cfg->src_h[i]);
    }

    test_vio_info("stitch out_w = %d out_h = %d\n", res_cfg->out_w, res_cfg->out_h);

    roi_region = cJSON_GetObjectItem((cJSON *)root, "roi_region");
    if (NULL == roi_region) {
        test_vio_err("parse roi_region fail\n");
        fclose(p_file);
        free(filebuf);
        cJSON_Delete(root);
        return -1;
    }
    cJSON *p_node_array = cJSON_GetObjectItem(roi_region, "roi");
    int count = cJSON_GetArraySize(p_node_array);

    if (NULL == p_node_array) {
        test_vio_err("no roi output node found");
        fclose(p_file);
        free(filebuf);
        cJSON_Delete(root);
        return -1;
    }

    res_cfg->roi_num = count;

    if (res_cfg->roi_num <= 0 || res_cfg->roi_num > 12 /*STITCH_MAX_ROI*/) {
        test_vio_err("invaild stitch roi num %d for (0, %u]]\n", res_cfg->roi_num, 12 /*STITCH_MAX_ROI*/);
        fclose(p_file);
        free(filebuf);
        cJSON_Delete(root);
        return -1;
    }
    for (int i = 0; i < count; i++) {
        p_node_roi = cJSON_GetArrayItem(p_node_array, i);
        res_cfg->roi_cfg[i].index = i;

        //src0 info
        res_cfg->roi_cfg[i].src_rect.src0_idx = GET_JSON_VALUE(p_node_roi, src0_idx);
        if (res_cfg->roi_cfg[i].src_rect.src0_idx >= 4 /*STITCH_SRC_IMAGE_CH*/) {
            test_vio_err("invaild res_cfg->roi_cfg[%d].src_rect.src0_idx = %d \n", i,
                      res_cfg->roi_cfg[i].src_rect.src0_idx);
            fclose(p_file);
            free(filebuf);
            cJSON_Delete(root);
            return -1;
        }
        res_cfg->roi_cfg[i].src_rect.src0_w = res_cfg->src_w[res_cfg->roi_cfg[i].src_rect.src0_idx];
        res_cfg->roi_cfg[i].src_rect.src0_h = res_cfg->src_h[res_cfg->roi_cfg[i].src_rect.src0_idx];
        res_cfg->roi_cfg[i].src_rect.src0_x = GET_JSON_VALUE(p_node_roi, src0_x);
        res_cfg->roi_cfg[i].src_rect.src0_y = GET_JSON_VALUE(p_node_roi, src0_y);

        //src1 info
        res_cfg->roi_cfg[i].src_rect.src1_idx = GET_JSON_VALUE(p_node_roi, src1_idx);
        if (res_cfg->roi_cfg[i].src_rect.src1_idx >= 4 /*STITCH_SRC_IMAGE_CH*/) {
            test_vio_err("invaild res_cfg->roi_cfg[%d].src_rect.src1_idx = %d \n", i,
                      res_cfg->roi_cfg[i].src_rect.src1_idx);
            {
                fclose(p_file);
                free(filebuf);
                cJSON_Delete(root);
                return -1;
            }
        }
        res_cfg->roi_cfg[i].src_rect.src1_w = res_cfg->src_w[res_cfg->roi_cfg[i].src_rect.src1_idx];
        res_cfg->roi_cfg[i].src_rect.src1_h = res_cfg->src_h[res_cfg->roi_cfg[i].src_rect.src1_idx];
        ;
        res_cfg->roi_cfg[i].src_rect.src1_x = GET_JSON_VALUE(p_node_roi, src1_x);
        res_cfg->roi_cfg[i].src_rect.src1_y = GET_JSON_VALUE(p_node_roi, src1_y);

        //dts info
        res_cfg->roi_cfg[i].dst_rect.dst_xpos = GET_JSON_VALUE(p_node_roi, dst_x);
        res_cfg->roi_cfg[i].dst_rect.dst_ypos = GET_JSON_VALUE(p_node_roi, dst_y);
        res_cfg->roi_cfg[i].dst_rect.roi_w = GET_JSON_VALUE(p_node_roi, width);
        res_cfg->roi_cfg[i].dst_rect.roi_h = GET_JSON_VALUE(p_node_roi, height);
        res_cfg->roi_cfg[i].dst_rect.dst_w = res_cfg->out_w;
        res_cfg->roi_cfg[i].dst_rect.dst_h = res_cfg->out_h;

        //ctl info
        res_cfg->roi_cfg[i].ctrl.mode = GET_JSON_VALUE(p_node_roi, mode);
        res_cfg->roi_cfg[i].ctrl.uven = GET_JSON_VALUE(p_node_roi, UVen);
        res_cfg->roi_cfg[i].ctrl.direct = GET_JSON_VALUE(p_node_roi, direct);
        res_cfg->roi_cfg[i].ctrl.margin = GET_JSON_VALUE(p_node_roi, margin);
        res_cfg->roi_cfg[i].ctrl.margin_inv = GET_JSON_VALUE(p_node_roi, margin_inv);
        ;

        //src 0 1 yuv gain info
        res_cfg->roi_cfg[i].src_gain.src0_gain_y = GET_JSON_VALUE(p_node_roi, src0_gain_y);
        res_cfg->roi_cfg[i].src_gain.src1_gain_y = GET_JSON_VALUE(p_node_roi, src1_gain_y);

        res_cfg->roi_cfg[i].src_gain.src0_gain_u = GET_JSON_VALUE(p_node_roi, src0_gain_u);
        res_cfg->roi_cfg[i].src_gain.src1_gain_u = GET_JSON_VALUE(p_node_roi, src1_gain_u);

        res_cfg->roi_cfg[i].src_gain.src0_gain_v = GET_JSON_VALUE(p_node_roi, src0_gain_v);
        res_cfg->roi_cfg[i].src_gain.src1_gain_v = GET_JSON_VALUE(p_node_roi, src1_gain_v);
    }
    for (int i = 0; i < count; i++) {
        test_vio_info("roi_cfg[%d].src_rect.src0_idx = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_idx);
        test_vio_info("roi_cfg[%d].src_rect.src0_w = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_w);
        test_vio_info("roi_cfg[%d].src_rect.src0_h = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_h);
        test_vio_info("roi_cfg[%d].src_rect.src0_x = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_x);
        test_vio_info("roi_cfg[%d].src_rect.src0_y = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_y);

        test_vio_info("roi_cfg[%d].src_rect.src1_idx = %d \n", i, res_cfg->roi_cfg[i].src_rect.src1_idx);
        test_vio_info("roi_cfg[%d].src_rect.src1_w = %d \n", i, res_cfg->roi_cfg[i].src_rect.src1_w);
        test_vio_info("roi_cfg[%d].src_rect.src1_h = %d \n", i, res_cfg->roi_cfg[i].src_rect.src1_h);
        test_vio_info("roi_cfg[%d].src_rect.src1_x = %d \n", i, res_cfg->roi_cfg[i].src_rect.src1_x);
        test_vio_info("roi_cfg[%d].src_rect.src1_y = %d \n", i, res_cfg->roi_cfg[i].src_rect.src0_y);

        test_vio_info("roi_cfg[%d].dst_rect.dst_xpos = %d \n", i, res_cfg->roi_cfg[i].dst_rect.dst_xpos);
        test_vio_info("roi_cfg[%d].dst_rect.dst_ypos = %d \n", i, res_cfg->roi_cfg[i].dst_rect.dst_ypos);
        test_vio_info("roi_cfg[%d].dst_rect.roi_w = %d \n", i, res_cfg->roi_cfg[i].dst_rect.roi_w);
        test_vio_info("roi_cfg[%d].dst_rect.roi_h = %d \n", i, res_cfg->roi_cfg[i].dst_rect.roi_h);
        test_vio_info("roi_cfg[%d].dst_rect.dst_w = %d \n", i, res_cfg->roi_cfg[i].dst_rect.dst_w);
        test_vio_info("roi_cfg[%d].dst_rect.dst_h = %d \n", i, res_cfg->roi_cfg[i].dst_rect.dst_h);

        test_vio_info("roi_cfg[%d].ctrl.mode = %d \n", i, res_cfg->roi_cfg[i].ctrl.mode);
        test_vio_info("roi_cfg[%d].ctrl.uven = %d \n", i, res_cfg->roi_cfg[i].ctrl.uven);
        test_vio_info("roi_cfg[%d].ctrl.direct = %d \n", i, res_cfg->roi_cfg[i].ctrl.direct);
    }
    test_vio_info("=========stitch_cfg_parser done.====================\n");

    fclose(p_file);
    free(filebuf);
    cJSON_Delete(root);
    return 0;
}

void init_lut_buf(stitch_resource_t resource, lut_table_t* lut_table){
    hb_mem_common_buf_t alpha_buffer;
    hb_mem_common_buf_t beta_buffer;
    if (resource.alpha_file_size != 0) {
        alloc_com_buffer(&alpha_buffer, resource.alpha_file_size, 1);
        load_file_2_buff(resource.alpha_file, (char *)alpha_buffer.virt_addr, resource.alpha_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr, resource.alpha_file_size);
        lut_table->alpha_lut_table.lut_parameter = (char*)alpha_buffer.virt_addr;
        lut_table->alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
        lut_table->alpha_lut_table.size = resource.alpha_file_size;
    }

    if (resource.beta_file_size != 0) {
        alloc_com_buffer(&beta_buffer, resource.beta_file_size, 1);
        load_file_2_buff(resource.beta_file, (char *)beta_buffer.virt_addr, resource.beta_file_size);
        hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr, resource.beta_file_size);
        lut_table->beta_lut_table.lut_parameter = (char*)beta_buffer.virt_addr;
        lut_table->beta_lut_table.pa_lut = beta_buffer.phys_addr;
        lut_table->beta_lut_table.size = resource.beta_file_size;
    }

}

void free_lut_buf(stitch_resource_t resource, lut_table_t* lut_table){
    if (resource.alpha_file_size != 0) {
        hb_mem_free_buf_with_vaddr((uint64_t)lut_table->alpha_lut_table.lut_parameter);
    }
    if (resource.beta_file_size != 0) {
        hb_mem_free_buf_with_vaddr((uint64_t)lut_table->beta_lut_table.lut_parameter);
    }
}

int stitch_test_init(void){
    int ret = 0;

    ret = hb_videostitch_init();
    if(ret != 0){
        test_vio_err("videostitch init failed, ret = %d", ret);
    } else {
        test_vio_info("videostitch init success!");
    }
    pthread_mutex_init(&g_sth_mutex, NULL);
    return ret;
}

int stitch_test_deinit(void){
    int ret = 0;
    ret = hb_videostitch_deinit();
    if(ret != 0){
        test_vio_err("videostitch deinit failed, ret = %d", ret);
    } else {
        test_vio_info("videostitch deinit success!");
    }
    pthread_mutex_destroy(&g_sth_mutex);
    return ret;
}


void fb_stitch_4_pic_internal_buf(stitch_resource_t resource, lut_table_t* lut_table, frame_t* src_frame, frame_t* dst_frame){
    sth_mode_ctrl_t mode_ctrl;
    memset(&mode_ctrl, 0, sizeof(sth_mode_ctrl_t));
    mode_ctrl.working_mode = STITCH_MODE_INTERNAL_BUF;
    mode_ctrl.obuf_num = 16;
    uint32_t roinum = resource.roi_num;
    roi_cfg_t *roi_cfg = resource.roi_cfg;
    int ret = 0;
    memset(dst_frame, 0, sizeof(frame_t));

    pthread_mutex_lock(&g_sth_mutex);
    ret = hb_videostitch_set_cfg(mode_ctrl, roinum, roi_cfg, lut_table, NULL);
    if(ret != 0){
        test_vio_err("hb_videostitch_set_cfg error, ret=%d", ret);
    }
    ret = hb_videostitch_blending_process(4, src_frame, dst_frame);
    if(ret != 0){
        test_vio_err("hb_videostitch_blending_process error, ret=%d", ret);
    }
    pthread_mutex_unlock(&g_sth_mutex);

    hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame->virt_y_addr, dst_frame->y_size);
    hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_frame->virt_uv_addr, dst_frame->uv_size);

}