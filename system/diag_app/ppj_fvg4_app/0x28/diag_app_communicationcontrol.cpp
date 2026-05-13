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
namespace
{
constexpr std::size_t kCommunicationControlRequestLength{2U};
}

GenericCommunicationControlUdsServiceAppl::GenericCommunicationControlUdsServiceAppl(const ara::core::StringView& context)
   : ara::diag::GenericUDSService{ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_CustomService_0x28")}
{
    std::cout << "[INFO] Communication Control constructor called" << std::endl;
}

GenericCommunicationControlUdsServiceAppl::~GenericCommunicationControlUdsServiceAppl() noexcept = default;

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<ara::diag::GenericUDSService::OperationOutput> GenericCommunicationControlUdsServiceAppl::HandleMessage(
    std::uint8_t sid,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
// PRQA S 2008 --

{
   
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<GenericUDSService::OperationOutput, ara::core::ErrorCode> promise;

    if (request_data.size() != kCommunicationControlRequestLength)
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kIncorrectMessageLengthOrInvalidFormat));
        return promise.get_future();
    }

    std::vector<std::uint8_t> request_msg;
    request_msg.push_back(sid);
    for (const auto& byte : request_data) {
        request_msg.push_back(byte);
    }
   

    std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
    const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);
      
    if (result == diagapp::IpcResult::Ok)
    {
        if(response_msg[ARRAY_INDEX_0] == NRC_CONDITIONS_NOT_CORRECT) 
        {
            std::cout << "if [0x28] response_msg[0]: "
                      << static_cast<unsigned int>(response_msg[ARRAY_INDEX_0]) << std::endl;
         
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
            return promise.get_future();

        }  
        else if(response_msg[ARRAY_INDEX_0] == NRC_REQUEST_OUT_OF_RANGE) 
        {
            std::cout << "else if [0x28] response_msg[0]: "
                      << static_cast<unsigned int>(response_msg[ARRAY_INDEX_0]) << std::endl;
            
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            return promise.get_future();
    
        }
        else
        {
            std::cout << "else [0x28] response_msg[0]: "
                      << static_cast<unsigned int>(response_msg[ARRAY_INDEX_0]) << std::endl;
            // Positive response 
            ara::diag::GenericUDSService::OperationOutput output{};
            output.responseData = {response_msg[0]};
            promise.set_value(output);
            return promise.get_future();
        } 
    }
    else
    {
        std::cout << "last else [0x28] response_msg[0]: "
                  << static_cast<unsigned int>(response_msg[ARRAY_INDEX_0]) << std::endl;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        return promise.get_future();
    }
}
} // namespace diagapp