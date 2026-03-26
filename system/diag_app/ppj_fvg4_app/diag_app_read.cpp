#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

using diagapp::SID_READ_DID;
using diagapp::POS_RESP_READ_DID;
using diagapp::ARRAY_INDEX_0;
using diagapp::MAX_RESP_BUFFER_SIZE;

extern bool g_reset_flag;
// Add for STM state request
#include "sm_manager.hpp" 
#include <string>
#include <cstdio>

namespace diagapp {

MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    /* Set OTA flag using echo */
    (void)system("echo 1 > /ota/ota_update_request.txt");
    g_reset_flag = 1;
    
    DataIdentifier_MyPort::Output output;
  
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;

    // Add for STM state request
    // ============================================================
    // Once DID 0x0458 requested, will check current state first
    // if S_On, trigger S_On -> S_Ota
    // if S_Ota, do nothing
    // ============================================================
    if (SMManager::Instance().IsReady()) {
        
        // 1. get current state
        std::string currentState;
        bool inTransition = false;
        bool getStateSuccess = SMManager::Instance().GetCurrentState(currentState, inTransition);

        if (getStateSuccess) {
            // check current
            bool isAlreadyOta = (currentState.find("S_Ota") != std::string::npos);

            if (isAlreadyOta) {
                printf("[DIAG_SM] DID 0x0458 Read: Already in OTA mode ('%s'). Skipping transition.\n", currentState.c_str());
            } else {
                // trigger state change
                printf("[DIAG_SM] DID 0x0458 Read: Current state is '%s'. Triggering ON->OTA...\n", currentState.c_str());
                std::string switchResult = SMManager::Instance().TriggerOnToOta();
                
                printf("[DIAG_SM] DID 0x0458 Read: Transition Result=%s\n", switchResult.c_str());
            }
        } else {
            // error case
            printf("[DIAG_SM] DID 0x0458 Read: Failed to read current state. Attempting transition anyway...\n");
            std::string switchResult = SMManager::Instance().TriggerOnToOta();
            printf("[DIAG_SM] DID 0x0458 Read: Transition Result=%s\n", switchResult.c_str());
        }

    } else {
        printf("[DIAG_SM] Warning: State Machine not ready, skipping transition logic.\n");
    }

    if (!g_ipc_is_ready) {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    
    const uint16_t did_to_request = MPU_DID;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    int result = ipc_request_response(request_msg, response_msg);
    
    if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        
        output.value = response_msg[ARRAY_INDEX_3]; 
        promise.set_value(output);
    } else {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    
    return promise.get_future();
}

} // namespace diagapp