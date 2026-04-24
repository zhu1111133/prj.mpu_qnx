/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file       camera_lib.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version    1.0
/// @remarks    Camera library extracted from camera_sample.c

#include "camera_lib.hpp"

#if defined(__linux__)
#include <sys/prctl.h>
#endif

#define CAMLIB_PR_FMT(fmt) "[camera_lib]:" fmt
#define camlib_pr_raw(fmt, ...)  fprintf(stdout, fmt, ##__VA_ARGS__)
#define camlib_pr_info(fmt, ...) fprintf(stdout, CAMLIB_PR_FMT(fmt), ##__VA_ARGS__)
#define camlib_pr_err(fmt, ...)  fprintf(stderr, CAMLIB_PR_FMT(fmt), ##__VA_ARGS__)

/// Static const data arrays
static const char* s_vio_types[HB_VIO_DATA_TYPE_MAX] = {
        "DS0",
        "DS1",
        "DS2",
        "DS3",
        "DS4",
        "US",
        "PYM_FB",
        "PYM_DATA",
        "SIF_DATA",
        "SIF_RAW",
        "SIF_YUV",
        "ISP_YUV",
        "GDC",
        "GDC1",
        "IARWB",
        "GDC_FB",
        "GDC1_FB",
        "PYM_LAYER",
        "MD_DATA",
        "ISP_RAW",
        "PYM_COMM",
        "PYM_DATA_V2",
        "PYM_DATA_V3",
        "CIM_FB",
        "CIM_RAW",
        "CIM_YUV",
        "CIM_ROI",
        "EMBED_DATA",
        "EMBED_INFO",
};

static const CAM_DATA_TYPE_E s_cam_type[] = {
        HB_CAM_RAW_DATA,
        HB_CAM_YUV_DATA,
        HB_CAM_ROI_DATA,
        HB_CAM_EMB_DATA,
        HB_CAM_EMB_INFO,
};

static const char* s_vio_filetypes[HB_VIO_DATA_TYPE_MAX] = {
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "raw",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "raw",
        "yuv",
        "yuv",
        "yuv",
        "yuv",
        "raw",
        "yuv",
        "roi",
        "emb",
        "einfo",
};

/// Static instance pointer for callbacks without user context
CameraLib* CameraLib::s_activeInstance = nullptr;

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

CameraLib::CameraLib()
        : run_time(-1)
        , end_time(0)
        , cam_cfg_file("./hb_j6dev.json")
        , vio_cfg_file("./vpm_config.json")
        , cam_resetmask(0)
        , cam_reset_time(1)
        , cam_reset_max(-1)
        , cam_goodmask(-1)
        , cam_diag_event(0)
        , vflow_pipe(0)
        , vflow_mask(0)
        , vflow_tbit(0)
        , vflow_type(0x1 << HB_VIO_CIM_RAW_DATA)
        , vflow_timeout(0)
        , vflow_dump(0)
        , vflow_dmax(0)
        , vflow_dadd(0)
        , vflow_log(1)
#ifdef ENABLE_HBPLAYER
        , vflow_show(0)
        , vflow_show_port(0)
        , vflow_show_event(nullptr)
#endif
{
        memset(vflow_type_pipe, 0, sizeof(vflow_type_pipe));
        memset(vflow_works, 0, sizeof(vflow_works));
        memset(&camrst_work, 0, sizeof(camrst_work));
        s_activeInstance = this;
}

CameraLib::~CameraLib()
{
        if (s_activeInstance == this) {
                s_activeInstance = nullptr;
        }
}

// ---------------------------------------------------------------------------
// Core utility
// ---------------------------------------------------------------------------

int32_t CameraLib::checkEnd()
{
        time_t now = time(nullptr);
        return !((run_time < 0) || ((now > end_time) && (run_time > 0)));
}

int32_t CameraLib::timeCostMs(struct timeval* start, struct timeval* end)
{
        int32_t time_ms = -1;
        time_ms = ((end->tv_sec * 1000 + end->tv_usec / 1000) -
                   (start->tv_sec * 1000 + start->tv_usec / 1000));
        return time_ms;
}

// ---------------------------------------------------------------------------
// VFlow pipe management
// ---------------------------------------------------------------------------

int32_t CameraLib::vflowPipeGood(int32_t pipe)
{
        return (vflow_mask & (0x1 << pipe)) ? 1 : 0;
}

int32_t CameraLib::vflowPipeIsValid(int32_t pipe)
{
        if (cam_goodmask != -1)
                return ((cam_goodmask & (0x1 << pipe))) ? 1 : 0;
        else
                return (vflow_mask & (0x1 << pipe)) ? 1 : 0;
}

