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

/// @file               stil_sid02.cpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version    1.0
/// @remarks

#include "stil_sid02.hpp"


//const char *vio_cfg_file = "./dep/vpm_config.json";
//const char *cam_cfg_file = "./dep/hb_j6dev.json";

// int32_t sid02::vflow_get_data(int32_t pipeId, VIO_DATA_TYPE_E type, vflow_data_s* img_data){
//     int32_t ret = -1;
//     const char *gfun_name;

//     if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
// 		gfun_name = "hb_cam_get_data";
// 		ret = hb_cam_get_data(pipeId, cam_type[type - HB_VIO_CIM_RAW_DATA], &img_data);
// 	} else {
// 		gfun_name = "hb_vio_get_data";
// 		ret = hb_vio_get_data(pipeId, (VIO_DATA_TYPE_E)type, &img_data);
// 	}
// 	if (ret < 0) {
// 		pr_slog2_err("%s(%d, %d) error %d", gfun_name, pipeId, type, ret);	
// 	}
//     return ret;
// }

// static void wflow_camera_reset(int32_t flow_id)
// {
// 	int32_t ret;
// 	camera_staus_t status = { 0 };

// 	ret = hb_cam_get_status(flow_id, &status);
// 	if (ret == 0) {
// 		pr_slog2_info("camera flow%d status: %s %s %s %s%s %s\n",
// 			flow_id, (status.inited) ? "inited" : "deinit",
// 			(status.started) ? "started" : "stoped",
// 			(status.diag_enable) ? "diag" : "no diag",
// 			(status.recov_enable) ? "recov" : "no recov",
// 			(status.recov_enable) ? ((status.link_status) ? " link up" : " link down") : "",
// 			(status.recov_enable && status.recoving) ? "recoving wait" : "reset");
// 		if (status.recov_enable && status.recoving)
// 			return;
// 		/* do reset */
// 		pr_slog2_info("hbn_camera_reset(%d) ...\n", flow_id);
// 		ret = hb_cam_reset(flow_id);
// 		if (ret < 0) {
// 			pr_slog2_info("hbn_camera_reset(%d) ret %d\n", flow_id, ret);
// 		}
// 	}
// }

// static void vflow_img_free(int32_t flow_id, uint32_t type, vflow_data_s *img_data)
// {

// 	if (type >= HB_VIO_CIM_RAW_DATA && type <= HB_VIO_EMBED_INFO) {
// 		(void)hb_cam_free_data(flow_id, cam_type[type - HB_VIO_CIM_RAW_DATA], &img_data);
// 	} else if ((type >= HB_VIO_IPU_DS0_DATA) && (type <= HB_VIO_IPU_US_DATA)) {
// 		(void)hb_vio_free_ipubuf(flow_id, &img_data->vio_buf);
// 	} else {
// 		switch (type) {
// 		case HB_VIO_ISP_YUV_DATA:
// 		case HB_VIO_ISP_RAW_DATA:
// 			(void)hb_vio_free_ispbuf(flow_id, &img_data->vio_buf);
// 			break;
// 		case HB_VIO_GDC_DATA:
// 		case HB_VIO_GDC1_DATA:
// 		case HB_VIO_GDC_FEEDBACK_SRC_DATA:
// 		case HB_VIO_GDC1_FEEDBACK_SRC_DATA:
// 			(void)hb_vio_free_gdcbuf(flow_id, &img_data->vio_buf);
// 			break;
// 		case HB_VIO_PYM_FEEDBACK_SRC_DATA:
// 		case HB_VIO_PYM_DATA:
// 		case HB_VIO_PYM_LAYER_DATA:
// 		case HB_VIO_PYM_COMMON_DATA:
// 		case HB_VIO_PYM_DATA_V2:
// 		case HB_VIO_PYM_DATA_V3:
// 		default:
// 			(void)hb_vio_free_pymbuf(flow_id, (VIO_DATA_TYPE_E)type, &img_data);
// 		}
// 	}
// }

