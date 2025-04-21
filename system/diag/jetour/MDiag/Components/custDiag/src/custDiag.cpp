/* PRQA S 4631 EOF #RB_DEVIATION_PJ-W3_qac_4631*/
/* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qac_3803*/
#include "custDiag.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "DiagIncHandler.h"
#include "DiagCEthernetHandlers.h"
#include "DiagCSystemInfoHandlers.h"
#include "DiagAswInfoHandlers.h"
#include "DiagDMClient.h"

namespace Diag
{
namespace MDiag
{

custDiag* custDiag::mDiagServicePtr = nullptr;

/**
* @brief The DiagMasterMcuHandler class is used for set/get Master Mcu info
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL(DiagCustMasterMcuHandlers)
{
    int32_t retCode = 0;

    DIAG_LOG_V <<"-- DiagCustMasterMcuHandlers --";

    const uint8_t msg_id = std::get<0>(m_msgId); //sid

    std::vector<uint8_t> msg_data;
    msg_data.clear();

    switch (msg_id)
    {
        case DIAG_SID_READ_DID_REQUEST:
        case DIAG_SID_WRITE_DID_REQUEST:
        {
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) >> 8 & 0xFF));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) & 0xFF));
            msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        }
        break;
        case DIAG_SIDROUTINE_REQUEST:
        {
            msg_data.push_back(static_cast<uint8_t>(std::get<1>(m_msgId)));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) >> 8 & 0xFF));
            msg_data.push_back(static_cast<uint8_t>((std::get<2>(m_msgId)) & 0xFF));
            msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        }
        break;
    default:
        {
            break;
        }
    }
    
    std::vector<uint8_t> responseData;

    const SendIncStatus status = DiagIncHandler::getInstance().sendIncMsg(MASTER_MCU, msg_id, msg_data, responseData);
    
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
            // if and only if negitive resp 22/2e/31 from mcu will be set to nrc 22 by MDiag
            vendor_response.assign(responseData.begin(),responseData.end());
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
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

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(DiagProgrammingSessionCheck)
{
    std::ignore = vendor_request;
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    DIAG_LOG_D << "-- check programming session pre condition --";
    const auto mcuHandler = DiagCustMasterMcuHandlers::myFactory.createInstance();
    if (mcuHandler == nullptr)
    {
        DIAG_LOG_E << "mcu handler create failed";
    }
    else
    {
        const std::vector<uint8_t> req;
        std::vector<uint8_t> resp;
        mcuHandler->setMessageId(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x0203));
        const auto ret = mcuHandler->IMessageIdHandler(req,resp);
        if (ret != static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
        {
            DIAG_LOG_E << "mcu handler failed";
        }
        else
        {
            DIAG_LOG_I << "programming session pre condition: " << Diag::bin2hexstr(resp, true) << " expect status is 0x00";
            if (resp.size() == 1 && resp[0] == 0x00)
            {
                retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
            }
            else
            {
                DIAG_LOG_E << "mcu resp length is incorrect or status is not expected";
            }
        }
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(DiagHardResetCheck)
{
    std::ignore = vendor_request;
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    DIAG_LOG_D << "-- check hard reset pre condition --";
    const auto mcuHandler = DiagCustMasterMcuHandlers::myFactory.createInstance();
    if (mcuHandler == nullptr)
    {
        DIAG_LOG_E << "mcu handler create failed";
    }
    else
    {
        const std::vector<uint8_t> req;
        std::vector<uint8_t> resp;
        mcuHandler->setMessageId(std::make_tuple(0x22,SSID_UNUSED,0x4002));
        const auto ret = mcuHandler->IMessageIdHandler(req,resp);
        if (ret != static_cast<int32_t>(eDiaResult::DIA_SUCCESS))
        {
            DIAG_LOG_E << "mcu handler failed";
        }
        else
        {
            DIAG_LOG_I << "current speed read is " << Diag::bin2hexstr(resp, true) << " expect below 0x50 (5 km/h)";
            if (resp.size() == 2)
            {
                const uint16_t speed = (static_cast<uint16_t>(resp[0]) << 8) | static_cast<uint16_t>(resp[1]); //PRQA S 3010 #RB_DEVIATION_PJ-W3_qacpp_3010
                if (speed <= 0x50u)    // speed should below 5 km/h, there is a conversion between resp and acctual value, so 5/0.0625 = 80
                {
                    retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
                }
                else
                {
                    DIAG_LOG_E << "speed is not in required range";
                }
            }
            else
            {
                DIAG_LOG_E << "mcu resp length is incorrect";
            }
        }
    }
    return retCode;
}

custDiag::custDiag()
    : diag::clear::dtc::skeleton::Svi_DiagClearDtcSkeleton{"1"}
{
}
custDiag::~custDiag()
{
    if(mDiagServicePtr != nullptr)
    {
        delete mDiagServicePtr; //PRQA S 1521 #RB_DEVIATION_PJ-W3_rcma_1521
    }
}
custDiag* custDiag::createInstance()
{
    if(nullptr == mDiagServicePtr)
    {
        mDiagServicePtr = new custDiag();
    }
    return mDiagServicePtr;
}

custDiag* custDiag::getInstance()
{
    return mDiagServicePtr;
}

void custDiag::start() // PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    DIAG_LOG_I << "enter custDiag::start()";
    if(nullptr != mDiagServicePtr)
    {
        //-----------------------------START ValidationCheckHandlers---------------------------------
        conditionCheckFactories.emplace(std::make_tuple(0x10,0x02,DID_UNUSED), &DiagProgrammingSessionCheck::myFactory);// cust requirement should emplace here
        conditionCheckFactories.emplace(std::make_tuple(0x11,0x01,DID_UNUSED), &DiagHardResetCheck::myFactory);
        conditionCheckFactories.emplace(std::make_tuple(0x11,0x03,DID_UNUSED), &DiagHardResetCheck::myFactory);
        //-----------------------------END ValidationCheckHandlers---------------------------------
        //-----------------------------START DiagCustMasterMcuHandlers---------------------------------
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4001), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4002), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4003), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4004), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf011), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf011), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf091), &DiagCustMasterMcuHandlers::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x0203), &DiagCustMasterMcuHandlers::myFactory);
        //-----------------------------END DiagCustMasterMcuHandlers---------------------------------
        //-----------------------------START DiagCEthernetHandler---------------------------------
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4008), &CEthernet::ReadPHYLinkStatus::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4009), &CEthernet::ReadPHYMinSqi::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x400a), &CEthernet::ReadPHYDroppedFrame::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x400b), &CEthernet::ReadPHYSqi::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x400c), &CEthernet::ReadPHYMode::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x400d), &CEthernet::ReadPHYTestMode::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x400e), &CEthernet::ReadPHYDroppedFramePercentange::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4085), &CEthernet::GetPortLineStatus::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4086), &CEthernet::SetPortMode::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4087), &CEthernet::SetPortTestMode::myFactory);
        //-----------------------------END DiagCEthernetHandler---------------------------------
        //-----------------------------START DiagCSystemInfoHandler---------------------------------
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf180), &CSystemInfo::ReadBootSoftwareVersion::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf186), &CSystemInfo::ReadActiveDiagnosticSession::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf187), &CSystemInfo::ReadVehicleManuFacturerSn::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf187), &CSystemInfo::WriteVehicleManuFacturerSn::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf189), &CSystemInfo::ReadVehicleECUSoftwareVersion::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf089), &CSystemInfo::ReadVehicleECUHardwareVersion::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf089), &CSystemInfo::WriteVehicleECUHardwareVersion::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf013), &CSystemInfo::ReadVehicleECUSoftwareVersionPn::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf013), &CSystemInfo::WriteVehicleECUSoftwareVersionPn::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf18a), &CSystemInfo::ReadSystemSupplierId::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf18c), &CSystemInfo::ReadEcuSerialNumberId::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf18c), &CSystemInfo::WriteEcuSerialNumberId::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf190), &CSystemInfo::ReadVINDataIdentifier::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0xf190), &CSystemInfo::WriteVINDataIdentifier::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4000), &CSystemInfo::ReadADCCParameterConfigOne::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4080), &CSystemInfo::ReadADCCParameterConfigTwo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4005), &CSystemInfo::ReadProductionMode::myFactory);
        T_factories.emplace(std::make_tuple(0x2e,SSID_UNUSED,0x4005), &CSystemInfo::WriteProductionMode::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0xf160), &CSystemInfo::ReadSignaturePublicKeyStatus::myFactory);
        //-----------------------------END DiagCSystemInfoHandler---------------------------------
        //-----------------------------START DiagAswInfoHandler---------------------------------
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4007),               &Asw::ReadCalibrationParameter::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4017),               &Asw::ReadHdMapAccountError::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x401A),               &Asw::ReadImuCalibrationParameter::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4081),    &Asw::StartEolAlignment::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0x4081),   &Asw::RequestEolAlignmentResult::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4082),    &Asw::StartAftersaleAlignment::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0x4082),   &Asw::RequestAftersaleAlignmentResult::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4083),    &Asw::StartTargetInquire::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4084),    &Asw::StartDynamicAlignment::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0x4084),   &Asw::RequestDynamicAlignmentResult::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0x4088),    &Asw::StartTargetCollection::myFactory);
        T_factories.emplace(std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0x4088),   &Asw::RequestTargetCollectionResult::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4019),               &Asw::ReadCameraLinkStatus::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4020),               &Asw::ReadEDRPrelimWarnInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4021),               &Asw::ReadEDRMainWarnInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4022),               &Asw::ReadEDRAutoPartBrakeInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4023),               &Asw::ReadEDRCityANBInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4024),               &Asw::ReadEDRTargetBrakeInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4025),               &Asw::ReadEDREssInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4026),               &Asw::ReadEDRAESInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4027),               &Asw::ReadEDRRCTAInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4028),               &Asw::ReadEDRRCTBInfo::myFactory);
        T_factories.emplace(std::make_tuple(0x22,SSID_UNUSED,0x4029),               &Asw::ReadEDRFunctionCounterInfo::myFactory);
        //-----------------------------END DiagAswInfoHandler---------------------------------
    }
    else
    {
        DIAG_LOG_E << "start unexpect failed !";
        return;
    }

    const auto ret = mDiagServicePtr->Svi_DiagClearDtcSkeleton::OfferService();
    if (!ret.HasValue())
    {
        const ara::core::ErrorCode error = ret.Error();
        DIAG_LOG_E << "Svi_DiagClearDtcSkeleton Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    // get notify of func 3E 80
    std::ignore = diag::rbcommon::proxy::DiagDMClient::getInstance();
}

void custDiag::stop() // PRQA S 4212 #RB_DEVIATION_PJ-W3_qacpp_4212
{
    // unsubscribe dm func 3E 80 notify
    DIAG_LOG_I << "custDiag::stop";
    diag::rbcommon::proxy::DiagDMClient::getInstance().stop();
}

ara::core::Future<OutputDiagClearDtc> custDiag::DiagClearDtc(void)
{
    ara::core::Promise<OutputDiagClearDtc> promise;

    OutputDiagClearDtc rt{};
    rt.ret = diag::clear::dtc::VResult::E_OK;
    DIAG_LOG_I << "DiagClearDtc() request from ota client";

    constexpr uint8_t msg_id = 0x14u;

    const std::vector<uint8_t> msg_data = {0xFF,0xFF,0xFF};//clear dtc

    std::vector<uint8_t> responseData;

    const SendIncStatus status = DiagIncHandler::getInstance().sendIncMsg(MASTER_MCU,msg_id,msg_data,responseData);
    
    if(status != SendIncStatus::POSITIVE_RESP)
    {
        DIAG_LOG_E <<"DiagClearDtc is Failed!";
        rt.ret = diag::clear::dtc::VResult::E_NOT_OK;
    }
    else
    {
        rt.ret = diag::clear::dtc::VResult::E_OK;
        DIAG_LOG_I << "DiagClearDtc is Success" << responseData.size();
    }

    promise.set_value(rt);

    return promise.get_future();
}

}   // end of namespace MDiag
}   // end of namespace Diag
