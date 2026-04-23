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
//PRQA S 2017,2323,4632,4331,2008,1800,4117,4102,3008,3010,4687,2427 EOF
GenericCommunicationControlUdsServiceAppl::GenericCommunicationControlUdsServiceAppl(const ara::core::StringView& root_ctx)
   : ara::diag::GenericUDSService(ara::core::InstanceSpecifier(ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x28"))
{
    std::cout << "[INFO] Communication Control constructor called" << std::endl;
}

GenericCommunicationControlUdsServiceAppl::~GenericCommunicationControlUdsServiceAppl()
{
    std::cout << "[INFO] Communication Control destructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericCommunicationControlUdsServiceAppl::HandleMessage(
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

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

   if( !request_data.empty() )
   {
        subFunction          = request_data[0] & 0x7FU; // mask out SPR bit
        suppressPosRspMsgIndicationBit = request_data[0] & 0x80U; // SPR bit
        if( (subFunction == 0x00U) || (subFunction == 0x01U) || (subFunction == 0x03U))
        {
            subfunctionAvailable = true;
        }
   }
   if( subfunctionAvailable )
   {
        std::cout << "28: 1." << std::endl;
        request_msg.push_back(sid); 
        for (size_t i = 0; i < request_data.size(); ++i)
        {
            request_msg.push_back(request_data[i]);
        }
    
        int result = ipc_request_response(request_msg, response_msg);
        
        if (result > 0)
        {
            if(response_msg[ARRAY_INDEX_0] == NRC_CONDITIONS_NOT_CORRECT) 
            {
                std::cout << "28: 2." << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));

            }  
            else if(response_msg[ARRAY_INDEX_0] == NRC_REQUEST_OUT_OF_RANGE) 
            {
                std::cout << "28: 3." << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        
            }
            else
            {
                // Positive response 
                std::cout << "28: 4." << std::endl;
                ara::diag::GenericUDSService::OperationOutput output;
                if (suppressPosRspMsgIndicationBit == 0x00U)
                {
                    output.responseData = {response_msg[0]};
                }
                promise.set_value(output);
            } 
        }
        else
        {
            std::cout << "28: 5." << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        }
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported));
    }
    return promise.get_future();
}
} // namespace diagapp
