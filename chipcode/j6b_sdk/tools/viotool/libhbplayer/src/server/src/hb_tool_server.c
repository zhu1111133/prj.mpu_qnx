#include <unistd.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <pthread.h>
#include "manager/list_func.h"
#include "manager/buf_manager.h"
#include "common/log_list.h"
#include "hb_tool_server.h"
#include "manager/receive_buf.h"
#include "common/server_cmd.h"
#include "socket/socket_manager.h"
#include "socket/socket.h"

#define HB_VIO_PIPELINE_MAX 64u

struct pipeline_y8bit_mem {
    uint8_t *mem_ptr;
    size_t mem_size;
};

static uint32_t default_ip_port = DEFAULT_PORT;
static struct pipeline_y8bit_mem g_pipeline_y8bit_mem[HB_VIO_PIPELINE_MAX];

static __attribute__((constructor)) void init(void)
{
    for (uint32_t pipeline_index = 0u; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
        g_pipeline_y8bit_mem[pipeline_index].mem_ptr = NULL;
        g_pipeline_y8bit_mem[pipeline_index].mem_size = 0;
    }
}

static __attribute__((destructor)) void term(void)
{
    for (uint32_t pipeline_index = 0u; pipeline_index < HB_VIO_PIPELINE_MAX; ++pipeline_index) {
        if (g_pipeline_y8bit_mem[pipeline_index].mem_ptr) {
            free(g_pipeline_y8bit_mem[pipeline_index].mem_ptr);
            g_pipeline_y8bit_mem[pipeline_index].mem_ptr = NULL;
            g_pipeline_y8bit_mem[pipeline_index].mem_size = 0;
        }
    }
}

tool_event_t *hb_tool_start_transfer(uint32_t port)
{
    int32_t ret = 0;
    tool_event_t * ev = NULL;
    uint32_t count = 10;
    tool_base_t *t_base = malloc(sizeof(tool_base_t));
    if (t_base != NULL) {
        memset(t_base, 0, sizeof(tool_base_t));
        t_base->ip_port = (port != 0) ? port : default_ip_port;
        ret = init_receive_buf(&t_base->receive_buf);
        if (ret) {
            goto malloc_buf_failed;
        }
	    ret = start_socket_service(t_base);
        if (ret) {
            goto start_socket_failed;
        }
        // check create pthread is success
        while (count) {
            usleep(100*1000);
            if ((t_base->ip_flag) || (port)) {
                break;
            }
            count--;
        }
        if (!t_base->ip_flag) {
            goto start_callback_failed;
        }
        default_ip_port = t_base->ip_port + 1;
        t_base->event.port = t_base->ip_port;
        t_base->event.ev_base = t_base;
        ev = &t_base->event;
        // create received flag
        ret = start_callback_service(t_base);
        if (ret) {
            goto start_callback_failed;
        }
    }

    return ev;
start_callback_failed:
    stop_socket_service(t_base);
start_socket_failed:
    deinit_receive_buf(&t_base->receive_buf);
malloc_buf_failed:
    free(t_base);
    t_base = NULL;
    return NULL;
}

int32_t hb_tool_stop_transfer(tool_event_t * ev)
{
    int32_t ret = 0;
    tool_base_t *t_base = NULL;
    if (ev) {
        t_base = ev->ev_base;
        if (t_base) {
            stop_callback_service(t_base);
            ret = deinit_receive_buf(&t_base->receive_buf);
			stop_socket_service(t_base);
        }
    }

    return ret;
}

