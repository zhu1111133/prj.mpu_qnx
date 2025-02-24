#include "buf_info_convert.h"
#include "hb_vpm_data_info.h"
#include "hbn_vpf_interface.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#endif
#define vio_test_pr_fmt(fmt) "[hbplayer show]:[%s][%d]" fmt, __func__, __LINE__

int pym_img_hbplayer_show(void *event, const pym_buffer_v3_t *pym_buf,
                          PYM_LAYER_TYPE enable_layer) {
  uint32_t pipe_id;
  uint32_t img_width = 0;
  uint32_t img_height = 0;
  uint32_t img_stride_size = 0;
  char *plane0_addr = NULL;
  char *plane1_addr = NULL;
  uint32_t type_index = 0;
  uint32_t ds_index = 0;

  if (pym_buf == NULL || enable_layer >= PYM_INVAILD_DATA || event == NULL) {
    vio_test_dbg("invaild param set, err.");
    return -1;
  }
  pipe_id = pym_buf->pym_img_info.pipeline_id;
  int buf_index = pym_buf->pym_img_info.buf_index;

#ifdef ENABLE_HBPLAYER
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
    vio_test_dbg("Pipe(%u)layer type %d off %d invaild frame %d buf%d size w x "
                 "h = %d x %d stride %d, skip send hbplayer\n",
                 pipe_id, enable_layer, type_index, hbplayer_info.frame_id,
                 buf_index, hbplayer_info.width, hbplayer_info.height,
                 hbplayer_info.stride);
    return -1;
  }
  hb_tool_send_yuv_pic((tool_event_t *)event, &hbplayer_info,
                       (void *)plane0_addr, size, (void *)(plane1_addr),
                       size / 2, 0, 0);
  vio_test_dbg("Pipe(%u)layer type %d off %d  Send to Hbplayer frame %d buf%d "
               "size w x h = %d x %d stride %d "
               "plane size %d  add0 %p add1 %p\n",
               pipe_id, enable_layer, type_index, hbplayer_info.frame_id,
               buf_index, hbplayer_info.width, hbplayer_info.height,
               hbplayer_info.stride, size, plane0_addr, plane1_addr);
#endif
  return 0;
}