int32_t CameraLib::vflowPipeTypeIsEnable(int32_t pipe, int32_t type)
{
        int32_t i;

        if (pipe < 0) {
                if (vflow_type != 0)
                        return 1;
                for (i = 0; i < (int32_t)HB_CAM_PIPELINE_MAX; i++) {
                        if (vflow_type_pipe[i] != 0)
                                return 1;
                }
                return 0;
        }

        if (pipe < (int32_t)HB_CAM_PIPELINE_MAX) {
                if (vflow_type_pipe[pipe] != 0)
                        return ((vflow_type_pipe[pipe] & (0x1 << type)) != 0) ? 1 : 0;
                else
                        return ((vflow_type & (0x1 << type)) != 0) ? 1 : 0;
        }
        return 0;
}

void CameraLib::vflowMaskAutoget()
{
        uint32_t i;

        if (vflow_mask != 0)
                return;
        if (vflow_pipe != 0) {
                vflow_mask = (0x1 << vflow_pipe) - 1;
                return;
        }

        /**
         * Note: prohibition of use in app.
         *       only for convenient use of sample test use.
         **/
        extern void* g_pipeline[HB_CAM_PIPELINE_MAX];
        for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
                if (g_pipeline[i] != nullptr) {
                        vflow_pipe++;
                        vflow_mask |= (0x1 << i);
                }
        }
        if (cam_goodmask) {
                camlib_pr_info("  auto get %d pipe mask 0x%x good 0x%x\n", vflow_pipe, vflow_mask, cam_goodmask);
        } else {
                camlib_pr_info("  auto get %d pipe mask 0x%x\n", vflow_pipe, vflow_mask);
        }
}

// ---------------------------------------------------------------------------
// VFlow lifecycle
// ---------------------------------------------------------------------------

int32_t CameraLib::vflowStartAll()
{
        int32_t ret = 0;
        uint32_t i;

        if (vio_cfg_file == nullptr)
                return ret;

        for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
                if (vflowPipeIsValid(i)) {
                        camlib_pr_info("hb_vio_start_pipeline(%d) ...\n", i);
                        ret = hb_vio_start_pipeline(i);
                        if (ret < 0) {
                                while (i > 0) {
                                        i--;
                                        if (vflowPipeIsValid(i))
                                                (void)hb_vio_stop_pipeline(i);
                                }
                                break;
                        }
                }
        }
        return ret;
}

void CameraLib::vflowStopAll()
{
        uint32_t i;
        if (vio_cfg_file == nullptr)
                return;

        for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
                if (vflowPipeIsValid(i)) {
                        camlib_pr_info("hb_vio_stop_pipeline(%d) ...\n", i);
                        (void)hb_vio_stop_pipeline(i);
                }
        }
}

int32_t CameraLib::vflowShowInit()
{
        int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
        if (vflow_show != 0) {
                camlib_pr_info("hb_tool_start_transfer(%d:%d) ...\n",
                        vflow_show_port, (vflow_show_port) ? vflow_show_port : DEFAULT_PORT);
                vflow_show_event = hb_tool_start_transfer(vflow_show_port);
                if (vflow_show_event != nullptr) {
                        hb_tool_event_setcb(vflow_show_event, nullptr, nullptr, nullptr, nullptr, nullptr);
                        ret = 0;
                } else {
                        ret = -1;
                }
        }
#endif

        return ret;
}

int32_t CameraLib::vflowShowExit()
{
        int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
        if ((vflow_show != 0) && (vflow_show_event != nullptr)) {
                hb_tool_stop_transfer(vflow_show_event);
        }
#endif

        return ret;
}

