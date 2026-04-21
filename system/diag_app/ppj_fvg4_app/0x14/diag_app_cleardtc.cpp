#include "diag_app_ipc.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include "diag_app_cleardtc.h"

#include <iostream>
#include <chrono> 
#include <thread> 

using diagapp::SID_CLEAR_DTC;
using diagapp::POS_RESP_CLEAR_DTC;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::NRC_78;



namespace diagapp { 
//PRQA S 4632,4331,2008,1800,2427,4117,3803,4208,4070,4102,2017,2323 EOF
GenericClearDtcUdsServiceAppl::GenericClearDtcUdsServiceAppl(const ara::core::StringView& context)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x14")}
{
    std::cout << "[INFO] clear dtc constructor called" << std::endl;
}

GenericClearDtcUdsServiceAppl::~GenericClearDtcUdsServiceAppl() noexcept
{
    std::cout << "[INFO] clear dtc destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericClearDtcUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
   std::ignore = sid;
   std::ignore = request_data;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

  
    

    /* if (sid != SID_READ_DTC_INFORMATION) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kServiceNotSupported));
        return promise.get_future();
    }*/

  /* if (request_data.size() > 0) {
        std::vector<uint8_t> response = {};
        ara::diag::GenericUDSService::OperationOutput output;
        output.responseData = response;
        promise.set_value(output);
        return promise.get_future();
    } else {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
        return promise.get_future();
    }*/

       
   std::vector<uint8_t> request_msg;
   uint8_t txid = 0;
   
   request_msg.push_back(SID_CLEAR_DTC); // SID for ClearDTC
   

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
  /* int result = ipc_request_response(request_msg, response_msg);

   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_CLEAR_DTC) {
        std::vector<uint8_t> response = {};
        ara::diag::GenericUDSService::OperationOutput output;
        output.responseData = response;
        promise.set_value(output);
        return promise.get_future();
    } else {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();*/

    const int result = ipc_request_response(request_msg, response_msg);
    if (result > 0 && response_msg[0] == NRC_78)
    {
        txid = response_msg[1];
        std::vector<uint8_t> poll_response(MAX_RESP_BUFFER_SIZE);

        while (true)
        {
            std::vector<uint8_t> poll_msg;
            poll_msg.push_back(0x14);
            poll_msg.push_back(txid);
            const int poll_result = ipc_request_response(poll_msg, poll_response);
            std::ignore = poll_result;
            if (poll_response[0] == NRC_78)
            {
                // Still pending
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else if (poll_response[0] == POS_RESP_CLEAR_DTC)
            {
                break;
            }
            else
            {
                // Unexpected response
                break;
            }
        }
        ara::diag::GenericUDSService::OperationOutput output{};
        const std::vector<uint8_t> response = {};
        output.responseData = response;
        promise.set_value(output);
        return promise.get_future();
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}


/*void GenericUdsServiceAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
      std::ignore = cancellation_handler_test;
}*/



} // namespace diagapp

