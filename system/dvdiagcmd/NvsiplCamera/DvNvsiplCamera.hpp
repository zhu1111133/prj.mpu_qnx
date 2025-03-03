#ifndef NVSILP_CAMERA
#define NVSILP_CAMERA

#include "CCmdLineParser.hpp"


class DvNvsiplCamera
{

private:
    static std::shared_ptr<DvNvsiplCamera> mDvNvsiplCameraPtr;
    int startNvSipl(CCmdLineParser &cmdline, uint32_t mask);
    std::atomic<bool> bStart{false};
    std::atomic<bool> bRunning{false};
    std::mutex m_mutex;

public:
    DvNvsiplCamera()
    {

    }
    ~DvNvsiplCamera()
    {

    }

    
    int startCamera(CCmdLineParser &cmdline, uint32_t mask);
    int stopCamera();
    bool getCameraRunnig();

    static std::shared_ptr<DvNvsiplCamera> getDvNvsiplCamera()
    {
        if(mDvNvsiplCameraPtr == nullptr)
        {
            mDvNvsiplCameraPtr = std::make_shared<DvNvsiplCamera>();
        }
        return mDvNvsiplCameraPtr;
    }

};


#endif