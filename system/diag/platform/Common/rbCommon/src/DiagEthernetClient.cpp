/* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
/* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287*/
/* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678*/
#include "DiagEthernetClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "ara/core/future.h"

namespace diag {
namespace rbcommon {
namespace proxy {

using com::bosch::wave3::esm::OutputGetPortLinkStatus;
using com::bosch::wave3::esm::OutputGetPortCurSqiValue;
using com::bosch::wave3::esm::OutputGetPortMinSqiValue;
using com::bosch::wave3::esm::OutputGetPortDropPktNum;
using com::bosch::wave3::esm::OutputGetPortPolarityStatus;
using com::bosch::wave3::esm::OutputGetPortMode;
using com::bosch::wave3::esm::OutputGetPortTestMode;
using com::bosch::wave3::esm::OutputReadPortFramLoseRate;
using com::bosch::wave3::esm::OutputGetPortSpeed;
using com::bosch::wave3::esm::OutputGetMgbe0_0WorkState;
using com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion;
using com::bosch::wave3::esm::OutputGetSwitchEfuseStatus;
using com::bosch::wave3::esm::OutputReadSwitchReg;
using com::bosch::wave3::esm::OutputSetPortTestMode;
using com::bosch::wave3::esm::OutputSetPortSpeed;
using com::bosch::wave3::esm::OutputSetPortMode;
using com::bosch::wave3::esm::OutputEnableTcpdump;
using com::bosch::wave3::esm::OutputDisableTcpDump;
using com::bosch::wave3::esm::OutputEnableSwitchPortMirror;
using com::bosch::wave3::esm::OutputDisableSwitchPortMirror;
using com::bosch::wave3::esm::OutputGetPortMibStatistics;
using com::bosch::wave3::esm::OutputGetPortLineStatus;
using com::bosch::wave3::esm::OutputEthWildcardCmd;

std::unique_ptr<com::bosch::wave3::esm::proxy::EsmInterfaceProxy> DiagEthernetClient::m_ethInterface_proxy = nullptr;

DiagEthernetClient::DiagEthernetClient()
    : DiagBaseClient{}

{
}

DiagEthernetClient::~DiagEthernetClient()
{
    if(m_ethInterface_proxy != nullptr)
    {
        m_ethInterface_proxy = nullptr;
    }
}

bool DiagEthernetClient::findAndSubscribeEthIf(void) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "[DiagEthernetClient] enter findAndSubscribeEthIf";
    bool ret{false};

