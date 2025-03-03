#ifndef DIAGETHERNETCLIENT_H__
#define DIAGETHERNETCLIENT_H__

#include "ara/core/string.h"
#include "gmock/gmock.h"
#include <vector>

using string = ara::core::String;
using EfuseStatus = enum class EfuseStatus : uint8_t {
    NONE_EFUSE = 0U,
    EFUSE = 1U
};

using EsmResult = enum class EsmResult : uint8_t {
    SUCCESS = 0U,
    TEST_MODE_NOT_SUPPORT = 0x81U,
    INVALID_PORT_ID = 0x82U,
    INVALID_PORT_SPEED = 0x83U,
    FAIL = 0xFFU
};

using PortMode = enum class PortMode : uint8_t {
    SLAVE = 0U,
    MASTER = 1U
};

using PortSpeed = enum class PortSpeed : uint8_t {
    SPEED_10M = 0U,
    SPEED_100M = 1U,
    SPEED_1G = 2U,
    SPEED_10G = 3U
};
namespace diag {
namespace rbcommon {
namespace proxy {

const uint8_t SWITCH_SW_VERSION_RESP_LEN = 30U;
const uint8_t SWITCH_PORT = 1U;
const uint16_t SWITCH_REG_ADDR = 3U;

class DiagEthernetClient
{
public:
    static DiagEthernetClient& getInstance()
    {
        static DiagEthernetClient instance;
        return instance;
    }
    // DID
    MOCK_METHOD(void, getPortLinkStatus, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortCurSqiValue, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortMinSqiValue, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortDropPktNum, (const std::vector<uint8_t>, std::vector<uint32_t>&));
    MOCK_METHOD(void, getPortPolarityStatus, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortMode, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortTestMode, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortFramLoseRate, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, getPortSpeed, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(bool, getPingTest, (EsmResult&));
    MOCK_METHOD(std::string, getEsmSwitchFwVersion, ());
    MOCK_METHOD(bool, getSwitchEfuseStatus, (EfuseStatus&));
    MOCK_METHOD(bool, getSwitchReg, (uint8_t, uint16_t, uint32_t&));
    // RID
    MOCK_METHOD(void, setPortTestMode, (std::vector<uint8_t>, std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(void, setPortSpeed, (std::vector<uint8_t>, std::vector<PortSpeed>, std::vector<uint8_t>&));
    MOCK_METHOD(void, setPortMode, (std::vector<uint8_t>, std::vector<PortMode>, std::vector<uint8_t>&));
    MOCK_METHOD(bool, enableTcpdump, (uint8_t, uint16_t, EsmResult&));
    MOCK_METHOD(bool, disableTcpDump, (EsmResult&));
    MOCK_METHOD(bool, enableSwitchPortMirror, (uint8_t, uint16_t, uint16_t, EsmResult&));
    MOCK_METHOD(bool, disableSwitchPortMirror, (EsmResult&));
    MOCK_METHOD(void, getPortMibStatistics, (uint8_t, std::vector<uint32_t>&));
    MOCK_METHOD(void, getPortLineStatus, (const std::vector<uint8_t>, std::vector<uint8_t>&));
    MOCK_METHOD(std::string, ethWildcardCmd, (std::string));
    MOCK_METHOD(uint8_t, getPortSpeedMode, (uint8_t, uint8_t));
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGETHERNETCLIENT_H__