int32_t CameraLib::vflowShowImg(CamLibVflowWork* vfw, CamLibVflowImg* img)
{
        int32_t ret = 0;

#ifdef ENABLE_HBPLAYER
        pic_info_t sinfo = { 0 };
        const char* ntype = "unknown";
        uint64_t size = 0;
        uint32_t type = img->type;
        image_info_t* info;
        address_info_t* addr;
        uint32_t plane_cnt, i;
        void* plane_addr[HB_VIO_BUFFER_MAX_PLANES];
        uint64_t plane_size[HB_VIO_BUFFER_MAX_PLANES];

        if ((vfw == nullptr) || (img == nullptr))
                return -1;
        if (vflow_show_event == nullptr)
                return 0;

        if (type == HB_VIO_EMBED_INFO) {
                return 0;
        } else {
                if (type == HB_VIO_PYM_DATA_V3) {
                        info = &img->data.pym_v3_buf.pym_img_info;
                        addr = &img->data.pym_v3_buf.ds_out[0];
                } else {
                        info = &img->data.vio_buf.img_info;
                        addr = &img->data.vio_buf.img_addr;
                }
                plane_cnt = info->planeCount;
                for (i = 0u; i < info->planeCount; i++) {
                        plane_addr[i] = addr->addr[i];
                        plane_size[i] = addr->stride_size * addr->height;
                        if (i > 0)
                                plane_size[i] = plane_size[i] / 2;
                        size += plane_size[i];
                }
        }
        if (size == 0u) {
                return 0;
        }

        sinfo.pipe_id = vfw->flow_id;
        sinfo.frame_id = info->frame_id;
        sinfo.width = addr->width;
        sinfo.height = addr->height;
        sinfo.stride = addr->stride_size;
        if (strcmp(s_vio_filetypes[type], "yuv") == 0) {
                sinfo.type = YUV_DATA;
                sinfo.frame_id = info->frame_id;
                sinfo.format = YUVNV12;
                ntype = "yuv420";

                if ((plane_cnt < 2) ||
                    (plane_addr[0] == nullptr) || (plane_addr[1] == nullptr) ||
                    (plane_size[0] == 0) || (plane_size[1] == 0)) {
                        camlib_pr_err("%s flow%d format 0x%x yuv frame %d buf error: %d plane: %p/0x%lx %p/0x%lx\n",
                                __func__, vfw->flow_id, info->img_format, info->frame_id, plane_cnt,
                                plane_addr[0], plane_size[0], plane_addr[1], plane_size[1]);
                        return -1;
                }
                size = plane_size[0] + plane_size[1];
                ret = hb_tool_send_yuv_pic(vflow_show_event, &sinfo,
                        plane_addr[0], plane_size[0], plane_addr[1], plane_size[1], nullptr, 0);
        } else {
                sinfo.type = RAW_DATA;
                sinfo.format = RAW_12;
                ntype = "raw12";

                if ((plane_cnt < 1) ||
                    (plane_addr[0] == nullptr) || (plane_size[0] == 0)) {
                        camlib_pr_err("%s flow%d format 0x%x raw frame %d buf error: %d plane: %p/0x%lx\n",
                                __func__, vfw->flow_id, info->img_format, info->frame_id, plane_cnt,
                                plane_addr[0], plane_size[0]);
                        return -1;
                }
                size = plane_size[0];
                ret = hb_tool_send_raw_pic(vflow_show_event, &sinfo,
                        plane_addr[0], plane_size[0], nullptr, 0);
        }

        if (vfw->flow_log & (0x1 << CAMERA_LIB_VFLOW_LOG_SHOW)) {
                if (ret == 0)
                        camlib_pr_info("send %s flow%d f%d: %dx%d size %lu\n",
                                ntype, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size);
                else
                        camlib_pr_err("send %s flow%d f%d: %dx%d size %lu error %d\n",
                                ntype, sinfo.pipe_id, sinfo.frame_id, sinfo.width, sinfo.height, size, ret);
        }
#else
        (void)vfw;
        (void)img;
#endif

        return ret;
}

int32_t CameraLib::vflowRunInit()
{
        int32_t ret = 0;
        uint32_t i, j;
        CamLibVflowWork* vfw;

        if ((vio_cfg_file == nullptr) || (!vflowPipeTypeIsEnable(-1, 0)))
                return ret;

        for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
                if (!vflowPipeGood(i))
                        continue;
                for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
                        if (!vflowPipeTypeIsEnable(i, j))
                                continue;
                        vfw = &vflow_works[i][j];
                        vfw->flow_id = i;
                        vfw->flow_type = j;
                        vfw->flow_dump = vflow_dump;
                        vfw->flow_dmax = vflow_dmax;
                        vfw->flow_dadd = vflow_dadd;
                        vfw->flow_log = vflow_log;
                        vfw->owner = this;
#ifdef ENABLE_HBPLAYER
                        vfw->flow_show = vflow_show;
#endif
                        ret = pthread_create(&vfw->flow_thid, nullptr,
                                vflowFrameThreadEntry, vfw);
                        if (ret < 0) {
                                vflowRunExit();
                                return ret;
                        }
                        vfw->th_create = 1;
                }
        }
        return ret;
}

void CameraLib::vflowRunExit()
{
        uint32_t i, j;
        CamLibVflowWork* vfw;

        if ((vio_cfg_file == nullptr) || (!vflowPipeTypeIsEnable(-1, 0)))
                return;

        for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
                if (!vflowPipeIsValid(i))
                        continue;
                for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
                        if (!vflowPipeTypeIsEnable(i, j))
                                continue;
                        vfw = &vflow_works[i][j];
                        if (vfw->th_create == 1) {
                                vfw->th_create = 2;
                                pthread_join(vfw->flow_thid, nullptr);
                        }
                }
        }
}