int normal_img_hbplayer_show(void *event, const hb_vio_buffer_t *normal_buf) {
  uint32_t pipe_id;
  char *plane0_addr = NULL;
  char *plane1_addr = NULL;

  if (normal_buf == NULL) {
    vio_test_dbg("NULL param set, err.");
    return -1;
  }
  pipe_id = normal_buf->img_info.pipeline_id;
  int buf_index = normal_buf->img_info.buf_index;

#ifdef ENABLE_HBPLAYER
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
  uint32_t plane_size[HBN_VIO_BUFFER_MAX_PLANES] = {0};

  switch (normal_buf->img_info.img_format) {
  case HB_YUV422:
    hbplayer_info.format = YUV422;
    vio_test_dbg(
        "isp image format YUV422 buf plane0 size (%d)plane1 size(%d)\n",
        normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
    plane_size[0] = size;
    plane_size[1] = size;
    vio_test_dbg("isp image format YUV422 y plane size %u\n", size);
    break;
  case HB_YUV420SP:
    hbplayer_info.format = YUVNV12;
    vio_test_dbg("isp image format NV12 buf plane0 size (%d)plane1 size(%d)\n",
                 normal_buf->img_info.size[0], normal_buf->img_info.size[1]);
    plane_size[0] = size;
    plane_size[1] = size / 2;
    vio_test_dbg("isp image format NV12 y planesiz %u\n", size);
    break;
  default:
    vio_test_dbg("invaild image format %d\n",
                 (int32_t)normal_buf->img_info.img_format);
    return -1;
  }

  if (size == 0 || plane0_addr == NULL || plane1_addr == NULL) {
    vio_test_dbg("Pipe(%u) invaild frame %d buf%d size w x h = %d x %d stride "
                 "%d, skip send hbplayer\n",
                 pipe_id,

                 hbplayer_info.frame_id, buf_index, hbplayer_info.width,
                 hbplayer_info.height, hbplayer_info.stride);
    return -1;
  }

  vio_test_info("Pipe(%u) yuv Send to Hbplayer frame %d buf%d size w x h = %d "
                "x %d stride %d "
                "plane size %d add0 %p size %u add1 %p size %u\n",
                pipe_id, hbplayer_info.frame_id, buf_index, hbplayer_info.width,
                hbplayer_info.height, hbplayer_info.stride, size, plane0_addr,
                plane_size[0], plane1_addr, plane_size[1]);
  hb_tool_send_yuv_pic((tool_event_t *)event, &hbplayer_info,
                       (void *)plane0_addr, plane_size[0],
                       (void *)(plane1_addr), plane_size[1], 0, 0);

#endif
  return 0;
}

int pym_layer_img_info_attach(const pym_buffer_v3_t *pym_buf,
                              PYM_LAYER_TYPE enable_layer, address_info_t *info)

{
  if (pym_buf == NULL || info == NULL || enable_layer >= PYM_INVAILD_DATA) {
    vio_test_dbg("invaild param in pym_layer_img_info_attach \n");
    return -1;
  }
  uint32_t type_index = 0;
  address_info_t pym_layer_info;
  uint32_t pipe_id = pym_buf->pym_img_info.pipeline_id;

  type_index = (uint32_t)(enable_layer);
  pym_layer_info = pym_buf->ds_out[type_index];

  vio_test_dbg("Pipe(%u)pym_layer_img_info_attach layer %d info: size w x h = "
               "%d x %d stride %d add0 %p add1 %p paddr0 %lx paddr1 %lx \n",
               pipe_id, (int)enable_layer, pym_layer_info.width,
               pym_layer_info.height, pym_layer_info.stride_size,
               pym_layer_info.addr[0], pym_layer_info.addr[1],
               pym_layer_info.paddr[0], pym_layer_info.paddr[1]);

  memcpy(info, &pym_layer_info, sizeof(address_info_t));
  return 0;
}

int get_img_info_from_pym(PYM_LAYER_TYPE pym_layer,
                          const pym_buffer_v3_t *pym_data,
                          hb_vio_buffer_t *data) {
  if (data == NULL || pym_data == NULL || pym_layer >= PYM_INVAILD_DATA ||
      pym_layer < PYM_DS0_DATA) {
    vio_test_dbg("get_img_info_from_pym -> invaild param set\n");
    return -1;
  }
  uint32_t pipe_id = pym_data->pym_img_info.pipeline_id;
  data->img_info = pym_data->pym_img_info;

  uint32_t layer_index;

  layer_index = (uint32_t)pym_layer;

  data->img_addr = pym_data->ds_out[layer_index];
  data->img_info.size[0] = data->img_addr.width * data->img_addr.height;
  data->img_info.size[1] = data->img_info.size[0] / 2;
  vio_test_dbg(
      "Pipe(%u)Pym layer %d info: frame %d bufindex %d,fd0=%d,fd1=%d\n",
      pipe_id, pym_layer, data->img_info.frame_id, data->img_info.buf_index,
      data->img_info.fd[0], data->img_info.fd[1]);
  vio_test_dbg(
      "Pipe(%u)Pym layer %d info: frame %d buf %d w x h = %d x %d addr0 %p, "
      "addr1 %p pddr0 0x%lx pddr1 0x%lx size0 %u size1 %u\n",
      pipe_id, pym_layer, data->img_info.frame_id, data->img_info.buf_index,
      data->img_addr.width, data->img_addr.height, data->img_addr.addr[0],
      data->img_addr.addr[1], data->img_addr.paddr[0], data->img_addr.paddr[1],
      data->img_info.size[0], data->img_info.size[1]);
  return 0;
}
