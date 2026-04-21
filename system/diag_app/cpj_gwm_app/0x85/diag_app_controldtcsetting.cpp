#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_controldtcsetting.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp { 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102,3008,3010 EOF
GenericControlDtcSettingUdsServiceAppl::GenericControlDtcSettingUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x85"))
{
    std::cout << "[INFO] Control DTC setting constructor called" << std::endl;
}

GenericControlDtcSettingUdsServiceAppl::~GenericControlDtcSettingUdsServiceAppl()
{
    std::cout << "[INFO] Control DTC setting destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericControlDtcSettingUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

   std::vector<uint8_t> request_msg;

   bool    subfunctionAvailable { false };
   uint8_t subFunction { 0U };
   uint8_t suppressPosRspMsgIndicationBit { 0U };
   std::int32_t result{0};

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

   if( !request_data.empty() )
   {
        subFunction          = request_data[0] & 0x7FU; // mask out SPR bit
        suppressPosRspMsgIndicationBit = request_data[0] & 0x80U; // SPR bit
        if((subFunction == 0x01U) || (subFunction == 0x02U))
        {
            subfunctionAvailable = true;
        }
   }
   if( subfunctionAvailable )
   {
        std::cout << "85: 1." << std::endl;
        switch( subFunction )
        {
            case 0x01:
            {
                request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
                request_msg.push_back(0x01); // Keep the SPR bit cleared in the request message
                int result = ipc_request_response(request_msg, response_msg);

                result = ipc_request_response(request_msg, response_msg);
                if (result > 0 && response_msg[0] == POS_RESP_CONTROL_DTC)
                {
                    std::cout << "85: 2." << std::endl;
                    ara::diag::GenericUDSService::OperationOutput output;
                    if (suppressPosRspMsgIndicationBit == 0x00U)
                    {
                        output.responseData = { response_msg[1] };
                    }

                    promise.set_value(output);
                }
                else
                {
                    std::cout << "85: 3." << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                }
                break;
            }
            break;
            case 0x02:
            {
                request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
                request_msg.push_back(0x02); // Keep the SPR bit cleared in the request message
                int result = ipc_request_response(request_msg, response_msg);

                result = ipc_request_response(request_msg, response_msg);
                if (result > 0 && response_msg[0] == POS_RESP_CONTROL_DTC)
                {
                    std::cout << "85: 4." << std::endl;
                    ara::diag::GenericUDSService::OperationOutput output;
                    if (suppressPosRspMsgIndicationBit == 0x00U)
                    {
                        output.responseData = { response_msg[1] };
                    }

                    promise.set_value(output);
                }
                else
                {
                    std::cout << "85: 5." << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                }
                break;
            }
            case 0x81:
            {
                std::cout << "85: 6." << std::endl;
                request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
                request_msg.push_back(0x81); // Keep the SPR bit cleared in the request message
                int result = ipc_request_response(request_msg, response_msg);

                result = ipc_request_response(request_msg, response_msg);
                break;
            }
            break;
            case 0x82:
            {
                std::cout << "85: 7." << std::endl;
                request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
                request_msg.push_back(0x82); // Keep the SPR bit cleared in the request message
                int result = ipc_request_response(request_msg, response_msg);

                result = ipc_request_response(request_msg, response_msg);
                break;
            }
            default:
            {
                std::cout << "85: 8." << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
                break;
            }
        }
    }
    else
    {
        std::cout << "85: 9." << std::endl;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
    }
    return promise.get_future();
}
} // namespace diagapp
