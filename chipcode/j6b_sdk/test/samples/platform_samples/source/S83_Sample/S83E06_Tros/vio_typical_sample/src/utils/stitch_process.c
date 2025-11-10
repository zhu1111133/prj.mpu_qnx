// Copyright 2022, Inc.
// All rights reserved.
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "cJSON.h"
#include "hb_mem_mgr.h"
#include "stitch_process.h"
#include "utils.h"
#define vio_test_pr_fmt(fmt)                                                   \
  "[VIO TEST UTIL STITCH]:[%s][%d]" fmt, __func__, __LINE__
#define GET_JSON_VALUE(n, f)                                                   \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : node->valueint

#define GET_JSON_STRING(n, f)                                                  \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : node->valuestring

#define STRCPY_JSON_STRING(n, f, out)                                          \
  ((node = cJSON_GetObjectItem(n, #f)) == NULL)                                \
      ? 0                                                                      \
      : strcpy(out, node->valuestring)

static inline void get_cfg_string(char *dst, char *src) {
  if (src == NULL)
    return;
  strcpy(dst, src);
}
int stitch_cfg_parser(const char *cfg_file, stitch_resource_t *res_cfg) {
  int fread_ret;
  struct stat statbuf;
  char *filebuf = NULL;
  FILE *p_file = NULL;

  cJSON *root = NULL;
  cJSON *node = NULL;
  cJSON *base_cfg = NULL;
  cJSON *roi_region = NULL;
  cJSON *p_node_roi = NULL;
  vio_test_info("=========stitch_cfg_parser start.====================\n");
  if (cfg_file == NULL || res_cfg == NULL) {
    vio_test_err("stitch_cfg_parser -> null param set\n");
    return -1;
  }

  p_file = fopen(cfg_file, "r");

  if (p_file == NULL) {
    vio_test_err("stitch_cfg_parser open %s fail!!", cfg_file);
    return -1;
  }

  (void)stat(cfg_file, &statbuf);
  vio_test_dbg("cfg_file = %s , statbuf.st_size = %ld", cfg_file,
               statbuf.st_size);

  if (0 == statbuf.st_size) {
    vio_test_err("cfg_file size is zero !!\n");
    fclose(p_file);
    return -1;
  }

  filebuf = (char *)malloc(statbuf.st_size);
  if (NULL == filebuf) {
    vio_test_err("vio malloc buff fail !!");
    fclose(p_file);
    return -1;
  }
  memset(filebuf, 0, statbuf.st_size);

  fread_ret = fread(filebuf, statbuf.st_size, 1, p_file);
  vio_test_dbg("filebuf read size : %d", fread_ret);

  root = cJSON_Parse((const char *)filebuf);
  if (NULL == root) {
    vio_test_err("Parse stitch_cfg_parser json failed!");
    fclose(p_file);
    free(filebuf);
    return -1;
  }

  base_cfg = cJSON_GetObjectItem((cJSON *)root, "base");
  if (NULL == base_cfg) {
    vio_test_err("parse base cfg fail\n");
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
    if (res_cfg->stitch_buf_num == 0) { //设置defalut 值
      res_cfg->stitch_buf_num = 4;
    }
    get_cfg_string(res_cfg->test_image_file[0],
                   GET_JSON_STRING(base_cfg, src0_file));
    get_cfg_string(res_cfg->test_image_file[1],
                   GET_JSON_STRING(base_cfg, src1_file));
    get_cfg_string(res_cfg->test_image_file[2],
                   GET_JSON_STRING(base_cfg, src2_file));
    get_cfg_string(res_cfg->test_image_file[3],
                   GET_JSON_STRING(base_cfg, src3_file));
    get_cfg_string(res_cfg->alpha_file, GET_JSON_STRING(base_cfg, alpha_file));
    get_cfg_string(res_cfg->beta_file, GET_JSON_STRING(base_cfg, beta_file));
    res_cfg->alpha_file_size = GET_JSON_VALUE(base_cfg, alpha_file_size);
    res_cfg->beta_file_size = GET_JSON_VALUE(base_cfg, beta_file_size);
  }

  for (uint32_t i = 0; i < res_cfg->src_nums; i++) {
    if (res_cfg->src_w[i] == 0 || res_cfg->src_h[i] == 0) {
      vio_test_err(
          "invaild stitch res_cfg->src_w[%d] = %d res_cfg->src_h[%d] = %d\n", i,
          res_cfg->src_w[i], i, res_cfg->src_h[i]);
      fclose(p_file);
      free(filebuf);
      cJSON_Delete(root);
      return -1;
    }
    vio_test_dbg("stitch res_cfg->src_w[%d] = %d res_cfg->src_h[%d] = %d\n", i,
                 res_cfg->src_w[i], i, res_cfg->src_h[i]);
  }

  vio_test_dbg("stitch out_w = %d out_h = %d\n", res_cfg->out_w,
               res_cfg->out_h);

  roi_region = cJSON_GetObjectItem((cJSON *)root, "roi_region");
  if (NULL == roi_region) {
    vio_test_err("parse roi_region fail\n");
    fclose(p_file);
    free(filebuf);
    cJSON_Delete(root);
    return -1;
  }
  cJSON *p_node_array = cJSON_GetObjectItem(roi_region, "roi");
  int count = cJSON_GetArraySize(p_node_array);

  if (NULL == p_node_array) {
    vio_test_err("no roi output node found");
    fclose(p_file);
    free(filebuf);
    cJSON_Delete(root);
    return -1;
  }

  res_cfg->roi_num = count;

  if (res_cfg->roi_num <= 0 || res_cfg->roi_num > 12 /*STITCH_MAX_ROI*/) {
    vio_test_err("invaild stitch roi num %d for (0, %u]]\n", res_cfg->roi_num,
                 12 /*STITCH_MAX_ROI*/);
    fclose(p_file);
    free(filebuf);
    cJSON_Delete(root);
    return -1;
  }
  for (int i = 0; i < count; i++) {
    p_node_roi = cJSON_GetArrayItem(p_node_array, i);
    res_cfg->roi_cfg[i].index = i;

    // src0 info
    res_cfg->roi_cfg[i].src_rect.src0_idx =
        GET_JSON_VALUE(p_node_roi, src0_idx);
    if (res_cfg->roi_cfg[i].src_rect.src0_idx >= 4 /*STITCH_SRC_IMAGE_CH*/) {
      vio_test_err("invaild res_cfg->roi_cfg[%d].src_rect.src0_idx = %d \n", i,
                   res_cfg->roi_cfg[i].src_rect.src0_idx);
      fclose(p_file);
      free(filebuf);
      cJSON_Delete(root);
      return -1;
    }
    res_cfg->roi_cfg[i].src_rect.src0_w =
        res_cfg->src_w[res_cfg->roi_cfg[i].src_rect.src0_idx];
    res_cfg->roi_cfg[i].src_rect.src0_h =
        res_cfg->src_h[res_cfg->roi_cfg[i].src_rect.src0_idx];
    res_cfg->roi_cfg[i].src_rect.src0_x = GET_JSON_VALUE(p_node_roi, src0_x);
    res_cfg->roi_cfg[i].src_rect.src0_y = GET_JSON_VALUE(p_node_roi, src0_y);

    // src1 info
    res_cfg->roi_cfg[i].src_rect.src1_idx =
        GET_JSON_VALUE(p_node_roi, src1_idx);
    if (res_cfg->roi_cfg[i].src_rect.src1_idx >= 4 /*STITCH_SRC_IMAGE_CH*/) {
      vio_test_err("invaild res_cfg->roi_cfg[%d].src_rect.src1_idx = %d \n", i,
                   res_cfg->roi_cfg[i].src_rect.src1_idx);
      {
        fclose(p_file);
        free(filebuf);
        cJSON_Delete(root);
        return -1;
      }
    }
    res_cfg->roi_cfg[i].src_rect.src1_w =
        res_cfg->src_w[res_cfg->roi_cfg[i].src_rect.src1_idx];
    res_cfg->roi_cfg[i].src_rect.src1_h =
        res_cfg->src_h[res_cfg->roi_cfg[i].src_rect.src1_idx];
    ;
    res_cfg->roi_cfg[i].src_rect.src1_x = GET_JSON_VALUE(p_node_roi, src1_x);
    res_cfg->roi_cfg[i].src_rect.src1_y = GET_JSON_VALUE(p_node_roi, src1_y);

    // dts info
    res_cfg->roi_cfg[i].dst_rect.dst_xpos = GET_JSON_VALUE(p_node_roi, dst_x);
    res_cfg->roi_cfg[i].dst_rect.dst_ypos = GET_JSON_VALUE(p_node_roi, dst_y);
    res_cfg->roi_cfg[i].dst_rect.roi_w = GET_JSON_VALUE(p_node_roi, width);
    res_cfg->roi_cfg[i].dst_rect.roi_h = GET_JSON_VALUE(p_node_roi, height);
    res_cfg->roi_cfg[i].dst_rect.dst_w = res_cfg->out_w;
    res_cfg->roi_cfg[i].dst_rect.dst_h = res_cfg->out_h;

    // ctl info
    res_cfg->roi_cfg[i].ctrl.mode = GET_JSON_VALUE(p_node_roi, mode);
    res_cfg->roi_cfg[i].ctrl.uven = GET_JSON_VALUE(p_node_roi, UVen);
    res_cfg->roi_cfg[i].ctrl.direct = GET_JSON_VALUE(p_node_roi, direct);
    res_cfg->roi_cfg[i].ctrl.margin = GET_JSON_VALUE(p_node_roi, margin);
    res_cfg->roi_cfg[i].ctrl.margin_inv =
        GET_JSON_VALUE(p_node_roi, margin_inv);
    ;

    // src 0 1 yuv gain info
    res_cfg->roi_cfg[i].src_gain.src0_gain_y =
        GET_JSON_VALUE(p_node_roi, src0_gain_y);
    res_cfg->roi_cfg[i].src_gain.src1_gain_y =
        GET_JSON_VALUE(p_node_roi, src1_gain_y);

    res_cfg->roi_cfg[i].src_gain.src0_gain_u =
        GET_JSON_VALUE(p_node_roi, src0_gain_u);
    res_cfg->roi_cfg[i].src_gain.src1_gain_u =
        GET_JSON_VALUE(p_node_roi, src1_gain_u);

    res_cfg->roi_cfg[i].src_gain.src0_gain_v =
        GET_JSON_VALUE(p_node_roi, src0_gain_v);
    res_cfg->roi_cfg[i].src_gain.src1_gain_v =
        GET_JSON_VALUE(p_node_roi, src1_gain_v);
  }
  for (int i = 0; i < count; i++) {
    vio_test_info("roi_cfg[%d].src_rect.src0_idx = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_idx);
    vio_test_info("roi_cfg[%d].src_rect.src0_w = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_w);
    vio_test_info("roi_cfg[%d].src_rect.src0_h = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_h);
    vio_test_info("roi_cfg[%d].src_rect.src0_x = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_x);
    vio_test_info("roi_cfg[%d].src_rect.src0_y = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_y);

    vio_test_info("roi_cfg[%d].src_rect.src1_idx = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src1_idx);
    vio_test_info("roi_cfg[%d].src_rect.src1_w = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src1_w);
    vio_test_info("roi_cfg[%d].src_rect.src1_h = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src1_h);
    vio_test_info("roi_cfg[%d].src_rect.src1_x = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src1_x);
    vio_test_info("roi_cfg[%d].src_rect.src1_y = %d \n", i,
                  res_cfg->roi_cfg[i].src_rect.src0_y);

    vio_test_info("roi_cfg[%d].dst_rect.dst_xpos = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.dst_xpos);
    vio_test_info("roi_cfg[%d].dst_rect.dst_ypos = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.dst_ypos);
    vio_test_info("roi_cfg[%d].dst_rect.roi_w = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.roi_w);
    vio_test_info("roi_cfg[%d].dst_rect.roi_h = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.roi_h);
    vio_test_info("roi_cfg[%d].dst_rect.dst_w = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.dst_w);
    vio_test_info("roi_cfg[%d].dst_rect.dst_h = %d \n", i,
                  res_cfg->roi_cfg[i].dst_rect.dst_h);

    vio_test_info("roi_cfg[%d].ctrl.mode = %d \n", i,
                  res_cfg->roi_cfg[i].ctrl.mode);
    vio_test_info("roi_cfg[%d].ctrl.uven = %d \n", i,
                  res_cfg->roi_cfg[i].ctrl.uven);
    vio_test_info("roi_cfg[%d].ctrl.direct = %d \n", i,
                  res_cfg->roi_cfg[i].ctrl.direct);
  }
  vio_test_info("=========stitch_cfg_parser done.====================\n");

  fclose(p_file);
  free(filebuf);
  cJSON_Delete(root);
  return 0;
}

static void stitch_lut_table_mem_free(lut_table_t *lut_table) {
  if (lut_table->alpha_lut_table.lut_parameter != NULL) {
    hb_mem_free_buf_with_vaddr(
        (int64_t)lut_table->alpha_lut_table.lut_parameter);
    lut_table->alpha_lut_table.lut_parameter = NULL;
  }
  if (lut_table->beta_lut_table.lut_parameter != NULL) {
    hb_mem_free_buf_with_vaddr(
        (int64_t)lut_table->beta_lut_table.lut_parameter);
    lut_table->beta_lut_table.lut_parameter = NULL;
  }
  return;
}

static int stitch_cgp_mem_alloc(uint32_t roi_num, cgp_addr_t *cgp_addr) {
  hb_mem_common_buf_t hb_common_buf;
  int64_t alloc_flags = 0;

  if (cgp_addr == NULL) {
    vio_test_dbg("cgp_addr in  resource null\n");
    return -1;
  }

  int ret = hb_videostitch_cgp_size(roi_num, &(cgp_addr->size));
  if (ret < 0 || cgp_addr->size == 0) {
    vio_test_dbg("cgp_addr in invaild size.\n");
    return -1;
  }
  memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

  alloc_flags = HB_MEM_USAGE_PRIV_HEAP_DMA | HB_MEM_USAGE_CPU_READ_OFTEN |
                HB_MEM_USAGE_CPU_WRITE_OFTEN | HB_MEM_USAGE_CACHED;

  ret = hb_mem_alloc_com_buf(cgp_addr->size, alloc_flags, &hb_common_buf);
  if (ret < 0) {
    vio_test_dbg("stitch_cgp_mem_alloc size %u failed \n",
                 cgp_addr->size); /*PRQA S 1035,1036*/
    return ret;
  }

  cgp_addr->virt_cgp = (char *)hb_common_buf.virt_addr;
  cgp_addr->pa_cgp = hb_common_buf.phys_addr;

  if (cgp_addr->virt_cgp == NULL) {
    vio_test_dbg("hb_vps_mem_alloc cgp alloc size = %d failed.\n",
                 cgp_addr->size);
    return -1;
  }
  memset(cgp_addr->virt_cgp, 0, cgp_addr->size);
  return 0;
}

static void stitch_cgp_mem_free(cgp_addr_t *cgp_addr) {
  if (cgp_addr != NULL) {
    if (cgp_addr->virt_cgp != NULL) {
      hb_mem_free_buf_with_vaddr((int64_t)cgp_addr->virt_cgp);
      cgp_addr->virt_cgp = NULL;
    }
  }
}

static void sittch_outbuf_ctl_deinit(buf_trans_controler *stitch_ctl) {
  if (stitch_ctl != NULL) {
    int buf_num = stitch_ctl->node_num;
    vio_test_dbg("sittch_outbuf_ctl_deinit buf_num %d \n", buf_num);
    buf_ctl_en_lock(stitch_ctl);
    queue_flush_Alltofree(stitch_ctl);
    for (int i = 0; i < buf_num; i++) {
      queue_node_t *buf_node = (queue_node_t *)pop_queue(stitch_ctl, FREE);
      if (buf_node != NULL) {
        hb_mem_free_buf_with_vaddr((int64_t)buf_node->result_addr.virt_img[0]);
      }
    }
    buf_ctl_un_lock(stitch_ctl);
    buf_trans_controler_deinit(stitch_ctl);
    vio_test_dbg("sittch_outbuf_ctl_deinit done. buf_num %d\n", buf_num);
  }
  return;
}

static buf_trans_controler *
sittch_outbuf_ctl_init(uint32_t out_w, uint32_t out_h, int buf_num) {
  hbn_vnode_image_t dst_img;

  buf_trans_controler *stitch_buf_ctl = NULL;
  stitch_buf_ctl = buf_trans_controler_init(0, HB_VIO_DATA_TYPE_MAX, buf_num);
  if (stitch_buf_ctl == NULL) {
    vio_test_dbg("stitch_buf_ctl alloc failed %u\n", buf_num);
    return NULL;
  }
  buffer_offset_t buf_offset = {0};
  int ret = hb_videostitch_calc_outbuf_size(out_w, out_h, &buf_offset);
  if (ret < 0) {
    vio_test_dbg(
        "stitch_calc_outbuf_size %d x %d alloc out %d x %d size %u failed.\n",
        out_w, out_h, buf_offset.width, buf_offset.height,
        buf_offset.size[0] + buf_offset.size[1]);
    return NULL;
  }

  memset(&dst_img, 0, sizeof(hbn_vnode_image_t));

  int alloc_state = 0;
  buf_ctl_en_lock(stitch_buf_ctl);
  for (int i = 0; i < buf_num; i++) {
    queue_node_t *buf_node = (queue_node_t *)pop_queue(stitch_buf_ctl, FREE);
    if (buf_node != NULL) {
      ret = alloc_graphic_buffer(&dst_img, out_w, out_h, 1, MEM_PIX_FMT_NV12);
      // ret = hb_mem_alloc_com_buf(buf_offset.size[0], alloc_flags,
      // &hb_common_buf);
      if (ret < 0) {
        vio_test_dbg("sittch_outbuf_ctl_init size %u failed \n",
                     buf_offset.size[0]);
        return NULL;
      }
      buf_node->result_addr.planeCount = dst_img.buffer.plane_cnt;
      buf_node->result_addr.virt_img[0] = (char *)dst_img.buffer.virt_addr[0];
      buf_node->result_addr.virt_img[1] = (char *)dst_img.buffer.virt_addr[1];
      buf_node->result_addr.pa_img[0] = dst_img.buffer.phys_addr[0];
      buf_node->result_addr.pa_img[1] = dst_img.buffer.phys_addr[1];
      buf_node->result_addr.size[0] = buf_offset.size[0];
      buf_node->result_addr.size[1] = buf_offset.size[1];
      buf_node->node_id = i;

      memset(buf_node->result_addr.virt_img[0], 0,
             buf_node->result_addr.size[0]);
      memset(buf_node->result_addr.virt_img[1], 0,
             buf_node->result_addr.size[1]);
      vio_test_dbg(
          "stitch_buf %d vadd0 %p paddr0 %lx size0 %d vadd1 %p paddr1 %lx "
          "size1 %d\n",
          i, buf_node->result_addr.virt_img[0], buf_node->result_addr.pa_img[0],
          buf_node->result_addr.size[0], buf_node->result_addr.virt_img[1],
          buf_node->result_addr.pa_img[0], buf_node->result_addr.size[1]);
      if (buf_node->result_addr.virt_img[0] == NULL ||
          buf_node->result_addr.virt_img[1] == NULL) {
        alloc_state = -1;
      }
      push_queue(stitch_buf_ctl, &(buf_node->node), FREE);
    } else {
      vio_test_dbg("stitch_buf_ctl buf %d pop failed.\n", i);
      alloc_state = -1;
      break;
    }
  }
  buf_ctl_un_lock(stitch_buf_ctl);
  if (alloc_state < 0) {
    vio_test_dbg("stitch_buf_ctl buf alloc_state  %d failed. Free bufs.\n",
                 alloc_state);
    sittch_outbuf_ctl_deinit(stitch_buf_ctl);
    return NULL;
  }
  vio_test_dbg("sittch_outbuf_ctl_init  out size w x h = %d x %d alloc plane "
               "%d %d ,buf_num %d\n",
               out_w, out_h, buf_offset.size[0], buf_offset.size[1], buf_num);
  return stitch_buf_ctl;
}

int stitch_init(const char *alpha_file, const char *beta_file,
                stitch_resource_t *resource) {
  hb_mem_common_buf_t alpha_buffer;
  hb_mem_common_buf_t beta_buffer;

  if (resource == NULL || alpha_file == NULL || beta_file == NULL) {
    vio_test_dbg("stitch_init invaild resource set\n");
    return -1;
  }
  uint32_t roi_num = resource->roi_num;
  uint32_t out_w = resource->out_w;
  uint32_t out_h = resource->out_h;

  if (roi_num == 0 || out_w == 0 || out_h == 0) {
    vio_test_dbg("stitch_init invaild set roi_num%u out_w %u out_h %u\n",
                 roi_num, out_w, out_h);
    return -1;
  }

  printf("stitch_init with param roi_num %u out w x h = %u x %u\n", roi_num,
         out_w, out_h);
  printf("stitch_init with alpha_file %s beta_file %s\n", alpha_file,
         beta_file);

  int ret = hb_videostitch_init();
  if (ret < 0) {
    vio_test_dbg("hb_videostitch_init error ret=%d\n", ret);
    return -1;
  }

  ret = stitch_cgp_mem_alloc(roi_num, &(resource->cgp_addr));
  if (ret < 0) {
    vio_test_dbg("stitch_cgp_mem_alloc failed ret=%d\n", ret);
    return -1;
  }

  if (resource->alpha_file_size != 0) {
    alloc_com_buffer(&alpha_buffer, resource->alpha_file_size, 1);
    load_file_2_buff(resource->alpha_file, (char *)alpha_buffer.virt_addr,
                     resource->alpha_file_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)alpha_buffer.virt_addr,
                                resource->alpha_file_size);
    resource->lut_table.alpha_lut_table.lut_parameter =
        (char *)alpha_buffer.virt_addr;
    resource->lut_table.alpha_lut_table.pa_lut = alpha_buffer.phys_addr;
    resource->lut_table.alpha_lut_table.size = resource->alpha_file_size;
  }
  if (resource->beta_file_size != 0) {
    alloc_com_buffer(&beta_buffer, resource->beta_file_size, 1);
    load_file_2_buff(resource->beta_file, (char *)beta_buffer.virt_addr,
                     resource->beta_file_size);
    hb_mem_flush_buf_with_vaddr((uint64_t)beta_buffer.virt_addr,
                                resource->beta_file_size);
    resource->lut_table.beta_lut_table.lut_parameter =
        (char *)beta_buffer.virt_addr;
    resource->lut_table.beta_lut_table.pa_lut = beta_buffer.phys_addr;
    resource->lut_table.beta_lut_table.size = resource->beta_file_size;
  }

  resource->dst_buf_ctl =
      sittch_outbuf_ctl_init(out_w, out_h, resource->stitch_buf_num);
  if (resource->dst_buf_ctl == NULL) {
    vio_test_dbg("sittch_outbuf_ctl_init dst_buf_ctl init failed\n");
    stitch_deinit(resource);
    return -1;
  }
  printf("stitch_init with param roi_num %u out w x h = %u x %u done.\n",
         roi_num, out_w, out_h);

  return 0;
}

void stitch_deinit(stitch_resource_t *resource) {
  if (resource != NULL) {
    stitch_cgp_mem_free(&(resource->cgp_addr));
    stitch_lut_table_mem_free(&(resource->lut_table));
    sittch_outbuf_ctl_deinit(resource->dst_buf_ctl);
  }
  hb_videostitch_deinit();
  return;
}
