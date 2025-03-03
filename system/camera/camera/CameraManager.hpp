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



class CameraManager : public Singleton<CameraManager>
{

public:
    ReturnVal init(const std::string& cfgPath);
    ReturnVal deInit();
    inline bool pipeIsValid(int32_t pipe);
    inline bool pipeIsGood(int32_t pipe);
    ReturnVal getCameraDevice(uint32_t pipeId, std::shared_ptr<CameraDevice>& cameraDevicePtr);
    void setPipeMask(uint32_t pipeMask) {mPipeMask = pipeMask;};
private:
    std::map<uint32_t, std::shared_ptr<CameraDevice>> cameraDeviceMap;
    uint32_t mPipeMask = 2047; //TODO
    uint32_t mPipeGoodMask = 0;
    uint32_t mPipBadMask = 0;
};

#endif