int32_t hb_tool_send_yuv_pic(tool_event_t * ev, pic_info_t *info, void *y, uint32_t y_size,
    void *uv, uint32_t uv_size, void *ext, uint32_t ext_size)
{
    int32_t ret = 0;
    cmd_header_new_t header = {0};
    tool_base_t *t_base = NULL;
    bool y_10_12bit_send = false;

    if ((ev) && (ev->ev_base)) {
        t_base = ev->ev_base;
    } else {
        return -1;
    }

    if (info->pipe_id >= HB_VIO_PIPELINE_MAX) {
        fprintf(stderr, "Invalide pipeline id %d, should be less than %d",
                info->pipe_id, HB_VIO_PIPELINE_MAX);
        return -1;
    }

    if (info->format == YUV_NV12_Y_10BIT || info->format == YUV_NV12_Y_12BIT) {
        y_10_12bit_send = true;
        if (g_pipeline_y8bit_mem[info->pipe_id].mem_ptr && g_pipeline_y8bit_mem[info->pipe_id].mem_size < y_size / 2) {
            free(g_pipeline_y8bit_mem[info->pipe_id].mem_ptr);
            g_pipeline_y8bit_mem[info->pipe_id].mem_ptr = (uint8_t *)malloc(y_size / 2);
            if (g_pipeline_y8bit_mem[info->pipe_id].mem_ptr == NULL) {
                fprintf(stderr, "%s,%d: Host no enough memory", __func__, __LINE__);
                return -1;
            }
            g_pipeline_y8bit_mem[info->pipe_id].mem_size = y_size / 2;
        } else if (!g_pipeline_y8bit_mem[info->pipe_id].mem_ptr) {
            g_pipeline_y8bit_mem[info->pipe_id].mem_ptr = (uint8_t *)malloc(y_size / 2);
            if (g_pipeline_y8bit_mem[info->pipe_id].mem_ptr == NULL) {
                fprintf(stderr, "%s,%d: Host no enough memory", __func__, __LINE__);
                return -1;
            }
            g_pipeline_y8bit_mem[info->pipe_id].mem_size = y_size / 2;
        }
        // convert nv12_y8_10bit to nv12_y8bit
        for (size_t y_mem_index = 1; y_mem_index < y_size; y_mem_index += 2) {
            g_pipeline_y8bit_mem[info->pipe_id].mem_ptr[y_mem_index / 2] = ((uint8_t *)y)[y_mem_index];
        }
        info->format = YUVNV12;
        info->stride = info->stride / 2u;
        y_size /= 2;
    }

    // create head
    header.len = y_size + uv_size + ext_size;
    header.type = YUV_DATA;
    header.format = info->format;

    header.metadata.pic_i.width = info->width;
    header.metadata.pic_i.height = info->height;
    header.metadata.pic_i.stride = info->stride;
    header.metadata.pic_i.code_type = info->code_type;
    header.metadata.pic_i.frame_plane = info->chn_id;
    header.packinfo.r_i.frame_id = info->frame_id;
    header.packinfo.r_i.pipe_id = info->pipe_id;
    header.packinfo.r_i.chn_id = info->chn_id;

    header.header_start = TOOL_HEADER_START_N;
    header.header_check1 = TOOL_HEADER_CHECK1_N;
    header.header_check2 = 0;
    header.header_end = TOOL_HEADER_END_N;
    header.header_crc = 0;
    header.chip_version = TOOL_VERSION;

    ret = send_data_to_pc_limit_bd(t_base, &header,
                                   y_10_12bit_send ? g_pipeline_y8bit_mem[info->pipe_id].mem_ptr : y,
                                   y_size,
                                   uv,
                                   uv_size,
                                   ext,
                                   ext_size,
                                   NULL,
                                   0);

    return ret;
}

int32_t hb_tool_send_raw_pic(tool_event_t * ev, pic_info_t *info, void *ptr, uint32_t size,
    void *ext, uint32_t ext_size)
{
    int32_t ret = 0;
    cmd_header_new_t header = {0};
    tool_base_t *t_base = NULL;

    if ((ev) && (ev->ev_base)) {
        t_base = ev->ev_base;
    } else {
        return -1;
    }
    // create head
    header.len = size + ext_size;
    header.type = RAW_DATA;
    header.format = info->format;

    header.metadata.pic_i.width = info->width;
    header.metadata.pic_i.height = info->height;
    header.metadata.pic_i.stride = info->stride;
    header.metadata.pic_i.frame_plane = info->chn_id;
    header.metadata.pic_i.code_type = info->code_type;
    header.packinfo.r_i.frame_id = info->frame_id;
    header.packinfo.r_i.pipe_id = info->pipe_id;
    header.packinfo.r_i.chn_id = info->chn_id;

    header.header_start = TOOL_HEADER_START_N;
    header.header_check1 = TOOL_HEADER_CHECK1_N;
    header.header_check2 = 0;
    header.header_end = TOOL_HEADER_END_N;
    header.header_crc = 0;
    header.chip_version = TOOL_VERSION;

	tranfer_info_t *tranfer_ctrl = &t_base->rece_info.tranfer_ctrl;
	if (tranfer_ctrl->raw_enable) {
		ret = send_data_to_pc_limit_bd(t_base, &header, ptr, size, ext, ext_size, NULL, 0, NULL, 0);
	}

    return ret;
}

