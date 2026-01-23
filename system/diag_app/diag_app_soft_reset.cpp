
#include "diag_app_soft_reset.h" 
#include "diag_app_ipc.h"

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


namespace diagapp { 


EcuResetSoftResetHandler::EcuResetSoftResetHandler( const ara::core::StringView& root_ctx )
  
   : ara::diag::EcuResetRequest(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_EcuSoftReset")
     )
{
    std::cout << "[INFO] EcuResetSoftResetHandler constructor called" << std::endl;
    //
}

EcuResetSoftResetHandler::~EcuResetSoftResetHandler()
{
    std::cout << "[INFO] EcuResetSoftResetHandler destructor called" << std::endl;
 
}

ara::core::Future<void> EcuResetSoftResetHandler::EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
    std::cout << "EnableRapidShutdown called (dummy success)." << std::endl;
    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
}

ara::core::Future<void> EcuResetSoftResetHandler::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler )
{
  
     std::cout << "[INFO] EcuResetSoftResetHandler::RequestReset called, resetType: "
              << static_cast<uint32_t>(resetType) << ", id: ";

  


    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    ara::core::Promise<void, ara::core::ErrorCode> promise;
    

      
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_ECU_RESET); // SID
    request_msg.push_back(SUBFUNC_SOFT_RESET);   
 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);


   

    
     if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_ECU_RESET) {
        
        
        promise.set_value();
    } else 
    {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    
    return promise.get_future();
}


void EcuResetSoftResetHandler::ExecuteReset(const ara::diag::MetaInfo& metaInfo) {
    std::cout << "[INFO] EcuResetSoftResetHandler::ExecuteReset called." << std::endl;
    std::ignore = metaInfo;


    std::cout << "[INFO] Simulating actual hard reset trigger on MCU via IPC." << std::endl;
    
}



} // namespace diagapp