int32_t CameraLib::vflowRunResult()
{
        int32_t ret = 0;
        uint32_t i, j;
        CamLibVflowWork* vfw;

        if ((vio_cfg_file == nullptr) || (!vflowPipeTypeIsEnable(-1, 0)))
                return ret;

        for (i = 0u; i < HB_CAM_PIPELINE_MAX; i++) {
                if (!vflowPipeIsValid(i))
                        continue;
                for (j = 0; j < HB_VIO_DATA_TYPE_MAX; j++) {
                        if (!vflowPipeTypeIsEnable(i, j))
                                continue;
                        vfw = &vflow_works[i][j];
                        if (vfw->frame_err > 0) {
                                camlib_pr_err("camera flow%d:t%d-%s error %d\n",
                                        i, j, s_vio_types[j], vfw->frame_err);
                                ret--;
                        }
                }
        }
        return ret;
}

// ---------------------------------------------------------------------------
// Image operations
// ---------------------------------------------------------------------------

int32_t CameraLib::vflowImgGet(CamLibVflowWork* vfw, CamLibVflowImg* img)
{
        int32_t ret;
        int32_t flow_id = vfw->flow_id;
        uint32_t type = (uint32_t)vfw->flow_type;
        const char* gfun_name;

        if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
                gfun_name = "hb_cam_get_data";
                ret = hb_cam_get_data(flow_id, s_cam_type[type - HB_VIO_CIM_RAW_DATA], &img->data);
        } else {
                gfun_name = "hb_vio_get_data";
                ret = hb_vio_get_data(flow_id, (VIO_DATA_TYPE_E)type, &img->data);
        }
        if (ret < 0) {
                camlib_pr_err("%s(%d, %d:%s) error %d\n", gfun_name, flow_id, type, s_vio_types[type], ret);
                vfw->frame_err++;
                return ret;
        }
        img->type = type;

        return ret;
}

void CameraLib::vflowImgFree(CamLibVflowWork* vfw, CamLibVflowImg* img)
{
        int32_t flow_id = vfw->flow_id;
        uint32_t type = img->type;

        if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
                (void)hb_cam_free_data(flow_id, s_cam_type[type - HB_VIO_CIM_RAW_DATA], &img->data);
        } else if ((type >= HB_VIO_IPU_DS0_DATA) && (type <= HB_VIO_IPU_US_DATA)) {
                (void)hb_vio_free_ipubuf(flow_id, &img->data.vio_buf);
        } else {
                switch (type) {
                case HB_VIO_ISP_YUV_DATA:
                case HB_VIO_ISP_RAW_DATA:
                        (void)hb_vio_free_ispbuf(flow_id, &img->data.vio_buf);
                        break;
                case HB_VIO_GDC_DATA:
                case HB_VIO_GDC1_DATA:
                case HB_VIO_GDC_FEEDBACK_SRC_DATA:
                case HB_VIO_GDC1_FEEDBACK_SRC_DATA:
                        (void)hb_vio_free_gdcbuf(flow_id, &img->data.vio_buf);
                        break;
                case HB_VIO_PYM_FEEDBACK_SRC_DATA:
                case HB_VIO_PYM_DATA:
                case HB_VIO_PYM_LAYER_DATA:
                case HB_VIO_PYM_COMMON_DATA:
                case HB_VIO_PYM_DATA_V2:
                case HB_VIO_PYM_DATA_V3:
                default:
                        (void)hb_vio_free_pymbuf(flow_id, (VIO_DATA_TYPE_E)type, &img->data);
                }
        }
}

void CameraLib::vflowImgBaseInfo(CamLibVflowWork* vfw, CamLibVflowImg* img,
                                  uint32_t* id, uint64_t* ts, uint32_t* w, uint32_t* h)
{
        uint32_t type = img->type;
        (void)vfw;

        if (type == HB_VIO_EMBED_INFO) {
                *id = img->data.embed_info.frame_id;
                *ts = img->data.embed_info.time_stamp;
                *w = img->data.embed_info.width;
                *h = img->data.embed_info.height;
        } else if (type == HB_VIO_PYM_DATA_V3) {
                *id = img->data.pym_v3_buf.pym_img_info.frame_id;
                *ts = img->data.pym_v3_buf.pym_img_info.time_stamp;
                *w = img->data.pym_v3_buf.ds_out[0].width;
                *h = img->data.pym_v3_buf.ds_out[0].height;
        } else {
                *id = img->data.vio_buf.img_info.frame_id;
                *ts = img->data.vio_buf.img_info.time_stamp;
                *w = img->data.vio_buf.img_addr.width;
                *h = img->data.vio_buf.img_addr.height;
        }
}

