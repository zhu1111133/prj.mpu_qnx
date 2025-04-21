#ifndef CameraTest_SERVICE_IMP
#define CameraTest_SERVICE_IMP

#include "com/bosch/wave3/cameratest/cameratestitf_skeleton.h"
#include <iostream>
#include <unistd.h>
#include <memory>
#include "logger.hpp"
#include "parser_utils.hpp"
#include "MvcManager.hpp"

#define CAMERA_PLATFORM_NUM 11

namespace rb
{
namespace vrte
{

enum RetCode : int8_t {
    PDCM_SUCCESS = 0,
    PDCM_FAIL = 1,
    PDCM_ON_PROGRESS = 2,
};

class CameraTestServiceImp
{
public:
    CameraTestServiceImp(option_parser& options);
    /*methods*/
    virtual int32_t DumpCameraYuv(const uint32_t& camera_id, std::string& file_path);
    virtual std::vector<uint8_t> GetSerDesPinstatus();
    virtual std::vector<bool>GetFrameLostInfo();
    virtual std::vector<bool>GetFrameRateInfo();

    virtual bool Init() {
        mvcManager = MvcManager::getInstance(mvcOption);
        return true;
    };
    virtual bool Run() {
        try {
            std::thread([&](){ mvcManager->run();}).detach(); /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        } catch (const std::exception& e) {
            std::cerr << e.what() << std::endl;
            MvcManager::deletInstance();
            return EXIT_FAILURE;
    }
        return true;
    };
    virtual bool Shutdown() {
        MvcManager::deletInstance();
        return true;
    };

protected:
    ara::log::Logger &m_logger;
    option_parser& mvcOption;
    MvcManager *mvcManager = nullptr;
    RetCode mDumpResult[CAMERA_PLATFORM_NUM] = {PDCM_ON_PROGRESS};
};

} /* namespace vrte */
} /* namespace rb */

#endif // CameraTest_SERVICE_IMP