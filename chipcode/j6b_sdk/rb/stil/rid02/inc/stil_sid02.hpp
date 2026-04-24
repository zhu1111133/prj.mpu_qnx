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

/// @file               stil_rid02.hpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version    1.0
/// @remarks

#include "stil_routine.hpp"
#include "camera_lib.hpp"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>

// typedef union vflow_data_s {
// 	hb_vio_buffer_t vio_buf;
// 	pym_buffer_v3_t pym_v3_buf;
// 	embed_data_info_t embed_info;
// } vflow_data_t;

// const char *vio_types[HB_VIO_DATA_TYPE_MAX] = {
// 	"DS0",
// 	"DS1",
// 	"DS2",
// 	"DS3",
// 	"DS4",
// 	"US",
// 	"PYM_FB",
// 	"PYM_DATA",
// 	"SIF_DATA",
// 	"SIF_RAW",
// 	"SIF_YUV",
// 	"ISP_YUV",
// 	"GDC",
// 	"GDC1",
// 	"IARWB",
// 	"GDC_FB",
// 	"GDC1_FB",
// 	"PYM_LAYER",
// 	"MD_DATA",
// 	"ISP_RAW",
// 	"PYM_COMM",
// 	"PYM_DATA_V2",
// 	"PYM_DATA_V3",
// 	"CIM_FB",
// 	"CIM_RAW",
// 	"CIM_YUV",
// 	"CIM_ROI",
// 	"EMBED_DATA",
// 	"EMBED_INFO",
// };

// const CAM_DATA_TYPE_E cam_type[] = {
// 	HB_CAM_RAW_DATA,
// 	HB_CAM_YUV_DATA,
// 	HB_CAM_ROI_DATA,
// 	HB_CAM_EMB_DATA,
// 	HB_CAM_EMB_INFO,
// };

// Services
class sid02 : public StilService{
    
#pragma pack(push, 1)
    struct sid02_req_t{
    };
    struct sid02_res_t{
        uint32_t cam_good_mask;
    };
#pragma pack(pop)

void processing(const StilRequest* req, StilResponse* res) override;
// int32_t vflow_get_data(int32_t pipeId, VIO_DATA_TYPE_E type, vflow_data_s* img_data);
int32_t cameraInitAndCapture(const char* vioCfg, const char* camCfg, uint32_t framesToCapture/*, VIO_DATA_TYPE_E dataType = HB_VIO_CIM_YUV_DATA*/);

};
