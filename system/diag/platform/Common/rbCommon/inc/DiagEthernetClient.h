#ifndef DIAGETHERNETCLIENT_H__
#define DIAGETHERNETCLIENT_H__

#include "DiagBaseClient.h"
#include "com/bosch/wave3/esm/esminterface_proxy.h"
#include <atomic>

namespace diag {
namespace rbcommon {
namespace proxy {

constexpr uint8_t SWITCH_SW_VERSION_RESP_LEN = 30U;
constexpr uint8_t SWITCH_PORT = 1U;
constexpr uint16_t SWITCH_REG_ADDR = 3U;

class DiagEthernetClient :public DiagBaseClient
{
private:
    static std::unique_ptr<com::bosch::wave3::esm::proxy::EsmInterfaceProxy> m_ethInterface_proxy;
    DiagEthernetClient();
    ~DiagEthernetClient();
    DiagEthernetClient(const DiagEthernetClient& copy) = delete;
    DiagEthernetClient& operator=(const DiagEthernetClient& assign) = delete;
    bool findAndSubscribeEthIf(void);

public:    
    static DiagEthernetClient& getInstance()
    {
        static DiagEthernetClient instance;
        return instance;
    }
    //DID
    void getPortLinkStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status);
    void getPortCurSqiValue(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& sqis);
    void getPortMinSqiValue(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& minsqis);
    void getPortDropPktNum(const std::vector<uint8_t>& portNo, std::vector<uint32_t>& pktnum);
    void getPortPolarityStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status);
    void getPortMode(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& mode);
    void getPortTestMode(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& testmode);
    void getPortFramLoseRate(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& loserate);
    void getPortSpeed(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& speed);
    bool getPingTest(EsmResult& esmResult);
    std::string getEsmSwitchFwVersion();
    bool getSwitchEfuseStatus(EfuseStatus& efuseStatus);
    bool getSwitchReg(uint8_t port,uint16_t regAddr, uint32_t& regVal);
    //RID
    void setPortTestMode(std::vector<uint8_t> phyId,std::vector<uint8_t> mode,std::vector<uint8_t>& status );
    void setPortSpeed(std::vector<uint8_t> phyId, std::vector<PortSpeed> speed,std::vector<uint8_t>& status);
    void setPortMode(std::vector<uint8_t> phyId, std::vector<PortMode> mode,std::vector<uint8_t>& status);
    bool enableTcpdump(uint8_t portId, uint16_t durationTime, EsmResult& esmResult);
    bool disableTcpDump(EsmResult& esmResult);
    bool enableSwitchPortMirror(uint8_t dstPort, uint16_t srcPorts, uint16_t durationTime, EsmResult& esmResult);
    bool disableSwitchPortMirror(EsmResult& esmResult);
    void getPortMibStatistics(uint8_t dstPort,std::vector<uint32_t>& status);
    void getPortLineStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status);
    std::string ethWildcardCmd(std::string req_data);
    //Helper Function
    uint8_t getPortSpeedMode(uint8_t speed, uint8_t mode);
};
} // namespace proxy
} // namespace rbcommon
} // namespace diag

#endif // DIAGETHERNETCLIENT_H__