    if (m_ethInterface_proxy == nullptr)
    {
        const ara::com::InstanceIdentifier insIden("1");
        const auto serviceHandlesResult =
            com::bosch::wave3::esm::proxy::EsmInterfaceProxy::FindService(insIden);
        if (serviceHandlesResult.HasValue())
        {
            auto serviceHandles = serviceHandlesResult.Value();
            if (serviceHandles.size() > 0)
            {
                DIAG_LOG_I << "[DiagEthernetClient] findAndSubscribeEthIf(): Get proxy";
                m_ethInterface_proxy = std::make_unique<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>(serviceHandles[0U]);
                ret = true;
            }
            else
            {
                ret = false;
                DIAG_LOG_I << "[DiagEthernetClient] findAndSubscribeEthIf(): server list is 0";
            }
        }
        else
        {
            ret = false;
            DIAG_LOG_I << "[DiagEthernetClient] findAndSubscribeEthIf(): server not found";
        }
    }
    else
    {
        ret = true;
        DIAG_LOG_I << "[DiagEthernetClient] findAndSubscribeEthIf(): server has found, not need to find";
    }
    DIAG_LOG_I << "[DiagEthernetClient] exit findAndSubscribeEthIf";
    return ret;
}

void DiagEthernetClient::getPortLinkStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortLinkStatus(portNo);
    OutputGetPortLinkStatus output = {};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        auto vecInfo = output.status;
        if (vecInfo.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortLinkStatus return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() GetPortLinkStatus successfully: " << Diag::bin2hexstr(vecInfo, true);
            status.assign(vecInfo.begin(), vecInfo.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortLinkStatus failed ";
    }
}

void DiagEthernetClient::getPortCurSqiValue(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& sqis)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortCurSqiValue(portNo);
    OutputGetPortCurSqiValue output = {};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    { 
        if(!output.sqi.empty())
        {
            std::vector<uint8_t> vecInfo = output.sqi;
            if (vecInfo.empty())
            {
                DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortCurSqiValue return an empty vector";
            }
            else
            {
                DIAG_LOG_I << "[DiagEthernetClient] Read() GetPortCurSqiValue successfully ";
                sqis.assign(vecInfo.begin(), vecInfo.end());
            }
        } 
        else 
        {
            DIAG_LOG_E << "output.sqi is uninitialized or empty.";
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortCurSqiValue failed ";
    }
}

void DiagEthernetClient::getPortMinSqiValue(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& minsqis)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortMinSqiValue(portNo);
    OutputGetPortMinSqiValue output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t> vecInfo = output.sqi;
        if (vecInfo.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() getPortMinSqiValue return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() getPortMinSqiValue successfully: " << Diag::bin2hexstr(vecInfo, true);
            minsqis.assign(vecInfo.begin(), vecInfo.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() getPortMinSqiValue failed ";
    }
}

void DiagEthernetClient::getPortDropPktNum(const std::vector<uint8_t>& portNo, std::vector<uint32_t>& pktnum)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortDropPktNum(portNo);
    OutputGetPortDropPktNum output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint32_t> vecInfo = output.pktNum;
        if (vecInfo.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() getPortDropPktNum return an empty vector";
        }
        else
        {
            std::string droppedPktStr = std::to_string(vecInfo[0]);
            for (uint8_t i = 1; i < pktnum.size(); i++)
            {
                droppedPktStr = droppedPktStr + " " + std::to_string(vecInfo[i]);
            }
            DIAG_LOG_I << "[DiagEthernetClient] Read() getPortDropPktNum successfully: " << droppedPktStr;
            pktnum.assign(vecInfo.begin(), vecInfo.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() getPortDropPktNum failed ";
    }
}

void DiagEthernetClient::getPortPolarityStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortPolarityStatus(portNo);
    OutputGetPortPolarityStatus output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t>& vecInfo = output.status;
        if (vecInfo.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortPolarityStatus return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() GetPortPolarityStatus successfully ";
            status.assign(vecInfo.begin(), vecInfo.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortPolarityStatus failed ";
    }
}

void DiagEthernetClient::getPortMode(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& mode)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto ret = m_ethInterface_proxy->GetPortMode(portNo);
    OutputGetPortMode output{};
    if (getFutureResult(output, std::move(ret), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t>& vecMode = output.mode;
        if (vecMode.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortMode return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() GetPortMode invoked successfully: " << Diag::bin2hexstr(vecMode, true);
            mode.assign(vecMode.begin(), vecMode.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortMode failed ";
    }
}

void DiagEthernetClient::getPortTestMode(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& testmode)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto ret = m_ethInterface_proxy->GetPortTestMode(portNo);
    OutputGetPortTestMode output{};
    if (getFutureResult(output, std::move(ret), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t>& vecMode = output.mode;
        if (vecMode.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() getPortTestMode return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() getPortTestMode invoked successfully: " << Diag::bin2hexstr(vecMode, true);
            testmode.assign(vecMode.begin(), vecMode.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() getPortTestMode failed ";
    }
}

void DiagEthernetClient::getPortFramLoseRate(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& loserate)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto ret = m_ethInterface_proxy->ReadPortFramLoseRate(portNo);
    OutputReadPortFramLoseRate output{};
    if (getFutureResult(output, std::move(ret), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t>& vecMode = output.rate;
        if (vecMode.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() getPortFramLoseRate return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() getPortFramLoseRate invoked successfully: " << Diag::bin2hexstr(vecMode, true);
            loserate.assign(vecMode.begin(), vecMode.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() getPortFramLoseRate failed ";
    }
}

void DiagEthernetClient::getPortSpeed(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& speed)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return;
    }
    auto res = m_ethInterface_proxy->GetPortSpeed(portNo);
    OutputGetPortSpeed output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        std::vector<uint8_t>& vecSpeed = output.speed;
        if (vecSpeed.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortSpeed return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() GetPortSpeed invoked successfully: " << Diag::bin2hexstr(vecSpeed, true);
            speed.assign(vecSpeed.begin(), vecSpeed.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetPortSpeed failed ";
    }
}

bool DiagEthernetClient::getPingTest(EsmResult& esmResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return isSuccess;
    }
    auto res = m_ethInterface_proxy->GetMgbe0_0WorkState();
    OutputGetMgbe0_0WorkState output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        esmResult = (output.result);
        isSuccess = true;
        DIAG_LOG_D << "[DiagEthernetClient] Read() GetMgbe0_0WorkState res " << static_cast<uint8_t>(esmResult);
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetMgbe0_0WorkState failed ";
    }
    return isSuccess;
}

std::string DiagEthernetClient::getEsmSwitchFwVersion()
{
    std::string ret;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return ret;
    }
    auto res = m_ethInterface_proxy->GetEsmSwitchFwVersion();
    OutputGetEsmSwitchFwVersion output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        string switch_swVer = output.switchFwVer;
        if (switch_swVer.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Read() GetEthSwitchSwVersion return an empty string";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Read() GetEthSwitchSwVersion successfully ";
            std::ignore = ret.assign(switch_swVer.begin(), switch_swVer.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetEthSwitchSwVersion failed ";
    }
    return ret;
}

bool DiagEthernetClient::getSwitchEfuseStatus(EfuseStatus& efuseStatus)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return isSuccess;
    }
    auto res = m_ethInterface_proxy->GetSwitchEfuseStatus();
    OutputGetSwitchEfuseStatus output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        efuseStatus = (output.status);
        isSuccess = true;
        DIAG_LOG_D << "[DiagEthernetClient] Read() GetEthSwitchEfuseStatus res " << static_cast<uint8_t>(efuseStatus);
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() GetSwitchEfuseStatus failed ";
    }
    return isSuccess;
}

bool DiagEthernetClient::getSwitchReg(uint8_t port, uint16_t regAddr, uint32_t& regVal)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() can not find service : EthInterface ";
        return isSuccess;
    }
    auto res = m_ethInterface_proxy->ReadSwitchReg(port, regAddr);
    OutputReadSwitchReg output{};
    if (getFutureResult(output, std::move(res), 20000)) /*PRQA S 3228 ++*/
    {
        regVal = output.regVal;
        isSuccess = true;
        DIAG_LOG_D << "[DiagEthernetClient] Read() ReadSwitchReg res " << ara::log::HexFormat(regVal);
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Read() ReadSwitchReg failed ";
    }
    return isSuccess;
}

