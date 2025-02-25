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
            ara::com::InstanceIdentifier l_instance("CameraTest");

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
}
