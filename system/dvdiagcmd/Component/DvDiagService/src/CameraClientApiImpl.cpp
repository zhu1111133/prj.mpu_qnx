#ifndef CAMERA_CLIENTAPIIMPL
#define CAMERA_CLIENTAPIIMPL

#include "CameraClientImpl.hpp"
#include "DvNvsiplCamera.hpp"

CameraClientApiImpl::CameraClientApiImpl()
{

}

bool CameraClientApiImpl::ShowCameraOnDisplay(const uint32_t camera_id, const uint32_t display_id)
{
    myLogger.LogInfo() << "ShowCameraOnDisplay";
    std::thread([&]{    
        uint32_t cameraId = camera_id;
        uint32_t groupIndex = cameraId/4;
        uint32_t maskIndex = cameraId%4;
        CCmdLineParser mCameraParameter;
        for(uint32_t i = 0; i < 4; i++)
        {
            std::string mask = "0x0000";
            if(i == groupIndex)
            {
                mask.replace(5 - maskIndex, 1, "1");
            }
            mCameraParameter.vMasks.push_back(stoi(mask, nullptr, 16));
        }

        mCameraParameter.sConfigName = mCameraPlatform[cameraId];

        
        if(mCameraParameter.sConfigName == CAMERA_SIMULATE)
        {
            mCameraParameter.bDisableRaw = false;
            mCameraParameter.bDisableISP0 = true; 
        }
        else
        {
            mCameraParameter.bDisableRaw = true;
            mCameraParameter.bDisableISP0 = false; 
        }
        mCameraParameter.sConfigName.replace(0, 1, "");
        mCameraParameter.sConfigName.replace(std::strlen((mCameraParameter.sConfigName).c_str())-1, 1, "");
        myLogger.LogInfo() << "ShowCameraOnDisplay: " << mCameraParameter.sConfigName;
        mCameraParameter.bDisableISP1 = true;
        mCameraParameter.bDisableISP2 = true;
        mCameraParameter.uNumDisplays = 1;
        mCameraParameter.uCamRecCfg = 1;
        mCameraParameter.bIgnoreError = true;
        DvNvsiplCamera::getDvNvsiplCamera()->startCamera(mCameraParameter, 0);
    }).detach();

    return true;

}

bool CameraClientApiImpl::DumpCameraYuv(const uint32_t camera_id)
{
    myLogger.LogInfo() << "DumpCameraYuv";
    if(camera_id == 12)
     {
        shouldPullFromSlave = true;
        return true;
     }
     if(camera_id > 12)
     {
        return false;
     }
    std::thread([&]{
        uint32_t cameraId = camera_id;
        uint32_t groupIndex = cameraId/4;
        uint32_t maskIndex = cameraId%4;
        CCmdLineParser mCameraParameter;
        m_dump_result[cameraId] = 1;
        for(uint32_t i = 0; i < 4; i++)
        {
            std::string mask = "0x0000";
            if(i == groupIndex)
            {
                mask.replace(5 - maskIndex, 1, "1");
            }
            mCameraParameter.vMasks.push_back(stoi(mask, nullptr, 16));
        }
        mCameraParameter.sConfigName = mCameraPlatform[cameraId];
        if(mCameraParameter.sConfigName == CAMERA_SIMULATE)
        {
            mCameraParameter.bDisableRaw = false;
            mCameraParameter.bDisableISP0 = true; 
        }
        else
        {
            mCameraParameter.bDisableRaw = true;
            mCameraParameter.bDisableISP0 = false; 
        }
        mCameraParameter.sConfigName.replace(0, 1, "");
        mCameraParameter.sConfigName.replace(std::strlen((mCameraParameter.sConfigName).c_str())-1, 1, "");
        mCameraParameter.bDisableISP1 = true;
        mCameraParameter.bDisableISP2 = true;
        mCameraParameter.uNumDisplays = 0;
        mCameraParameter.uCamRecCfg = 1;
        mCameraParameter.bIgnoreError = true;
        //mCameraParameter.verbosity = 4;
        mCameraParameter.uNumWriteFrames = 1;
        mCameraParameter.sFiledumpPrefix = "/tmp/" + to_string(cameraId);
        
        int ret = DvNvsiplCamera::getDvNvsiplCamera()->startCamera(mCameraParameter, 0);
        
        std::string fileYuv = mCameraParameter.sFiledumpPrefix;
        if(!mCameraParameter.bDisableRaw)
        {
            fileYuv.append("_cam_out.raw");
        }
        else
        {
            fileYuv.append("_cam_out.yuv");
        }
        int tryTime = 5;
        while(tryTime > 0)
        {
            if(!access(fileYuv.c_str(), F_OK))
            {
                break;
            }
            sleep(1);
            tryTime --;
        }
        if(tryTime > 0)
        {
            m_dump_result[cameraId] = 0;
        }
        else
        {
            m_dump_result[cameraId] = 2;
        }
    }).detach();

    return true;

}

