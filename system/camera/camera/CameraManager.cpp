#include "CameraManager.hpp"
#include "logger.hpp"
#include "hb_mem_mgr.h"
#include "hb_camera_interface.h"
#include <thread>


ReturnVal CameraManager::init(const std::string& cfgPath)
{
    std::string vioCfgPath = cfgPath + "/vpm_config.json";
    std::string camCfgPath = cfgPath + "/hb_j6dev.json";
    int32_t ret = hb_vio_init(vioCfgPath.c_str());
    if (ret < 0) {
        loge("hb_vio_init (%s) error %d", vioCfgPath.c_str(), ret);
        return ReturnVal::FAILED;
    }

    ret = hb_cam_init(0, camCfgPath.c_str());
    if (ret < 0) {
        loge("hb_cam_init (%s) error %d", camCfgPath.c_str(), ret);
        (void)hb_vio_deinit();
        return ReturnVal::FAILED;
    } else if (ret == 0) {
        mPipeGoodMask = mPipeMask;
    } else {
        loge("Part of the cameras are not connected, good mask: %d", ret);
        mPipeGoodMask = ret;
    }

    for (int32_t pipe = 0; pipe < HB_VIO_PIPELINE_MAX; pipe++) {
        if (pipeIsGood(pipe)) {

            ret = hb_cam_set_event_callback(pipe, [](cam_event_t* fault_info){
                        logw("pipe %d, status %d, event_id 0x%x, module_id 0x%x, event_type %d",
                        fault_info->port,
                        fault_info->status,
                        fault_info->event_id,
                        fault_info->module_id,
                        fault_info->event_type);});
            if(ret < 0) {
                loge("cam set event callback fail error %d", ret);
            }

            logw("hb_vio_start_pipeline(%d) ...", pipe);
            ret = hb_vio_start_pipeline(pipe);
            if (ret < 0) {
                loge("hb_vio_start_pipeline failed(%d) ...", pipe);
            } else {
                ret = hb_cam_start(pipe);
                // if pipeline start successfully and camera start successfully
                if(ret == 0) {
                    cameraDeviceMap[pipe] = std::shared_ptr<CameraDevice>(new CameraDevice(pipe));
                } else {
                    loge("hb_cam_start failed(%d)", pipe);
                }
            }
        }
    }

    if (ret < 0) {
        loge("- vflow_start_all() error %d", ret);
        deInit();
        return ReturnVal::FAILED;
    }

    return ReturnVal::OK;
}

ReturnVal CameraManager::deInit()
{
    (void)hb_cam_deinit(0);
    (void)hb_vio_deinit();
    return ReturnVal::OK;
}

inline bool CameraManager::pipeIsValid(int32_t pipe)
{
    return (mPipeMask & (0x1 << pipe)) ? true : false;
}

inline bool CameraManager::pipeIsGood(int32_t pipe)
{
    return (mPipeGoodMask & (0x1 << pipe)) ? true : false;
}

ReturnVal CameraManager::getCameraDevice(uint32_t pipeId, std::shared_ptr<CameraDevice>& cameraDevicePtr)
{
    if (cameraDeviceMap.find(pipeId) != cameraDeviceMap.end())
    {
        cameraDevicePtr = cameraDeviceMap.at(pipeId);
        return ReturnVal::OK;
    }
    cameraDevicePtr = nullptr;
    return ReturnVal::FAILED;
}
