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
GenericControlDtcSettingUdsServiceAppl::GenericControlDtcSettingUdsServiceAppl(const ara::core::StringView& context)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x85")}
{
    std::cout << "[INFO] Control DTC setting constructor called" << std::endl;
}

GenericControlDtcSettingUdsServiceAppl::~GenericControlDtcSettingUdsServiceAppl() noexcept = default;

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericControlDtcSettingUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
// PRQA S 2008 --

{
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

   std::vector<std::uint8_t> request_msg;

   bool    subfunctionAvailable { false };
   uint8_t subFunction { 0U };

    std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

   if( !request_data.empty() )
   {
        subFunction          = request_data[0];
        subfunctionAvailable = true;
   }
   if( subfunctionAvailable )
   {
        if(subFunction == 0x01 || subFunction == 0x02)
        {
           request_msg.push_back(SID_CONTROL_DTC); //SID for control DTC setting
           request_msg.push_back(subFunction);

           const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);
           if (result == diagapp::IpcResult::Ok && response_msg[0] == POS_RESP_CONTROL_DTC)
           {
                std::cout << "if [0x85] response_msg[0]: "
                          << static_cast<unsigned int>(response_msg[0]) << std::endl;
                ara::diag::GenericUDSService::OperationOutput output{};
                output.responseData = { subFunction };
                promise.set_value(output);
           }
           else
           {
               std::cout << "else [0x85] response_msg[0]: "
                         << static_cast<unsigned int>(response_msg[0]) << std::endl;
               promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
           }
        }
        else
        {
           promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        }
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
    }
   return promise.get_future();
}
} // namespace diagapp

