#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_reportsupportdtc.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp 
{ 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericReadDtcUdsServiceAppl::GenericReadDtcUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x19"))
{
    std::cout << "[INFO] DTC constructor called" << std::endl;
}

GenericReadDtcUdsServiceAppl::~GenericReadDtcUdsServiceAppl()
{
    std::cout << "[INFO] dtc destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericReadDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   std::vector<uint8_t> request_msg;
   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    if (request_data.size() > 0) 
    {
        while(true)
        {
            request_msg.push_back(SID_READ_DTC);
            request_msg.push_back(request_data[0]);
            std::int32_t result = ipc_request_response(request_msg, response_msg);
            
            if(response_msg[0] == NRC_78)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else if(response_msg[0] == POS_RESP_READ_DTC)
            {
                ara::diag::GenericUDSService::OperationOutput output;
                output.responseData = response_msg;
                promise.set_value(output);
                break;
            }
            else if(response_msg[0] == NRC_GENERAL_PROGRAMMING_FAILURE)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
                break;
            }
        }

        return promise.get_future();
    } 
    else 
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}

} // namespace diagapp
