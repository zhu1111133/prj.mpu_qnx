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

   const uint8_t sub_function = request_data[0] & 0x7F;
   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

   if (request_data.size() > 0) 
   {
      std::vector<uint8_t> request_buffer(request_data.begin(), request_data.end());
      request_buffer.push_back(sid);
      request_buffer.push_back(static_cast<uint8_t>(sub_function));

      int result = ipc_request_response(request_buffer, response_msg);

      ara::diag::GenericUDSService::OperationOutput output;

      if (response_msg[ARRAY_INDEX_0] == POS_RESP_CONTROL_DTC)
      { 
         output.responseData = response_msg;
         promise.set_value(output);
      } 
      else 
      {
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
      }
   }
   else 
   {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
   }

   return promise.get_future();
}
} // namespace diagapp
