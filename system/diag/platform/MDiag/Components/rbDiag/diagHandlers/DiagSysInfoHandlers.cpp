#include <fstream>

#include "DiagSysInfoHandlers.h"
#include "DiagLog.h"
#include "DiagType.h"
#include "DiagUtilities.h"
#include "DiagVariantClient.h"
#include "PromiseNoException.h"

namespace Diag {
namespace MDiag {
namespace SysInfo {

using diag::rbcommon::proxy::DiagVariantClient;

//marco define handler class static member:myFactory and method:IMessageIdHandler
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadHwVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read Master SOC Hw Version --";

    auto hwVersionData = DiagVariantClient::getInstance().getHwVersion();

    if(hwVersionData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read hwVersionData size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(hwVersionData.begin(),hwVersionData.end());
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSwVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read Master SOC Sw Version --";

    auto swVersionData = DiagVariantClient::getInstance().getSystemSupplierECUSoftwareVersionNumber();

    if(swVersionData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read swVersionData size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(swVersionData.begin(),swVersionData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read Sw Version data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}


DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadProductPartNumber)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read ProductPartNumber --";

    auto resultData = DiagVariantClient::getInstance().getProductPartNumber();

    if(resultData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read ProductPartNumber size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resultData.begin(),resultData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read ProductPartNumber data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadProductSerialNumber)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read ProductSerialNumber --";

    auto resultData = DiagVariantClient::getInstance().getProductSerialNumber();

    if(resultData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read ProductSerialNumber size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resultData.begin(),resultData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read ProductSerialNumber data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadHDMapVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read HDMap version --";

    auto resultData = DiagVariantClient::getInstance().getHDMapVersion();

    if(resultData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read HDMap version is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(resultData.begin(),resultData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read HDMap version data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteProductPartNumber)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] WriteProductPartNumber --";
    std::string in;
    std::ignore = in.assign(vendor_request.begin(),vendor_request.end());
    const auto result = DiagVariantClient::getInstance().setProductPartNumber(in);
    if(result == SysInfoResult::kUnKnown )
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] WriteProductPartNumber failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(WriteProductSerialNumber)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] WriteProductSerialNumber --";
    std::string in;
    std::ignore = in.assign(vendor_request.begin(),vendor_request.end());
    const auto result = DiagVariantClient::getInstance().setProductSerialNumber(in);
    if(result == SysInfoResult::kUnKnown )
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] WriteProductSerialNumber failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadBSWSwVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read Master Bsw Sw Version --";

    auto swVersionData = DiagVariantClient::getInstance().getBswSocVersion();

    if(swVersionData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read swVersionData size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(swVersionData.begin(),swVersionData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read Sw Version data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadSOCSwVersion)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read Master soc Sw Version --";

    auto swVersionData = DiagVariantClient::getInstance().getSOCSoftwareVersionNumber();

    if(swVersionData.size() == 0)
    {
        DIAG_LOG_E <<"[DiagSysInfoHandler] Read swVersionData size is 0";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
        return retCode;
    }

    vendor_response.assign(swVersionData.begin(),swVersionData.end());
    DIAG_LOG_I <<"----[DiagSysInfoHandler] Read Sw Version data--"<< bin2hexstr(vendor_response, true);
    return retCode;
}

bool readIDFromFile(const std::string& path, std::string& content) /*PRQA S 2642 #RB_DEVIATION_PJ-W3_qacpp_2642*/
{
    bool ret = false;
    content.clear();

    std::ifstream file(path, std::ios::in);
    if (!file)
    {
        DIAG_LOG_E << "[readIDFromFile] Fail to open file ";
        return ret;
    }

    content.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    if (file) {
        DIAG_LOG_D << "[readIDFromFile] Successfully read file " << path;
        ret = true;
    } else {
        DIAG_LOG_E << "[readIDFromFile] Failed to read the entire file " << path;
        DIAG_LOG_E << "[readIDFromFile] content is " << content;
    }

    file.close();
    return ret;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(ReadChipIDAndUID)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    DIAG_LOG_V <<"----[DiagSysInfoHandler] Read chip ID and UID --";

    std::string chip_id{};
    if (readIDFromFile("/sys/class/boardinfo/chip_id", chip_id))
    {
        chip_id.erase(chip_id.find_last_not_of("\r\n") + 1);
        DIAG_LOG_D << "----[DiagSysInfoHandler] chip id is " << chip_id;
        vendor_response.assign(chip_id.begin(),chip_id.end());
    }
    else
    {
        DIAG_LOG_E << "----[DiagSysInfoHandler] chip id read failed";
        return retCode;
    }
    std::string uid{};
    if (readIDFromFile("/sys/class/boardinfo/soc_uid", uid))
    {
        uid.erase(uid.find_last_not_of("\r\n") + 1);
        DIAG_LOG_D << "----[DiagSysInfoHandler] uid is " << uid;
        vendor_response.push_back(0x7Cu);       // instert a "|" for separate id
        vendor_response.insert(vendor_response.end(), uid.begin(),uid.end());
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    }
    else
    {
        DIAG_LOG_E << "----[DiagSysInfoHandler] uid read failed";
    }
    return retCode;
}

}
} // namespace MDiag
} // namespace Diag
