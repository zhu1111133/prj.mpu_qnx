/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagEthernetHandlers.h"
#include "DiagEthernetClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"

namespace Diag {
namespace MDiag {
namespace Ethernet {

using diag::rbcommon::proxy::DiagEthernetClient;
using diag::rbcommon::proxy::SWITCH_SW_VERSION_RESP_LEN;
using diag::rbcommon::proxy::SWITCH_PORT;
using diag::rbcommon::proxy::SWITCH_REG_ADDR;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] Read PHY Status --";

    std::vector<uint8_t> status;
    DiagEthernetClient::getInstance().getPortLinkStatus(ETH_PHY_RB_V, status);

    if (status.size() == 0)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] Read PHY Status size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(status.begin(), status.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSQIValues)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] Read SQI values --";

    std::vector<uint8_t> resp = {};
    DiagEthernetClient::getInstance().getPortCurSqiValue(ETH_PHY_RB_V, resp);

    if (resp.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] Read SQI values size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPolarityDetectionStatus)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadPolarityDetectionStatus --";

    std::vector<uint8_t> resp = {};
    DiagEthernetClient::getInstance().getPortPolarityStatus(ETH_PHY_RB_V, resp);

    if (resp.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadPolarityDetectionStatus size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resp.begin(), resp.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYSpeedMode)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadPHYSpeedMode --";

    std::vector<uint8_t> respSpeed = {};

    DiagEthernetClient::getInstance().getPortSpeed(ETH_PHY_RB_V, respSpeed);

    if (respSpeed.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadPHYSpeedMode-speed size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    std::vector<uint8_t> respMode = {};
    DiagEthernetClient::getInstance().getPortMode(ETH_PHY_RB_V, respMode);

    if (respMode.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadPHYSpeedMode-mode size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    std::vector<uint8_t> vecInfo;
    for (size_t i = 0; i < respSpeed.size() && i < respMode.size(); i++) /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
    {
        const auto speedMode = DiagEthernetClient::getInstance().getPortSpeedMode(respSpeed[i], respMode[i]);
        vecInfo.push_back(speedMode);
    }
    vendor_response.assign(vecInfo.begin(), vecInfo.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPingTestStatus)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadPingTestStatus --";

    EsmResult resp = EsmResult::SUCCESS;
    const auto isSuccess = DiagEthernetClient::getInstance().getPingTest(resp);

    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadPingTestStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.push_back(static_cast<uint8_t>(resp));
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSwitchSWVersion)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadSwitchSWVersion --";

    std::string switch_swVer = DiagEthernetClient::getInstance().getEsmSwitchFwVersion();

    if (switch_swVer.size() == 0)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadSwitchSWVersion switch_swVer size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.assign(switch_swVer.begin(), switch_swVer.end());

    if (SWITCH_SW_VERSION_RESP_LEN > vendor_response.size())
    {
        std::ignore = vendor_response.insert(vendor_response.cend(), SWITCH_SW_VERSION_RESP_LEN - vendor_response.size(), static_cast<uint8_t>(' '));
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSwitchEFuseStatus)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadSwitchEFuseStatus --";

    EfuseStatus resp = EfuseStatus::NONE_EFUSE;
    const auto isSuccess = DiagEthernetClient::getInstance().getSwitchEfuseStatus(resp);

    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadSwitchEFuseStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    vendor_response.push_back(static_cast<uint8_t>(resp));
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSwitchChipID)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] ReadSwitchChipID --";

    uint32_t resp = 0u;
    auto const isSuccess = DiagEthernetClient::getInstance().getSwitchReg(SWITCH_PORT, SWITCH_REG_ADDR, resp);

    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] ReadSwitchChipID failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    Diag::convertUint32ToUint8Vector(resp, vendor_response);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartPHYTestMode)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] StartPHYTestMode --";
    if (vendor_request.size() < 2)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagEthernetHandler] StartPHYTestMode failed for vendor_request invalid :size() < 2 ";
        return retCode;
    }
    std::vector<uint8_t> respStatus = {};
    std::vector<uint8_t> phyId;
    phyId.push_back(vendor_request[0]);
    std::vector<uint8_t> mode;
    mode.push_back(vendor_request[1]);
    DiagEthernetClient::getInstance().setPortTestMode(std::move(phyId), std::move(mode), respStatus);
    if (respStatus.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartPHYTestMode return an empty status ";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        std::ignore = vendor_response.insert(vendor_response.cend(), respStatus.cbegin(), respStatus.cend());
        DIAG_LOG_I << "[DiagEthernetHandler] StartPHYTestMode successfully ";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartPHYSpeedAndMasterSlave)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] StartPHYSpeedAndMasterSlave --";
    if (vendor_request.size() < 3)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagEthernetHandler] StartPHYSpeedAndMasterSlave failed for vendor_request invalid :size() < 3 ";
        return retCode;
    }
    std::vector<uint8_t> respSpeedStatus = {};
    std::vector<uint8_t> respModeStatus = {};
    std::vector<uint8_t> phyId;
    phyId.push_back(vendor_request[0]);
    std::vector<PortMode> mode;
    mode.push_back(static_cast<PortMode>(vendor_request[1]));
    std::vector<PortSpeed> speed;
    speed.push_back(static_cast<PortSpeed>(vendor_request[2]));

    DiagEthernetClient::getInstance().setPortSpeed(phyId, std::move(speed), respSpeedStatus);
    DiagEthernetClient::getInstance().setPortMode(std::move(phyId), std::move(mode), respModeStatus);
    if (respSpeedStatus.empty() || respModeStatus.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartPHYSpeedAndMasterSlave return an empty status ";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(respModeStatus[0]);
        vendor_response.push_back(respSpeedStatus[0]);
        DIAG_LOG_I << "[DiagEthernetHandler] StartPHYSpeedAndMasterSlave successfully ";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartTCPDumpAction)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] StartTCPDumpAction --";
    if (vendor_request.size() < 3)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagEthernetHandler] StartTCPDumpAction failed for vendor_request invalid :size() < 3 ";
        return retCode;
    }
    EsmResult esmResult = EsmResult::SUCCESS;
    const uint8_t portId = vendor_request[0];
    const uint16_t durationTime = static_cast<uint16_t>((static_cast<uint16_t>(vendor_request[1]) << 8) | static_cast<uint16_t>(vendor_request[2])); /*PRQA S 3133 ++*/
    const auto isSuccess = DiagEthernetClient::getInstance().enableTcpdump(portId, durationTime, esmResult);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartTCPDumpAction failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(esmResult));
        DIAG_LOG_I << "[DiagEthernetHandler] StartTCPDumpAction successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopTCPDumpAction)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] StopTCPDumpAction --";
    EsmResult esmResult = EsmResult::SUCCESS;
    const auto isSuccess = DiagEthernetClient::getInstance().disableTcpDump(esmResult);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StopTCPDumpAction failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(esmResult));
        DIAG_LOG_I << "[DiagEthernetHandler] StopTCPDumpAction successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartPortMirror)
{
    int32_t retCode = static_cast<int32_t>(static_cast<int32_t>(eDiaResult::DIA_SUCCESS));
    DIAG_LOG_V << "----[DiagEthernetHandler] StartPortMirror --";
    if (vendor_request.size() < 5)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagEthernetHandler] StartPortMirror failed for vendor_request invalid :size() < 5 ";
        return retCode;
    }
    EsmResult esmResult = EsmResult::SUCCESS;
    const uint8_t dstPort = vendor_request[0];
    const uint16_t srcPorts = static_cast<uint16_t>((static_cast<uint16_t>(vendor_request[1]) << 8) | static_cast<uint16_t>(vendor_request[2]));     /*PRQA S 3133 ++*/
    const uint16_t durationTime = static_cast<uint16_t>((static_cast<uint16_t>(vendor_request[3]) << 8) | static_cast<uint16_t>(vendor_request[4])); /*PRQA S 3133 ++*/
    const auto isSuccess = DiagEthernetClient::getInstance().enableSwitchPortMirror(dstPort, srcPorts, durationTime, esmResult);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartPortMirror failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(esmResult));
        DIAG_LOG_I << "[DiagEthernetHandler] StartPortMirror successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StopPortMirror)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] StopPortMirror --";
    EsmResult esmResult = EsmResult::SUCCESS;
    const auto isSuccess = DiagEthernetClient::getInstance().disableSwitchPortMirror(esmResult);
    if (!isSuccess)
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StopPortMirror failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(static_cast<uint8_t>(esmResult));
        DIAG_LOG_I << "[DiagEthernetHandler] StopPortMirror successfully";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartReadPHYMibStatistics)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] StartReadPHYMibStatistics --";
    if (vendor_request.size() < 1)
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        DIAG_LOG_I << "[DiagEthernetHandler] StartReadPHYMibStatistics failed for vendor_request invalid :size() < 1 ";
        return retCode;
    }
    std::vector<uint32_t> status = {};
    const uint8_t dstPort = vendor_request[0];
    DiagEthernetClient::getInstance().getPortMibStatistics(dstPort, status);
    if (status.empty())
    {
        vendor_response.push_back(0x01);
        DIAG_LOG_E << "[DiagEthernetHandler] StartReadPHYMibStatistics failed";
    }
    else
    {
        vendor_response.push_back(0x00);
        std::vector<uint8_t> tempU8;
        for (auto& mibItem : status)
        {
            Diag::convertUint32ToUint8Vector(mibItem, tempU8);
            std::ignore = vendor_response.insert(vendor_response.cend(), tempU8.cbegin(), tempU8.cend()); /* PRQA S 3804 #RB_DEVIATION_PJ-W3_qac_3804*/
        }
        DIAG_LOG_I << "[DiagEthernetHandler] StartReadPHYMibStatistics successfully " << Diag::bin2hexstr(vendor_response, true);
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(StartReadPHYLineStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] StartReadPHYLineStatus --";
    std::vector<uint8_t> status = {};
    DiagEthernetClient::getInstance().getPortLineStatus(ETH_PHY_RB_V, status);
    if (status.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartReadPHYLineStatus failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(status.begin(), status.end());
        DIAG_LOG_I << "[DiagEthernetHandler] StartReadPHYLineStatus successfully ";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(StartEsmTest)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagEthernetHandler] StartEsmTest --";
    // if (vendor_request.size() < 1)
    // {
    //     retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    //     DIAG_LOG_I << "[DiagEthernetHandler] StartEsmTest failed for vendor_request invalid :size() < 1 ";
    //     return retCode;
    // }
    std::string req_data(vendor_request.begin(), vendor_request.end());
    std::string result = DiagEthernetClient::getInstance().ethWildcardCmd(std::move(req_data));
    if (result.empty())
    {
        DIAG_LOG_E << "[DiagEthernetHandler] StartEsmTest failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(result.begin(), result.end());
        DIAG_LOG_I << "[DiagEthernetHandler] StartEsmTest successfully ";
    }
    return retCode;
}
} // namespace Ethernet
} // namespace MDiag
} // namespace Diag
