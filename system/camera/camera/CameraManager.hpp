#ifndef CAMERA_MANAGER
#define CAMERA_MANAGER

#include <iostream>
#include <unistd.h>
#include <string>
#include <map>
#include <vector>
#include <memory>
#include "hb_vio_interface.h"
#include "CameraDevice.hpp"
#include "singleton.hpp"
#include "diag_timer.hpp"



class CameraManager : public Singleton<CameraManager>
{

public:
    ReturnVal init(const std::string& cfgPath);
    ReturnVal deInit();
    inline bool pipeIsValid(int32_t pipe);
    inline bool pipeIsGood(int32_t pipe);
    ReturnVal getCameraDevice(uint32_t pipeId, std::shared_ptr<CameraDevice>& cameraDevicePtr);
    void setPipeMask(uint32_t pipeMask) {mPipeMask = pipeMask;};
    std::vector<bool> getFrameLostErrInfo();
    std::vector<bool> getFrameRateErrInfo();
    CameraManager();

private:
    void monitorTask();
    std::map<uint32_t, std::shared_ptr<CameraDevice>> cameraDeviceMap;
    uint32_t mPipeMask = 2047; //TODO
    uint32_t mPipeGoodMask = 0;
    uint32_t mPipBadMask = 0;
    DiagTimer mMonitorTimer{};
    uint64_t mFrameCountList[HB_VIO_PIPELINE_MAX] = {0};
    std::vector<std::atomic_bool> mHasFrameLostErr;
    std::vector<std::atomic_bool> mHasFrameRateErr;
    struct timespec lastTimeFps[HB_VIO_PIPELINE_MAX] = {0};
    struct timespec curTimeFps[HB_VIO_PIPELINE_MAX] = {0};
    uint32_t mFpsNormalCycle[HB_VIO_PIPELINE_MAX] = {0};
    uint32_t mFpsFaultCycle[HB_VIO_PIPELINE_MAX] = {0};

};

#endif