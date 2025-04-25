#include "CameraManager.hpp"
#include "logger.hpp"
#include "hb_mem_mgr.h"
#include "hb_camera_interface.h"
#include <thread>
#include <algorithm>

CameraManager::CameraManager() 
    : mHasFrameLostErr(HB_VIO_PIPELINE_MAX)
    , mHasFrameRateErr(HB_VIO_PIPELINE_MAX)
    {}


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

    for(auto &item : mHasFrameLostErr){
        item.store(false);
    }

    for(auto &item : mHasFrameRateErr){
        item.store(false);
    }

    mMonitorTimer.start(200, [&](){
        monitorTask();
    });

    return ReturnVal::OK;
}

void CameraManager::monitorTask()
{
    for (int32_t pipe = 0; pipe < HB_VIO_PIPELINE_MAX; pipe++) {
        if (pipeIsGood(pipe)) {
            if(cameraDeviceMap.find(pipe) != cameraDeviceMap.end()){
                uint64_t counter = cameraDeviceMap[pipe]->getFrameCount();
                // No other frames received within 200ms
                if(counter == mFrameCountList[pipe]){
                    mHasFrameLostErr[pipe] = true;
                    logw("Pipe %d frame count freeze. count[%lu]", pipe, counter);
                }else{
                    mHasFrameLostErr[pipe] = false;
                }

                // More than ±10% frame rate exception within 5s 
                clock_gettime(CLOCK_MONOTONIC, &curTimeFps[pipe]);
                if(lastTimeFps[pipe].tv_sec == 0 && lastTimeFps[pipe].tv_nsec == 0) {
                    lastTimeFps[pipe] = curTimeFps[pipe];
                    continue;
                }
                unsigned long duration_fps = labs(TIMESPEC_TO_US(curTimeFps[pipe]) - TIMESPEC_TO_US(lastTimeFps[pipe]));

                if(duration_fps >= 1000000) {
                    uint64_t diff_counter = (counter > mFrameCountList[pipe]) ? (counter - mFrameCountList[pipe]) : 0;
                    float fps = static_cast<float>(diff_counter) / (duration_fps / 1000000.0);
                    if(fps < 27.0 || fps > 33.0){
                        mFpsFaultCycle[pipe]++;
                        mFpsNormalCycle[pipe] = 0;
                        if(mFpsFaultCycle[pipe] >= 5){
                            mHasFrameRateErr[pipe] = true;
                            loge("Pipe %d set FrameRateErr", pipe);
                        }
                        logw("Pipe %d fps: %ff/s, diff_counter %lu, diff_time %lu", pipe, fps, diff_counter, duration_fps);
                    }else{
                        mFpsNormalCycle[pipe]++;
                        mFpsFaultCycle[pipe] = 0;
                        if(mHasFrameRateErr[pipe].load() && mFpsNormalCycle[pipe] >= 5){
                            mHasFrameRateErr[pipe] = false;
                            logw("Pipe %d clear FrameRateErr", pipe);
                        }
                        if(mFpsNormalCycle[pipe] % 10 == 0){
                            logi("Pipe %d fps: %ff/s", pipe, fps);
                        }
                    }

                    mFrameCountList[pipe] = counter;
                    lastTimeFps[pipe] = curTimeFps[pipe];
                }
            }else{
                loge("cameraDeviceMap has no pipe %d", pipe);
            }
        }
    }
}

ReturnVal CameraManager::deInit()
{
    mMonitorTimer.stop();
    logw("hb_cam_deinit");
    (void)hb_cam_deinit(0);
    logw("hb_vio_deinit");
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

std::vector<bool> CameraManager::getFrameLostErrInfo()
{
    std::vector<bool> ret;
    for (int32_t pipe = 0; pipe < HB_VIO_PIPELINE_MAX; pipe++) {
        if (pipeIsGood(pipe)) {
            ret.push_back(mHasFrameLostErr[pipe].load());
        }
    }
    return ret;
}

std::vector<bool> CameraManager::getFrameRateErrInfo()
{
    std::vector<bool> ret;
    for (int32_t pipe = 0; pipe < HB_VIO_PIPELINE_MAX; pipe++) {
        if (pipeIsGood(pipe)) {
            ret.push_back(mHasFrameRateErr[pipe].load());
        }
    }
    return ret;
}