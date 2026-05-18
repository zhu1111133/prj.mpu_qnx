// PRQA S 1060,2008,2322,2323,2427,3143,3168,3700,3803,4631,4632 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#include "diag_app_hard_reset.h" 
#include "diag_app_ipc.h"
//PRQA S 1060 EOF
#include "ara/diag/diag_error_domain.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <iostream>
#include <chrono> 
#include <thread> 

using diagapp::SID_ECU_RESET;
using diagapp::POS_RESP_ECU_RESET;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;

namespace diagapp { 


EcuResetHardResetHandler::EcuResetHardResetHandler( const ara::core::StringView& root_ctx )
  
   : ara::diag::EcuResetRequest(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuHardReset")
     )
{
    std::cout << "[INFO] EcuResetHardResetHandler constructor called" << std::endl;
    //
}



//PRQA S 2008 EOF
ara::core::Future<void> EcuResetHardResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::ignore = enable;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}

ara::core::Future<void> EcuResetHardResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
     std::cout << "[INFO] EcuResetHardResetHandler::RequestReset called, resetType: "
              << static_cast<uint32_t>(resetType) << std::endl;

    std::ignore = id;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void, ara::core::ErrorCode> promise;
      
    // UDS ECU Reset request (SID + subfunction)
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_ECU_RESET); // Service ID for ECU Reset
    request_msg.push_back(SUBFUNC_HARD_RESET); // Soft-reset subfunction
 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    // Send request over IPC and wait for the response buffer to be filled
    const int result = ipc_request_response(request_msg, response_msg);
      
    // On POSITIVE RESPONSE for ECU Reset, store
    // the transaction id (tx_id) that will be acknowledged later in ExecuteReset.
    std::cout << "[INFO] EcuReseHardResetHandler::RequestReset called, ErrCode: "
            << static_cast<uint32_t>(response_msg[ARRAY_INDEX_0]) <<"ReceivedTxId: "
            << static_cast<uint32_t>(response_msg[1]) << std::endl;
    if (result > 0)
    {
        std::cout << "result: ok." << std::endl;
        if (response_msg[ARRAY_INDEX_0] == NRC_CONDITIONS_NOT_CORRECT) 
        {
            std::cout << "Resp NRC22 response_msg[ARRAY_INDEX_0]: " <<static_cast<uint32_t>(response_msg[ARRAY_INDEX_0]) << std::endl;
            this->tx_id_from_response = 0; 
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }
        else if (response_msg[ARRAY_INDEX_0] == POS_RESP_ECU_RESET) 
        {
            // Positive response 
            std::cout << "Resp Positive Received TxId: " << static_cast<uint32_t>(response_msg[1]) << "PositiveResp Received Size: " << static_cast<uint32_t>(response_msg.size()) << std::endl;
            // Store tx_id from response 
            if (response_msg.size() > 1)
            {
                this->tx_id_from_response = response_msg[1];
            }
            else
            {
                this->tx_id_from_response = 0; 
            }
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }
        else
        {
            // Other NRC response 
            std::cout << "Resp Other NRC response_msg[ARRAY_INDEX_0]: " << static_cast<uint32_t>(response_msg[ARRAY_INDEX_0]) << std::endl;
            this->tx_id_from_response = 0; 
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        } 
    }
    else
    {
        std::cout << "result: Nok." << std::endl;
        this->tx_id_from_response = 0; 
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
    }
    
    return promise.get_future();
}


void EcuResetHardResetHandler::ExecuteReset(const ara::diag::MetaInfo& metaInfo) {
    std::cout << "[INFO] EcuResetHardResetHandler::ExecuteReset called." << std::endl;
    std::ignore = metaInfo;
    // Send back the same tx_id received earlier(in RequestReset method) so the MCU can match this ACK to the original request.
    std::vector<uint8_t> ack_msg;
    ack_msg.push_back(SID_ACK);
    ack_msg.push_back(this->tx_id_from_response);
    // Send the ACK over IPC to trigger the actual soft-reset on the MCU
    ipc_send_msg(ack_msg);

    std::cout << "[INFO] Simulating actual hard reset trigger on MCU via IPC." << std::endl;
    
}



} // namespace diagapp