void CameraLib::vflowImgInfo(CamLibVflowWork* vfw, CamLibVflowImg* img)
{
        uint32_t type = img->type;
        image_info_t* info;
        embed_data_info_t* einfo;

        if (type == HB_VIO_EMBED_INFO) {
                einfo = &img->data.embed_info;
                camlib_pr_info("[%ld.%06ld] flow%d:%s f%d: exp %d temp %d ts %lu.%03lu.%03lu\n",
                        einfo->tv.tv_sec, einfo->tv.tv_usec, vfw->flow_id, s_vio_types[vfw->flow_type],
                        einfo->frame_count, einfo->exposure, einfo->temperature,
                        ts2s(einfo->time_stamp), ts2us(einfo->time_stamp) / 1000UL, ts2us(einfo->time_stamp) % 1000UL);
                return;
        }

        if (type == HB_VIO_PYM_DATA_V3)
                info = &img->data.pym_v3_buf.pym_img_info;
        else
                info = &img->data.vio_buf.img_info;
        camlib_pr_info("[%ld.%06ld] flow%d:%s f%d: buffer %d format %d ts %lu.%03lu.%03lu\n",
                info->tv.tv_sec, info->tv.tv_usec, vfw->flow_id, s_vio_types[vfw->flow_type],
                info->frame_id, info->buf_index, info->img_format,
                ts2s(info->time_stamp), ts2us(info->time_stamp) / 1000UL, ts2us(info->time_stamp) % 1000UL);
}

void CameraLib::vflowImgDetail(CamLibVflowWork* vfw, CamLibVflowImg* img)
{
        uint32_t i;
        uint32_t type = img->type;
        image_info_t* info;
        embed_data_info_t* einfo;
        address_info_t* addr;

        if (type == HB_VIO_EMBED_INFO) {
                einfo = &img->data.embed_info;
                camlib_pr_info("    flow%d:%s f%d: %dx%d exp %d temp %d state %d\n",
                        vfw->flow_id, s_vio_types[vfw->flow_type],
                        einfo->frame_count, einfo->width, einfo->height, einfo->exposure, einfo->temperature,
                        einfo->check_state);
                for (i = 0u; i < einfo->num_exp; i++) {
                        camlib_pr_info("    flow%d:%s f%d: exp %d: %d\n",
                                vfw->flow_id, s_vio_types[vfw->flow_type], einfo->frame_count, i, einfo->exposures[i]);
                }
                for (i = 0u; i < einfo->num_temp; i++) {
                        camlib_pr_info("    flow%d:%s f%d: temp %d: %d\n",
                                vfw->flow_id, s_vio_types[vfw->flow_type], einfo->frame_count, i, einfo->temperatures[i]);
                }
                return;
        }

        if (type == HB_VIO_PYM_DATA_V3) {
                info = &img->data.pym_v3_buf.pym_img_info;
                addr = &img->data.pym_v3_buf.ds_out[0];
        } else {
                info = &img->data.vio_buf.img_info;
                addr = &img->data.vio_buf.img_addr;
        }

        camlib_pr_info("    flow%d:%s f%d: %dx%d stride %d format %d plane %d\n",
                vfw->flow_id, s_vio_types[vfw->flow_type],
                info->frame_id, addr->width, addr->height, addr->stride_size,
                info->img_format, info->planeCount);
        for (i = 0u; i < info->planeCount; i++) {
                camlib_pr_info("    flow%d:%s f%d: plane %d: fd %d vaddr %p paddr 0x%lx\n",
                        vfw->flow_id, s_vio_types[vfw->flow_type],
                        info->frame_id, i, addr->fd[i],
                        addr->addr[i], addr->paddr[i]);
        }
}

