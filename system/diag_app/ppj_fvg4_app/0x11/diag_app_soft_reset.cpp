#include "diag_app_soft_reset.h" 
#include "diag_app_ipc.h"
#include "ara/diag/diag_error_domain.h"
// PRQA S 1060 EOF
// 1060 # Required include for error code enums used in this file; false positive, removal breaks build.
#include "ara/diag/diag_uds_nrc_error_domain.h"

// Basic C++ includes
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <exception>
#include <iostream>
#include <chrono> 
#include <thread> 


namespace {

ara::core::Future<void> MakeGeneralProgrammingFailureFuture() noexcept
{
    try {
        ara::core::Promise<void, ara::core::ErrorCode> promise;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        return promise.get_future();
    } catch (const std::exception&) {
        return {};
    }
}

} // namespace

using diagapp::SID_ECU_RESET;
using diagapp::POS_RESP_ECU_RESET;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;

namespace diagapp { 


EcuResetSoftResetHandler::EcuResetSoftResetHandler( const ara::core::StringView& root_ctx )
  
   : ara::diag::EcuResetRequest{
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuSoftReset")
     }
{
    
    std::cout << "[INFO] EcuResetSoftResetHandler constructor called" << std::endl;
}

EcuResetSoftResetHandler::~EcuResetSoftResetHandler() noexcept = default;

// PRQA S 2008 ++# Signature required by base class/interface; cannot change to reference.
ara::core::Future<void> EcuResetSoftResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::ignore = enable;
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;
    try {
        std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
        ara::core::Promise<void, ara::core::ErrorCode> promise;
        promise.set_value();
        return promise.get_future();
    } catch (const std::exception&) {
        return MakeGeneralProgrammingFailureFuture();
    }
}
// // PRQA S 2008 --

// PRQA S 2008 ++ # Signature required by base class/interface; cannot change to reference.
ara::core::Future<void> EcuResetSoftResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    try {
        std::cout << "[INFO] EcuResetSoftResetHandler::RequestReset called, resetType: "
                  << static_cast<uint32_t>(resetType) << ", id: ";

        std::ignore = id;
        std::ignore = metaInfo;
        std::ignore = cancellationHandler;

        ara::core::Promise<void, ara::core::ErrorCode> promise;

        // UDS ECU Reset request (SID + subfunction)
        std::vector<std::uint8_t> request_msg;
        request_msg.push_back(SID_ECU_RESET); // Service ID for ECU Reset
        request_msg.push_back(SUBFUNC_SOFT_RESET); // Soft-reset subfunction

        std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
        // Send request over IPC and wait for the response buffer to be filled
        const diagapp::IpcResult result = ipc_request_response(request_msg, response_msg);
        // On POSITIVE RESPONSE for ECU Reset, store the transaction id (tx_id) that will be acknowledged later in ExecuteReset.
        if (result == diagapp::IpcResult::Ok && response_msg[ARRAY_INDEX_0] == POS_RESP_ECU_RESET) {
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
    } catch (const std::exception&) {
        return MakeGeneralProgrammingFailureFuture();
    }
}
// PRQA S 2008 --

void EcuResetSoftResetHandler::ExecuteReset(const ara::diag::MetaInfo& metaInfo) {

    try {
        std::cout << "[INFO] EcuResetSoftResetHandler::ExecuteReset called." << std::endl;
        std::ignore = metaInfo;
        // Send back the same tx_id received earlier(in RequestReset method) so the MCU can match this ACK to the original request.
        std::vector<std::uint8_t> ack_msg;
        ack_msg.push_back(SID_ACK);
        ack_msg.push_back(this->tx_id_from_response);
        // Send the ACK over IPC to trigger the actual soft-reset on the MCU
        std::ignore = ipc_send_msg(ack_msg);

        std::cout << "[INFO] Soft reset trigger on MCU via IPC." << std::endl;
    } catch (const std::exception&) {
        return;
    }

}



} // namespace diagapp
