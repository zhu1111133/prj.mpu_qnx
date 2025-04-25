#include "DiagCEthernetHandlers.h"
#include "DiagEthernetClient.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
/* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000 */
namespace Diag {
namespace MDiag {
namespace CEthernet {

using diag::rbcommon::proxy::DiagEthernetClient;

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYLinkStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY Status --";

    std::vector<uint8_t> vecLinkStatus;
    DiagEthernetClient::getInstance().getPortLinkStatus(ETH_PHY_CUST_V, vecLinkStatus);

    if (vecLinkStatus.size() != 0)
    {
        bool portErr = false;

        for (const auto& status : vecLinkStatus)
        {
            if (0x80 == (status & ETH_RET_ERROR_FLAG_BIT))
            {
                DIAG_LOG_E << "[DiagCEthernetHandler] port error: " << status;
                portErr = true;
                break;
            }
        }
        if (!portErr)
        {
            DIAG_LOG_D << "[DiagCEthernetHandler] GetPortLinkStatus successfully: " << bin2hexstr(vecLinkStatus, true);
            std::ignore = vecLinkStatus.insert(vecLinkStatus.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_4008_RESERVE);
            combineVectorToU8(vecLinkStatus, vendor_response, 1u);
        }
        else
        {
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client false";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYMinSqi)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY mini sqi --";

    std::vector<uint8_t> vecMinSqi;
    DiagEthernetClient::getInstance().getPortMinSqiValue(ETH_PHY_CUST_V, vecMinSqi);

    if (vecMinSqi.size() != 0)
    {
        std::ignore = vecMinSqi.insert(vecMinSqi.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_4009_RESERVE);
        DIAG_LOG_I << "[DiagCEthernetHandler] getPortMinSqiValue successfully: " << bin2hexstr(vecMinSqi, true);
        vendor_response.assign(vecMinSqi.begin(), vecMinSqi.end());
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client error";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYDroppedFrame)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY dropped frame number --";

    std::vector<uint32_t> pktNum;
    DiagEthernetClient::getInstance().getPortDropPktNum(ETH_PHY_CUST_V, pktNum);
    if (pktNum.size() != 0)
    {
        std::ignore = pktNum.insert(pktNum.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_400A_RESERVE);
        vendor_response.clear();
        for (const auto& num : pktNum)
        {
            std::vector<uint8_t> ret_port;
            Diag::convertUint32ToUint8Vector(num, ret_port);
            std::ignore = vendor_response.insert(vendor_response.end(), ret_port.begin(), ret_port.end());
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client false";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYSqi)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY SQI --";

    std::vector<uint8_t> vecCurSqi;
    DiagEthernetClient::getInstance().getPortCurSqiValue(ETH_PHY_CUST_V, vecCurSqi);

    if (vecCurSqi.size() != 0)
    {
        std::ignore = vecCurSqi.insert(vecCurSqi.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_400B_RESERVE);
        DIAG_LOG_I << "[DiagCEthernetHandler] GetPortCurSqiValue successfully: " << bin2hexstr(vecCurSqi, true);
        vendor_response.assign(vecCurSqi.begin(), vecCurSqi.end());
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client error";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY master/slave mode --";

    std::vector<uint8_t> vecPhyMode;
    DiagEthernetClient::getInstance().getPortMode(ETH_PHY_CUST_V, vecPhyMode);
    if (vecPhyMode.size() != 0)
    {
        bool portErr = false;

        for (const auto& status : vecPhyMode)
        {
            if (0x80 == (status & ETH_RET_ERROR_FLAG_BIT))
            {
                DIAG_LOG_E << "[DiagCEthernetHandler] port error: " << status;
                portErr = true;
                break;
            }
        }
        if (!portErr)
        {
            DIAG_LOG_D << "[DiagCEthernetHandler] getPortMode successfully: " << bin2hexstr(vecPhyMode, true);
            std::ignore = vecPhyMode.insert(vecPhyMode.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_400C_RESERVE);
            combineVectorToU8(vecPhyMode, vendor_response, 1u);
        }
        else
        {
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client false";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYTestMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY Test Mode --";

    std::vector<uint8_t> vecTestMode;
    DiagEthernetClient::getInstance().getPortTestMode(ETH_PHY_CUST_V, vecTestMode);

    if (vecTestMode.size() != 0)
    {
        std::ignore = vecTestMode.insert(vecTestMode.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), DID_400D_RESERVE);
        DIAG_LOG_I << "[DiagCEthernetHandler] GetPortCurSqiValue successfully: " << bin2hexstr(vecTestMode, true);
        vendor_response.assign(vecTestMode.begin(), vecTestMode.end());
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] eth client error";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadPHYDroppedFramePercentange)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY Status --";

    std::vector<uint8_t> droppedRate;
    DiagEthernetClient::getInstance().getPortFramLoseRate(ETH_PHY_CUST_V, droppedRate);

    if (droppedRate.size() != 0)
    {
        // each port have a integer byte and a fractional byte, so reserve byte should be double
        std::ignore = droppedRate.insert(droppedRate.end(), (ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size()) * 2, DID_400B_RESERVE);
        vendor_response.assign(droppedRate.begin(), droppedRate.end());
    }
    else
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] Read PHY Status size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}


DEF_HANDLER_FACTORY_AND_METHOD_IMPL(GetPortLineStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] Read PHY Status --";

    std::vector<uint8_t> vecReq;             // seprated req from bit to byte
    std::vector<uint8_t> vecRet;             // diag resp in vector uint8
    std::vector<uint8_t> vecReqPhy;          // vector para for GetPortLineStatus
    Diag::seprateU8ToVector({vendor_request[0]}, vecReq, ETH_RESERVE_BIT);
    std::ignore = vecReq.erase((vecReq.begin() + ETH_PHY_CUST_V.size()), vecReq.end()); // cut req according to number of required phy
    for (uint8_t i=0; i<vecReq.size(); i++)     /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
    {
        if (vecReq[i] == static_cast<uint8_t>(ETH_PHY_REQ::INACTIVE))
        {
            vecRet.push_back(ETH_SET_WITHOUT_REQ);
        }
        else
        {
            vecRet.push_back(0xfe);
            vecReqPhy.push_back(ETH_PHY_CUST_V[i]);
        }
    }
    DIAG_LOG_D << "Read() getPortLineStatus vecReqPhy: " << bin2hexstr(vecReqPhy, true);
    if (vecReqPhy.size() != 0)
    {
        std::vector<uint8_t> vecCable;
        DiagEthernetClient::getInstance().getPortLineStatus(std::move(vecReqPhy), vecCable);

        if (vecCable.empty())
        {
            DIAG_LOG_E << "[DiagCEthernetHandler] Read PHY vecCable size is 0";
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
        else
        {
            DIAG_LOG_I << "Read() GetPortLineStatus successfully: " <<  Diag::bin2hexstr(vecCable, true);
            uint8_t j = 0;
            for (uint8_t i=0; i<vecRet.size(); i++)     /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                if (vecReq[i] == static_cast<uint8_t>(ETH_PHY_REQ::ACTIVE))
                {
                    vecRet[i] = static_cast<uint8_t>(vecCable[j]);
                    j++;
                }
            }
            DIAG_LOG_D << "Read() GetPortLineStatus invoked successfully: " <<  Diag::bin2hexstr(vecRet, true);
        }
    }
    std::ignore = vecRet.insert(vecRet.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), RID_4085_01_RESERVE);
    vendor_response.assign(vecRet.begin(), vecRet.end());
    return retCode;

}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(SetPortMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] SetPortMode --";
    std::vector<uint8_t> vecReq;              // seprated req from bit to byte
    std::vector<PortMode> vecPhyMode;         // convert req from byte to PortMode
    Diag::seprateU8ToVector({vendor_request[0]}, vecReq, ETH_RESERVE_BIT);
    std::ignore = vecReq.erase((vecReq.begin() + ETH_PHY_CUST_V.size()), vecReq.end()); // cut req according to number of required phy
    DIAG_LOG_D << "Read() SetPortMode input mode: " << bin2hexstr(vecReq, true);
    for (auto& item : vecReq)
    {
        vecPhyMode.push_back(static_cast<PortMode>(item));
    }
    std::vector<uint8_t> status;
    DiagEthernetClient::getInstance().setPortMode(ETH_PHY_CUST_V, std::move(vecPhyMode), status);

    if (status.empty())
    {
        DIAG_LOG_E << "[DiagCEthernetHandler] SetPortMode size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        std::vector<uint8_t> vecSetResultU8;        // convert out of SetPortMode to U8
        for(auto& item : status)
        {
            if (item == static_cast<uint8_t>(EsmResult::SUCCESS))
            {
                vecSetResultU8.push_back(ETH_SET_SUCCESS);
            }
            else
            {
                vecSetResultU8.push_back(ETH_SET_FAILED);
            }
        }
        DIAG_LOG_D << "Read() SetPortMode invoked successfully: " << bin2hexstr(vecSetResultU8, true);
        std::ignore = vecSetResultU8.insert(vecSetResultU8.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), RID_4086_01_RESERVE);
        std::vector<uint8_t> vecRet;              // diag resp in bit
        Diag::combineVectorToU8(vecSetResultU8, vecRet, ETH_PHY_ID_BIT);
        DIAG_LOG_I << "Read() ret: " << bin2hexstr(vecRet, true);

        vendor_response.assign(vecRet.begin(), vecRet.end());
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(SetPortTestMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCEthernetHandler] SetPortTestMode --";
    /* SetPortTestMode */
    std::vector<uint8_t> vecReq;            // seprated req from bit to byte
    std::vector<uint8_t> vecRet;            // diag resp in vector uint8
    std::vector<uint8_t> vecReqPhy;         // vector para for SetPortTestMode
    std::vector<uint8_t> vecReqTestMode;    // vector para for SetPortTestMode
    Diag::seprateU8ToVector({vendor_request[0]}, vecReq, 2);
    std::ignore = vecReq.erase((vecReq.begin() + ETH_PHY_CUST_V.size()), vecReq.end()); // cut req according to number of required phy
    for (uint8_t i=0; i<vecReq.size(); i++)     /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
    {
        if (vecReq[i] == static_cast<uint8_t>(ETH_PHY_REQ::INACTIVE))
        {
            vecRet.push_back(ETH_SET_WITHOUT_REQ);
        }
        else
        {
            vecRet.push_back(0xff);
            vecReqPhy.push_back(ETH_PHY_CUST_V[i]);
            vecReqTestMode.push_back(vendor_request[1]);
        }
    }
    DIAG_LOG_D << "Read() SetPortTestMode vecReqPhy: " << bin2hexstr(vecReqPhy, true);
    DIAG_LOG_D << "Read() SetPortTestMode vecReqTestMode: " << bin2hexstr(vecReqTestMode, true);
    
    if (vecReqPhy.size() != 0)
    {
        // call eth client only if phy list is not empty
        std::vector<uint8_t> status;

        DiagEthernetClient::getInstance().setPortTestMode(std::move(vecReqPhy), std::move(vecReqTestMode), status);

        if (status.empty())
        {
            DIAG_LOG_E << "[DiagCEthernetHandler] SetPortTestMode size is 0";
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
        else
        {
            size_t j = 0;
            for (uint8_t i=0; i<vecRet.size(); i++)     /*PRQA S 4297 # RB_DEVIATION_PJ-W3_qac_4297*/
            {
                if (vecReq[i] == static_cast<uint8_t>(ETH_PHY_REQ::ACTIVE))
                {
                    switch (static_cast<EsmResult>(status[j]))
                    {
                        case EsmResult::SUCCESS:
                        {
                            vecRet[i] = ETH_SET_SUCCESS;
                            break;
                        }
                        case EsmResult::TEST_MODE_NOT_SUPPORT:
                        {
                            vecRet[i] = ETH_SET_NOT_SUPPORTED;
                            break;
                        }
                        default:
                        {
                            vecRet[i] = ETH_SET_FAILED;
                            break;
                        }
                    }
                    j++;
                }
            }
            DIAG_LOG_D << "Read() SetPortTestMode invoked successfully: " << bin2hexstr(vecRet, true);
        }
    }
    std::ignore = vecRet.insert(vecRet.end(), ETH_CUST_LEN_OVERALL - ETH_PHY_CUST_V.size(), RID_4087_01_RESERVE);
    std::vector<uint8_t> vecCombinedResp;               // combine diag ret from byte to bit
    Diag::combineVectorToU8(vecRet, vecCombinedResp, ETH_PHY_TEST_MODE_BIT);
    DIAG_LOG_I << "Read() ret: " << bin2hexstr(vecCombinedResp, true);
    vendor_response.assign(vecCombinedResp.begin(), vecCombinedResp.end());
    return retCode;
}

} // namespace Ethernet
} // namespace MDiag
} // namespace Diag