int32_t CameraLib::vflowImgDump(char* filename, CamLibVflowImg* img)
{
        FILE* fd;
        uint64_t size = 0u;
        char* buffer;
        uint32_t i;
        uint32_t type = img->type;
        image_info_t* info;
        embed_data_info_t* einfo;
        address_info_t* addr;
        uint32_t plane_cnt;
        void* plane_addr[HB_VIO_BUFFER_MAX_PLANES];
        uint32_t plane_size[HB_VIO_BUFFER_MAX_PLANES];

        if (!img || !filename)
                return -1;

        if (type == HB_VIO_EMBED_INFO) {
                einfo = &img->data.embed_info;
                plane_cnt = 1u;
                plane_addr[0] = einfo;
                plane_size[0] = sizeof(embed_data_info_t);
                size = plane_size[0];
        } else {
                if (type == HB_VIO_PYM_DATA_V3) {
                        info = &img->data.pym_v3_buf.pym_img_info;
                        addr = &img->data.pym_v3_buf.ds_out[0];
                } else {
                        info = &img->data.vio_buf.img_info;
                        addr = &img->data.vio_buf.img_addr;
                }
                plane_cnt = info->planeCount;
                for (i = 0u; i < info->planeCount; i++) {
                        plane_addr[i] = addr->addr[i];
                        plane_size[i] = addr->stride_size * addr->height;
                        if (i > 0)
                                plane_size[i] = plane_size[i] / 2;
                        size += plane_size[i];
                }
        }

        if ((plane_cnt == 0u) || (size == 0u))
                return 0;

        buffer = (char*)malloc(size);
        if (buffer == nullptr) {
                camlib_pr_err("dump %s malloc failed", filename);
                return -1;
        }

        fd = fopen(filename, "w+");
        if (fd == nullptr) {
                camlib_pr_err("dump %s open failed", filename);
                free(buffer);
                return -1;
        }

        size = 0;
        for (i = 0u; i < plane_cnt; i++) {
                memcpy(&buffer[size], plane_addr[i], plane_size[i]);
                size += plane_size[i];
        }

        fflush(stdout);

        size_t bytesWritten = fwrite(buffer, 1, size, fd);
        if (bytesWritten != size) {
                if (ferror(fd)) {
                        camlib_pr_info("Error occurred during fwrite()! Error message: %s. Bytes written: %zu.",
                                strerror(errno), bytesWritten);
                } else if (feof(fd)) {
                        camlib_pr_info("EOF during fwrite()!");
                } else {
                        camlib_pr_info("Unknown error occurred during fwrite()!");
                }
        }

        fflush(fd);
        fclose(fd);
        free(buffer);

        camlib_pr_info("dump %s size %ld done\n", filename, size);
        return 0;
}

// ---------------------------------------------------------------------------
// Frame processing
// ---------------------------------------------------------------------------

int32_t CameraLib::vflowFrameDo(CamLibVflowWork* vfw)
{
        int32_t ret, dump = 0;
        CamLibVflowImg img;
        memset(&img, 0, sizeof(img));
        int32_t flow_id = vfw->flow_id;
        uint32_t type = (uint32_t)vfw->flow_type;
        char dump_name[128];
        int32_t tsdiff = 0;
        uint32_t id = 0u, w = 0u, h = 0u;
        uint64_t tslast = 0ul, ts = 0ul;

        /* get */
        ret = vflowImgGet(vfw, &img);
        if (ret < 0) {
                vfw->frame_err++;
                cameraResetDo(vfw->flow_id);
                return ret;
        }

        /* base info */
        vflowImgBaseInfo(vfw, &img, &id, &ts, &w, &h);
        vfw->frame_cntall++;
        vfw->frame_cntfps++;
        tslast = (vfw->ts_last) ? vfw->ts_last : ts;
        vfw->ts_last = ts;

        /* get show */
        if (vfw->flow_log & (0x1 << CAMERA_LIB_VFLOW_LOG_GET)) {
                tsdiff = tsDiff(tslast, ts);
                camlib_pr_info("camera flow%d:t%d-%s get: ts %lu.%06lu (+%d %.3fms) id %d\n",
                        flow_id, type, s_vio_types[type], ts2s(ts), ts2us(ts),
                        tsdiff, (ts2us(tsdiff) / 1000.0), id);
        }
        /* info show */
        if (vfw->flow_log & (0x1 << CAMERA_LIB_VFLOW_LOG_INFO)) {
                vflowImgInfo(vfw, &img);
        }
        /* detail show */
        if (vfw->flow_log & (0x1 << CAMERA_LIB_VFLOW_LOG_DETAIL)) {
                vflowImgDetail(vfw, &img);
        }
        /* dump */
        if (vfw->flow_dump) {
                if ((vfw->flow_dadd) && ((vfw->frame_cntall % vfw->flow_dadd) == 0)) {
                        dump = 1;
                }
                if ((vfw->flow_dmax) && (vfw->frame_dump < vfw->flow_dmax)) {
                        dump = 1;
                }
                if (dump) {
                        snprintf(dump_name, sizeof(dump_name), "p%d_cam_%s_%dx%d_d%d_f%u_t%lu.%lu.%s",
                                vfw->flow_id, s_vio_types[type], w, h,
                                vfw->frame_dump, id, ts2s(ts), ts2us(ts), s_vio_filetypes[type]);
                        vflowImgDump(dump_name, &img);
                        vfw->frame_dump++;
                }
        }
        /* show */
        if (vfw->flow_show) {
                if ((vfw->frame_cntall % vfw->flow_show) == 0)
                        vflowShowImg(vfw, &img);
        }
        /* free */
        vflowImgFree(vfw, &img);

        return ret;
}