bool CameraClientApiImpl::CombineAllCamerasToDisplay(const uint32_t display_id)
{
    myLogger.LogInfo() << "CombineAllCamerasToDisplay";
    static std::atomic<bool> fail{false};
    std::thread([&]{
        std::string mask = "0x1111";
        CCmdLineParser mCameraParameter;
        for(uint32_t i = 0; i < 3; i++)
        {
            mCameraParameter.vMasks.push_back(stoi(mask, nullptr, 16));
        }
        mCameraParameter.vMasks.push_back(stoi("0x0000", nullptr, 16));
        mCameraParameter.sConfigName = mCameraPlatform[0];
        if(mCameraParameter.sConfigName == CAMERA_SIMULATE)
        {
            mCameraParameter.bDisableRaw = false;
            mCameraParameter.bDisableISP0 = true; 
        }
        else
        {
            mCameraParameter.bDisableRaw = true;
            mCameraParameter.bDisableISP0 = false; 
        }
        mCameraParameter.sConfigName.replace(0, 1, "");
        mCameraParameter.sConfigName.replace(std::strlen((mCameraParameter.sConfigName).c_str())-1, 1, "");
        mCameraParameter.bDisableISP1 = true;
        mCameraParameter.bDisableISP2 = true;
        mCameraParameter.uNumDisplays = 1;
        mCameraParameter.uCamRecCfg = 1;
        mCameraParameter.bIgnoreError = true;
        std::thread([&]{
            fail = false;
            while(!fail && !DvNvsiplCamera::getDvNvsiplCamera()->getCameraRunnig())
            {
                sleep(1);
            }
            if(fail)
            {
                myLogger.LogInfo() << "exit";
                return;
            }
            system("sh dv_file/display.sh 96717 &");
        }).detach();

        DvNvsiplCamera::getDvNvsiplCamera()->startCamera(mCameraParameter, 1);
        fail = true;

    }).detach();

    return true;

}

bool CameraClientApiImpl::CombineCameraGroupToDisplay(const uint32_t camera_group_id, const uint32_t display_id)
{
    myLogger.LogInfo() << "CombineCameraGroupToDisplay";
    static std::atomic<bool> fail{false};
    std::thread([&]{
        CCmdLineParser mCameraParameter;
        for(uint32_t i = 0; i < 4; i++)
        {
            if(i == camera_group_id)
            {
                mCameraParameter.vMasks.push_back(stoi("0x1111", nullptr, 16)); 
            }
            else
            {
                mCameraParameter.vMasks.push_back(stoi("0x0000", nullptr, 16));
            }
        }
        mCameraParameter.sConfigName = mCameraPlatform[0];
        if(mCameraParameter.sConfigName == CAMERA_SIMULATE)
        {
            mCameraParameter.bDisableRaw = false;
            mCameraParameter.bDisableISP0 = true; 
        }
        else
        {
            mCameraParameter.bDisableRaw = true;
            mCameraParameter.bDisableISP0 = false;
        }
        mCameraParameter.sConfigName.replace(0, 1, "");
        mCameraParameter.sConfigName.replace(std::strlen((mCameraParameter.sConfigName).c_str())-1, 1, "");
        mCameraParameter.bDisableISP1 = true;
        mCameraParameter.bDisableISP2 = true;
        mCameraParameter.uNumDisplays = 1;
        mCameraParameter.uCamRecCfg = 1;
        mCameraParameter.bIgnoreError = true;
        if(camera_group_id == 2)
        {
            std::thread([&]{
                fail = false;
                while(!fail && !DvNvsiplCamera::getDvNvsiplCamera()->getCameraRunnig())
                {
                    sleep(1);
                }
                if(fail)
                {
                    myLogger.LogInfo() << "exit";
                    return;
                }
                system("sh dv_file/display.sh 96717 &");
            }).detach();
        }
        DvNvsiplCamera::getDvNvsiplCamera()->startCamera(mCameraParameter, 0);
        fail = true;

    }).detach();


    return true;
}

bool CameraClientApiImpl::StopCameraPreview(void)
{
    myLogger.LogInfo() << "StopCameraPreview";
    int ret = DvNvsiplCamera::getDvNvsiplCamera()->stopCamera();
    if(ret)
    {
        return false;
    }
    return true;

}



#endif // CAMERA_CLIENTIMPL