uint8_t DiagEthernetClient::getPortSpeedMode(uint8_t speed, uint8_t mode) //PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    constexpr uint8_t _100M = static_cast<uint8_t>(PortSpeed::SPEED_100M);
    constexpr uint8_t _1000M = static_cast<uint8_t>(PortSpeed::SPEED_1G);
    constexpr uint8_t MASTER = static_cast<uint8_t>(PortMode::MASTER);
    constexpr uint8_t SLAVE = static_cast<uint8_t>(PortMode::SLAVE);
    // 1000M & master
    if ((_1000M == speed) && (MASTER == mode))
    {
        return 0x00u;
    }
    // 1000M & slave
    else if ((_1000M == speed) && (SLAVE == mode))
    {
        return 0x01u;
    }
    // 100M & master
    else if ((_100M == speed) && (MASTER == mode))
    {
        return 0x02u;
    }
    // 100M & slave
    else if ((_100M == speed) && (SLAVE == mode))
    {
        return 0x03u;
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] getPortSpeedMode error, speed:" << speed << " mode:" << mode;
        return 0xFFu;
    }
}

void DiagEthernetClient::setPortTestMode(std::vector<uint8_t> phyId, std::vector<uint8_t> mode, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] setPortTestMode() can not find service : EthInterface ";
        return;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() set phy test mode.";
    auto resFuture = m_ethInterface_proxy->SetPortTestMode(std::move(phyId), std::move(mode));
    OutputSetPortTestMode output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto ret = output.result;
        if (ret.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] SetPortTestMode return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] SetPortTestMode successfully ";
            for (auto& state : ret)
            {
                status.push_back(static_cast<uint8_t>(state));
            }
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Start() SetPortTestMode failed";
    }
}

void DiagEthernetClient::setPortSpeed(std::vector<uint8_t> phyId, std::vector<PortSpeed> speed, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] setPortSpeed() can not find service : EthInterface ";
        return;
    }
    auto res_speed_future = m_ethInterface_proxy->SetPortSpeed(std::move(phyId), std::move(speed));
    OutputSetPortSpeed outputSpeed{};
    if (getFutureResult(outputSpeed, std::move(res_speed_future), 20000)) /*PRQA S 3228 # RB_DEVIATION_PJ-W3_qac_3228*/
    {
        auto result_speed = outputSpeed.result;
        const std::vector<uint8_t> result;
        if (result_speed.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] setPortSpeed() return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] setPortSpeed() set phy speed successfully.";
            for (auto& state : result_speed)
            {
                status.push_back(static_cast<uint8_t>(state));
            }
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] setPortSpeed() failed";
    }
}

void DiagEthernetClient::setPortMode(std::vector<uint8_t> phyId, std::vector<PortMode> mode, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] setPortMode() can not find service : EthInterface ";
        return;
    }
    auto res_mode_future = m_ethInterface_proxy->SetPortMode(std::move(phyId), std::move(mode));
    OutputSetPortMode outputMode{};
    if (getFutureResult(outputMode, std::move(res_mode_future), 20000)) /*PRQA S 3228 # RB_DEVIATION_PJ-W3_qac_3228*/ /*PRQA S 3230 # RB_DEVIATION_PJ-W3_qac_3230*/
    {
        auto result_mode = outputMode.result;
        const std::vector<uint8_t> result;
        if (result_mode.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] SetPortMode() return an empty vector";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] SetPortMode() set phy mode successfully.";
            for (auto& state : result_mode)
            {
                status.push_back(static_cast<uint8_t>(state));
            }
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] SetPortMode() failed";
    }
}

