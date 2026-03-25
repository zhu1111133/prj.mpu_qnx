#include "diag_app_hard_reset.h"
#include "diag_app_ipc.h"

#include "ara/diag/diag_error_domain.h"
#include "ara/diag/diag_uds_nrc_error_domain.h" // PRQA S 1060 # this is used in this file for setting NRC response!

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <iostream>
#include <chrono> 
#include <thread> 


namespace diagapp { 


EcuResetHardResetHandler::EcuResetHardResetHandler( const ara::core::StringView& root_ctx )
  
   : ara::diag::EcuResetRequest(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuHardReset")
     )
{
    std::cout << "[INFO] EcuResetHardResetHandler constructor called" << std::endl;
}

// PRQA S 2008  1 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify
ara::core::Future<void> EcuResetHardResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
    std::ignore = enable;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}

// PRQA S 2008  2 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify
ara::core::Future<void> EcuResetHardResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::cout << "[INFO] EcuResetHardResetHandler::RequestReset called, resetType: "
              << static_cast<uint32_t>(resetType) << ", id: ";

    if (id.has_value()) {

        std::cout << static_cast<uint32_t>(id.value_or(0));
    } else {
        std::cout << "N/A";
    }
    std::cout << std::endl;

    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void, ara::core::ErrorCode> promise;

    // UDS ECU Reset request (SID + subfunction)
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_ECU_RESET); // Service ID for ECU Reset
    request_msg.push_back(SUBFUNC_HARD_RESET); // Hard-reset subfunction

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    // Send request over IPC and wait for the response buffer to be filled
    const int32_t result = ipc_request_response(request_msg, response_msg);

    // On POSITIVE RESPONSE for ECU Reset, store
    // the transaction id (tx_id) that will be acknowledged later in ExecuteReset.
    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_ECU_RESET) {
        // Store tx_id from response 
        if (response_msg.size() > 1) {
            this->tx_id_from_response = response_msg[1];
        } else {
            this->tx_id_from_response = 0; 
        }
        
        promise.set_value();
    } else {
        
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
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
    std::ignore = ipc_send_msg(ack_msg);

    std::cout << "[INFO] Soft reset trigger on MCU via IPC." << std::endl;
}



} // namespace diagapp
