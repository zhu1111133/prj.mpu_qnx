#ifndef CAMERA_CLIENTAPIIMPL
#define CAMERA_CLIENTAPIIMPL

#include "CameraClientImpl.hpp"
#include "DvNvsiplCamera.hpp"

CameraClientSlaveApiImpl::CameraClientSlaveApiImpl()
{

}

bool CameraClientSlaveApiImpl::DumpCameraYuv(const uint32_t camera_id)
{
	myLogger.LogInfo() << "DumpCameraYuv";
    if(camera_id != 12)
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
        if(mCameraParameter.sConfigName == CAMERA_SIMULATE_S)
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
        mCameraParameter.bIgnoreError = false;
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

        int tryTime = 8;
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

        if(!serverHadCreated && tryTime > 0)
	    {
		    int res = putenv("SOCK=/sock4");
		    myLogger.LogInfo() << "putenv: " << res;
		    char* sockEnv = getenv("SOCK");
		    myLogger.LogInfo() << "sockEnv: " << sockEnv;
	        pullCameraYuvByTcp();
	    }

    }).detach();

    return true;

}
#endif // CAMERA_CLIENTIMPL