// ---------------------------------------------------------------------------
// Thread entry points (static, for pthread compatibility)
// ---------------------------------------------------------------------------

void* CameraLib::vflowFrameThreadEntry(void* arg)
{
        CamLibVflowWork* vfw = (CamLibVflowWork*)arg;
        if ((vfw == nullptr) || (vfw->owner == nullptr) ||
            ((uint32_t)vfw->flow_id >= HB_CAM_PIPELINE_MAX)) {
                return nullptr;
        }

        CameraLib* self = vfw->owner;
        int32_t ret, good = 1;
        float fps;
        struct timeval last, now;
        char tname[32];

        snprintf(tname, sizeof(tname), "cam%d:%s", vfw->flow_id, s_vio_types[vfw->flow_type]);
        pthread_setname_np(0, tname);

        camlib_pr_info("thread %s work\n", tname);
        gettimeofday(&last, nullptr);
        while (self->checkEnd() && (vfw->th_create <= 1)) {
                if (!self->vflowPipeIsValid(vfw->flow_id)) {
                        if (good == 1) {
                                camlib_pr_info("camera flow%d:o%d-%s not good: break\n",
                                        vfw->flow_id, vfw->flow_type, s_vio_types[vfw->flow_type]);
                                good = 0;
                        }
                        usleep(50 * 1000);
                        continue;
                }
                if (good == 0) {
                        camlib_pr_info("camera flow%d:o%d-%s as good: continue\n",
                                vfw->flow_id, vfw->flow_type, s_vio_types[vfw->flow_type]);
                        good = 1;
                }
                ret = self->vflowFrameDo(vfw);
                if (ret < 0) {
                        if ((ret == (-HB_VIO_VIN_TYPE_MISSMATCH)) || (ret == (-HB_VIO_INVALID_DATATYPE))) {
                                camlib_pr_err("camera flow%d:t%d-%s type mismatch\n",
                                        vfw->flow_id, vfw->flow_type, s_vio_types[vfw->flow_type]);
                                break;
                        }
                        usleep(1 * 1000);
                        continue;
                }
                /* fps cal and show */
                gettimeofday(&now, nullptr);
                if (self->timeCostMs(&last, &now) >= (CAMERA_LIB_FPS_TIMER_MS - 1)) {
                        memcpy(&last, &now, sizeof(struct timeval));
                        fps = vfw->frame_cntfps / (CAMERA_LIB_FPS_TIMER_MS / 1000.0);
                        vfw->frame_cntfps = 0;
                        if (vfw->flow_log & (0x1 << CAMERA_LIB_VFLOW_LOG_FPS))
                                camlib_pr_info("camera flow%d:t%d-%s frame %d: fps %.2f\n",
                                        vfw->flow_id, vfw->flow_type, s_vio_types[vfw->flow_type],
                                        vfw->frame_cntall, fps);
                }
        }

        vfw->th_create = 0;
        camlib_pr_info("thread %s exit\n", tname);

        return nullptr;
}

void* CameraLib::cameraResetThreadEntry(void* arg)
{
        CamLibResetWork* rst = (CamLibResetWork*)arg;
        if ((rst == nullptr) || (rst->owner == nullptr)) {
                return nullptr;
        }

        CameraLib* self = rst->owner;
        int32_t ret, reset_do, cnt = 0;
        uint32_t i;
        char tname[32];

        snprintf(tname, sizeof(tname), "camrst:0x%x", rst->reset_mask);
#if defined(__linux__)
        prctl(PR_SET_NAME, tname);
#else
        pthread_setname_np(0, tname);
#endif

        camlib_pr_info("thread %s work\n", tname);
        reset_do = (rst->reset_mask & ~(rst->reset_done));
        camlib_pr_info("thread %s work, reset_do = %#x, cam_reset_max = %d\n", tname, reset_do, self->cam_reset_max);
        while (self->checkEnd() && (rst->th_create <= 1) && (reset_do != 0) &&
               ((self->cam_reset_max < 0) || (cnt < self->cam_reset_max))) {
                for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
                        if ((reset_do & 0x1) != 0) {
                                camlib_pr_info("hb_cam_reset(%d) %d ...\n", i, cnt);
                                ret = hb_cam_reset(i);
                                if (ret < 0) {
                                        camlib_pr_info("hb_cam_reset(%d) %d ret %d\n", i, cnt, ret);
                                } else {
                                        camlib_pr_info("hb_vio_start_pipeline(%d) ...\n", i);
                                        ret = hb_vio_start_pipeline(i);
                                        if (ret < 0)
                                                camlib_pr_info("hb_vio_start_pipeline(%d) ret %d\n", i, ret);
                                }
                                if (ret == 0) {
                                        camlib_pr_info("hb_cam_reset(%d) %d to good\n", i, cnt);
                                        rst->reset_done |= (0x1 << i);
                                        self->cam_goodmask |= (0x1 << i);
                                }
                        }
                        reset_do >>= 1;
                        if (reset_do == 0)
                                break;
                }
                reset_do = (rst->reset_mask & ~(rst->reset_done));
                if (reset_do != 0)
                        usleep(self->cam_reset_time * 1000 * 1000);
                cnt++;
        }

        rst->th_create = 0;
        camlib_pr_info("thread %s %d done 0x%x exit\n", tname, cnt, rst->reset_done);

        return nullptr;
}

