#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "promise.h"

#include <iostream>
#include <cstdint>
#include <diag_uds_nrc_error_domain.h>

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

    

   DataIdentifier_MyPort::Output output;
   // output.value = 0x04;
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;

    if (!initialize_ipc()) {
        printf(" initialize IPC failed.\n");
        promise.SetError(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
        return promise.get_future();
    }
     const uint16_t did_to_request = 0x0457;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(0x22); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> 8));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & 0xFF)); 

    std::vector<uint8_t> response_msg(4096); 
    int result = ipc_request_response(request_msg, response_msg);


   

    
     if (result > 0 && response_msg[0] == 0x62) {
        
        output.value = response_msg[3]; 
        promise.set_value(output);
    } else {
        // Handle timeout or error
        printf("Failed to get response from MCU. Result: %d\n", result);
        
    }
    

    std::cout << "[INFO] Returning value: " << static_cast<int>(output.value) << std::endl;
    
    return promise.get_future();
}

} // namespace diagapp