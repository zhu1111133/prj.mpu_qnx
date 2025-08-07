
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "DiagVariantClient.h"
#include "PromiseNoException.h"
#include "DiagCSystemInfoHandlers.h"
#include "ara/diag/conversation.h"
#include "DiagLCMClient.h"
#include "DiagIncHandler.h"
#include "DiagSecurityClient.h"
namespace Diag {
namespace MDiag {
namespace CSystemInfo {

using diag::rbcommon::proxy::DiagVariantClient;
using diag::rbcommon::proxy::DiagLCMClient;
using diag::rbcommon::proxy::DiagSecurityClient;

/*DID Length*/
static constexpr uint8_t SYSTEM_VEHICLE_SPARE_PN_DATA_LENGTH = 16u;
static constexpr uint8_t SYSTEM_VEHICLE_SW_PN_DATA_LENGTH = 16u;
static constexpr uint8_t SYSTEM_VEHICLE_ECU_HW_NUM_DATA_LENGTH = 24u;
static constexpr uint8_t SYSTEM_VEHICLE_ECU_SW_NUM_DATA_LENGTH = 24u;
static constexpr uint8_t SYSTEM_SUPPLIER_IDENTIFIER_DATA_LENGTH = 10u;
static constexpr uint8_t SYSTEM_ECU_SERIAL_NUM_DATA_LENGTH = 36u;
static constexpr uint8_t SYSTEM_VIN_DATA_IDENTIFIER_DATA_LENGTH = 17u;
static constexpr uint8_t SYSTEM_BOOTLOADER_VERSION_DATA_LENGTH = 32u;

static constexpr uint8_t CUSTOM_SYS_NORMAL = 0u;
static constexpr uint8_t CUSTOM_SYS_PRODUCTION = 1u;
static constexpr uint8_t RB_SYS_NORMAL = 0u;
static constexpr uint8_t RB_SYS_CF = 5u;

const std::map<uint8_t, uint8_t> SYS_MODE =
{
    {CUSTOM_SYS_NORMAL, RB_SYS_NORMAL},
    {CUSTOM_SYS_PRODUCTION, RB_SYS_CF}
};

static eDiaResult syncSystemInfotoMcu(uint8_t& msg_id, const std::vector<uint8_t>& msg_data) //PRQA S 4283 #RB_DEVIATION_PJ-W3_qacpp_4283
{
    eDiaResult retCode = eDiaResult::DIA_SUCCESS;

    std::vector<uint8_t> responseData;

    const SendIncStatus status = DiagIncHandler::getInstance().sendIncMsg(MASTER_MCU,msg_id, msg_data,responseData);

    switch (status)
    {
        case SendIncStatus::FAILURE:
        {
            DIAG_LOG_E <<"DiagMasterMcuHandler is Failed!";
            retCode = eDiaResult::DIA_FAILED;
            break;
        }
        case SendIncStatus::POSITIVE_RESP:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler is positive resp!"<< bin2hexstr(responseData, true);
            retCode = eDiaResult::DIA_SUCCESS;
            break;
        }
        case SendIncStatus::NEGATIVE_RESP:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler is nagative resp!";

            retCode = eDiaResult::DIA_FAILED;

            break;
        }
        default:
        {
            DIAG_LOG_D <<"DiagMasterMcuHandler unrecognized inc status: " << static_cast<uint8_t>(status);
            retCode = eDiaResult::DIA_FAILED;
        }
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadBootSoftwareVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadBootSoftwareVersion --";

    auto version = DiagVariantClient::getInstance().getFBLVersion();