// ---------------------------------------------------------------------------
// Camera reset
// ---------------------------------------------------------------------------

void CameraLib::cameraResetDo(int32_t flow_id)
{
        int32_t ret;
        camera_staus_t status = { 0 };

        if ((cam_resetmask & (0x1 << flow_id)) == 0)
                return;

        ret = hb_cam_get_status(flow_id, &status);
        if (ret == 0) {
                camlib_pr_info("camera flow%d status: %s %s %s %s%s %s\n",
                        flow_id, (status.inited) ? "inited" : "deinit",
                        (status.started) ? "started" : "stoped",
                        (status.diag_enable) ? "diag" : "no diag",
                        (status.recov_enable) ? "recov" : "no recov",
                        (status.recov_enable) ? ((status.link_status) ? " link up" : " link down") : "",
                        (status.recov_enable && status.recoving) ? "recoving wait" : "reset");
                if (status.recov_enable && status.recoving)
                        return;
                camlib_pr_info("hbn_camera_reset(%d) ...\n", flow_id);
                ret = hb_cam_reset(flow_id);
                if (ret < 0) {
                        camlib_pr_info("hbn_camera_reset(%d) ret %d\n", flow_id, ret);
                }
        }
}

int32_t CameraLib::cameraResetInit()
{
        int32_t ret = 0;
        int32_t reset_mask = 0;

        camlib_pr_info("1 vflow_mask = %#x...cam_goodmask = %#x, cam_resetmask = %#x,reset_mask = %d\n",
                vflow_mask, cam_goodmask, cam_resetmask, reset_mask);
        if (cam_resetmask == 0)
                return 0;

        if (cam_goodmask < 0)
                return 0;

        reset_mask = vflow_mask & (~cam_goodmask) & cam_resetmask;
        if (reset_mask == 0)
                return 0;
        camlib_pr_info("vflow_mask = %#x...cam_goodmask = %#x, cam_resetmask = %#x,reset_mask = %d\n",
                vflow_mask, cam_goodmask, cam_resetmask, reset_mask);

        camrst_work.reset_mask = reset_mask;
        camrst_work.reset_done = 0;
        camrst_work.owner = this;
        ret = pthread_create(&camrst_work.reset_thid, nullptr,
                cameraResetThreadEntry, &camrst_work);
        if (ret < 0) {
                return ret;
        }
        camrst_work.th_create = 1;
        return ret;
}

void CameraLib::cameraResetExit()
{
        if (cam_resetmask == 0)
                return;

        if (camrst_work.th_create == 1) {
                camrst_work.th_create = 2;
                pthread_join(camrst_work.reset_thid, nullptr);
        }
}

// ---------------------------------------------------------------------------
// Diagnostics
// ---------------------------------------------------------------------------

void CameraLib::cameraDiagEventCallbackStatic(cam_event_t* fault_info)
{
        if (fault_info == nullptr) {
                camlib_pr_err("** camera event cb: fault_info NULL\n");
                return;
        }
        camlib_pr_info("** p%d %s event: module_id=0x%04x event_id=0x%04x status=%d\n",
                fault_info->port, (fault_info->event_type == HB_CAM_EVENT_DIAG) ? "diag" : "unknown",
                fault_info->module_id, fault_info->event_id, fault_info->status);
}

int32_t CameraLib::cameraDiagEventCbInit()
{
        int32_t ret = 0;
        uint32_t i;

        if (!cam_diag_event)
                return 0;

        camlib_pr_info("hb_cam_set_event_callback() ...\n");
        for (i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
                if (!vflowPipeIsValid(i))
                        continue;
                ret = hb_cam_set_event_callback(i, cameraDiagEventCallbackStatic);
                if (ret < 0) {
                        camlib_pr_err("hb_cam_set_event_callback(%d) error %d\n", i, ret);
                        return ret;
                }
        }

        return ret;
}
