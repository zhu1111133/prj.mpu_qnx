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
    MOCK_METHOD(bool, cameraDiagInfo, (const uint8_t& , const std::vector<uint8_t>& , std::vector<uint8_t>& ));

};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif //DIAGCAMERACLENT_H_
