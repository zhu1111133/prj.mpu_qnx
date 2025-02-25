#ifndef DIAGCAMERACLIET_H_
#define DIAGCAMERACLIET_H_

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagCameraClient
{
public:    
    static DiagCameraClient& getInstance()
    {
        static DiagCameraClient instance;
        return instance;
    }
    MOCK_METHOD(bool, getCameraLinkStatus, (std::vector<uint8_t>&));
    MOCK_METHOD(bool, writeCameraRegVal, (const uint8_t, const uint8_t, const uint16_t, const uint8_t, std::vector<uint8_t>&));
    MOCK_METHOD(bool, getCameraFirmware, (const uint8_t, std::string&));
    MOCK_METHOD(bool, readCameraRegVal, (const uint8_t, const uint8_t chipId, const uint16_t, std::vector<uint8_t>&));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif //DIAGCAMERACLENT_H_