    if (version.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadBootSoftwareVersion size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(version.size() < SYSTEM_BOOTLOADER_VERSION_DATA_LENGTH)
    {
        version.append((SYSTEM_BOOTLOADER_VERSION_DATA_LENGTH-version.size()),' '); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(version.begin(), version.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadActiveDiagnosticSession)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadActiveDiagnosticSession --";

    //cstd::vector<uint8_t> status;
    auto conversations = ara::diag::Conversation::GetAllConversations();

    if (conversations.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadActiveDiagnosticSession size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    const auto res = conversations[0].get().GetDiagnosticSession();
    DIAG_LOG_D << "Read() session is " << static_cast<uint8_t>(res.Value());
    const auto diagSession = static_cast<uint8_t>(res.Value());
    vendor_response.push_back(diagSession);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadVehicleManuFacturerSn)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadVehicleManuFacturerSn --";

    auto vehicleSparePn = DiagVariantClient::getInstance().getSparePartNumber();

    if (vehicleSparePn.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadVehicleManuFacturerSn size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(vehicleSparePn.size() < SYSTEM_VEHICLE_SPARE_PN_DATA_LENGTH)
    {
        vehicleSparePn.append((SYSTEM_VEHICLE_SPARE_PN_DATA_LENGTH-vehicleSparePn.size()),' '); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(vehicleSparePn.begin(), vehicleSparePn.end());

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteVehicleManuFacturerSn)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] WriteVehicleManuFacturerSn --";

    std::string in;

    std::ignore = in.assign(vendor_request.begin(),std::find(vendor_request.begin(), vendor_request.end(), 0x20)); // drop data after 0x20 (ASCII of space)
    DIAG_LOG_D << "Write() vehicle spare part num size is: " << in.size() << " content is " << in;
    const auto isSuccess = DiagVariantClient::getInstance().setSparePartNumber(in);

    if(SysInfoResult::kSuccess != isSuccess)
    {
        DIAG_LOG_E << "WriteVehicleManuFacturerSn failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "WriteVehicleManuFacturerSn to successed";
        uint8_t msg_id = getServiceId(); //sid
        std::vector<uint8_t> msg_data;
        msg_data.clear();
        msg_data.push_back(static_cast<uint8_t>(getId() >> 8 & 0xFF));
        msg_data.push_back(static_cast<uint8_t>(getId() & 0xFF));
        std::ignore = msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        retCode = static_cast<int32_t>(syncSystemInfotoMcu(msg_id, msg_data));
    }

    return retCode;    
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadVehicleECUSoftwareVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadVehicleECUSoftwareVersion --";

    //std::vector<uint8_t> status;
    auto vehicleSwNum = DiagVariantClient::getInstance().getManufacturerEcuSWVersion();

    if (vehicleSwNum.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadVehicleECUSoftwareVersion size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(vehicleSwNum.size() < SYSTEM_VEHICLE_ECU_SW_NUM_DATA_LENGTH)
    {
        vehicleSwNum.append((SYSTEM_VEHICLE_ECU_SW_NUM_DATA_LENGTH-vehicleSwNum.size()),' ');   /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(vehicleSwNum.begin(), vehicleSwNum.end());
    return retCode;
}


DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadVehicleECUHardwareVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadVehicleECUHardwareVersion --";

    auto hwNumber = DiagVariantClient::getInstance().getHardwareNumber();

    if (hwNumber.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadVehicleECUHardwareVersion size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(hwNumber.size() < SYSTEM_VEHICLE_ECU_SW_NUM_DATA_LENGTH)
    {
        hwNumber.append((SYSTEM_VEHICLE_ECU_SW_NUM_DATA_LENGTH-hwNumber.size()),' ');   /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(hwNumber.begin(), hwNumber.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteVehicleECUHardwareVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] WriteVehicleECUHardwareVersion --";

    std::string in;

    std::ignore = in.assign(vendor_request.begin(),std::find(vendor_request.begin(), vendor_request.end(), 0x20)); // drop data after 0x20 (ASCII of space)
    DIAG_LOG_D << "Write() Write Vehicle ECU Hardware Version size is: " << in.size() << " content is " << in;
    const auto isSuccess = DiagVariantClient::getInstance().setHardwareNumber(in);

    if(SysInfoResult::kSuccess != isSuccess)
    {
        DIAG_LOG_E << "WriteVehicleECUHardwareVersion failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "WriteVehicleECUHardwareVersion to successed";

        uint8_t msg_id = getServiceId(); //sid
        std::vector<uint8_t> msg_data;
        msg_data.clear();
        msg_data.push_back(static_cast<uint8_t>(getId() >> 8 & 0xFF));
        msg_data.push_back(static_cast<uint8_t>(getId() & 0xFF));
        std::ignore = msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        retCode = static_cast<int32_t>(syncSystemInfotoMcu(msg_id, msg_data));
    }

    return retCode;    
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadVehicleECUSoftwareVersionPn)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadVehicleECUSoftwareVersionPn --";

    auto vehicleSwPn = DiagVariantClient::getInstance().getManufacturerLogisticSWPartNumber();

    if (vehicleSwPn.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadVehicleECUSoftwareVersionPn size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(vehicleSwPn.size() < SYSTEM_VEHICLE_SW_PN_DATA_LENGTH)
    {
        vehicleSwPn.append((SYSTEM_VEHICLE_SW_PN_DATA_LENGTH-vehicleSwPn.size()),' ');  /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(vehicleSwPn.begin(), vehicleSwPn.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteVehicleECUSoftwareVersionPn)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] WriteVehicleECUSoftwareVersionPn --";

    std::string in;

    std::ignore = in.assign(vendor_request.begin(),std::find(vendor_request.begin(), vendor_request.end(), 0x20)); // drop data after 0x20 (ASCII of space)

    const auto isSuccess = DiagVariantClient::getInstance().setSoftwarePartNumber(in);

    if(SysInfoResult::kSuccess != isSuccess)
    {
        DIAG_LOG_E << "WriteVehicleECUSoftwareVersionPn failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "WriteVehicleECUSoftwareVersionPn to successed";
        uint8_t msg_id = getServiceId(); //sid
        std::vector<uint8_t> msg_data;
        msg_data.clear();
        msg_data.push_back(static_cast<uint8_t>(getId() >> 8 & 0xFF));
        msg_data.push_back(static_cast<uint8_t>(getId() & 0xFF));
        std::ignore = msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        retCode = static_cast<int32_t>(syncSystemInfotoMcu(msg_id, msg_data));
    }
    DIAG_LOG_D << "Write Vehicle ECU Software Version Pn: " << in.size() << " content is " << in;

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSystemSupplierId)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadSystemSupplierId Status --";

    auto supplierIdentifier = DiagVariantClient::getInstance().getSystemSupplierIdentifier();

    if (supplierIdentifier.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadSystemSupplierId size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(supplierIdentifier.size() < SYSTEM_SUPPLIER_IDENTIFIER_DATA_LENGTH)
    {
        supplierIdentifier.append((SYSTEM_SUPPLIER_IDENTIFIER_DATA_LENGTH-supplierIdentifier.size()),' ');  /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    vendor_response.assign(supplierIdentifier.begin(), supplierIdentifier.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadEcuSerialNumberId)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadEcuSerialNumberId --";

    //std::vector<uint8_t> status;
    auto ecuSerialNum = DiagVariantClient::getInstance().getEcuSerialNumber();

    if (ecuSerialNum.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadEcuSerialNumberId size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(ecuSerialNum.begin(), ecuSerialNum.end());

    if(ecuSerialNum.size() < SYSTEM_ECU_SERIAL_NUM_DATA_LENGTH)
    {
        vendor_response.insert(vendor_response.end(), (SYSTEM_ECU_SERIAL_NUM_DATA_LENGTH-ecuSerialNum.size()), 0xff);  /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteEcuSerialNumberId)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    std::string in;
    
    std::ignore = in.assign(vendor_request.begin(), vendor_request.end());

    const auto isSuccess = DiagVariantClient::getInstance().setEcuSerialNumber(in);

    if(SysInfoResult::kSuccess != isSuccess)
    {
        DIAG_LOG_E << "WriteEcuSerialNumberId failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_D << "WriteEcuSerialNumberId variant successed";

        uint8_t msg_id = getServiceId(); //sid
        std::vector<uint8_t> msg_data;
        msg_data.clear();
        msg_data.push_back(static_cast<uint8_t>(getId() >> 8 & 0xFF));
        msg_data.push_back(static_cast<uint8_t>(getId() & 0xFF));
        std::ignore = msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        retCode = static_cast<int32_t>(syncSystemInfotoMcu(msg_id, msg_data));
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadVINDataIdentifier)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadVINDataIdentifier --";

    //std::vector<uint8_t> status;
    auto vindata = DiagVariantClient::getInstance().getVinDataIdentifier();

    if (vindata.empty())
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadVINDataIdentifier size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    if(vindata == "0")
    {
        vendor_response.assign(SYSTEM_VIN_DATA_IDENTIFIER_DATA_LENGTH, 0xFF);  /*PRQA S 3018 ++*/ /*PRQA S 3137 ++*/ /*PRQA S 3717 ++*/
    }
    else
    {
        DIAG_LOG_D << "Read() get vin size()"<< vindata.size();
        vendor_response.assign(vindata.begin(), vindata.end());
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteVINDataIdentifier)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    bool invalidflag{true};

    for(const auto& value : vendor_request)
    {
        if(value != 0xFF)
        {
            invalidflag = false;
            break;
        }
    }

    if(invalidflag)
    {
        DIAG_LOG_E << "WriteVINDataIdentifier failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    std::string in;
    
    std::ignore = in.assign(vendor_request.begin(), vendor_request.end());

    const auto isSuccess = DiagVariantClient::getInstance().setVinDataIdentifier(in);

    if(SysInfoResult::kSuccess != isSuccess)
    {
        DIAG_LOG_E << "WriteVINDataIdentifier variant failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        DIAG_LOG_E << "WriteVINDataIdentifier variant successed";

        uint8_t msg_id = getServiceId(); //sid
        std::vector<uint8_t> msg_data;
        msg_data.clear();
        msg_data.push_back(static_cast<uint8_t>(getId() >> 8 & 0xFF));
        msg_data.push_back(static_cast<uint8_t>(getId() & 0xFF));
        std::ignore = msg_data.insert(msg_data.end(), vendor_request.begin(), vendor_request.end());
        retCode = static_cast<int32_t>(syncSystemInfotoMcu(msg_id, msg_data));
    }

    return retCode;
}



DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadADCCParameterConfigOne)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadADCCParameterConfigOne --";

    std::vector<uint8_t> adccParameterCfg1Data;
    adccParameterCfg1Data.push_back(0xFB);
    adccParameterCfg1Data.push_back(0xFC);
    adccParameterCfg1Data.push_back(0x02);
    adccParameterCfg1Data.push_back(0xC0);

    vendor_response.assign(adccParameterCfg1Data.begin(), adccParameterCfg1Data.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadADCCParameterConfigTwo)
{
    constexpr int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadADCCParameterConfigTwo Status --";

    std::vector<uint8_t> adccParameterCfg2Data;
    adccParameterCfg2Data.push_back(0xDF);
    adccParameterCfg2Data.push_back(0x00);
    adccParameterCfg2Data.push_back(0x00);
    adccParameterCfg2Data.push_back(0x00);

    vendor_response.assign(adccParameterCfg2Data.begin(), adccParameterCfg2Data.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadProductionMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadProductionMode --";

    uint8_t status = 0xFFu;
    
    const bool isSuccess = DiagLCMClient::getInstance().getSystemMode(status);
    
    const auto compare_func = [status](const std::pair<uint8_t, uint8_t>& iter) -> bool { return (iter.second == status); };

    if(!isSuccess)
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadProductionMode Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        const auto iter = std::find_if(SYS_MODE.begin(), SYS_MODE.end(), compare_func);
        if (iter != SYS_MODE.end())
        {
            DIAG_LOG_D << "Read(): master soc sys mode is correct: " << (iter->first);
            retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
            vendor_response.assign({iter->first});
        }
        else
        {
            DIAG_LOG_E << "Read(): master soc sys mode is not correct: " << status;
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteProductionMode)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    const auto iter = SYS_MODE.find(vendor_request[0]);

    if (iter != SYS_MODE.end())
    {
        DIAG_LOG_D << "Write(): WriteProductionMode is valid: " << vendor_request[0];
        const uint8_t mode = iter->second;

        const bool isSuccess = DiagLCMClient::getInstance().setSystemMode(mode);

        if(!isSuccess)
        {
            DIAG_LOG_E << "WriteProductionMode failed";
            retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        }
        else
        {
            retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
            DIAG_LOG_D << "WriteProductionMode to successed";
        }
    }
    else
    {
        DIAG_LOG_E << "WriteProductionMode failed" << vendor_request[0];
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED); 
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSignaturePublicKeyStatus)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "----[DiagCSysteminfoHandler] ReadSignaturePublicKeyStatus --";

    SignatureKeyType status = SignatureKeyType::SIGNATURE_KEY_NONE;

    const bool isSuccess = DiagSecurityClient::getInstance().GetSignatureKeyType(status);

    if(!isSuccess)
    {
        DIAG_LOG_E << "[DiagCSysteminfoHandler] ReadSignaturePublicKeyStatus Failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign({static_cast<uint8_t>(status)});
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    }
    return retCode;
}

} // namespace SystemInfo
} // namespace MDiag
} // namespace Diag
