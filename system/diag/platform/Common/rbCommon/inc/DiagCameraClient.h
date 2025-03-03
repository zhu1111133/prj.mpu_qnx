#ifndef DIAGCAMERACLIET_H_
#define DIAGCAMERACLIET_H_
#include "rb/camera/service/cameradiaginfo_proxy.h"
namespace diag {
namespace rbcommon {
namespace proxy {

class DiagCameraClient
{
private:
    static std::unique_ptr<rb::camera::service::proxy::CameraDiagInfoProxy> m_CameraGw_Proxy;
    DiagCameraClient();
    ~DiagCameraClient();
    DiagCameraClient(const DiagCameraClient& copy) = delete;
    DiagCameraClient& operator=(const DiagCameraClient& assign) = delete;
    bool findAndSubscribeToCameraGw();

public:    
    static DiagCameraClient& getInstance()
    {
        static DiagCameraClient instance;
        return instance;
    }

    bool cameraDiagInfo(const uint8_t& request_type,const std::vector<uint8_t>& Request, std::vector<uint8_t>& data);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif //DIAGCAMERACLENT_H_
