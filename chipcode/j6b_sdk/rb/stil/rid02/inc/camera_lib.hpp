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

/// @file       camera_lib.hpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version    1.0
/// @remarks    Camera library extracted from camera_sample.c

#ifndef CAMERA_LIB_HPP
#define CAMERA_LIB_HPP

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <cerrno>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>

#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vpm_common.h"
#include "hb_vio_interface.h"
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#endif

#ifndef HB_CAM_PIPELINE_MAX
#define HB_CAM_PIPELINE_MAX 24u
#endif

#define CAMERA_LIB_FPS_TIMER_MS (1000)

enum CameraLibVflowLog {
        CAMERA_LIB_VFLOW_LOG_FPS,
        CAMERA_LIB_VFLOW_LOG_GET,
        CAMERA_LIB_VFLOW_LOG_INFO,
        CAMERA_LIB_VFLOW_LOG_DETAIL,
        CAMERA_LIB_VFLOW_LOG_SHOW,
};

class CameraLib;

struct CamLibVflowWork {
        pthread_t flow_thid;
        int32_t th_create;
        int32_t flow_id;
        int32_t flow_type;
        int32_t flow_dump;
        int32_t flow_dmax;
        int32_t flow_dadd;
        int32_t flow_log;
        int32_t flow_show;
        int32_t frame_cntall;
        int32_t frame_cntfps;
        int32_t frame_dump;
        int32_t frame_err;
        int64_t ts_last;
        CameraLib* owner;
};

struct CamLibResetWork {
        pthread_t reset_thid;
        int32_t th_create;
        int32_t reset_mask;
        int32_t reset_done;
        CameraLib* owner;
};

union CamLibVflowData {
        hb_vio_buffer_t vio_buf;
        pym_buffer_v3_t pym_v3_buf;
        embed_data_info_t embed_info;
};

struct CamLibVflowImg {
        CamLibVflowData data;
        uint32_t type;
};

class CameraLib {
public:
        CameraLib();
        ~CameraLib();

        /// Configuration (public, matching original global variable style)
        time_t run_time;
        time_t end_time;
        const char* cam_cfg_file;
        const char* vio_cfg_file;
        int32_t cam_resetmask;
        int32_t cam_reset_time;
        int32_t cam_reset_max;
        int32_t cam_goodmask;
        int32_t cam_diag_event;
        int32_t vflow_pipe;
        int32_t vflow_mask;
        int32_t vflow_tbit;
        int32_t vflow_type;
        int32_t vflow_type_pipe[HB_CAM_PIPELINE_MAX];
        int32_t vflow_timeout;
        int32_t vflow_dump;
        int32_t vflow_dmax;
        int32_t vflow_dadd;
        int32_t vflow_log;
        CamLibVflowWork vflow_works[HB_CAM_PIPELINE_MAX][HB_VIO_DATA_TYPE_MAX];
        CamLibResetWork camrst_work;
#ifdef ENABLE_HBPLAYER
        int32_t vflow_show;
        int32_t vflow_show_port;
        tool_event_t* vflow_show_event;
#endif

        /// Core utility
        int32_t checkEnd();
        int32_t timeCostMs(struct timeval* start, struct timeval* end);

        /// Timestamp utilities
#ifdef CAMERA_TS_AS_RTC
        static inline uint64_t ts2rtc(uint64_t ts) {
                return (((ts >> 16) * 32000ul) + (ts & 0xffff));
        }
        static inline uint64_t rtc2us(uint64_t rtc) {
                return (rtc * 1000000ul / 32000ul);
        }
        static inline uint64_t ts2s(uint64_t ts) {
                return (ts >> 16);
        }
        static inline uint64_t ts2us(uint64_t ts) {
                return rtc2us(ts & 0xffff);
        }
        static inline int64_t tsDiff(uint64_t ts_a, uint64_t ts_b) {
                return ((int64_t)ts2rtc(ts_b) - (int64_t)ts2rtc(ts_a));
        }
#else
        static inline uint64_t ts2s(uint64_t ts) {
                return (ts / 1000000000ul);
        }
        static inline uint64_t ts2us(uint64_t ts) {
                return ((ts % 1000000000ul) / 1000ul);
        }
        static inline int64_t tsDiff(uint64_t ts_a, uint64_t ts_b) {
                return (int64_t)(ts_b - ts_a);
        }
#endif

        /// VFlow pipe management
        int32_t vflowPipeGood(int32_t pipe);
        int32_t vflowPipeIsValid(int32_t pipe);
        int32_t vflowPipeTypeIsEnable(int32_t pipe, int32_t type);
        void vflowMaskAutoget();

        /// VFlow lifecycle
        int32_t vflowStartAll();
        void vflowStopAll();
        int32_t vflowShowInit();
        int32_t vflowShowExit();
        int32_t vflowRunInit();
        void vflowRunExit();
        int32_t vflowRunResult();

        /// Image operations
        int32_t vflowImgGet(CamLibVflowWork* vfw, CamLibVflowImg* img);
        void vflowImgFree(CamLibVflowWork* vfw, CamLibVflowImg* img);
        void vflowImgBaseInfo(CamLibVflowWork* vfw, CamLibVflowImg* img,
                              uint32_t* id, uint64_t* ts, uint32_t* w, uint32_t* h);
        void vflowImgInfo(CamLibVflowWork* vfw, CamLibVflowImg* img);
        void vflowImgDetail(CamLibVflowWork* vfw, CamLibVflowImg* img);
        int32_t vflowImgDump(char* filename, CamLibVflowImg* img);
        int32_t vflowShowImg(CamLibVflowWork* vfw, CamLibVflowImg* img);

        /// Frame processing
        int32_t vflowFrameDo(CamLibVflowWork* vfw);

        /// Camera reset
        void cameraResetDo(int32_t flow_id);
        int32_t cameraResetInit();
        void cameraResetExit();

        /// Diagnostics
        int32_t cameraDiagEventCbInit();

private:
        static void* vflowFrameThreadEntry(void* arg);
        static void* cameraResetThreadEntry(void* arg);
        static void cameraDiagEventCallbackStatic(cam_event_t* fault_info);
        static CameraLib* s_activeInstance;
};

#endif // CAMERA_LIB_HPP