int32_t sid02::cameraInitAndCapture(const char* vioCfg, const char* camCfg, uint32_t framesToCapture/*, VIO_DATA_TYPE_E dataType*/) {
    int32_t ret = 0;
    int32_t cam_goodmask = -1;
    CameraLib vin;

    // 1. VIO init from JSON config
    pr_slog2_info("hb_vio_init(%s) ...", vioCfg);
    ret = hb_vio_init(vioCfg);
    if (ret < 0) {
        pr_slog2_err("hb_vio_init() error %d", ret);
        return ret;
    }
    
    // 2. Camera init from JSON config
    pr_slog2_info("hb_cam_init(0, %s) ...", camCfg);
    ret = hb_cam_init(0, camCfg);
    if (ret < 0) {
        pr_slog2_err("hb_cam_init(%s) error %d", camCfg, ret);
        (void)hb_vio_deinit();
        return ret;
    } else if (ret > 0) {
        pr_slog2_info("hb_cam_init(%s) good 0x%x", camCfg, ret);
        cam_goodmask = ret;
    }

    // 3. Start valid pipelines
    for (uint32_t i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
        if (!(cam_goodmask & (0x1 << i))) {
            continue;
        }
        pr_slog2_info("hb_vio_start_pipeline(%d) ...", i);
        ret = hb_vio_start_pipeline(i);
        
        if (ret < 0) {
            pr_slog2_err("hb_vio_start_pipeline(%d) error %d", i, ret);
            // Rollback already started pipelines
            while (i > 0) {
                i--;
                if (cam_goodmask & (0x1 << i)) {
                    (void)hb_vio_stop_pipeline(i);
                }
            }
            (void)hb_cam_deinit(0);
            (void)hb_vio_deinit();
            return ret;
        }
    }

    // 4. Capture frames from each valid pipeline
    for (uint32_t frame = 0; frame < framesToCapture; frame++) {
        for (uint32_t i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
            if (!(cam_goodmask & (0x1 << i))) {
                continue;
            }
            // vflow_data_s img_data;
            // memset(&img_data, 0, sizeof(img_data));
            ret = vin.vflowStartAll();
            if (ret < 0) {
                //wflow_camera_reset(i);
                pr_slog2_err("vflow_get_data(%d) error: %d", i, ret);
                continue;
            }
            // pr_slog2_info("Pipeline %d frame %d captured: frame_id=%d",
            //               i, frame, img_data.vio_buf.img_info.frame_id);

            //vflow_img_free(i, dataType, &img_data);
        }
    }

    // 5. Stop pipelines
    for (uint32_t i = 0; i < HB_CAM_PIPELINE_MAX; i++) {
        if (cam_goodmask & (0x1 << i)) {
            pr_slog2_info("hb_vio_stop_pipeline(%d) ...", i);
            (void)hb_vio_stop_pipeline(i);
        }
    }

    // 6. Deinit
    pr_slog2_info("hb_cam_deinit() ...");
    (void)hb_cam_deinit(0);
    pr_slog2_info("hb_vio_deinit() ...");
    (void)hb_vio_deinit();

    return cam_goodmask;
}


void sid02::processing(const StilRequest* req, StilResponse* res){

    sid02_req_t reqParams;
    sid02_res_t resParams;
    buffer reqRawDataBuf = {nullptr, 0};
    buffer resRawDataBuf = {nullptr, 0};

    pr_slog2_info("Service 0x02 called with request parameter length: %d", req->params.len);

    // get request parameters
    if(getReqParams<sid02_req_t>(&reqParams, req, &reqRawDataBuf)){

        int32_t ret = 0/* = cameraInitAndCapture(vio_cfg_file, cam_cfg_file, DEFAULT_FRAMES_TO_CAPTURE)*/;

        if (ret < 0) {
            pr_slog2_err("cameraInitAndCapture failed with error %d", ret);
            res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
            return;
        }

        resParams.cam_good_mask = static_cast<uint32_t>(ret);

        // set response parameters
        if(!setResParams<sid02_res_t>(&resParams, res, &resRawDataBuf)) {
            res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
        } 
        pr_slog2_info("Service 0x02 executed with response parameter length: %d", res->params.len);
        res->setStatusCode(STIL_GLOBAL_OK);
    }
    else{
        pr_slog2_err("Service 0x02 request parsing error! Return with 0x%02X", STIL_GLOBAL_ERROR_INVALID_LENGTH);
        res->setStatusCode(STIL_GLOBAL_ERROR_INVALID_LENGTH);
    }  
}
