#ifndef DIAGPDCAMERACLIENT_H__
#define DIAGPDCAMERACLIENT_H__

#include "DiagBaseClient.h"
#include "com/bosch/wave3/pdcamera/pdcameraitf_proxy.h"
#include "com/bosch/wave3/cameratest/cameratestitf_proxy.h"
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagPDCameraClient : public DiagBaseClient
{
private:
    static std::unique_ptr<com::bosch::wave3::pdcamera::proxy::PdCameraItfProxy> m_PdCameraIf_Proxy;
    static std::unique_ptr<com::bosch::wave3::cameratest::proxy::CameraTestItfProxy> m_CameraTestIf_Proxy;
    DiagPDCameraClient();
    ~DiagPDCameraClient();
    DiagPDCameraClient(const DiagPDCameraClient& copy) = delete;
    DiagPDCameraClient& operator=(const DiagPDCameraClient& assign) = delete;
    bool findAndSubscribeToPdCamera();
    bool findAndSubscribeToCameraTest();

public:
    static DiagPDCameraClient& getInstance()
    {
        static DiagPDCameraClient instance;
        return instance;
    }
    bool queryPocStatus(PD_CAMERA_POWER_STATUS& status);
    bool queryGPIOStatus(PD_CAMERA_GPIO_RESULT& result);

    bool queryDumpResult(PD_CAMERA_ID cameraId, PD_CAMERA_RESULT& result);
    bool dumpCameraYuv(PD_CAMERA_ID cameraId, PD_CAMERA_RESULT& result, string& path);
    bool deleteCameraYuv(string path, PD_CAMERA_RESULT& result);
    //For Camera Test Interface
    bool dumpCameraYuv(CAMERA_TEST_ID  cameraId, CAMERA_TEST_RESULT & result, string& path);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGPDCAMERACLIENT_H__
