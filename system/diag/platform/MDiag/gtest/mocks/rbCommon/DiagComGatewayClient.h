#ifndef __DIAGCOMGATEWAYCLIENT_H__
#define __DIAGCOMGATEWAYCLIENT_H__

#include "gmock/gmock.h"

namespace diag {
namespace rbcommon {
namespace proxy {

class DiagComGatewayClient
{
public:

    static DiagComGatewayClient& getInstance()
    {
        static DiagComGatewayClient instance;
        return instance;
    }
    MOCK_METHOD(bool, getImuInfo, (std::vector<uint8_t>&));
    MOCK_METHOD(bool, getGnssInfo, (std::vector<uint8_t>&));
    MOCK_METHOD(bool, getGnssLBandInfo, (std::vector<uint8_t>&));
    MOCK_METHOD(bool, getGnssMEDataInfo, (std::vector<uint8_t>&));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag
#endif // __DIAGCOMGATEWAYCLIENT_H__