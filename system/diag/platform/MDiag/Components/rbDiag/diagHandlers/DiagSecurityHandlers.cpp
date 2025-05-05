/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "DiagLog.h"
#include "DiagSecurityHandlers.h"
#include "DiagSecurityClient.h"
#include "DiagType.h"

namespace Diag{
namespace MDiag{
namespace Security{

using diag::rbcommon::proxy::DiagSecurityClient;

/**
* @brief The FirewallControl class is used for FirewallControl
*/
DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(FirewallControl)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    const auto switchFirewall = [this](uint8_t on_off)->bool
        {
            bool ret{false};
            std::string cmd = "";
            if(0 == on_off)   // disable firewall
            {
                cmd = "pfctl -d & pfctl -ef /system/etc/pf.conf 2>&1";
            }
            else if(1 == on_off)   // enable firewall
            {
                cmd = "pfctl -d & pfctl -ef /system/etc/pf_bosch.conf 2>&1";
            }
            else
            {
                return ret;
            }
            DIAG_LOG_D << "execute cmd: " << cmd;
            FILE* pipe = popen(cmd.c_str(), "r");   /*PRQA S 4117 # RB_DEVIATION_PJ-W3_qac_4117*/

            if (pipe == nullptr)
            {
                DIAG_LOG_E << "popen() failed!";
            }
            else
            {
                char *buffer = new char[128]();     /*PRQA S 4117 # RB_DEVIATION_PJ-W3_qac_4117*/
                const uint8_t rspLenth = static_cast<uint8_t>(fread(static_cast<void *>(buffer), 1, 128, pipe));
                if (rspLenth > 0)
                {
                    DIAG_LOG_I << "command return:" << static_cast<const char*>(buffer);  /*PRQA S 2956 # RB_DEVIATION_PJ-W3_qac_2956*/
                }
                delete[] buffer;    /*PRQA S 2956 # RB_DEVIATION_PJ-W3_qac_2956*/

                if (pclose(pipe) == -1)
                {
                    DIAG_LOG_E << "pclose() failed!";
                }
                ret = true;
            }

            return ret;
        };

    if(vendor_request.empty())
    {
        DIAG_LOG_E << "[DiagSecurityHandler] vendor_request is null ";
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }


    if(switchFirewall(vendor_request[0]))
    {
        DIAG_LOG_D << "switchFirewall to " << vendor_request[0] << " succeeded";
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    }
    else
    {
        DIAG_LOG_E << "switchFirewall failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_RESP(SetLifeCycle)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    const auto isSuccess = DiagSecurityClient::getInstance().SetLifecycle(vendor_request);

    if(!isSuccess)
    {
        DIAG_LOG_E << "SetLifeCycle failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        DIAG_LOG_D << "SetLifeCycle to successed";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(GetLifeCycle)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);

    uint8_t resp = 0u;
    const auto isSuccess = DiagSecurityClient::getInstance().GetLifecycle(resp);

    if(!isSuccess)
    {
        DIAG_LOG_E << "SetLifeCycle failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.push_back(resp);
        retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
        DIAG_LOG_D << "SetLifeCycle to successed";
    }

    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(InjectKey)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "-- InjectKey --";

    if(vendor_request.size() < 2)
    {
        DIAG_LOG_E << "InjectKey vendor_request is null ";
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    const uint8_t key_id = vendor_request[0];
    std::vector<uint8_t> result = {};

    DiagSecurityClient::getInstance().InjectKey(key_id,vendor_request,result);

    if (result.empty())
    {
        DIAG_LOG_E << "InjectKey failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(result.begin(), result.end());
        DIAG_LOG_I << "InjectKey successfully ";
    }
    return retCode;
}

DEF_HANDLER_FACTORY_AND_METHOD_IMPL(GetKeyInjectResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "GetKeyInjectResult";

    if(vendor_request.size() < 2)
    {
        DIAG_LOG_E << "GetKeyInjectResultvendor_request is null ";
        return static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }

    const uint8_t key_id = vendor_request[0];
    const uint8_t storage_location = vendor_request[1];
    std::vector<uint8_t> result = {};

    DiagSecurityClient::getInstance().GetKeyInjectResult(key_id,storage_location,result);

    if (result.empty())
    {
        DIAG_LOG_E << "GetKeyInjectResult failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(result.begin(), result.end());
        DIAG_LOG_I << "GetKeyInjectResult successfully ";
    }
    return retCode;
}


DEF_HANDLER_FACTORY_AND_METHOD_IMPL_UNUSE_REQ(GetALLKeyInjectResult)
{
    int32_t retCode = static_cast<int32_t>(eDiaResult::DIA_SUCCESS);
    DIAG_LOG_V << "GetALLKeyInjectResult";

    const std::vector<uint8_t> key_list = {0x01, 0x02, 0x03, 0x04,
                                     0x05, 0x06, 0x07, 0x08};
    std::vector<uint8_t> result = {};

    std::ignore = DiagSecurityClient::getInstance().GetALLKeyInjectResult(key_list,result);

    if (result.empty())
    {
        DIAG_LOG_E << "GetALLKeyInjectResult failed";
        retCode = static_cast<int32_t>(eDiaResult::DIA_FAILED);
    }
    else
    {
        vendor_response.assign(result.begin(), result.end());
        DIAG_LOG_I << "GetKeyInjectResult successfully ";
    }
    return retCode;
}
} // Security
} // MDiag
} // Diag
