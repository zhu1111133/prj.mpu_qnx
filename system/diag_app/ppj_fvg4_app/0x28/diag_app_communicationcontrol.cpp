#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_communicationcontrol.h"

#include <iostream>
#include <chrono> 
#include <thread> 

namespace diagapp { 
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102 EOF
GenericComControlDtcUdsServiceAppl::GenericComControlDtcUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pCommunicationControl"))
{
    std::cout << "[INFO] com control constructor called" << std::endl;
}

GenericComControlDtcUdsServiceAppl::~GenericComControlDtcUdsServiceAppl()
{
    std::cout << "[INFO] com control destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericComControlDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
   std::ignore = sid;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

  
    

    /* if (sid != SID_READ_DTC_INFORMATION) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return promise.get_future();
    }*/

    if (request_data.size() > 0) {
        std::vector<uint8_t> response = {0x00};
        ara::diag::GenericUDSService::OperationOutput output;
        output.responseData = response;
        promise.set_value(output);
        return promise.get_future();
    } else {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        return promise.get_future();
    }

   /*const uint8_t subfunc_to_request = SUBFUNC_REPORT_SUPPORTED_DTC;
   std::vector<uint8_t> request_msg;
   
   request_msg.push_back(SID_READ_DID); // SID for ReadDTCInformation
   request_msg.push_back(static_cast<uint8_t>(subfunc_to_request)); // Subfunction for ReportSupportedDTC

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
   int result = ipc_request_response(request_msg, response_msg);

   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
      GenericUDSService::OperationOutput output;
      output.response_data = ara::core::Span<const std::uint8_t>(response_msg.data(), response_msg.size());
      promise.set_value(output);
   } else {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   }

   return promise.get_future();*/
}

/*void GenericUdsServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
      std::ignore = cancellation_handler_test;
}*/



} // namespace diagapp