bool DiagEthernetClient::enableTcpdump(uint8_t portId, uint16_t durationTime, EsmResult& esmResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] enableTcpdump() can not find service : EthInterface ";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() tcp dump.";
    DIAG_LOG_D << "[DiagEthernetClient] Start() Port No:" << static_cast<uint16_t>(portId)
               << " Duration time:" << durationTime;

    auto resFuture = m_ethInterface_proxy->EnableTcpdump(portId, durationTime);
    OutputEnableTcpdump output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        esmResult = (output.result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] EnableTcpdump timeout";
    }
    return isSuccess;
}

bool DiagEthernetClient::disableTcpDump(EsmResult& esmResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] disableTcpDump() can not find service : EthInterface ";
        return isSuccess;
    }
    DIAG_LOG_I << "Stop() tcp dump.";
    auto resFuture = m_ethInterface_proxy->DisableTcpDump();
    OutputDisableTcpDump output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        esmResult = (output.result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "Stop() DisableTcpDump timeout";
    }
    return isSuccess;
}

bool DiagEthernetClient::enableSwitchPortMirror(uint8_t dstPort, uint16_t srcPorts, uint16_t durationTime, EsmResult& esmResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] enableSwitchPortMirror() can not find service : EthInterface ";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() port mirror.";
    DIAG_LOG_D << "[DiagEthernetClient] Start() Mirror Ports " << srcPorts << " to:" << static_cast<uint16_t>(dstPort) << "during time " << durationTime;
    auto resFuture = m_ethInterface_proxy->EnableSwitchPortMirror(dstPort, srcPorts, durationTime);
    OutputEnableSwitchPortMirror output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        esmResult = (output.result);
        isSuccess = true;
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Start() EnableSwitchPortMirror timeout";
    }
    return isSuccess;
}

bool DiagEthernetClient::disableSwitchPortMirror(EsmResult& esmResult)
{
    bool isSuccess = false;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] disableSwitchPortMirror() can not find service : EthInterface ";
        return isSuccess;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Stop() port mirror.";
    auto resFuture = m_ethInterface_proxy->DisableSwitchPortMirror();
    OutputDisableSwitchPortMirror output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        esmResult = (output.result);
        isSuccess = true;
        DIAG_LOG_D << "[DiagEthernetClient] Stop() port mirror result: " << static_cast<uint8_t>(esmResult);
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Stop() DisableSwitchPortMirror timeout";
    }
    return isSuccess;
}

void DiagEthernetClient::getPortMibStatistics(uint8_t dstPort, std::vector<uint32_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] getPortMibStatistics() can not find service : EthInterface ";
        return;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() get ports " << dstPort << " MIB statistics.";
    auto resFuture = m_ethInterface_proxy->GetPortMibStatistics(dstPort);
    OutputGetPortMibStatistics output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto result = output.mib;

        status.assign(result.begin(), result.end());
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Start() GetPortMibStatistics timeout";
    }
}

void DiagEthernetClient::getPortLineStatus(const std::vector<uint8_t>& portNo, std::vector<uint8_t>& status)
{
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] getPortLineStatus() can not find service : EthInterface ";
        return;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() get ETH_GET_CURRENT_LINE_STATUS.";
    auto resFuture = m_ethInterface_proxy->GetPortLineStatus(portNo);
    OutputGetPortLineStatus output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto result = output.status;
        for (auto& temp : result)
        {
            status.push_back(static_cast<uint8_t>(temp));
        }
        DIAG_LOG_I << "[DiagEthernetClient] Start() GetPortLineStatus successfully: " << Diag::bin2hexstr(status, true);
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Start() GetPortLineStatus timeout";
    }
}

std::string DiagEthernetClient::ethWildcardCmd(std::string req_data)
{
    std::string result;
    if (!findAndSubscribeEthIf())
    {
        DIAG_LOG_E << "[DiagEthernetClient] ethWildcardCmd() can not find service : EthInterface ";
        return result;
    }
    DIAG_LOG_I << "[DiagEthernetClient] Start() test info.";
    auto resFuture = m_ethInterface_proxy->EthWildcardCmd(req_data);
    OutputEthWildcardCmd output{};
    if (getFutureResult(output, std::move(resFuture), 20000)) /*PRQA S 3228 ++*/
    {
        auto ret = output.rsp;
        if (ret.empty())
        {
            DIAG_LOG_E << "[DiagEthernetClient] Start() EthWildcardCmd return an empty string";
        }
        else
        {
            DIAG_LOG_I << "[DiagEthernetClient] Start() EthWildcardCmd successfully";
            std::ignore = result.assign(ret.begin(), ret.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagEthernetClient] Start() EthWildcardCmd timeout";
    }
    return result;
}

} // namespace proxy
} // namespace rbcommon
} // namespace diag