int32_t hb_tool_send_video_pic(tool_event_t * ev, pic_info_t *info, void *ptr, uint32_t size)
{
    int32_t ret = 0;
    cmd_header_new_t header = {0};
    tool_base_t *t_base = NULL;

    if ((ev) && (ev->ev_base)) {
        t_base = ev->ev_base;
    } else {
        return -1;
    }
    // create head
    header.len = size;
    header.type = VIDEO_DATA;
    header.format = info->format;

    header.metadata.pic_i.width = info->width;
    header.metadata.pic_i.height = info->height;
    header.metadata.pic_i.stride = info->stride;
    header.metadata.pic_i.frame_plane = info->chn_id;
    header.metadata.pic_i.code_type = info->code_type;
    header.packinfo.r_i.frame_id = info->frame_id;
    header.packinfo.r_i.pipe_id = info->pipe_id;
    header.packinfo.r_i.chn_id = info->chn_id;

    header.header_start = TOOL_HEADER_START_N;
    header.header_check1 = TOOL_HEADER_CHECK1_N;
    header.header_check2 = 0;
    header.header_end = TOOL_HEADER_END_N;
    header.header_crc = 0;
    header.chip_version = TOOL_VERSION;

    ret = send_data_to_pc_full_bd(t_base, &header, ptr, size, NULL, 0, NULL, 0, NULL, 0);

    return ret;
}

int32_t hb_tool_used_define_pic(tool_event_t * ev, cmd_header_new_t *info, void *ptr, uint32_t size)
{
    int32_t ret = 0;
    tool_base_t *t_base = NULL;

    if ((ev) && (ev->ev_base)) {
        t_base = ev->ev_base;
    } else {
        return -1;
    }

    // create head
    info->header_start = TOOL_HEADER_START_N;
    info->header_check1 = TOOL_HEADER_CHECK1_N;
    info->header_check2 = 0;
    info->header_end = TOOL_HEADER_END_N;
    info->header_crc = 0;
    info->chip_version = TOOL_VERSION;

    ret = send_data_to_pc_full_bd(t_base, info, ptr, size, NULL, 0, NULL, 0, NULL, 0);

    return ret;
}

int32_t hb_tool_event_enable(tool_event_t * ev, uint32_t event)
{
    int32_t ret = 0;
    uint32_t flag = 0;
    tool_base_t *t_base = NULL;
    if (ev) {
        t_base = ev->ev_base;
        if (t_base) {
            flag = t_base->cb_param.cb_flag;
            flag = flag | event;
            t_base->cb_param.cb_flag = flag;
        }
    }

    return ret;
}

int32_t hb_tool_event_disable(tool_event_t * ev, uint32_t event)
{
    int32_t ret = 0;
    uint32_t flag = 0;
    tool_base_t *t_base = NULL;
    if (ev) {
        t_base = ev->ev_base;
        if (t_base) {
            flag = t_base->cb_param.cb_flag;
            event = ~event;
            flag = flag & event;
            t_base->cb_param.cb_flag = flag;
        }
    }

    return ret;
}

void hb_tool_event_setcb(tool_event_t * ev, hb_reg_ctrl_func regcb, hb_api_ctrl_func apicb,
    hb_calib_ctrl_func calibcb, hb_common_ctrl_func commcb, void *cbarg)
{
    tool_base_t *t_base = NULL;
    if (ev) {
        t_base = ev->ev_base;
        if (t_base) {
            t_base->event.cbarg = cbarg;
            t_base->event.regcb = regcb;
            t_base->event.apicb = apicb;
            t_base->event.calibcb = calibcb;
            t_base->event.commcb = commcb;
        }
    }
}
