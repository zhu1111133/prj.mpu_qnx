#include "CameraClient.h"
#include "logger.hpp"

namespace cm
{
    CameraClient::CameraClient()
    :myLogger { ara::log::CreateLogger("CameraTest", "Exe_camera_Client",
                                                        ara::log::LogLevel::kVerbose) }
    {
        // initialize m_camera_Proxy, if it hasn't been done before
        if (m_camera_Proxy == nullptr)
        {
            //PDCM_LOG_W(myLogger) << "[CameraClient]: Create instance";
#if defined (__QNX__)
            ara::com::InstanceIdentifier l_instance("1"); //note: change instance name from CameraTest to 1 as it has problem with string value
#else
            ara::com::InstanceIdentifier l_instance("CameraTest");
#endif

            /* The required service might not  have been offered by the application
            running on another domain, the while loop is busy waiting for Find Service
            to return a handle.
            */
            //PDCM_LOG_W(myLogger) << "[CameraClient]: FindService---";
            auto serviceHandlesResult = com::bosch::wave3::cameratest::proxy::CameraTestItfProxy::FindService(l_instance);
            while (!serviceHandlesResult.HasValue())
            {
                //PDCM_LOG_W(myLogger) << "[CameraClient]:Busy waiting for find Service";
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                serviceHandlesResult = com::bosch::wave3::cameratest::proxy::CameraTestItfProxy::FindService(l_instance);
            }
            //PDCM_LOG_W(myLogger) << "[CameraClient]: Create m_camera_Proxy";
            auto serviceHandles = serviceHandlesResult.Value();
            if (0 != serviceHandles.size())
            {
                m_camera_Proxy = std::make_unique<com::bosch::wave3::cameratest::proxy::CameraTestItfProxy>(serviceHandles[0U]);
            }else
            {
                //PDCM_LOG_W(myLogger) << "[CameraClient]: can not get m_camera_Proxy";
            }
        }
    }

    uint8_t CameraClient::DumpCameraYuv(const CAMERA_TEST_ID camera_id)
    {
        if(m_camera_Proxy == nullptr)
        {
            return 1;
        }
        //PDCM_LOG_W(myLogger) << "[CameraClient] Start to dump frame.";
        auto result_req = m_camera_Proxy->DumpCameraYuv(camera_id);
        auto res = result_req.get();
        //PDCM_LOG_W(myLogger) << "[CameraClient] DumpCameraYuv():result: "
        //                    << static_cast<uint8_t>(res.result) << "path: "
        //                    << res.path;
        return static_cast<uint8_t>(res.result);
    }

    int32_t CameraClient::GetSerDesPinstatus()
    {
        if(m_camera_Proxy == nullptr)
        {
            return -1;
        }

        auto result_req = m_camera_Proxy->GetSerDesPinstatus();
        auto res = result_req.get();
        std::stringstream status_result;
        for(auto &pstatus : res.result){
            status_result << std::hex << static_cast<int>(pstatus) << " ";
        }
        LogW << "[CameraClient] GetSerDesPinstatus():result size: " << res.result.size() << ", " << status_result.str();

        return 0;
    }

    int32_t CameraClient::GetFrameLostInfo()
    {        
        if(m_camera_Proxy == nullptr)
        {
            return -1;
        }

        auto result_req = m_camera_Proxy->GetFrameLostInfo();
        auto res = result_req.get();
        std::stringstream status_result;
        std::string status_str;
        for(int32_t i = 0; i < res.result.size(); ++i){
            switch (res.result[i])
            {
            case CAMERA_TEST_RESULT::FAIL:
                status_str = "fail";
                break;
            
            case CAMERA_TEST_RESULT::SUCCESS:
                status_str = "success";
                break;
            
            default:
                status_str = "unkown" ;
                break;
            }
            LogW << "[CameraClient] GetFrameLostInfo(): pipe " << i << ": " << status_str;
        }

        return 0;
    }

    int32_t CameraClient::GetFrameRateInfo()
    {
        if(m_camera_Proxy == nullptr)
        {
            return -1;
        }

        auto result_req = m_camera_Proxy->GetFrameRateInfo();
        auto res = result_req.get();
        std::stringstream status_result;
        std::string status_str;
        for(int32_t i = 0; i < res.result.size(); ++i){
            switch (res.result[i])
            {
            case CAMERA_TEST_RESULT::FAIL:
                status_str = "fail";
                break;
            
            case CAMERA_TEST_RESULT::SUCCESS:
                status_str = "success";
                break;
            
            default:
                status_str = "unkown";
                break;
            }
            LogW << "[CameraClient] GetFrameRateInfo(): pipe " << i << ": " << status_str;
        }

        return 0;
    }
}
