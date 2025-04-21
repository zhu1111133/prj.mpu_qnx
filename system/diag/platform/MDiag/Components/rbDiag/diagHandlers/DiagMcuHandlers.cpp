/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagLog.h"
#include "DiagMcuHandlers.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "DiagIncHandler.h"

namespace Diag {
namespace MDiag {
namespace Mcu {

/**
* @brief The DiagMasterMcuHandler class is used for set/get Master Mcu info
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL(DiagMasterMcuHandlers)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    DIAG_LOG_V <<"-- DiagMasterMcuHandler --";

    const uint8_t msg_id = getServiceId(); //sid

    std::vector<uint8_t> msg_data;
    msg_data.clear();

    switch (msg_id)
    {
        case DIAG_SID_READ_DID_REQUEST:
        case DIAG_SID_WRITE_DID_REQUEST:
        {
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) >> 8 & 0xFF));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) & 0xFF));
            std::ignore = msg_data.insert(msg_data.end(), vendor_request.cbegin(), vendor_request.cend());
            break;
        }
        case DIAG_SIDROUTINE_REQUEST:
        {
            msg_data.push_back(static_cast<uint8_t>(std::get<1>(m_msgId)));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) >> 8 & 0xFF));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) & 0xFF));
            std::ignore = msg_data.insert(msg_data.end(), vendor_request.cbegin(), vendor_request.cend());
            break;
        }
        case DIAG_SID_ClearDiagnosticInfo:
        case DIAG_SID_CommunicationCtrl:
        case DIAG_SID_ControlDTCSetting:
        case DIAG_SID_reportDTCByStatusMask:
        {
            msg_data.assign(vendor_request.begin(), vendor_request.end());
            break;
        }
        case DIAG_SID_RB_SEC_REQUEST:
        {
            msg_data.push_back(static_cast<uint8_t>(std::get<1>(m_msgId)));
            std::ignore = msg_data.insert(msg_data.end(), vendor_request.cbegin(), vendor_request.cend());
            break;
        }
    default:
        {
            break;
        }
    }
    
    std::vector<uint8_t> responseData = {};

    const SendIncStatus status = DiagIncHandler::getInstance().sendIncMsg(MASTER_MCU,msg_id,msg_data,responseData);

    switch (status)
    {
        case SendIncStatus::FAILURE:
        {
            DIAG_LOG_E <<"DiagMasterMcuHandler is Failed!";
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
            break;
        }
        case SendIncStatus::POSITIVE_RESP:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler is positive resp!";
            vendor_response.assign(responseData.begin(),responseData.end());
            retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
            break;
        }
        case SendIncStatus::NEGATIVE_RESP:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler is nagative resp!";
            if (msg_id == DIAG_SID_ClearDiagnosticInfo ||
                msg_id == DIAG_SID_CommunicationCtrl ||
                msg_id == DIAG_SID_ControlDTCSetting ||
                msg_id == DIAG_SID_reportDTCByStatusMask)
            {
                // nrc content of 19/14/28/85 should be passed to message handler directly
                retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
            }
            else
            {
                // negitive resp 22/2e/31 from mcu will be set to nrc 22 by MDiag
                retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
            }
            vendor_response.assign(responseData.begin(),responseData.end());
            break;
        }
        default:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler unrecognized inc status: " << static_cast<uint8_t>(status);
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
    }

    return retCode;
}

} // namespace Mcu
} // namespace MDiag
} // namespace Diag
